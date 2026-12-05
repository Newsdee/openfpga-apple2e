# SSI-263 / Phasor — Handover

Handover for a fresh agent. Covers the Phasor slot-4 card work and the SSI-263
speech integration, the current branch/commit state, what is done, what is in
progress, the immediate next step (the Q3-gate measurement bug), and the
load-bearing gotchas. Read `apple2e-pocket/AGENTS.md` and the two SSI-263 docs
(`docs/PLAN_PHASOR_SSI263.md`, `docs/SSI263_CLOCK_DOMAIN_REVIEW.md` v3,
`docs/SSI263_DUALSOCKET_HARNESS_BRIEF.md` v2) before editing.

## 1. Repository / worktree state

| folder | branch | tip | state |
|---|---|---|---|
| `apple2e-pocket` | `main` | `80a06af` | clean (EARLY_VIDEO NCST fix committed) |
| `apple2e-pocket-phasor` | `feature/phasor-only-newvia` | `d86c865` | Phase 2 committed (Mockingboard removed, Phasor unconditional) |
| `apple2e-pocket-ssi263` | `feature/phasor-ssi263` | `91224aa`→`3abcb01` | **active worktree** — SSI-263 Steps 0-1 done, clock-domain confirmed, brief v2, Q3-gate harness written (measurement bug open) |

- `appletini-one` = AppleTini reference (shallow clone @ `a336cfc`).
- Remote `origin` = `https://github.com/Newsdee/openfpga-apple2e.git`.
- `feature/phasor-ssi263` is based on main tip + the phasor merge (`a689020`);
  it will need a fast-forward after the Phasor Phase-2 merge ships to main.

### SSI-263 branch history (newest last)
`a689020` (merge phasor) → `829cc7c` (Step 0) → `c16acb1` (Quartus minus-cast
fix) → `21cda40`/`d9cccdb` (Step 0 complete) → `f47fc23` (Step 1 G2) →
`f48eba1` (clock-domain v1) → `22ade17` (v2) → `4f2f414` (v3, expert
confirmed) → `91224aa` (dual-socket brief v1) → `3abcb01` (brief v2, expert
corrections).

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

## 3. What is in progress — Milestone 1 (live Q3 gate)

The first dual-socket-harness milestone: instantiate the **production
`timing_generator`** (14.311905 MHz machine clock) + **production
`ssi263_xck_ce`** (133.12 MHz fabric), run a full frame, and report the Q3
interval/dwell histograms, input-rise vs emitted-enable counts, and the minimum
enable spacing (must be ≥ 62).

- **Harness written**: `verilog/ssi263/tb_ssi263_q3gate.sv` + runner
  `verilog/ssi263/run_tb_ssi263_q3gate.sh` (compiles
  `machine/timing_generator.v` + `ssi263_xck_ce.sv` + the TB; `--binary
  --timing`; two async clock generators at the exact shipping frequencies).
- **It builds, links, and runs** (Verilator 5.050, 2.65 s, 2.22 M fabric
  cycles).
- **Result (run 2026-12-03)**:
  ```
  q3_rise_count=34022  xck_enable_count=34021
  min_enable_gap=1  (must be >= 62)
  rise_gap_hist / high_dwell_hist / low_dwell_hist / enable_gap_hist: all = gap 1
  ```
- **Interpretation**:
  - `q3_rise_count=34022` over 2.22 M fabric cycles = **once per ~65.3 fabric
    cycles**, which **matches the expert's ~65.1 prediction**. So the Q3
    rising-edge *detection* (and the live timing_generator + xck_ce
    instantiation) is working.
  - But **every gap/dwell histogram bin is 1** and `min_enable_gap=1`. That is
    a **measurement bug, not a real result** — a real Q3 has ~65-fabric-clock
    gaps, not 1. The counts (34,022 / 34,021) are sane; the *spacing*
    arithmetic is wrong.
