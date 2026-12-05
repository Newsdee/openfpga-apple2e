# SSI-263 / Phasor — Handover

Handover for a fresh agent. Covers the Phasor slot-4 card work and the SSI-263
speech integration, the current branch/commit state, what is done, what is in
progress, the immediate next step (**Milestone 2: the `ssi263_card.sv` wrapper —
write mailbox + IFR ordered-event channel**), and the load-bearing gotchas. Read
`apple2e-pocket/AGENTS.md` and the two SSI-263 docs
(`docs/PLAN_PHASOR_SSI263.md`, `docs/SSI263_CLOCK_DOMAIN_REVIEW.md` v3,
`docs/SSI263_DUALSOCKET_HARNESS_BRIEF.md` v2) before editing.

> **2026-12-04 update:** Milestone 1 is **COMPLETE and PASSING**. The Q3-gate
> measurement bug was a broken *ruler* in the harness, not a DUT fault; the
> expert's predicted cadence was confirmed exactly. Details in §3.

## 1. Repository / worktree state

| folder | branch | tip | state |
|---|---|---|---|
| `apple2e-pocket` | `main` | `80a06af` | clean (EARLY_VIDEO NCST fix committed) |
| `apple2e-pocket-phasor` | `feature/phasor-only-newvia` | `d86c865` | Phase 2 committed (Mockingboard removed, Phasor unconditional) |
| `apple2e-pocket-ssi263` | `feature/phasor-ssi263` | `3abcb01`→`65a1d31` | **active worktree** — SSI-263 Steps 0-1 done, clock-domain confirmed, brief v2, **Milestone 1 Q3 gate PASS (2026-12-04, uncommitted)** |

- `appletini-one` = AppleTini reference (shallow clone @ `a336cfc`).
- Remote `origin` = `https://github.com/Newsdee/openfpga-apple2e.git`.
- `feature/phasor-ssi263` is based on main tip + the phasor merge (`a689020`);
  it will need a fast-forward after the Phasor Phase-2 merge ships to main.

### SSI-263 branch history (newest last)
`a689020` (merge phasor) → `829cc7c` (Step 0) → `c16acb1` (Quartus minus-cast
fix) → `21cda40`/`d9cccdb` (Step 0 complete) → `f47fc23` (Step 1 G2) →
`f48eba1` (clock-domain v1) → `22ade17` (v2) → `4f2f414` (v3, expert
confirmed) → `91224aa` (dual-socket brief v1) → `3abcb01` (brief v2, expert
corrections) → `65a1d31` (this handover). Milestone 1 PASS + the harness + the
AGENTS.md gotchas are **uncommitted** working-tree changes on top of `65a1d31`.

## 2. What is done

