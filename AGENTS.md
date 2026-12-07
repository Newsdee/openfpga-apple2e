# AGENTS.md — Apple IIe **Analogue Pocket** core

## Purpose

Operational guide for an agent working in `apple2e-pocket/` with no prior
conversation context. Work as an FPGA/HDL engineer, preserve existing behaviour,
explain decisions in plain language, and validate at the narrowest useful level
before widening scope.

The **workspace-root `../AGENTS.md` covers the MiSTer project** (`Apple-II_MiSTer/`)
and does not mention the Pocket at all. Its general HDL rules, MSYS byte-safety
rules and Git-safety rules **do** apply here; its Quartus revision names, source
lists, `files.qip`, CONF_STR/OSD bit allocation and Verilator simulator sections
**do not** — this project has different equivalents, recorded below.

Read this file and `README.md` before editing. For current task context see the
newest `docs/PLAN_*.md` and `docs/BRIEF_*_KICKOFF_*.md`.

## Non-negotiables (learned the hard way)

1. **One Quartus process at a time.** All runs share `src/fpga/db`. Concurrent
   compiles corrupt it and produce mutually inconsistent reports. See
   "Build discipline" for the 2026-10-25 incident.
2. **Never edit RTL while a compile is in flight.** The compile reads sources at
   unpredictable times; editing underneath it yields results that describe no
   coherent source snapshot.
3. **Never delete `src/fpga/db/`.** It is the only thing that makes a rebuild take
   ~1 minute instead of ~30.
4. **`sd_root/Cores/Newsdee.Apple2e/` is the single source of truth**
   for all core manifest JSONs. There are deliberately no copies at the repo root;
   `tools\dev\apf_apple2_build.bat` **fails the build** if one reappears.
5. **Do not commit unless asked. Do not start a full Quartus compile unless asked**
   — the owner runs those.
6. **Preserve unrelated uncommitted work.** Multiple agents have worked this tree
   concurrently. Before finishing, re-check `git status` and confirm you did not
   clobber someone else's edits.
7. **No soft CPU / no PicoRV32 in this core** (owner decision 2026-10-27). Media
   transfer for HDV, floppy write-back and save states is a **hardwired FSM in the
   bridge domain**, using APF target commands `0x0180`/`0x0184` against `deferload`
   data slots. This is how MiSTer already does it: `Apple-II_MiSTer/Apple-II.sv:887-919`
   is a ~40-line FSM (`hdd_read`/`hdd_write` pending latches -> `sd_rd[1]`/`sd_wr[1]`
   -> wait `sd_ack[1]`, with `cpu_wait_hdd` stalling the 6502). Some other Pocket
   cores (openfpga-PCXT, myc64-pocket, OpenFPGA_ZX-Spectrum) do use a PicoRV32 -
   **do not copy that here**: their softcore exists mainly for the on-screen
   keyboard, settings UI and key binding (1,516 of PCXT's 3,230 firmware lines;
   all non-disk-service firmware is 2,268, and the disk mover we would actually
   reuse is only 962),
   which this core gets from `interact.json`, `input.json` and the RTL OSK in
   `machine/osk/`. Borrowing the "spare" CPU from the 6502/65C02 switch is also
   rejected: both CPUs live inside the byte-pinned `machine/apple2.v`, `cpu` is a
   runtime user switch so neither is statically free, they share one bus with the
   video generator, both are gated by the `machine_ce` that save states stall, and
   a ~1 MHz 8-bit/64 KB core is a poor fit for 32-bit bridge registers.
   Adopt from those cores the *protocol*, not the CPU: `deferload` slots, per-512-byte
   sector transfers, write-through with no cache (so no `0x0188` flush dependency),
   and their data-slot datatable gotchas. Revisit only if we ever need a write-back
   cache with dirty-bitmap tracking, multi-sector blocking, or save-state streaming
   that an FSM genuinely cannot express - and if throughput ever proves inadequate,
   the first fix is multi-sector blocking in the FSM, not a CPU.

## Repository map

