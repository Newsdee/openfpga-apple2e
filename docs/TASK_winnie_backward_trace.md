# TASK: Winnie-the-Pooh disk-1 validation failure — full-machine backward trace to first divergence

**Why:** The Pocket Apple IIe core fails a deterministic read on "Winnie the Pooh in the Hundred
Acre Wood" disk 1 (game prints *"problem with your disk drive"* before the disk-2 prompt). The
same WOZ image works on the MiSTer core (same-lineage engine) and AppleWin. Two speculative RTL
fixes were already tried and ruled out, and an external expert review (2026-12-03) concluded the
next step is **not another guessed mechanism** but: reproduce the actual failure in the
full-machine simulation, then trace the failing branch backward to the **first divergence**.

**You are working in:** `E:\MiSTer\Apple-II_FPGAdev\apple2e-pocket` (branch `main`).
Read `AGENTS.md` in this repo first (Quartus/Verilator environment, AV notes, build discipline),
then `docs/Winnie_Pocket_review_brief_2026-12-03.md` (full evidence + expert review + title-test
matrix). This task is its §8 method made concrete.

## 1. What is already established (do NOT re-derive)

| Fact | Evidence |
|------|----------|
| Deterministic failure: disk-1 validation read returns wrong data on Pocket only | HW on 3 bitstreams (baseline, +rescale, +cleaned-gate) — all fail |
| Same image works on MiSTer core and AppleWin | HW (MiSTer) + AppleWin run (user-confirmed) |
| Balance of Power fails on **both** MiSTer (no GH#1022 rescale — as predicted) and Pocket (rescale present) | HW 2026-12-03 — see brief §4.0 |
| All 35 tracks decode cleanly under an idealized IWM model (30 `D5 AA 96` prologs/track) → data + framing logic self-consistent | `tools/python/winnie_iwm.py` (runs in MSYS2 python; image: `E:\MiSTer\a2\Disks\Winnie\Winnie the Pooh in the Hundred Acre Wood disk 1.woz`) |
| The WOZ engine is essentially identical across the two cores: `woz_cell525.sv` byte-identical; `disk_ii_woz.sv` IWM logic-identical; `woz_floppy_controller.sv` identical except a reverted experiment; `flux_drive.v` differs only by the committed `xtrk_*` GH#1022 rescale | brief §4.1 (diff-verified) |
| GH#1022 cross-track rescale (committed `1246643`) is NOT the fix — HW: no regression, Winnie still fails | brief §3.1 |
| `disk_cleaned` weak-bit-noise gate was REVERTED (it inverted the WOZ `cleaned` flag's meaning per spec; uncommitted, gone) | brief §7b/§9 |
| `sd_buff_blk` (`woz_sd_buff_addr[13:9]`) was undriven in the top; now explicitly tied to 0 (`apf_stream_video_top.v`, uncommitted 1-line fix) — verify it stays in place | brief §5.2 |
| AppleWin debugger ground truth: breakpoint at `$C051` works; `TEXT.HOLE` buffers at `$05F8`/`$0578`; game subroutines `$B800`/`$B944`/`$BA00`/`$BE5A`; drive control regs `$C0E0`–`$C0EF` | investigation screenshots (owner has them) |
| Disk: WOZ 2.0, `cleaned=1 synced=1 WP=0`, **13-sector** (header byte 58 = 1), 35 tracks, prolog `D5 AA 96` | verified from header bytes |
| HW failure signature (2026-12-05 overlay series): during the title scroll the head **walks past the disk's track range** (T=14→0→14→4→48→68→104 on a 35-track disk), `R` (CPU data-port reads) **frozen** (~1380) for 56 s, controller `S=3` (IDLE) throughout, M/A toggling | 11 Pocket screenshots 2026-12-04/05; interpreted: a disk-search loop that never finds its target and never reads data |
| `C` (cached track) mirrors `T` even for unmapped tracks: the controller sets `current_track_id_side0` to the *requested* track for out-of-range requests with `bit_count=0` (ghost track) — **T=C proves nothing about data being loaded** | `woz_floppy_controller.sv` line ~1040 ("track not in WOZ map" branch) |
| `B` (blocks-1) is only valid during `S_READ_TRACK` (`(state==S_READ_TRACK) ? rd_chunk_m1 : 6'd0`) — B=00 in idle snapshots is expected | `woz_floppy_controller.sv` line 443 |
| **D-field delta destabilizes placement (do not re-ship)**: the build carrying the D= overlay field (`woz_data_last <= m_ram_do` latch in the top + 'D' glyph + gid[35:39] + `data_byte` port) failed disk loading in 2/2 rolls (01:02 build: dead; 08:51 build: clacking retries then `*` prompt); builds WITHOUT it worked (Dec 4 10:48, Dec 5 12:32 "build B"). Mechanism unproven (fanout load on `m_ram_do` or ~40 display ALMs shifting read-path placement) — 2:2 correlation only. The tap on `m_ram_do` must not be re-added without a different implementation + fitter-seed pinning + HW re-verification | 2026-12-05 A/B builds, user HW tests |

## 2. Hypothesis space (expert-ranked; trace to test, do not pre-commit)

1. **Transport latency / byte delivery** — Pocket: single-block SDRAM transport
   (`sdram_woz_transport.v`); MiSTer: multi-block. How/when 512-byte blocks reach the controller
   (`blocks_processed`, `rd_blk_index`, `track_load_addr`, load-complete timing) could change the
   angular position at read start or the bit stream delivered.
2. **Write-protect presentation** — Pocket hardwires `IMG_READONLY(1'b1)` and the WP output in
   `apf_stream_video_top.v`; the image is `WP=0`. Check what WP the game's drive-status reads
   actually see (cheap pre-check — do it early).
3. **CPU selection** — Pocket forces the 65C02; the successful MiSTer test's CPU is unrecorded.
4. **Reset / pause during seeks and track load** — `RESET` vs `DD_RESET` sequencing; any engine
   hold/pause mid-seek or mid-load.
5. **Drive-select / motor / seek path** — slot-6 I/O → `IO_SELECT`/`DEVICE_SELECT` mapping and
   the 4-phase stepper head model (a quarter-track-off seek mis-frames the read).
6. **`PHASE_ZERO`** drive quality/phase vs the machine clock (data-register write strobe).
7. **Clock-domain/phase offset** — DEMOTED (both flux generator and sequencer share the machine
   clock). Only if 1–6 are clean.

## 3. The harnesses (survey them in Phase 0, extend minimally)

- **Full machine:** `verilog/pocket_boot/tb_pocket_boot.sv` + `pocket_main.cpp` + `build.sh`.
  Instantiates the real `stream_video_core_top` (machine + WOZ engine + SDRAM storage + video)
  with the real 6502-class CPU, drives the APF host bridge, and takes `--woz FILE.woz`.
  `--smoke` is headless (auto-boot, ≤20 s sim time, frames + engine-read check). It already has
  `/* verilator public */` diagnostic taps (host load results, `woz_sd_ack`, `sd_rd`, parser
  state, transport faults). This is the reproduction vehicle.
- **Core level (fast iteration):** `verilog/tb/tb_woz_machine.sv` — real `disk_ii_woz`
  (engine+transport+controller), CPU stubbed, ROM-backed golden image with byte-exact transport
  checking (`exp_byte` pattern today; `img_mem` via `$readmemh`). A Winnie hex already exists:
  `verilog/tb/golden/winnie1_full.hex` (234,802 B, full WOZ). Repoint/extend it to drive the
  exact Disk II read sequence and byte-compare IWM output against the `winnie_iwm.py` golden.
- **Broken TB:** `verilog/tb/tb_woz_read.sv` (untracked) — expert review found concrete defects:
  266.24 MHz clocks (`#(PC/2)`), 7.16 MHz PHASE_ZERO (`#69.84`), capture window (~200.008 ms) >
  200 ms watchdog, only 4096 samples for a ~51k-cell track, captures `sr[0]` (≠ raw flux),
  verdict checks activity not bytes. Either repair all of that or supersede it; do not trust it
  as-is.
- **Golden decoder:** `tools/python/winnie_iwm.py` — idealized IWM (exact sr/QA/stall model) over the
  clean WOZ bits. Currently verifies prologs; extend it to emit the full sector byte stream
  (address mark, data, checksums) so Phase 2 has an exact byte-level golden.

## 4. Phases (each phase is a gate — report before moving on)

### Phase 0 — harness survey (½ day)
Read the three harnesses above; confirm: (a) `tb_pocket_boot` can mount the full 234,802 B Winnie
WOZ and run past boot; (b) what taps exist vs what the trace needs; (c) sim speed of the full
machine (run `--smoke` once with the Winnie WOZ, time it). Write a 1-page survey note with the
tap list you plan to add. **No RTL changes yet.**

### Phase 1 — REPRODUCE (gate)
Run the full-machine sim with the real Winnie WOZ, headless, long enough to reach the validation
read (extend the smoke wait as needed). Confirm the sim exhibits the same failure as hardware
(the game prints "problem with your disk drive" / the validation read returns wrong data —
visible in the frame capture or a CPU I/O tap).
**If the sim does NOT reproduce it, STOP and report** — that is a sim-fidelity finding, not a
root cause, and the next step would be finding the sim/silicon gap. Do not proceed to trace.

### Phase 2 — capture the failing read + byte-level golden
Instrument the sim (hierarchical `/* verilator public */` taps, no DUT edits):
- CPU slot-6 I/O: address, R/W, data in/out (Disk II reads + `$C0E0`–`$C0EF` drive control).
- Engine: selected track, `bit_position`, `bit_count`, IWM `sr`/`seq_armed`/`stall_cnt`,
  `motor_spinning`, `track_load_complete`, transport `sd_rd`/`sd_ack`/`blocks_processed`.
- Record the **first read whose returned byte ≠ golden** (golden = extended `winnie_iwm.py`
  output for that track/position): which track, which byte offset, expected vs actual, and the
  engine state at that instant.

### Phase 3 — backward trace to the first divergence
Reproduce that exact read at core level (`tb_woz_machine` + Winnie hex) for fast iteration, then
walk backward from the bad byte:
CPU-visible byte → IWM `sr`/QA state → drive `bit_position`/track state at read start →
BRAM/transport contents (were the right bits loaded, in order?) → transport block timing →
seek/head position. At each stage compare against (a) the idealized golden and (b) the MiSTer
core's behavior (static diff of `Apple-II_MiSTer/rtl/woz/` + its integration for the stages
where Pocket and MiSTer differ: transport, WP, reset, drive-select). **The first stage where
Pocket diverges from the golden/MiSTer is the root-cause region.**

### Phase 4 — root cause + minimal fix
One falsifiable root-cause statement that accounts for ALL of: (a) works on MiSTer + AppleWin,
(b) fails deterministically on Pocket, (c) clean flux + self-consistent IWM, (d) unaffected by
the rescale and the (reverted) noise gate. Propose the smallest fix; TB-verify it (Phase 2/3
harnesses flip to PASS); report. **No full Quartus compile, no hardware handoff — the owner
compiles and HW-tests.**

## 5. Environment & discipline (from AGENTS.md — non-negotiable)

- MSYS2 UCRT64 under `C:\msys64`; export `VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator`;
  use `verilator_bin.exe` directly (the Perl wrapper is broken under MINGW64); `PATH` needs
  `C:\msys64\ucrt64\bin` + `C:\msys64\usr\bin` (sh for make recipes); make shim
  (`C:/msys64/tmp/makeshim`) for the `--binary` link step.
- Freshly linked C++ PEs can be AV-killed (exit 127, zero output): chain
  `rm <exe> && make && ./<exe>` in ONE command; if a plain C probe dies too, the AV phase-2
  block is active — stop and retry later.
- Exes must run with CWD at the repo root (`$readmemh` paths are CWD-relative).
- Do NOT run Quartus (no A&S unless explicitly asked). No long compiles. One Quartus process
  at a time; never delete `src/fpga/db/`.
- No speculative RTL changes while tracing — instrumentation is TB-side taps only. The one
  sanctioned uncommitted RTL change in the tree is the `sd_buff_blk` tie-off in
  `apf_stream_video_top.v` — keep it.
- Preserve all untracked files (there are several pre-existing: `obj_dir_*` logs,
  `verilog/build_tb_woz_read.sh`, `verilog/tb/tb_woz_read.sv`, `verilog/tb/golden/winnie1_full.hex`,
  `verilog/run_hardened3.sh`, `.validation-tmp/`). Dated docs are gitignored — working notes
  belong in `docs/` with a date suffix.
- EOL: mixed file set; preserve untouched bytes; `git diff --check` after every edit.
- **Do not commit unless explicitly asked.**

## 6. Definition of done

1. Phase 1 gate: sim reproduces the hardware failure (or a sim-fidelity report explaining why
   not — that alone is a valid deliverable).
2. The failing read captured: track, byte offset, expected vs actual, engine state at the
   instant of failure.
3. The first divergence identified (stage + signal + why Pocket differs from golden/MiSTer).
4. A root-cause statement satisfying §4.4's four conditions, plus a minimal fix proposal with
   TB evidence (harness flips fail→pass).
5. A report in plain language first, technical detail second: what was changed, what was tested,
   what remains unverified (Quartus/HW are the owner's), exact re-run commands.

## 7. 2026-12-05 update: debug overlay + build-stability findings

### 7.1 WOZ debug overlay (in tree, uncommitted)

`src/fpga/core/apple2e/woz_status_overlay.v` — standalone 1-line overlay (bottom-left), gated by
`WOZ_DBG` build parameter on `apf_top_apple2.v` / `apf_stream_video_top.v` (0 = pure pass-through
= shipping; 1 = diagnostic line). Current shipping-RTL state on K: is **WOZ_DBG=1, build B**
(2026-12-05 12:32, build ID `20261205/00122044/dcdf4e90`).

Line (35 chars, 6px pitch, ROW0=150, X0=44 A/B marker): `T=hh C=hh S=h B=hh R=hhhhhh M=h A=h`
- T = physical head position (`qtrack − 2`, `disk_ii_woz.sv` line 253)
- C = `current_track_id_side0` (`dbg_cached_track` tap; mirrors T for ghost tracks — see §1)
- S = controller FSM state (0=init 1=detect 2=scan 3=IDLE 4=SEEK_LOOKUP 5=READ_TRACK 6=SAVE)
- B = `sd_blk_cnt` (blocks-1; only valid in S_READ_TRACK)
- R = CPU data-port reads since reset, saturating 24-bit (decode mirrors `data_write_sel`:
  `m_dev_sel[6] & ~m_cpu_we & (m_addr[3:2]==2'b11) & m_addr[0]` — this core remaps Disk II to
  devselect[6], NOT `$C08D`)
- M = D1_MOTOR_ON, A = D1_ACTIVE

Font: 5×7, bit0=leftmost, row0=top: `bitidx = (6−grow)*5 + (4−ccol)`, `px_on = in_win && gl[bitidx]`.
Two traps that cost a build cycle (see AGENTS.md lessons): (a) `(gl >> bitidx)` inside `&&` is a
nonzero test (reduction-OR), not LSB extraction → whole rows lit as bars; must index
`gl[bitidx]` directly. (b) `gid[ch[4:0]]` truncated a 6-bit char index → chars 32–34 wrapped to
0–2; use full `gid[ch]` (in_win bounds ch).
Render-verified by `verilog/tb/tb_woz_overlay_render.sv` (PBM capture keyed on the DUT's own
`row`/`col` — the TB's raster counters are phase-shifted and produced empty captures): 0/1225
pixel mismatches (35 chars × 7 rows).

### 7.2 Hardware evidence so far (see §1 new rows)

- Title-scroll walk: T=14→0→14→4→48→68→104 on a 35-track disk, R frozen ~0x564 for 56 s,
  S=3, M/A toggling. Post-failure reset: `T=00 C=00 S=3 B=00 R=000000 M=0 A=0` (shot
  `20261205_121452.png` — the `*` prompt idle state; R=0 since reset).
- The 08:51 (D-field, marginal) build: normal disk loads then **clacking retries on bad reads**
  → boot fails → `*` prompt; normal reads on normal disks are quiet. Clacking = audible
  step/re-read retry storm.

### 7.3 Placement-instability / fitter-lottery findings

- Same source re-rolled twice gave two different failure modes (01:02 dead, 08:51 marginal):
  placement of the storage/WOZ/SDRAM paths is **lottery-sensitive** in this design state (echoes
  the 0.4.9 Sound-Mix episode; M0 hardening FIFO 512/timeout 16384 did not remove the
  sensitivity).
- The D-field delta correlation (2 D-field builds failed / 2 non-D builds passed) is recorded in
  §1. Current stable base = build B (no D field, font fixed, readable line).
- If D= ever becomes essential again: different tap implementation (not on `m_ram_do`),
  fitter-seed pinning in the QSF, and HW re-verification before any use.

### 7.4 Immediate next steps (2026-12-05)

1. **Hardware (owner):** run Winnie on the flag-line build (this session); screenshots of
   the line at (a) title scroll, (b) the "problem with your disk drive" moment, (c) end of
   the failed load. The sticky flag row (§7.5) answers "did X ever happen" from a single
   end-of-load screenshot. Expected signature to confirm/refute: X (out-of-range T) lit,
   5 (READ_TRACK ever) unlit, F (read stall) lit.
2. **Sim (this task):** Phase 0–1 per §4 — reproduce the failure in `tb_pocket_boot` with the
   real Winnie WOZ (234,802 B). If sim does not reproduce → sim-fidelity report (valid
   deliverable).
3. `tools/python/winnie_iwm.py` TRKS parser fixed (160×8-byte LE metadata + 512-byte blocks); re-run to
   emit the Phase-2 byte-level golden.
4. `tb_woz_read.sv` remains non-diagnostic — repair per §3 or supersede before using it.

### 7.5 Sticky flag line (2026-12-05, this session)

Problem: a live snapshot line can only report the state at screenshot time; the 56 s stall
is already over by the time the game prints its error. Suggestion (owner): flag "value x
went above A / below B"-style conditions so ONE screenshot at the end of the failed load
reports everything that happened during the load.

Implementation: `woz_status_overlay.v` now renders a **second line** (ROW0+9 = rows
159..165, same X0) of **8 sticky flags** below the live line. Each flag latches permanently
on `machine_reset` and stays lit for the rest of the run (white = latched, 0x606060 dim =
not yet seen): `X L F K D M E 5`, one glyph per 4-char slot.

| flag | condition (all machine-domain, thresholds in `HZ` ticks) |
|------|-----------------------------------------------------------|
| X | `T >= TMAX` ever (out-of-range track request; TMAX param, default 35 = Winnie disk 1) |
| L | `T != C` held ≥ 3 s (requested track never loads) |
| F | `R` frozen ≥ 10 s **and** `A` high during the window (CPU read stall with drive selected — the 56 s signature) |
| K | `S = 4` (SEEK_LOOKUP) held ≥ 1 s (stuck lookup) |
| D | `S = 5` (READ_TRACK) held ≥ 10 s (stuck track load) |
| M | `M` (motor) held ≥ 10 s (motor stuck on) |
| E | `S = 5` with `B = 0` ever (empty/ghost track load) |
| 5 | `S = 5` ever (positive: a track read ever happened; UNLIT after a failed load = controller never entered track-read state) |

Design constraints honored (per §7.3): **zero new core taps** — all flag logic (5×28-bit
held-conditions counters + 8 latches + slot/glyph select) lives inside the overlay module,
driven only by inputs the overlay already received in build B; no `m_ram_do` or other
data-path fanout added. `HZ` is a module parameter (default 14,318,000) so TBs can run the
threshold tests fast; `TMAX` is a parameter for other disks. `WOZ_DBG=0` shipping build is
still a pure pass-through.

Verified: `verilog/tb/tb_woz_overlay_render.sv` (extended, HZ=14318) — two phases:
A (all-quiet inputs, one frame captured: line 2 all dim, exact pixel asserted 0x606060),
B (all 8 fault conditions applied: every flag latches — `FLAGS-ALL-LATCHED OK` — line 2 all
white, exact pixel asserted 0xFFFFFF): `WOZ-OVL-RENDER PASS`. Lint: 0 errors; 10 width
warnings, all pre-existing shipped patterns (same code as build B). Glyphs: X/L/K/D added
to the 5x7 font (MSB = leftmost convention — the first draft had the rows LSB-first and
rendered mirrored; caught by the render TB).

Reading a screenshot: unlit `5` + lit `X`/`F` = the engine never streamed a track while the
game demanded out-of-range seeks and stopped reading data — points at seek/transport rather
than IWM data. Lit `5` + lit `D` = track loads started but never completed (transport
timing). Lit `E` = loads complete but produce empty tracks (WOZ map/bit-count problem).
Lit `K` = stuck in lookup. Lit `M` alone = motor stuck on (FSM/motor path).

### 7.6 Flag-line hardware result (2026-12-05 14:36, build `20261205/00134858/44d7d2a2`)

Owner screenshots `K:/Memories/Screenshots/20261205_1436{13,56,143704}.png` (14:36:13 title,
14:36:56 error, 14:37:04 error+OSK). Flag line read **programmatically** (exact glyph-bitmap
correlation; 100% pixel match in all 3 shots; the game's error text overlaps line 2's raster
rows and the OSK covers it in shot 3 — neither affected the reading). Results identical in
all 3 (latched):

- **LIT: X, F, E, 5** — **DIM: L, K, D, M**
- Live: boot `T=14 C=14 S=3 B=00 R=0x54 M=0 A=0` → failure `T=68 C=68 S=3 B=00 R=0x662 M=0 A=0`

Interpretation:
- The controller FSM is NOT stuck: K/D/M dim (seeks and track loads complete promptly,
  motor never stuck). The walk-out is REQUEST-DRIVEN — the game demanded out-of-range
  tracks (X) and the controller accepted them as 0-block ghost loads (E lit = S_READ_TRACK
  with B=0; L dim = C always mirrors T within 3 s, the known unmapped-track behavior).
- Real track reads happened early (5 lit; R ran 0 → 0x662 = 1634 reads), then a ≥10 s
  read stall WITH the drive active (F lit — the 56-s signature confirmed), then idle
  at T=C=68 (out of the 0..34 range).
- Caveat: X was already lit at R=0x54 (title start) — it could include a boot-time
  transient in the track register, but E lit (a real controller READ_TRACK event on a
  0-block track) independently proves the out-of-range request reached the engine.

**Consequence for the trace:** the controller state machine is exonerated; the root cause
is in the data path (transport timing/byte delivery, seek framing, or the first corrupt
read corrupting the game's track pointer so the walk IS the game's retry loop). Proceed
to Phase 1–2: reproduce in `tb_pocket_boot` with the real Winnie WOZ, then capture the
first read whose byte diverges from the extended `winnie_iwm.py` golden.

**Direction change (2026-12-05, owner decision):** hardware iteration moves to the
`level_m2` slim core (`Newsdee.Apple2eBareBone` — see `docs/TASK_fastbuild_level_m2.md`
+ `docs/PLAN_level_m2_impl.md`): faster compiles, no placement lottery, WOZ stack fully
retained so the bug reproduces there (a non-reproduction would itself be a finding).
Continuation in a fresh session: **`docs/TASK_winnie_level_m2_continue_2026-12-05.md`**
(contains the init prompt, state snapshot, work order A–D, discipline, DoD). This doc
remains the evidence canon that the continuation reads first.