- **Phasor slot-4 card** (Phase 2): Mockingboard removed, Phasor is the
  unconditional slot-4 card. Hardware-verified ("the phasor card works as
  expected"). Committed `d86c865`.
- **SSI-263 Step 0 (dry run)**: 15 files ported to `src/fpga/core/phasor/ssi/`
  (sha256-verified vs AppleTini), calibration TB, audio generation verified
  (4,260/7,200 nonzero, peak ±12,603), all mechanical gates pass.
- **SSI-263 Step 1 (engine-direct, G2 PASS)**: engine harness in
  `verilog/ssi263/engine/`, three cases (hello_four/stress/amp_zero_hold)
  byte-identical to the frozen host PCM, timed + fault/reset contracts pass.
- **Quartus minus-cast fix** (`c16acb1`): `-24'(expr)` is unsupported in
  Quartus 17; fixed with `localparam signed [23:0] VOICE_TRIM_NEG_24`.
- **Full compile clean** (uninstantiated SSI): 14,922/18,480 ALM (81%),
  STA worst +0.358 ns, TNS 0.000.
- **NCST 40-col text right-shift fix** (`80a06af` on main): `EARLY_VIDEO`
  gained `~TEXT_MODE` on the DHGR term.
- **Clock-domain decision confirmed by expert** (report v3): both engines +
  shared `xck_ce` run on the existing zero-phase **133.12 MHz
  `sdram_ctrl_clk`**; no new PLL; do NOT use the SDRAM reset as card reset.
- **Dual-socket harness brief v2** (`3abcb01`): expert corrections applied
  (Q3 does not depend on display mode; `ss_wdata[18]` is a savestate write;
  use the live timing generator, not a captured trace; audio handoff is 18-bit
  L/R after the mixer; phase sweep = fractions of a receiver cycle; PCM ref =
  frozen C++ model on the new schedule; recommended order).
- **Milestone 1 — live Q3 gate PASS** (2026-12-04, uncommitted): production
  `timing_generator` + `ssi263_xck_ce` measured over one full frame; the expert's
  cadence prediction is confirmed exactly (period 7 mc ×33,725 / 9 mc ×261, high
  dwell 4, low dwell 3 / 5, zero other values), no Q3 rise is lost
  (34,058 rises = 34,058 enables), and `min_enable_gap` = 65 ≥ 62. The reported
  "measurement bug" was a static block-scope initialiser in the old harness, not a
  DUT fault — full write-up in §3.

## 3. Milestone 1 (live Q3 gate) — COMPLETE, PASSING (2026-12-04)

The first dual-socket-harness milestone: instantiate the **production
`timing_generator`** (14.311905 MHz machine clock) + **production
`ssi263_xck_ce`** (133.12 MHz fabric), run a full frame, and report the Q3
interval/dwell histograms, input-rise vs emitted-enable counts, and the minimum
enable spacing (must be ≥ 62).

**Result: the expert's predicted cadence is confirmed exactly, and the converter
loses no edges.** Reproduce with §9; the gate prints `Q3GATE_PASS` and the runner
exits 0. Measured over one full frame (2,218,329 fabric clocks ≈ 238,500 machine
clocks), post-drain window:

| Measurement | Prediction (machine clocks) | Measured | Verdict |
|---|---|---|---|
| Rise period | 129×7 + 1×9 (per 912 repeat) | 7: 33,725 / 9: 261 / other: **0** | ratio 0.00768 vs predicted 1/130 = 0.00769 |
| High dwell | 4 | 4: 33,986 / other: **0** | exact |
| Low dwell | 3, with 5 once per repeat | 3: 33,725 / 5: 261 / other: **0** | `low5 == period9` exactly |
| Input rises vs enables | equal (no lost edges) | 34,058 machine-tap = 34,058 fabric-tap = 34,058 enables | exact |
| `min_enable_gap` | ≥ 62 fabric clocks | **65** (max 84, violations 0) | pass |

Fabric-domain spacing/dwell, quantised at the 9.30117 ratio (the ±1 bands are the
machine-clock prediction sampled on the 133.12 MHz receiver clock): rise spacing
65/66 (7 mc = 65.106) and 83/84 (9 mc = 83.711); high dwell 37/38 (37.20); low
dwell 27/28 (27.90) and 46/47 (46.51). Measured fabric/machine cycle ratio 9.3014
vs 9.30117 theoretical — both clock generators run at the exact shipping
frequencies.

**The `min_enable_gap` is 65, not 62**: the nominal Q3 interval never approaches
the converter's floor, so the `rise_pending_q` deferral path is *unused* in normal
operation. The 62-clock cases seen in an early run were startup transient, now
excluded by the post-drain window. Consequence for later milestones: the deferral
path needs its own directed stimulus — the live Q3 cadence will never exercise it.

### What the "measurement bug" actually was

It was a **broken ruler, not a broken DUT**. Two independent harness defects, both
silent:

1. **Static block-scope variable with an initialiser inside a `--timing` process**
   (the real cause). The old TB computed each gap as
   `longint g = clk_cycle - last_rise;` *inside* a nested `begin/end`. A variable
   declared in an unnamed procedural block has **static** lifetime, so that
   initialiser runs once at time 0 → `g = 0 − (−1) = 1` forever. Verilator 5.050
   does not re-evaluate it and does not warn. Result: every histogram collapsed
   into bin 1 and `min_enable_gap` reported 1, while the event *counts* stayed
   correct — which is exactly why the run looked like a DUT timing failure. Proved
   with a minimal standalone probe: the same expression as
   `automatic longint g = ...` histograms 65 correctly.
2. **The `q3_sync2` hierarchical tap into `xck.q3_sync2_q`** was not the cause (the
   internal `ssi263_xck_ce` registers track fine), but it was removed anyway —
   measuring a DUT's private synchroniser state is the wrong contract; the correct
   signals are the top-level `Q3` and `xck_ce` nets.

The earlier "hierarchical refs can be frozen" theory is therefore **disproven for
this case**. It stays a valid general caution, and the new harness obeys it, but it
was not what produced the all-1s histogram.

### Harness rules now encoded in the TB

`verilog/ssi263/tb_ssi263_q3gate.sv` documents, and the repo `AGENTS.md` gained
matching gotchas (2026-12-04):

- Tap only **top-level nets**; no hierarchical references into DUT internals.
- **No block-scoped variable with an initialiser** inside any process — module-scope
  temporaries (`d_rise`, `d_hi`, `d_lo`, `d_en`) assigned with plain statements.
- Measurement in **`always @(negedge …)` blocks**, not an `initial` +
  `@(posedge clk)` + `#1` loop, so a mis-stepped iteration space cannot masquerade
  as data. Negedge sampling gives half-cycle margin on the asynchronous `Q3` and
  reads the posedge-registered `xck_ce` while stable.
- Every quality check is gated to the **post-drain window** (4,000 fabric clocks:
  2FF + 8-sample filter + first spacing countdown), so startup transient cannot
  fail the gate — and pre-drain events are counted and reported separately, never
  silently dropped.
- Clock half-periods are **numeric literals** (`#34.936`, `#3.7560`): a real-valued
  delay expression in a `forever` clock generator makes Verilator 5.050 abort with
  `%Error-DIDNOTCONVERGE … Inactive region did not converge`.
- Both clock domains are reported side by side, and the checks compare against the
  machine-clock prediction **directly** rather than only through fabric-domain
  quantisation.

**Scope of this result** (do not over-read it): the harness ties the video inputs
to 0 and never asserts `ss_wren`, so it proves the Q3 cadence under normal cadence
only. `HBLANK`/`VBLANK`/`GR1`/`GR2`/`SEGA-C`/`VIDEO_ADDRESS` are connected but
unobserved, and `H` (`reg [6:0]`) / `V` (`reg [8:0]`) free-run from `RASRISE1`
without forming a representative raster. `machine_ce` pause/resume and the
`ss_wdata[18]` savestate load of `Q3` are **separate** tests still owed, per the
brief's own instruction. `RAS_N_PRE` reads `H0`/`COLOR_REF` only through its
`(~RAS_N & … & H0 & PHI0)` terms, so they can move when `RAS_N` rises (the Q3 low
period) but cannot shorten a high Q3 — and the exact match to the independent
equation solve shows these tie-offs reproduce production cadence.


## 4. Key decisions (do not re-litigate)

- **SSI-263 primary clock = `sdram_ctrl_clk`** (133.119993 MHz, zero-phase
  `apple2e_sdram_pll` outclk_0). No new PLL. 148.5 MHz only as a fallback for a
  *demonstrated* cycles-per-tick shortage.
- **Do NOT use the SDRAM controller reset** as card/Apple reset — the engines
  need card/Apple reset semantics (wrapper `rstn`/`card_enabled`/`apple_res`).
- **Machine clock rejected** for the engines: at 14.318 MHz the 8-sample
  glitch filter never settles (Q3 half-period ~3.5 clocks) → missing XCK →
  silence.
- **Q3 is a derived clock phase** (function of PHI0/AX/RAS_N/CLK_7M, and the H
  counter low bit), **not** a simple divide, and **not** display-mode-dependent.
  `ss_wdata[18]` load is a **savestate write**, not a reset.
- **Q3 pass criterion = output contract**: one enable per genuine rise after
  drain, every output gap ≥ 62, both levels qualify via the 8-sample filter,
  neither engine busy. A single raw interval < 62 is diagnostic (the converter
  defers one early edge via `rise_pending_q`), not an automatic failure.
- **IFR delivery = one ordered event channel** `{socket, set_mask, clear_mask}`,
  applied one machine clock, flags left in the VIA; one-entry ack mailbox or
  small async FIFO. One record must represent both sockets firing on the same
  fast edge. VIA set-wins for simultaneous set/clear.
- **Write mailbox round-trip**: source holds off until the held-data mailbox
  completes its round trip (fast-side ack), not just acceptance.
- **Audio handoff = 133.12 MHz → I2S audio domain** (not "→ machine"). Each
  voice emits **16-bit signed mono** + `audio_valid`; the
  `ssi263_stereo_mixer` publishes **18-bit L/R**; the crossing carries **18-bit
  L/R**. `audio_tick` from one polarity of synchronized LRCK (once per stereo
  frame). Held, acknowledged stereo pair for the next complete I2S frame.
  Deliberately stagger the two voice `valid`s.
- **Module boundary**: a separate production `ssi263_card.sv` (two engines +
  shared `xck_ce` + CDC) instantiated by **both** the Phasor card and the
  harness. Apple address decode + VIA flags stay in their existing owners.
  Add one thin integration test through the real card decode + VIA.
- **PCM reference** = the frozen C++ model driven by the **new** schedule (not
  the Step-1 PCM file). Transaction check and PCM check stay **separate** so a
  broken CDC cannot make its own golden.
- **Phase sweep** = fractions of a receiver cycle (0, ¼, ½, ¾ period, ±1 sim
  step), not integer shifts. LRCK varied independently.
- **Recommended order**: live Q3 gate → wrapper write/IFR tests → per-socket
  PCM parity → mixed next-frame I2S check → full fit + TimeQuest.
- **Engine power model** (learned by diagnosis): CTTRAMP[7]=power-down,
  [6:4]=articulation, [3:0]=ampct target (0=muted); backend starts on DURPHON
  only while ampct target is 0; a new phone write after ampct is set restarts
  the stored amplitude.
- **No Votrax/SC-01 in Phasor**: both `ssi263_voice` use `HAS_SC01(1'b0)`,
  votrax ports tied to 0.

## 5. Load-bearing gotchas (this host / toolchain)

- **One Quartus process at a time**; never edit RTL mid-compile; never delete
  `src/fpga/db/`. User launches Quartus manually — do not start a long compile
  unless asked.
- **Verilator 5.050 `--cc --exe`** needs an `sc_time_stamp()` stub
  (`sc_stub.cpp`); `--binary` provides it. CFLAGS `-I` paths need `cygpath`
  Windows form. Link step needs the `make` shim (rename `mingw32-make.exe` →
  `make.exe`).
- **Host AV kills freshly linked C++ PEs** (exit 127 / 0xC0000061). Chain
  `rm <exe> && make && <exe>` in one command; run the important tests first.
  If every fresh PE dies at creation (Phase-2 block), fall back to
  `verilator --lint-only -sv` and document the re-run command.
- **Hierarchical refs can be frozen** under `--binary --timing`. Verify through
  output ports / top-level nets, not internal regs. Still a valid caution, but it
  was **not** the Q3-gate cause — see §3.
- **Never declare a variable with an initialiser inside a procedural block**
  (2026-12-04, the actual Q3-gate bug). An unnamed `begin/end` block variable has
  **static** lifetime, so `longint g = a - b;` runs once at time 0 and every later
  read is stale; Verilator 5.050 neither warns nor errors. Symptom: plausible event
  **counts** with every spacing pinned to one small constant. Prefer module-scope
  temporaries with plain assignments, or `automatic`. The general rule: if a
  measurement contradicts itself, **doubt the ruler** — cross-check the same
  quantity a second way (`$realtime`, an independent posedge counter, the other
  clock domain) before believing a timing failure. Full write-up: §3 and
  `AGENTS.md`.
- **Real-valued delay expressions in a clock generator abort the build**:
  `forever #(500.0/F_MHZ)` → `%Error-DIDNOTCONVERGE … Inactive region did not
  converge`. Use numeric-literal half-periods.
- **`$time` units**: ns in expressions, ps in `%0t` (×1000). Keep window
  constants in ns.
- **EOL**: HEAD blobs are LF; `core.autocrlf=true`. After editing, `tr -cd
  '\r' | wc -c` must be 0 before commit. `eol_guard.sh` lives at the
  **workspace root** (`../eol_guard.sh`) and is **vacuous** if run from the
  workspace root (not a git repo) — run it from inside the worktree.
- **`.gitignore:125`** blocks `docs/*_YYYY-MM.md` — use non-dated filenames for
  tracked plan/handover docs.
- **Bitstream + interact.json move as a pair** (manifest must match the
  bitstream's RTL). Stage via `rbf2rbf_r.py` (bit-reversal to APF `.rbf_r`).
  `sd_root/Cores/Newsdee.Apple2e/` is the single source of truth.
- **Quartus 17**: only `-N'(expr)` (unary minus before an SV cast) is
  unsupported — use a `localparam`. Other casts and `'0` literals are fine.
- **`sdram_ctrl_clk`** is the second PLL on the device (`apple2e_sdram_pll`
  outclk_0); `apple2e_pll`/mp1 has all 4 outputs in use. 2 of 4 device PLLs
  used.

## 6. File map (SSI-263, in `apple2e-pocket-ssi263`)

- `src/fpga/core/phasor/ssi/` — 14 `.sv` + 1 `.mem` (the ported engine +
  wrapper + xck_ce + stereo mixer + parameter ROM).
- `src/fpga/core/phasor/phasor.v` — the Phasor card (2× via6522_v2 + 4×
  YM2149); **has a `[DBG]` TEMP DEBUG `$display` block to remove before
  shipping**.
- `src/fpga/core/phasor/via6522_v2.v` — VIA; `ifr_set/clr_ext[6:0]` reserved
  for SSI-263.
- `machine/timing_generator.v` — the production Q3/clock-phase generator
  (self-contained, no sub-modules). Q3 = `~((~AX&~PHI0&~CLK_7M)|(~AX&PHI0&CLK_7M)|(~Q3&~RAS_N))`,
  loaded from `ss_wdata[18]` only on `ss_wren`.
- `src/fpga/core/phasor/ssi/ssi263_xck_ce.sv` — the XCK converter (2FF +
  8-sample filter + 62-clock min-spacing + `rise_pending_q` deferral).
- `src/fpga/core/phasor/ssi/ssi263_stereo_mixer.sv` — 16-bit mono in, 18-bit
  L/R out.
- `verilog/ssi263/` — Step 0 harness (`tb_ssi263_calibration.sv`,
  `run_tb_ssi263.sh`, `synth/`).
- `verilog/ssi263/engine/` — Step 1 harness (`engine_replay.cpp`, `host/`,
  `gen_cases.py`, `run_engine_replay.sh`, `sc_stub.cpp`, ROM).
- `verilog/ssi263/tb_ssi263_q3gate.sv` + `run_tb_ssi263_q3gate.sh` — **the
  Milestone-1 Q3-gate harness (PASS 2026-12-04, see §3; UNTRACKED — commit it)**.
  Measurement is by `always @(negedge …)` taps on top-level nets only, with the
  harness rules of §3 documented in the file header.
- `docs/PLAN_PHASOR_SSI263.md`, `docs/SSI263_CLOCK_DOMAIN_REVIEW.md` (v3),
  `docs/SSI263_DUALSOCKET_HARNESS_BRIEF.md` (v2).

## 7. Immediate next steps (priority order)

1. ~~**Fix the Q3-gate measurement**~~ — **DONE 2026-12-04**, `Q3GATE_PASS`, the
   expert's prediction confirmed exactly (§3). The bug was the harness ruler, not
   the DUT.
2. **Milestone 1 follow-ups** (small, and the gate currently cannot reach them):
   - **Directed deferral test** for `rise_pending_q` / the 62-clock floor: the live
     Q3 cadence gives `min_enable_gap` 65 and **never** exercises deferral, so only
     injected glitch/early-edge stimulus can prove that path.
   - **`machine_ce` pause/resume** and **`ss_wdata[18]` savestate load of `Q3`** —
     the brief requires these tested separately from normal cadence; the current
     harness ties `machine_ce=1`, `ss_wren=0`.
3. **Milestone 2** — `ssi263_card.sv` wrapper write-mailbox + IFR ordered-event
   channel tests (transaction check + IFR check, set-then-clear, simultaneous,
   reset-in-flight; thin integration test through the real card decode + VIA).
4. **Milestone 3** — per-socket PCM parity vs the frozen C++ model on the new
   schedule; mixed next-frame I2S check.
5. **Step 2 card integration** — `$C000–$C007` decode in `phasor.v`, two
   `ssi263_bus_wrapper` instances, VIA `ifr` wiring, `speaker_i2s` 18-bit L/R
   mix, `card_enabled` gating, Q3 wiring (`m_clk2m` → `xck_ce` in the
   `sdram_ctrl_clk` domain).
6. **Step 3 (fit)** — Quartus compile after integration; check the ALM budget
   (currently 14,922/18,480 with uninstantiated SSI; expect a jump when wired
   in).
7. **Step 4 (HW)** — hardware verification of speech audio through I2S.
8. **Remove the `[DBG]` TEMP DEBUG `$display` block** from `phasor.v` before
   shipping.
9. **Rebuild the shipping bitstream** (`DEVKEY_DIAG=0`) and stage to K:.
10. **Phase-2 merge to main** — rebase onto main tip, merge, version bump, tag.
11. **G1 physical-calibration replay** — needs the `SSI263-CAL-PAL-01.zip`
    tester artifact (user is looking for it); if unavailable, regenerate the
    calibration from scratch.
12. **NCST fix HW A/B** — compile main (with `80a06af`), verify NCST.dsk text
    aligns; regression-check 80-col text / DHGR / HGR.

## 8. Open items / known issues

- ~~**Q3-gate measurement bug** (§3)~~ — **RESOLVED 2026-12-04**; Milestone 1
  passes and the prediction is confirmed. The Q3 harness files are **uncommitted**
  (`verilog/ssi263/tb_ssi263_q3gate.sv`, `run_tb_ssi263_q3gate.sh`) — commit them
  with the doc update.
- **SSI-263 deferral path is untested** — live Q3 never reaches the 62-clock floor
  (§3); needs directed stimulus.
- **G1 calibration package** `SSI263-CAL-PAL-01.zip` — not in the repo; user
  searching.
- **Native right-channel audio** (D3 address fix) — `tb_phasor` has 5 known
  native-audio D3 failures; `tb_phasor_modeswitch` all pass.
- **`[DBG]` TEMP DEBUG block** in `phasor.v` — remove before shipping.
- **DSK/WOZ load failure** — confirmed a placement lottery, not a logic bug;
  if it recurs, `slot_fifo #(.DEPTH(512))` → `DEPTH(1024)`.
- **Working bitstream cache**: `C:\Temp\apple2e_bitstream_cache\`.
- **Fit progression**: 16,172 (88%) → 15,692 (85%) → 14,884 (81%) Phase 2 →
  16,178 (88%) DEVKEY_DIAG → 14,922 (81%) SSI uninstantiated.

## 9. Reproduce the current Q3-gate run (expected PASS)

```bash
cd /e/MiSTer/Apple-II_FPGAdev/apple2e-pocket-ssi263
bash verilog/ssi263/run_tb_ssi263_q3gate.sh 2>&1 | tail -32
# full output: verilog/ssi263/build/run_q3gate.log
```

Expected tail (deterministic; runner exits 0 and prints `TB-RESULT: PASS`):

```
Q3GATE_REPORT fabric=133.119993 MHz  machine=14.311905 MHz  ratio=9.30117
  window: 2218329 fabric cycles (~238500 machine clocks = one frame)
  measured: machine posedges=238926  fabric posedges=2222348  ratio=9.3014
  Q3 rises machine-tap=34058  fabric-tap=34058  xck_ce enables=34058 (gaps sampled=34057, pre-drain=61)
   rise period (mc) : 7:33725 9:261
   HIGH dwell (mc)  : 4:33986
   LOW dwell (mc)   : 3:33725 5:261
   rise spacing     : 65:30034 66:3701 83:75 84:186
   HIGH dwell       : 37:27007 38:6990
   LOW dwell        : 27:3235 28:30500 46:129 47:132
   xck_ce spacing   : 65:30035 66:3700 83:75 84:186
   min_enable_gap=65 (must be >= 62)  max_enable_gap=84  violations=0
Q3GATE_PASS min_enable_gap=65 rises=34058 enables=34058  7mc:33725 9mc:261 high4:33986 low3:33725 low5:261
TB-RESULT: PASS
```

The run takes ~2 s of sim plus a ~100 s Verilator build. If a future edit makes the
histograms collapse to one bin again, read §3 first — the ruler has failed before.