```
src/fpga/                     Quartus project (revision apf_apple2, top apf_top_apple2)
  apf_apple2.qsf        source list - register every new file here
  apf/                        Analogue APF shell (bridge, pad, ddio, build_id_gen.tcl)
  core/apple2e/               Pocket-specific integration + glue  <-- edit here
  output_files_apple2e/       reports, .sof/.rbf
  db/  incremental_db/        synthesis cache - NEVER delete db/
machine/                      machine core; several files BYTE-PINNED to the MiSTer donor
  apple2.v keyboard.v ...     pinned - checked by check_machine_sync.sh
  osk/                        on-screen keyboard
verilog/                      Verilator harnesses
  tb/                         self-driving SystemVerilog testbenches
  pocket_boot/                boot smoke harness
tools/                        tooling: dev/ (build/stage/tb), python/ (dev .py), a2k + a2o user tools
sd_root/                      EXACT card layout - copy to the Pocket SD root
  Cores/Newsdee.Apple2e/   all manifests + bitstream.rbf_r
  Platforms/apple2e.json
docs/                         plans, briefs, expert reviews, handovers
refs/                         reference material: basicassets/ (nes-pocket/ moved to docs/refs/ 2026-11-22)
tools/dev/                  build/stage/tb tools (apf_apple2_build.bat,
                            stage_*.ps1, run_sta_report.bat,
                            tb_applemouse_build_run.bat, check_machine_sync.sh)
tools/python/               dev python tools (rbf2rbf_r, gen_*_q17, probes)
tools/release/              repackage.bat (bitstream-only repackaging)
```

Donor repository: `../Apple-II_MiSTer` (MiSTer core). Reference for pinning
revision is recorded in the relevant `NOTICE.md`. Note `refs/myc64-pocket` lives
at the **workspace root**, not under this project.

