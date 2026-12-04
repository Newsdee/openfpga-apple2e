# SSI263 Speech Engine on the Pocket — Clock-Domain Design

**Architecture confirmed by expert review. v3 — incorporates the expert's
confirmation and two refinements (Q3 pass criterion; IFR ordered-event
channel).** Raised during Phase 3 (SSI263 speech) Step 2 (card integration)
of the `feature/phasor-ssi263` branch. The blocker changes the shape of the
whole integration, so it is surfaced before any card RTL is written.

> **v2 → v3 (per expert confirmation):** the expert **confirmed** the
> primary net (`sdram_ctrl_clk`, zero-phase `outclk_0`; clock both engines
> *and* their shared Q3 converter from it; no new PLL; 148.5 MHz only as a
> demonstrated cycles-per-tick fallback) and the overall sequence. Two
> refinements were applied: (1) the **Q3 pass criterion** is the *output*
> contract (one enable per genuine rise after startup/drain, every output
> gap ≥ 62, both levels qualify through the 8-sample filter, neither engine
> busy at its next effective tick) — a single raw interval < 62 is a
> *diagnostic*, not an automatic failure, because the converter defers one
> early edge; and (2) **IFR delivery is one ordered event channel** (carry
> `{socket, set_mask, clear_mask}`, apply each record for one machine clock,
> leave the flags in the VIA), not independent set/clear synchronizers. The
> write mailbox must complete its round trip before the next legal write
> (fast-side acceptance alone does not free the source). This is approval of
> the *architecture*, not a claim the timing/replay gates have passed.

> **v1 → v2 change (per expert review):** v1 recommended adding a new ~148.5 MHz
> PLL. The review correctly points out that the Pocket **already has a
> 133.12 MHz clock** — the zero-phase SDRAM-controller output
> (`sdram_ctrl_clk`) — which is the right primary choice, and that the
> integration risk is **preserving the order of CPU writes, speech ticks,
> interrupts, and audio frames**, not matching AppleTini's fabric frequency
> exactly. v2 also corrects the slow-clock diagnosis (the real failure at the
> machine clock is **missing XCK → silence**, not steady one-ninth-speed
> speech) and refines each clock-domain crossing to match what it carries.
> 148.5 MHz is retained as a fallback, not the primary.

---

## 1. Context

The Phasor slot-4 card (Pocket core) is being extended with the SSI-263AP
speech engine, ported from AppleTini (`appletini-one @ a336cfc`). The engine
is a 5-formant speech synthesizer: a controller + pitch + source + tract
pipeline that consumes an **XCK** clock and emits one stereo sample pair per
**audio_tick** (48 kHz).

Two steps are complete and de-risk the engine *itself*:

- **Step 0 (dry run):** all 14 modules + ROM ported, compile-clean, and a
  dual-socket TB produces real speech audio in Verilator.
- **Step 1 (engine-direct harness, G2 PASS):** the full audio datapath is
  compared **sample-by-sample** against AppleTini's frozen C++ host reference
  on three traces (hello_four, stress, amp_zero_hold) — 545,570 sample
  checks, zero mismatches, plus a 1M-clock timed-contract stress and
  fault/reset contracts. The frozen-renderer PCM is byte-identical to the
  Verilated engine PCM in every case.

In all of the above, the engine ran on a **133.333 MHz fabric clock**
(matching AppleTini's board). The engine's internal work interval is
**121 fabric clocks** per effective XCK tick (the driver measured
`max_tick_latency = 121`, against a `<128` deadline).

## 2. The blocker

### 2.1 The XCK is tied to Q3

The engine's XCK is driven by the Apple II **Q3** clock (2.046 MHz raw on
NTSC; the engine's internal DIV2 consumes every second enable → 1.023 MHz
effective). This matches AppleTini's physical calibration (effective XCK
≈ 1.015–1.023 MHz). The speech is synthesized at this XCK rate; slowing the
XCK slows the speech proportionally.

### 2.2 `xck_ce` has two fabric-clock-dependent gates

`ssi263_xck_ce` (the Q3→fabric-enable converter) has **two** gates, both
calibrated for a ~133 MHz fabric:

1. **Glitch filter:** a 2-flop synchronizer **plus a requirement of eight
   consecutive equal samples** before a level is recognized
   (`q3_history_q`, `if (&q3_history_q) ...`). At a 133 MHz fabric the Q3
   half-period is ~32 fabric clocks, so the 8-sample window settles cleanly.
2. **Min-spacing:** a 62-fabric-clock minimum between XCK enables
   (`MIN_SPACING_MINUS_ONE = 61`), so the DIV2'd engine gets ≥ 124 clocks per
   effective tick against its 121-clock work interval.

Both gates assume the raw Q3 period (in fabric clocks) is comfortably above
8 and above 62 — true at 133 MHz (raw period ≈ 65), false at the Pocket's
14.318 MHz machine clock (raw period ≈ 7).

### 2.3 Consequence at the machine clock: silence, not slow speech

At the Pocket's **14.318 MHz** machine clock the raw Q3 period is **7 fabric
clocks** (half-period ≈ 3.5). Two independent failures result:

- **Missing XCK (dominant):** the 8-sample glitch filter needs 8 consecutive
  equal samples, but the Q3 level only holds ~3.5 fabric clocks per half-
  period, so the 8-sample window always spans a transition and the filtered
  level never settles. **No rising edges qualify → no XCK → the engine is
  silent.** (v1's "steady speech at one-ninth speed" was wrong — the
  converter already synchronizes and filters; a slow Q3 simply never
  qualifies. Do **not** add a second Q3 synchronizer ahead of the existing
  one.)
- **Overrun (if edges did qualify):** 14.318 MHz gives **14 fabric clocks per
  effective tick** (7 per raw edge × 2 for DIV2), far below the 121-clock
  work interval.

Either way the machine clock is rejected. The decision stands; the mechanism
(missing XCK → a *silent* prototype, not audible slow speech) matters for
diagnosis.

## 3. The clock solution: reuse the existing 133.12 MHz SDRAM controller clock

### 3.1 The clock already exists — no new PLL needed for the primary path

`apple2e_sdram_pll` (`outclk_0`) produces **133.119993 MHz, zero phase**,
wired in the integration top as `sdram_ctrl_clk` (the io_sdram controller
clock). The sibling outputs are the 180° chip clock (`sdram_chip_clk`) and
the DDR-capture phase (`sdram_chip_clk_90`, unused) — **use the zero-phase
controller output**, not the phase-shifted chip or capture clock. Sharing the
clock does **not** make speech an SDRAM client; it is just another user of an
existing clock net.

Clock **both engines and their shared Q3 converter** from `sdram_ctrl_clk`.
Do **not** use the SDRAM controller's reset as a substitute for the Apple/card
reset — the speech engines need the card/Apple reset semantics (the wrapper's
`rstn`/`card_enabled`/`apple_res`), which are distinct from the DRAM
controller's reset.

### 3.2 Operating point at 133.12 MHz

At the nominal rates, 133.12 MHz gives **65.1 fabric cycles per raw Q3
period** and **130.1 per effective tick**, against the 62 min-spacing and the
121 measured work cycles. That is **essentially the donor's operating point**
(AppleTini ran at 133.333 MHz). Both gates pass with margin:

- Raw period 65.1 > 62 min-spacing → full Q3 rate, no throttling.
- Effective tick 130.1 vs 121 work → ~9 clocks margin (the donor's margin).
- 8-sample filter: Q3 half-period ≈ 32 clocks ≫ 8 → settles cleanly.

**Verify the shortest actual intervals, not the average.** The 65.1 figure is
the *mean* Q3 period. The binding constraints are the *shortest* raw-Q3
interval (must clear the 62 min-spacing) and the shortest level-hold (must
clear the 8-sample filter). Measure these from the Pocket's actual Q3
waveform — `apple2.v` exports `CLK_2M = Q3`, and it is the **timing
generator, not a constant in the wrapper**, that defines the cadence. Measure
**rising-edge spacing and the high and low dwell separately**, in 133.12 MHz
receiver samples, **over a complete video frame and varied starting phases**.
Include the **shipping 14.311905 MHz machine PLL setting** (the simulation
stub approximates it as 14.318 MHz).

**Q3 pass criterion (the output contract, not the mean frequency).** A single
raw interval below 62 is a *diagnostic*, not an automatic failure — the
converter **defers one early edge** (`rise_pending_q`: an early qualified rise
is held until the spacing clears, then emitted, not discarded). The pass
criterion is the *output* contract:

- **one output enable per genuine rise** after startup and drain (no lost
  edges),
- **every output gap ≥ 62 clocks** (the min-spacing enforces this),
- **both levels reliably qualify** through the eight-sample filter,
- **neither engine busy** when its next effective tick arrives (no overrun).

This tests the actual contract rather than the mean frequency: a < 62 raw
interval is acceptable if the converter defers it and still emits one enable
per genuine rise.

### 3.3 148.5 MHz fallback (not the primary)

148.5 MHz = exactly 2× the 74.25 MHz reference (clean derivation). It buys
more *cycles per tick* (effective period ≈ 145 vs 130) but gives every
register-to-register path **less time per cycle** (6.73 ns vs 7.51 ns). Those
are different kinds of margin. Use it only as a fallback for a **demonstrated
cycles-per-tick shortage** in the 133.12 MHz replay — **not** for a failed
setup path. **If the full fit fails setup at 133.12 MHz, increasing the clock
is not the remedy** — a faster clock reduces per-cycle time and makes setup
harder.

## 4. Clock-domain crossings: treat each by what it carries

The engine runs on `sdram_ctrl_clk` (133.12 MHz). The card's CPU-facing
logic, the VIA, and the I2S audio path run on other clocks. Each crossing is
handled according to what it carries:

### 4.1 CPU → speech writes (one ordered transaction)

Transfer **one ordered transaction per accepted Apple bus write**: the
socket-select mask, the register, and the data move **together** (not as
independent signals that can reorder). Use a **held-data request/acknowledge
handshake** if the engine side can accept the fastest legal back-to-back
writes; otherwise a **small asynchronous FIFO**. **Test a single write that
selects both sockets** (the decode routes one Apple write to both
`ssi263_voice` instances when both `addr[5]` and `addr[6]` are set).

**Round-trip, not just acceptance:** the source (machine domain) must not
issue the next legal write until the held-data mailbox has **completed its
round trip** (the fast side has *acknowledged* the previous write). Fast-side
*acceptance* alone does **not** free the source — the source must hold off
until the ack returns. This is what keeps back-to-back writes ordered and
lossless.

### 4.2 Speech → CPU / VIA (levels vs an ordered event channel)

- **`ssi_d7` and `direct_irq` are levels** — a plain 2-flop synchronizer is
  fine (sample the level each machine cycle), **provided the immediate
  write-then-read test passes at the CPU sampling edge** (a D7 read immediately
  after a write returns the written value).
- **`via_ifr_set` / `via_ifr_clr` are single-fast-clock *pulses*** (the bus
  wrapper assigns `7'd0` every cycle and sets bits conditionally, so each is
  high for one 133.12 MHz cycle ≈ 7.5 ns — less than 1/9 of a machine cycle).
  A plain 2-flop level sampler can **miss them entirely**.

**IFR delivery: one ordered event channel, not independent set/clear
synchronizers.** Carry a record **`{socket, set_mask, clear_mask}`** (or both
sockets' masks together) across the boundary and **apply each record for
exactly one machine clock**, leaving the flags in the VIA. Use a **one-entry
acknowledged mailbox** only if a second event cannot arrive before the first
is free; otherwise a **small async FIFO**. This preserves *set-then-clear* as
**two ordered events** while letting the VIA's existing **set-wins** rule
resolve a genuinely simultaneous set/clear on the same bit.

- **Ordering contract to test:** an immediate D7 read after a write; a speech
  completion coincident with an IRQ clear; **set-then-clear** (two events,
  order preserved) and **simultaneous set/clear** (VIA set-wins); and the
  interactions with **PCR, card mode, disable, and reset** — including **reset
  with an event in flight: no stale IRQ after release** (the wrapper re-routes
  a pending D7 on a mode change and asserts direct IRQ entering Phasor mode).

### 4.3 Speech → I2S (LRCK-derived frame, held stereo pair)

- **Yes** to deriving `audio_tick` from **one polarity of the synchronized
  LRCK** — **once per stereo frame, not once per channel**.
- **No** to feeding fast-domain samples directly into the existing PSG/MB
  latch in `speaker_i2s` — its producer runs on the **machine clock**. Give
  speech **its own held stereo-pair handshake**, launched on sample-valid.
- Use the **completed pair for the next whole frame** so left and right cannot
  come from different frames. **Mute / publish zero on disable and reset** so
  a held sample cannot persist.

## 5. The next gate: prove Pocket behavior, not just replay

Keep the existing golden replay (Step 1) — it is valuable. But note: the
timed driver uses a **fixed 65-cycle raw-Q3 schedule**, and the engine **can
defer a sample while work is in flight**. **Changing a clock-period constant
alone does not prove PCM equivalence under a new schedule.**

**Before any Quartus run**, test **both sockets at 133.12 MHz** with:
- the **real Pocket Q3 waveform** (not an ideal square wave),
- **LRCK-derived frame requests**,
- **varied relative starting phases** (engine vs Q3 vs LRCK).

Require, in that harness:
- **no lost Q3 edges after startup** (the 8-sample filter settles and the
  min-spacing passes every edge),
- **no engine faults**,
- **every accepted write delivered exactly once**,
- **correct D7 / IRQ behavior** (levels and the lossless IFR events),
- **one coherent stereo pair per frame** (L and R from the same frame).

Then **compare PCM against the reference for the same ordered events** (not
just the same stimulus). Then run the **full fit and TimeQuest** to check both
the speech timing (SSI setup/hold) *and* that the **existing SDRAM paths still
meet their constraints** (adding speech as a `sdram_ctrl_clk` user must not
perturb the DRAM controller's timing).

> **Scope of the expert confirmation:** the expert's sign-off is approval of
> the *architecture* (the `sdram_ctrl_clk` primary net, the CDC design, and
> this sequence). It is **not** a claim that the timing or replay gates have
> already passed — those are exactly what this section's harness must prove
> before any Quartus run.

## 6. Rejected / deferred options

- **`clk_74a` (74.25 MHz):** below the ~127 MHz threshold; XCK throttles to
  ~599 kHz effective → speech ~1.7× too slow. Rejected.
- **Redesign the tract pipeline shorter:** changes the audio model (the sound
  itself); the engine is already verified against the host reference. Rejected.
- **Derive XCK from the engine clock:** the bottleneck is the engine's
  *processing speed* (121 fabric clocks/tick), not the XCK *source*. A slower
  fabric still overruns. Invalid.
- **Single-socket fallback:** reasonable as an **explicitly limited build** if
  a *measured* dual-socket fit fails **and** the target software works with
  one populated socket. The absent socket must behave as **empty** (empty-slot
  reads, no audio, no IRQ), **not** mirror the first. Do **not** cut the
  second socket, redesign the tract, or add a PLL **before testing the
  existing 133.12 MHz clock**.

## 7. Other issues encountered during Step 2 investigation

1. **Quartus 17 minus-cast parse error** (fixed, commit `c16acb1`): a unary
   minus directly in front of a SystemVerilog cast (`-24'(expr)`) is Error
   10170. Replaced with a `localparam` (bit-identical). The other ~40 cast
   expressions and unsized `'0` fill literals parse fine.
2. **SSI address decode** (resolved in favor of the golden): the plan's early
   "$C000–$C007" sketch was superseded by the AppleTini reference decode —
   **secondary socket = addr[5], primary = addr[6], register = addr[2:0]**,
   reads constrained to `!addr[4] && !addr[7] && (addr[6]||addr[5])`, read
   bit7 = selected socket's `ssi_d7`. A single Apple write can select both
   sockets.
3. **`audio_tick` phase alignment** (design detail, §4.3): derive from one
   polarity of synchronized LRCK (once per stereo frame); a machine-clock-
   derived tick would drift against LRCK.
4. **Q3 / VIA-PCR availability** (resolved, no new ports needed): `CLK_2M`
   (= Q3) is already a `machine/apple2.v` output wired to top `m_clk2m`;
   `via6522_v2.pcr_out` already exists (currently unconnected in `phasor.v`).
5. **`xck_ce` min-spacing is a `localparam`** (tuning note): hardcoded to 62.
   At 133.12 MHz it is correct as-is (raw period 65.1 > 62). If the fabric
   frequency changes, re-check the min-spacing against the new raw-Q3 period
   and the 8-sample filter against the new level-hold.

## 8. Open questions

1. **Shortest-interval verification:** where is the authoritative source for
   the Pocket Q3 waveform's *shortest* raw-Q3 interval and level-hold (the
   `machine/apple2.v` timing generator, or a measured Verilator trace)? The
   65.1 mean is not sufficient proof for the 62 min-spacing and 8-sample
   filter.
2. **Write-transaction handshake:** held-data req/ack vs a small async FIFO —
   is the engine's write port able to accept the fastest legal back-to-back
   Apple writes (which decides which is needed)?
3. **Lossless IFR event delivery:** preferred pattern for the single-fast-
   clock `ifr_set`/`ifr_clr` pulses (event latch into the machine domain vs
   delivering them already in the machine domain)?
4. **`sdram_ctrl_clk` as a shared user:** confirm in TimeQuest that adding
   speech logic clocked by `sdram_ctrl_clk` does not perturb the existing
   SDRAM controller paths (same net, new fan-out).
5. **Anything in the engine's clocking assumptions** (XCK = Q3/2, 48 kHz
   audio_tick, 121-clock work interval, sample deferral under in-flight work)
   that is misread.

## Appendix A — Verified facts and file references

- Engine work interval = **121 fabric clocks** per effective XCK tick
  (driver `max_tick_latency`, `<128` deadline). `verilog/ssi263/engine/`.
- `xck_ce`: 2-flop sync + **8-consecutive-sample** glitch filter + **62**-
  fabric-clock min-spacing (`ssi263_xck_ce.sv`,
  `MIN_SPACING_MINUS_ONE = 61`), calibrated for a ~133 MHz fabric.
- **`sdram_ctrl_clk` = 133.119993 MHz, zero phase** (`apple2e_sdram_pll`
  `outclk_0`), available in `apf_stream_video_top.v` (declared line ~2372,
  used by the io_sdram controller `.clk_ctrl`). Siblings: `sdram_chip_clk`
  (180°), `sdram_chip_clk_90` (DDR capture, unused).
- Pocket clocks: machine `clk_core_14318` = 14.318 MHz; `clk_74a` = 74.25 MHz
  (PLL reference); I2S `mclk` = 12.288 MHz, `lrck` = 48 kHz.
- Q3 = `machine/apple2.v` `CLK_2M` output (= internal `Q3` wire), wired to
  top `m_clk2m`.
- SSI decode (AppleTini golden, `hdl/apple/mockingboard.sv`): secondary
  `addr[5]`, primary `addr[6]`, register `addr[2:0]`; a write may select both.
- `via6522_v2.pcr_out` exists; unconnected in `phasor.v` today.
- `ssi263_bus_wrapper` `via_ifr_set`/`via_ifr_clr` are **single-fast-clock
  pulses** (assigned `7'd0` each cycle, set conditionally); `ssi_d7` and
  `direct_irq` are **levels**.

## Appendix B — Step 0 / Step 1 results (engine correctness, at 133 MHz)

- **Step 0:** dual-socket TB produces speech audio; mechanical gates pass
  (bus write acceptance, XCK edge count exact, 48 kHz sample rate, no
  faults).
- **Step 1 (G2 PASS):** engine-direct harness vs frozen host reference:
  - hello_four: 205,440 frames, 410,892 sample checks, `max_tick_latency=121`.
  - stress (all 64 phones): 4,939 frames, 9,878 sample checks.
  - amp_zero_hold (calibration holdout shape): 62,400 frames, 124,800 checks.
  - Frozen-renderer PCM **byte-identical** to the Verilated engine PCM in
    every case.

All of the above is at a 133.333 MHz fabric. The open question is how to run
that same, verified engine on the Pocket's **existing 133.12 MHz
`sdram_ctrl_clk`** at correct speech speed while preserving the ordering of
writes, ticks, interrupts, and audio frames — which §3–§5 address.