- **Likely causes to check (in order)**:
  1. **Hierarchical-ref staleness** — `wire q3_sync2 = xck.q3_sync2_q;` taps an
     *internal* xck_ce register. Verilator 5.050 `--binary --timing` is known
     to freeze/misread `dut.<internal reg>` (see the AGENTS.md HDV-bridge
     gotcha: "hierarchical refs can be frozen … verify through output ports,
     not internal counters"). The `q3_sync2` tap may not track the real
     register even though the *count* happens to look right. **Fix: expose the
     measurement signals as real output ports** (a `dbg` variant of the xck_ce,
     or measure the timing_generator's `Q3` output net directly, which is a
     top-level net, not an internal reg).
  2. **Gap arithmetic** — confirm `clk_cycle`/`last_rise` are the same
     iteration space and that `last_rise` is only updated on a detected rise.
     (The all-1s histogram suggests `clk_cycle - last_rise` is collapsing to 1;
     check whether `clk_cycle` is actually advancing per fabric cycle in the
     `--timing` build, or whether the `#1` after `@(posedge clk)` is aliasing.)
  3. **`xck_ce` is a 1-cycle pulse** (source line 74 `xck_ce <= 1'b1`, default
     `1'b0` line 64), so the enable-gap histogram should be ~65, not 1 — same
     root cause as (1)/(2).
- **Next step (this is the immediate task)**: fix the Q3-gate measurement so
  the gap/dwell histograms show the real ~65/~37/~28-fabric-clock spacing and
  `min_enable_gap ≥ 62`, then confirm the expert's prediction (912 repeat /
  129×7+1×9 / high 4 / low 3-5 machine clocks ≈ 65.1/83.7/37.2/27.9-46.5
  fabric clocks). Do **not** trust the internal-reg tap; use top-level nets or
  a debug port.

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
- **Hierarchical refs can be frozen** under `--binary --timing` (see §3).
  Verify through output ports / top-level nets, not internal regs.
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
  Milestone-1 Q3-gate harness (measurement bug open, see §3)**.
- `docs/PLAN_PHASOR_SSI263.md`, `docs/SSI263_CLOCK_DOMAIN_REVIEW.md` (v3),
  `docs/SSI263_DUALSOCKET_HARNESS_BRIEF.md` (v2).

## 7. Immediate next steps (priority order)

1. **Fix the Q3-gate measurement** (§3): stop trusting the internal-reg
   hierarchical tap; expose `q3_sync2`/`xck_ce` as top-level nets or a debug
   port, verify `clk_cycle` advances per fabric cycle, and re-run. Target: gap
   histograms at ~65/~37/~28 fabric clocks, `min_enable_gap ≥ 62`, rise count
   == enable count. Confirm or disprove the expert's prediction.
2. **Milestone 2** — `ssi263_card.sv` wrapper write-mailbox + IFR ordered-event
   channel tests (transaction check + IFR check, set-then-clear, simultaneous,
   reset-in-flight; thin integration test through the real card decode + VIA).
3. **Milestone 3** — per-socket PCM parity vs the frozen C++ model on the new
   schedule; mixed next-frame I2S check.
4. **Step 2 card integration** — `$C000–$C007` decode in `phasor.v`, two
   `ssi263_bus_wrapper` instances, VIA `ifr` wiring, `speaker_i2s` 18-bit L/R
   mix, `card_enabled` gating, Q3 wiring (`m_clk2m` → `xck_ce` in the
   `sdram_ctrl_clk` domain).
5. **Step 3 (fit)** — Quartus compile after integration; check the ALM budget
   (currently 14,922/18,480 with uninstantiated SSI; expect a jump when wired
   in).
6. **Step 4 (HW)** — hardware verification of speech audio through I2S.
7. **Remove the `[DBG]` TEMP DEBUG `$display` block** from `phasor.v` before
   shipping.
8. **Rebuild the shipping bitstream** (`DEVKEY_DIAG=0`) and stage to K:.
9. **Phase-2 merge to main** — rebase onto main tip, merge, version bump, tag.
10. **G1 physical-calibration replay** — needs the `SSI263-CAL-PAL-01.zip`
    tester artifact (user is looking for it); if unavailable, regenerate the
    calibration from scratch.
11. **NCST fix HW A/B** — compile main (with `80a06af`), verify NCST.dsk text
    aligns; regression-check 80-col text / DHGR / HGR.

## 8. Open items / known issues

- **Q3-gate measurement bug** (§3) — the immediate blocker for Milestone 1.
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

## 9. Reproduce the current Q3-gate run

```bash
cd /e/MiSTer/Apple-II_FPGAdev/apple2e-pocket-ssi263
bash verilog/ssi263/run_tb_ssi263_q3gate.sh 2>&1 | tail -40
# full output: verilog/ssi263/build/run_q3gate.log
```