Device: Cyclone V **5CEBA4F23C8** — 18,480 ALMs, 3,153,920 memory bits, 308 M10K,
66 DSP, 4 PLL, 224 pins. Toolchain: **Quartus Prime 17.0.2 Lite**
(`C:\intelFPGA_lite\17.0\quartus\bin64\`).

## Build discipline

### Cold cache vs warm cache — a 23× difference

Measured on this design, same size, different cache state:

| Condition | Analysis & Synthesis |
|---|---|
| warm `db/`, no top-level source change | **00:01:16** |
| cold `db/`, or a top-level source changed | **00:27:07** (~33 min wall for the flow) |

Quartus's A&S cache is invalidated for a changed module **and everything
instantiated above it**. `core/apple2e/apf_stream_video_top.v` sits directly under
`apf_top_apple2`, so **any edit to it costs a full ~30-minute synthesis.** Editing a
leaf module (`pdl_timer.v`, `sdram_status_overlay.v`) does not.

Consequences:

- **Batch top-level edits.** Collect several `apf_stream_video_top.v` changes into
  one compile instead of one compile per change.
- Also invalidating: adding or removing source files, and editing the `.qsf`.
  **`apf/build_id.mif` is NOT one of these** — it is regenerated on every build
  (`PRE_FLOW_SCRIPT_FILE`) and its date/time/hash words do change, but the
  generator's own comments state that *"MIF bram contents like above won't affect
  the random seed or trigger recompilation"*. The Verilog variant
  (`generateBuildID_Verilog`) would force a recompile and is deliberately
  commented out. Do not chase the MIF as a cause of slow builds.

### Cold A&S took ~26 minutes for a 6,700-ALM design - root cause found and fixed (measured 2026-10-25)

The earlier hypothesis ("database I/O; move to NVMe") was **wrong** - the
cost was **single-threaded CPU time spent processing the procedural RAM
zero-initialization representation** (the nested 256x256 `initial` loop that
zero-filled the 64 KiB main/aux RAM, entered in commit 9085041). The
"Elapsed Time Per Partition: Top 00:00:41" reading is misleading: the
partition timer does not account for the memory-initialization merge pass
that runs outside it. CPU time ~= wall time (26:40 vs 25:55) is the
tell-tale of a single-threaded phase.

Controlled probe evidence (verilog/ram_repro_*, identical one-bank 64Kx8 RAM,
5CEBA4F23C8, same volume and host):

| Init representation            | A&S wall | CPU (single-thread) |
|--------------------------------|----------|---------------------|
| none / plain                   | ~16 s    | 3 s                 |
| nested 256x256 zero loop       | 19:13    | 18:52               |
| $readmemh 64 KiB zero image    | 1:28     | 1:13                |

The fix (shipped 2026-10-25): the loop was replaced by two `$readmemh` calls
from the canonical `src/fpga/rtl/roms/ram_zero_64k.hex` (65,536 x "00";
`*.hex text eol=lf` in .gitattributes so checkouts stay byte-exact). Full-core
result: **A&S 25:55 -> 2:14 (11.7x), total flow 30:15 -> 7:24**, with
bit-identical resources (8,060 ALM / 6,696 regs / 1,527,836 mem bits),
hardware-verified (power-on boot + reboot-on-load). Cold `quartus_map` after
a top-level edit is now on the order of minutes, not ~27.

Open follow-ups: (1) the runtime clearing sweep already zeroes both banks
after every cold reset and Cyclone V M10K power-up contents are defined -
removing configuration-time init entirely (the "none" probe is just as fast)
is a hardware-verified decision, deliberately NOT made as part of the
build-speed fix; (2) the 19:13 loop number is historical (2026-10-24); a
fresh loop-repeat control (~20 min) was not run - the plain/none/file
numbers are fresh (2026-10-25).

Lessons that survived the correction: a stage that is slow despite a short
per-partition timer means look for work OUTSIDE the partition (init
processing, netlist passes) instead of blaming disk I/O; `flow.rpt` stage
totals plus "Total CPU time" are the honest numbers (CPU ~= wall implies a
single-threaded phase). The endpoint-AV interference documented in this file
is real for *simulation* builds (it kills freshly linked executables), but it
is not the A&S bottleneck.

- **`quartus_map` alone is the cheap interface check** - and after the
  2026-10-25 file-init fix even a cold run is on the order of minutes for
  this design (A&S 2:14), so it is a legitimate shortcut after a top-level
  edit again.
- A "stuck at 22%" progress bar is **normal**: the netlist synthesis/optimisation
  phase emits no messages for tens of minutes and `db/*.map.qmsg` stops growing.
  Prove liveness with CPU time, not the log —
  `powershell "Get-Process quartus_map | Select Name,CPU"` sampled ~8 s apart. A
  pegged core means it is working. Peak A&S virtual memory is ~5.1 GB; a few
  hundred MB means it is still early.

### Verify report coherence before reading any number

Reports in `output_files_apple2e/` are overwritten **per stage, not per run**. A
map-only run updates `map.summary` while leaving `fit.summary` from an earlier
full compile — so the two can describe **different designs**. Before trusting
resource numbers:

1. Compare mtimes of `map.summary`, `fit.summary`, `sta.summary`, `asm.rpt`. They
   must belong to one run (fit/asm/sta within a couple of minutes of each other).
2. Confirm no RTL file has an mtime **inside** the compile window:
   `ls -lt --time-style=+%H:%M:%S src/fpga/core/apple2e/*.v machine/*.v`.
3. Confirm only one Quartus process was running.

### Acceptance baseline

Three coherent full builds exist; know which one you are comparing against.

**Current reference - 2026-10-25 11:02** (first coherent full build *including*
the joystick; `joystick_input:u_joy` and `pdl_timer:u_pdl` both present in the
netlist, rbf staged to `sd_root` at 11:41):

```
Fitter        6,688 / 18,480 ALMs (36 %)
Registers     6,255 (fit)  /  5,738 (map)
Memory bits   1,527,836 / 3,153,920 (48 %)   <-- unchanged, inference fine
RAM blocks    190 / 308      DSP 4 / 66      PLLs 2 / 4
Worst slack   +0.900 ns, all corners positive, TNS 0.000
Stage times   A&S 25:49 | Fitter 3:38 | Asm 0:07 | STA 0:21 | total 29:55
```

The **4 DSP blocks are expected and benign**: `pdl_timer.v` ports the donor's
`2800 + 22 * $signed(axis)` and Quartus infers DSP for those multiplies. Record
the change from the old 0-DSP baseline; do not "fix" it. (22*x is expressible as
16x+4x+2x if the DSPs are ever needed elsewhere.)

Earlier references, for delta tracking:

| Build | ALMs | Regs (fit/map) | Mem bits | DSP | Notes |
|---|---|---|---|---|---|
| 2026-10-25 11:02 | 6,688 (36%) | 6,255 / 5,738 | 1,527,836 | 4 | **current**; + joystick |
| 2026-10-25 00:59 | 6,489 (35%) | 6,101 / 5,708 | 1,527,836 | 0 | `OVL_DEBUG=0` overlay gate |
| 2026-10-24 22:30 | 7,962 (43%) | 6,573 / 6,067 | 1,527,836 | 0 | overlay still drawing; slack +1.104 ns |

Read the deltas, not the absolutes: 22:30 -> 00:59 dropped 1,473 ALMs because
`OVL_DEBUG=0` folds the overlay drawing logic away (**intended - do not
"recover" it**); 00:59 -> 11:02 added 199 ALMs, 154 registers and 4 DSPs for the
joystick, which is the right order of magnitude for ~240 lines of donor logic.

**`1,527,836` block memory bits has been identical across all three** and is the
single most important regression check. Any change means a RAM was inferred that
should not have been, or one stopped being inferred - stop and investigate before
proceeding.

### Stage the bitstream

A successful compile writes `output_files_apple2e/apf_apple2.rbf`, but the
**card copy is separate**: `sd_root/Cores/Newsdee.Apple2e/bitstream.rbf_r`.
It is easy to finish a build and leave the card stale. After an accepted build,
verify the staged file's mtime and size actually moved:

```bash
ls -l --time-style=+%m-%d_%H:%M:%S \
  src/fpga/output_files_apple2e/apf_apple2.rbf \
  sd_root/Cores/Newsdee.Apple2e/bitstream.rbf_r
```

`tools\dev\apf_apple2_build.bat` performs the copy and validates the manifests; prefer
it over ad-hoc copying.

## The RAM-inference trap (has cost hours three times)

Quartus 17 will not infer block RAM from idioms that simulate correctly. Observed
here:

- An async-clear idiom produced **1,053,672 registers** instead of RAM.
- A write-sweep with a **muxed write address** produced fitter **Error 276003**.
- **A second read consumer that can't fold into the single-port write-first
  template** (2026-11-14, `apple2e_ram_bank.v` savestate-manager read) -
  TWO distinct poisons, both hit the same day, both diagnosed by expert
  review against `verilog/ram_repro_matrix`:
  1. *Duplicate*: the manager read used a DISTINCT address expression from
     the machine read (`ram[ss_ram_addr]` vs `ram[m_ram_addr_s]`). Quartus
     did not infer a dual-port M10K; it **duplicated each bank** into a
     second M10K cluster (4 x 64KiB = 2,097,152 bits instead of 1,048,576)
     - a deterministic A&S fallback when the second read port can't be
     merged and memory looks sufficient - pushing device memory to 83% ->
     fitter **Error 11802** (RAM blocks placed 0/308). A&S looked perfectly
     healthy; only the per-hierarchy memory table shows it.
  2. *Uninferred*: with the address expressions unified (all accesses share
     one expression), the SECOND READ STATEMENT ITSELF was the poison:
     `if (ss_ram_rd) mgr_ram_rdata <= bank ? ram_aux[A] : ram_main[A]` - a
     read-enable unrelated to the write-enable feeding a destination shared
     across two arrays through a bank mux. Quartus's single-port write-first
     template matcher can't fold it and emits the generic **276007
     "uninferred due to asynchronous read logic"** on BOTH banks (the wording
     is misleading - the read is synchronous in the source) -> register
     explosion -> **A&S Error 276003**. A second same-address read with a
     PRIVATE register (matrix u_g) or a distinct-address TDP read (u_h/u_j)
     are untested until the 2026-11-14 matrix extension (u_g..u_j) runs.
  Working shapes for a second reader (pending matrix verdict): the manager
  read at its OWN address in a separate always block (TDP shape, u_j) if it
  infers; otherwise explicit `altsyncram` TDP per bank (Option C - the repo's
  proven 17.0.2-legal parameter templates apply: omit `ADDRESS_REG_*` /
  `WRCONTROL_*` for unregistered, `"UNREGISTERED"` only legal for
  `OUTDATA_REG_*`, write-first via fabric bypass on `q_a` NOT RDW params).
  Verify RAM count in the map report's per-hierarchy memory table after any
  edit near a RAM - especially when a previously-pruned client goes live
  (pruned clients silently shrink the inferred port count: a design can fit
  with a dead path and not fit with the same module alive).

Proven-good shapes are in `verilog/ram_repro_plain` and `verilog/ram_repro_init`
(3 registers, 524,288 block memory bits). Precise rule from `verilog/ram_repro_matrix`
(corrected 2026-11-14 per expert review of the failing `m_mux_addr` case):
**the poison is WRITE and READ using DIFFERENT address expressions on the same
array** (`ram[wr_addr]` write vs `ram[waddr]` read). A MUXED address that BOTH
the write and the read use (the October sweep shape, `m_ram_addr_f`) infers
fine; muxed write DATA or an OR'd write ENABLE are fine.
(The shipping RAM-clear works exactly this way: the sweep muxes the address
on the _f nets, and the read uses the identical _f expression.)

Symptom of the failure mode: a compile that runs for **hours** in the Fitter, not
minutes. If the Fitter is thrashing, check the register count in `map.summary`
before waiting it out.

## The Verilog-2001 trap (Quartus 17 `.v` files) — cost a 16:05 compile fail (2026-10-26)

Quartus 17 parses `.v` files as **Verilog-2001**, while Verilator parses the same
file as SystemVerilog by default. Anything SV-only compiles clean in the sim
harness and then dies in A&S with `Error (10170) ... near text: "'"`:

- **Size casts `N'(expr)`** — hit on 2026-10-26 (`2'(colour_opt_m[1:0] + 2'd1)`
  in `apf_stream_video_top.v`, 0.2.6 colour-knob merge). The donor
  `machine/osk/virtual_keyboard_controller.sv` had 15 of these and was fixed the
  same way (see the comment above the `virtual_keyboard_controller_q17.sv`
  port). In new `.v` code: never use `N'(expr)`; write a 2-bit wire and let the
  self-determined context size the operation.
- `parameter string`, `logic`/`bit` types, `typedef`, `always_ff/always_comb`,
  multi-dimensional unpacked array ports.
- **Unnamed generate blocks** (different error code, not 10170): a `for (...) begin`
  inside a `generate` without a `: name` label parses clean in Verilator but dies in
  A&S with **Error 10644** "this block requires a name" (hit 2026-12-01 on the
  `a2o_text_cache.v` static-repack generates; Verilator 5.050 built and passed all
  five a2o TBs on the same code). Always name generate-for blocks:
  `for (i = 0; ...) begin : g_x`. Grep touched `.v` for `) begin$` inside
  generate regions before handing a build to the owner.

Verilator passing is NOT evidence of Quartus parseability. Before handing a
build to the owner, grep the touched `.v` files for `'(` size-cast patterns
(and the other SV-only forms above). `.sv` files are parsed as SystemVerilog by
Quartus 17 and may use these; only `.v` is restricted.

## The multi-driver trap (one reg written by two `always` blocks) — cost a 09:54 A&S fail (2026-12-03)

Quartus A&S fails with **Error 10028** "Can't resolve multiple constant drivers"
(+ **Info 10041** "Inferred latch") when a single `reg` is written from **two**
`always` blocks. **Verilator silently merges the drivers** (last nonblocking
assignment wins per cycle), so the sim harness builds and passes — this is a
Quartus-only failure, exactly like the Verilog-2001 trap above.

The shape that triggers it: you add a register that is driven by its **own
dedicated `always` block** (e.g. a small FSM), but *also* reset it in a
sibling/main `always` block's `if (RESET)` list. The main block's reset is a
second driver → 10028 on every bit, and because the main block only writes the
reg on reset (not in its else branch) Quartus also infers a latch (10041) on
the bits it doesn't reset.

**Rule:** each `reg` is owned by **exactly one** `always` block. When adding a
register driven by its own block, do **not** also reset it in a sibling block —
the new block owns it end-to-end, reset included (give it its own
`always @(posedge CLK or posedge RESET)` with a full `if (RESET)` reset list).
Other blocks may **read** the reg (e.g. a main block latching
`x <= fsm_result` and asserting `skip = fsm_apply`), but only the owning block
may **write** it.

Caught 2026-12-03 on the `flux_drive.v` cross-track rescale: the new
`xtrk_*` FSM registers were reset in both the FSM block and the main rotation
block's reset list → 20× 10028 + 10041 + an elaboration abort
(`stream_video_core_top:ic|disk_ii_woz:woz|flux_drive:drive_g[0].drive`).
Fix = delete the resets from the main block.

**Detection before handing off:** for each new `reg`, grep its name across all
`always` blocks — it must appear in exactly one. Verilator will not catch this,
so a passing `--lint-only` / TB run is no proof. (Same root cause as the
VHDL-donor "two same-clock processes writing one array" note in the MiSTer
AGENTS.md HDV-bridge gotchas.)

## AppleWin WOZ fidelity (copy-protection reference) — the mechanisms we do/don't have

AppleWin's native WOZ bit-level Disk II (`source/Disk.cpp`, `Disk2InterfaceCard`) implements
four bit-stream fidelity/protection mechanisms that MAME (sector-soft, no raw flux) and —
before 2026-12-03 — this core do NOT. They matter for copy-protected disks that time nibble
counts across tracks or tracks with weak-bit/sync regions. Reference source downloaded to
`/tmp/aw_disk.cpp` (AppleWin master, 2026-12-03); line numbers approximate.

| Ref (AppleWin PR/issue) | Mechanism | AppleWin source | Status here |
|---|---|---|---|
| **GH#1022** | Cross-track angular rescale: `bitOffset = (pos × newBitCount)/oldTrackLen; +7` (round-up), wrapped. Preserves spindle angle across tracks of differing bit count. | `Disk.cpp` ~374 (new-track latch handler) | **DONE 2026-12-03** — `flux_drive.v` `xtrk_*` ratio FSM (ratio precomputed in the load window, applied atomically on `TRACK_LOAD_COMPLETE`). HW-verified: no floppy regression. |
| **GH#1020** | Significant-bit-cell resync / weak-bit: when a read skips >100 bit-cells, run 100 bits through the sequencer to re-sync ("long stream of weak bits and/or 5× 10-bit sync FF nibbles"). | `Disk.cpp` ~1368 (`significantBitCells = 100`) | NOT implemented |
| **GH#1125** | Track-seam jitter: for T33.0+ with `longestSyncFFRunLength > 110`, randomly skip 1 bit-cell at the FF/2 track seam. Requires per-track sync-FF run-length detection at load. | `Disk.cpp` ~1315 (`AddTrackSeamJitter`) + ~1594 (run-length scan) | NOT implemented |
| **GH#930** | T00S00 jitter: after T$00,S$00, if the T00S00 prolog pattern matched, randomly skip 1 bit-cell (Disk-II-firmware→user-code transition). 16-sector titles only. | `Disk.cpp` ~1290 (`AddJitter`) | NOT implemented (13-sector disks never match) |

Issue URLs: `https://github.com/AppleWin/applewin/issues/<N>` (1022, 1020, 1125, 930).

**Winnie the Pooh (Hundred Acre Wood) — open:** 13-sector **5&3 GCR** disk (`cleaned=1`,
no FLUX chunk, cross-track synced), 5.25", 35 tracks. Boots to title in AppleWin, then a
disk-1 validation read fails on the Pocket ("problem with your disk drive") while AppleWin
proceeds to the disk-2 prompt. GH#1022 is now in and **did NOT fix it** (2026-12-03 HW test:
no regression, but still fails) → the failing read is most likely a **weak-bit** (GH#1020)
or **track-seam** (GH#1125) read on the high tracks (T33/34 have weak-bit zero-runs / long
sync-FF runs). Next step: pin the exact failing track/sector (AppleWin debugger trace of the
post-title check) before implementing GH#1020/GH#1125. The 5&3 GCR nibble convention was
cracked (prolog `D5 AA B5` = 5 data bits + `101` sync); a full sector decoder still needs
the Disk II sequencer model to cut through the sync/weak-bit runs.

## Core JSON files

All manifests live **only** in `sd_root/Cores/Newsdee.Apple2e/`
(`core.json`, `data.json`, `interact.json`, `video.json`, `audio.json`,
`input.json`, `variants.json`) plus `sd_root/Platforms/apple2e.json`. Root-level
copies were removed in commit `c40a26d` after they silently drifted (empty
`data_slots`, a missing option, a 320×240 `video.json` contradicting the shipping
native 560×192 stream). The build script now errors if any reappear.
`refs/basicassets/` and `archive/sd-legacy/` keep their own JSONs and are not part
of the package.

Budgets — do not re-derive, these are settled and hardware-validated:

- **`interact.json`: `variables[] ≤ 16`, but "list options don't count"** — a
  multi-way `list` costs ONE entry regardless of option count (`options ≤ 16`).
  Spend entries on *variables*, not choices.
- Skill **KB-079**: the 17th+ entry is not merely hidden, it is **never persisted**,
  with no error, warning or log line anywhere in the toolchain.
- Second combined cap: **interact + user-reloadable data slots ≤ 20**. `data.json`
  `parameters: 9` has bit0 set, so the disk slot already spends 1.
- `input.json`: `controllers[] ≤ 4`, `mappings[] ≤ 8` of `{id, name ≤19 chars, key}`,
  keys ∈ `pad_btn_a/b/x/y`, `pad_trig_l/r`, `pad_btn_start`, `pad_btn_select`.
  **The d-pad is not remappable.** A non-empty `input.json` is what enables the
  user remap UI.
- The Pocket gives almost no feedback on malformed JSON. Validate against the skill
  reference and check Tools → Developer → Builds and `/System/Logs/`.

Planned allocation (4 of 16): `Reboot on load` (exists) + 1 joystick + 2 video
(`Display Mode`, `Colour Preset`).

## Pinned files and CDC

- **Do not edit byte-pinned files under `machine/`** (e.g. `apple2.v`,
  `keyboard.v`, `joystick_input.sv`). They are synchronised with the donor and
  verified by `check_machine_sync.sh`. Put Pocket-specific behaviour in glue under
  `src/fpga/core/apple2e/`.
- Every pinned import needs a **`NOTICE.md`** recording donor repo, revision, file,
  that it is byte-pinned, and any local deviation with its reason — mirroring
  `src/fpga/core/woz/NOTICE.md`. Known example: the donor comment at
  `machine/apple2.v:119` labels gameport bits 3/2/1 `pb3 pb2 pb1`, but the real
  Apple II convention is `$C061`=PB0, `$C062`=PB1, `$C063`=PB2. **There is no
  PB3.** Record it in the NOTICE; do not edit the pinned comment.
- **Licensing (2026-11-02):** the repo is **GPL-3.0-or-later** (`LICENSE`);
  complete corresponding source for the shipped bitstream is this public repo.
  The MiSTer donor family and the PCXT/myc64 Pocket references are all GPL-3,
  so verbatim imports stay within one compatible license - no clean-room needed.
- **Verbatim third-party imports** follow the same discipline as pinned
  `machine/` files: **zero local edits**, provenance (upstream repo, commit,
  path, license, SHA-256) recorded in a sibling `NOTICE_*.md`. Any required
  change is made in *our* glue, never in the imported file; if the import must
  ever diverge, re-diff against upstream first and record the deviation in the
  NOTICE. Current example: `src/fpga/core/hid_to_ps2.sv` (+
  `NOTICE_hid_to_ps2.md`), imported from `github.com/desaster/openfpga-PCXT`.
- **CDC (skill KB-009):** pad signals arrive in the 74.25 MHz pad domain; machine
  logic runs at 14.318 MHz. The 3FF pattern in `apple2e_osk.v` is acceptable for a
  quasi-static button bitmap (a torn read costs one frame) — **but write that
  justification in a comment.** Do **not** copy `refs/myc64-pocket`, which syncs
  whole 32-bit buses under its own comment *"XXX: This is not the right way to do
  clock domain crossing"*. Keep multi-bit state inside one domain where possible.

## Testbenches

Self-driving SystemVerilog TBs live in `verilog/tb/`. Working invocation
(MSYS2 UCRT64, from the repo root):

```bash
cd E:/MiSTer/Apple-II_FPGAdev/apple2e-pocket
# VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
verilator_bin --binary --timing -j 4 --top tb_ovl_status \
  -Wno-fatal -Wno-undriven -Wno-unused -Wno-width -Wno-style -Wno-latch \
  --Mdir verilog/obj_dir_ovl \
  src/fpga/core/apple2e/sdram_status_overlay.v verilog/tb/tb_ovl_status.sv
./verilog/obj_dir_ovl/Vtb_ovl_status
```

Environment facts (all previously cost time; see workspace-root `AGENTS.md`):

- Use **`verilator --binary`**, not `--exe` — `--binary` supplies the
  `sc_time_stamp()` stub that `--timing` links need.
- Use **native `mingw32-make`**, never MSYS `/usr/bin/make` (it strips `TMP` from
  recipe children → `Cannot create temporary file in C:\WINDOWS`).
- The `--binary` link step calls a bare `make`; ucrt64 ships only
  `mingw32-make.exe`. Put a shim dir on `PATH` containing a copy renamed `make.exe`.
- Export `VERILATOR_ROOT`, put `C:\msys64\ucrt64\bin` on `PATH`, and call
  `verilator_bin.exe` directly (the Perl wrapper is broken under MINGW64 Perl).
- Run exes with CWD at the repo root — DUT `$readmemh` paths are CWD-relative.
  The savestate TBs specifically need `verilog/real_1157_blob.hex` and
  `verilog/rtl/roms/*.hex`; running the exe from `obj_dir/...` makes
  `$readmemh` silently load all-zero data (Verilator prints
  `%Warning: <file>:0: $readmem file not found`) and the sim then looks like
  "writes never land" (2026-11-17, cost hours). The `run_tb_*.sh` runners
  enforce the correct CWD — prefer them over manual exe invocation, and check
  run logs for `$readmem file not found` before trusting data-level results.
- **Any DUT port-list change must sweep ALL harness instantiations** (2026-11-17,
  `word_op_start` lesson): TBs that instantiate the module DIRECTLY (not via a
  wrapper like `sdram_storage`) silently keep the old port list; Verilator
  ties the unconnected input to 0 (PINMISSING) and the resulting failure
  appears far from the cause (a "catastrophic G0" that was actually an
  unconnected `word_op_start`). After adding/removing a DUT port:
  `grep -l "<module> " verilog/tb/*.sv`, wire the port in each, and check the
  build log for `%Warning-PINMISSING`.
- **A `--timing` measurement loop silently fabricates its own results** (2026-12-04,
  cost a full mis-diagnosis of the Q3 gate). Two rules, both from the same bug:
  - **Never declare a variable with an initialiser inside a procedural block.** A
    variable declared in an unnamed `begin/end` has STATIC lifetime, so
    `longint g = a - b;` executes its initialiser ONCE at time 0 and every later
    read returns that stale value. Verilator 5.050 neither warns nor errors. In the
    Q3 harness this pinned every gap to `0 - (-1) = 1` while the event *counts*
    stayed correct, so the run looked like a failing DUT instead of a broken
    ruler. Declare temporaries at module scope and assign them with a plain
    statement (or mark the block `automatic`); a minimal probe of the *fixed*
    shape is the cheapest way to prove a histogram.
  - **Tap with `always @(negedge clk)` blocks, not an `initial` + `@(posedge clk)`
    + `#1` loop.** A structural tap cannot mis-step its own iteration space, and
    negedge sampling gives half-cycle margin on asynchronous inputs while reading
    posedge-registered outputs while they are stable.
  - Diagnostic signature to remember: **event counts plausible but every spacing
    equal to a small constant** means the ruler is broken, not the DUT. Cross-check
    the same quantity a second way (`$realtime` windows, an independent posedge
    counter, the other clock domain) before believing any timing failure.
- **Real-valued delay expressions in a clock generator abort the build**: a
  `forever #(500.0/F_MHZ)` produces `%Error-DIDNOTCONVERGE ... Inactive region did
  not converge` under `--binary --timing` (2026-12-04). Write half-periods as
  numeric literals (`#34.936`, `#3.7560`); a probe with 266,241 posedges per 2 ms
  confirms literal delays give the exact 133.119993 MHz.
- **Host AV kills freshly linked C++ exes.** Chain `rm <exe> && make && <exe>` in
  one command and run the most important tests first. If a one-line probe compile
  exits 1 with no output and no stderr, the AV block is active: stop retrying, fall
  back to `verilator --lint-only -sv`, and document the exact re-run command.
- Regression gate for anything touching input or the OSK: **`tb_wrapper_kbd`,
  `tb_kbd_protocol`, `tb_osk_ctrl` must pass unchanged.**
- `tb_phase2_shots.sv` defaults to `DEC=1`; shipping is `DEC2X=0` — pass `DEC=0`
  explicitly.

## Editing and Git safety

The repo mixes LF and CRLF. Preserve untouched bytes; never normalise a whole file.
After edits, run these from **inside a git repository** (`apple2e-pocket/`, or the
relevant sibling repo) — **not** from the workspace root:

```bash
cd E:/MiSTer/Apple-II_FPGAdev/apple2e-pocket
git diff --check
git diff --numstat
git diff --numstat --ignore-all-space   # should be close to the above
bash ../eol_guard.sh                    # CR-count drift vs HEAD
```

> **`eol_guard.sh` is vacuous at the workspace root.** `E:/MiSTer/Apple-II_FPGAdev`
> is *not* a git repo, so its `cd "$(git rev-parse --show-toplevel)"` resolves to
> `cd ""` (a no-op in bash), `git diff` returns nothing, and the script prints
> "no CR-count drift" and **exits 0** regardless of the true state. Always confirm
> it actually inspected files — it prints one `EOL-DRIFT`/`ok` line per modified
> file, so **no per-file lines at all means it checked nothing.** This trap caused
> a whole session of falsely-reported "eol_guard clean" results (2026-10-25).

Known recurring drift, all from Quartus rewriting files with CRLF: `apf/build_id.mif`
(regenerated every build), `apf_apple2.qsf`, `verilog/ram_repro/ram_repro.qsf`.
Check whether the diff is pure EOL or carries real content (`--numstat` vs
`--numstat --ignore-all-space`); the `.qsf` legitimately gains a line per newly
registered source file. Decide consciously whether to keep or revert the EOL churn.

MSYS `sed`/`awk`/`cat -A` silently mangle `\r` (CRLF counts always read 0). Use
`od -c`, `xxd`, `tr -cd '\r' | wc -c`, or `perl` in `:raw` mode. LLM edit tools can
flatten a whole file's line endings; if that happens, rebuild from
`git show HEAD:<file>` with byte-exact `perl :raw` replacements rather than
re-normalising by hand. When scripting edits to CRLF files, anchor on **exact line
equality**, never a substring — a label like `:errmanifest` also matches
`goto :errmanifest` and will corrupt the file. Remove temporary scripts before
finishing.

Quartus may rewrite `apf_apple2.qsf`; review such changes and keep only
intentional settings. `apf/build_id.mif` and `.qws` files churn as build noise.
Note the workspace-root `AGENTS.md` is **not version controlled** (the root is not
a repo), so edits to it leave no diff trail — state explicitly what was changed.

## Completion checklist

Before calling work complete, report:

- behavioural requirement and owning module;
- clock, reset, width, signedness and language-boundary implications;
- exact files changed, including any mirrored/pinned copies and their `NOTICE.md`;
- narrow TB result plus the regression gate, when applicable;
- Quartus status: which stages ran, **whether the reports are from one coherent
  run**, and new vs known warnings;
- resource delta against the acceptance baseline — call out any movement in
  **block memory bits**, registers, ALMs, DSP, PLLs, and worst slack;
- whether `bitstream.rbf_r` was staged, with its new mtime/size;
- remaining hardware-only checks, naming the actual software to test;
- `eol_guard.sh` result and confirmation that no stray temp files remain.

Explain the outcome in plain language first, then give the technical detail needed
to reproduce it.
