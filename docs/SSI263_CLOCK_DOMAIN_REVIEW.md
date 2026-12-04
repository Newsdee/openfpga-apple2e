# SSI263 Speech Engine on the Pocket — Clock-Domain Blocker

**For expert review.** Raised during Phase 3 (SSI263 speech) Step 2 (card
integration) of the `feature/phasor-ssi263` branch. The blocker changes the
shape of the whole integration, so it is surfaced before any card RTL is
written.

---

## 1. Context

The Phasor slot-4 card (Pocket core) is being extended with the SSI-263AP
speech engine, ported from AppleTini (`appletini-one @ a336cfc`). The engine
is a 5-formant speech synthesizer: a controller + pitch + source + tract
pipeline that consumes an **XCK** clock and emits one 16-bit sample per
**audio_tick** (48 kHz).

Two steps are complete and de-risk the engine *itself*:

- **Step 0 (dry run):** all 14 modules + ROM ported, compile-clean, and a
  dual-socket TB produces real speech audio in Verilator.
- **Step 1 (engine-direct harness, G2 PASS):** the full audio datapath is
  compared **sample-by-sample** against AppleTini's frozen C++ host reference
  on three traces (hello_four, stress, amp_zero_hold) — 545,570 sample
  checks, zero mismatches, plus a 1M-clock timed-contract stress and
  fault/reset contracts. The frozen renderer PCM is byte-identical to the
  Verilated engine PCM in every case.

In all of the above, the engine ran on a **133.333 MHz fabric clock**
(matching AppleTini's board). The engine's internal work interval is
**121 fabric clocks** per effective XCK tick (the driver measured
`max_tick_latency = 121`, against a `<128` deadline).

## 2. The blocker

The plan assumed the engine would run on the Pocket's **14.318 MHz machine
clock** and that "9× the time" (133/14.318 ≈ 9.3) would let the 121-clock
tract chain close. That is true for *not overrunning* — but it misses the
**speech rate**, which is the real requirement.

### 2.1 The XCK is tied to Q3

The engine's XCK is driven by the Apple II **Q3** clock (2.046 MHz raw on
NTSC; the engine's internal DIV2 consumes every second enable → 1.023 MHz
effective). This matches AppleTini's physical calibration (effective XCK
≈ 1.015–1.023 MHz). The speech is synthesized at this XCK rate; slowing the
XCK slows the speech proportionally.

### 2.2 `xck_ce` enforces a fabric-clock-dependent min-spacing

`ssi263_xck_ce` (the Q3→fabric-enable converter) enforces a **62-fabric-clock
minimum spacing** between XCK enables. That constant is calibrated for a
**133.333 MHz** fabric, where the raw Q3 period is 65 fabric clocks — just
above 62, so every edge passes and the engine sees the full 2.046 MHz Q3
rate.

At the Pocket's **14.318 MHz** machine clock, the raw Q3 period is only
**7 fabric clocks** — far below the 62-clock min-spacing. The filter therefore
**drops ~89% of the Q3 edges**, throttling the XCK:

| Fabric clock | Raw Q3 period (fabric clocks) | After min-spacing(62) | Effective XCK (÷2) | Speech rate |
|---|---|---|---|---|
| 133.333 MHz (AppleTini) | 65 | full 2.046 MHz | 1.023 MHz | **correct** |
| 74.25 MHz (`clk_74a`) | 36.3 | throttled 1.197 MHz | 599 kHz | **1.71× too slow** |
| 14.318 MHz (machine) | 7.0 | throttled 231 kHz | 115 kHz | **8.9× too slow** |

### 2.3 Consequence

On the machine clock the engine **does not overrun** (the min-spacing happens
to space the effective ticks 8.66 µs apart vs the 8.45 µs work interval), so
timing "closes" — but the speech comes out **~9× too slow**. A word takes 9×
as long. This is not usable.

The engine needs a fabric clock where the raw Q3 period ≥ the 62-clock
min-spacing, i.e. **fabric ≥ 62 × 2.046 MHz ≈ 127 MHz**, to see the full Q3
rate. Below that, it throttles and the speech slows.

## 3. Why the plan's assumption was wrong

The plan's Step 3 note — *"the engine's 111-clock tract chain has 9× the time
AppleTini's 133 MHz fabric had, expect closure"* — is correct about **not
overrunning** but silent about **speech rate**. The min-spacing filter quietly
throttles the XCK on a slow fabric, so the engine keeps up by *slowing the
speech* rather than by having more margin. "Closes" and "correct speed" are
different properties, and only the latter matters for usable speech.

## 4. Options

### Option A — New ~148.5 MHz PLL domain for the engine (recommended)

Add a clock output (new PLL instance, or an extra output on the existing
PLL) generating **148.5 MHz = exactly 2× the Pocket's 74.25 MHz reference**.
Run `ssi263_xck_ce` + the two engine instances on this clock.

Why 148.5 MHz specifically:
- **Clean ×2 of the 74.25 MHz reference** — no fractional-PLL gymnastics.
  (Matching AppleTini's 133.333 MHz exactly is *not* a clean multiple of
  74.25 MHz and would need a fractional VCO.)
- Raw Q3 period = 72.6 fabric clocks > 62 → **full Q3 rate, no throttling**.
- Effective XCK period = 145.2 fabric clocks vs the 121-clock work interval
  → **24 clocks of margin** (AppleTini's 133 MHz had only ~9). Safer.
- 6.73 ns clock period — Cyclone V (`5CEBA4F23C8`) closes this easily.
- 22 MHz above the 127 MHz throttle threshold.

The audio output is **identical** to the 133 MHz case (the sample values depend
only on the XCK rate and the 48 kHz audio_tick, both unchanged); only the
timing margin changes (improves). A cheap re-verification is to re-run the
Step-1 engine harness at a 148.5 MHz fabric and confirm the PCM is unchanged.

CDC work this adds (all standard, well-understood patterns):
- **Q3** (2.046 MHz, machine) → 2FF into the 148.5 MHz domain (xck_ce input).
- **SSI register writes** (CPU/machine domain) → 148.5 MHz domain
  (write-strobe + reg + data; the engine samples them per its own schedule).
- **Audio samples** (48 kHz, 148.5 MHz domain) → I2S `mclk` (12.288 MHz)
  domain via the existing `speaker_i2s` valid-gated latch (same pattern as the
  existing MB/PSG audio).
- **`ssi_d7` readback** and **speech-completion IRQ** (148.5 MHz) → machine
  domain (VIA IFR injection / `O_IRQ_L`).
- **`audio_tick`** (48 kHz) should be **derived from `lrck`** (edge-detected in
  the 148.5 MHz domain) so SSI samples stay phase-aligned with the I2S framing
  rather than drifting against it.

Resource/clock cost: 1 extra PLL output (device has 2 of 4 PLLs free), ~4 CDC
paths, and the engine's own resources (the dual-tract engines are the bulk —
see Step 3). Timing closure at 148.5 MHz is expected to be easy.

### Option B — Run on `clk_74a` (74.25 MHz), accept ~1.7× slow speech

74.25 MHz is below the 127 MHz threshold, so the XCK throttles to ~599 kHz
effective → speech **1.71× too slow**. Rejected: still clearly wrong for real
speech, and it buys nothing over Option A except avoiding a PLL.

### Option C — Redesign the tract pipeline to be shorter

Shorten the 5-formant tract's 121-clock work interval so the engine fits a
slower fabric clock. Rejected: it changes the audio model (the sound itself),
is out of scope, and the engine is already verified against the host reference
in its current form.

### Option D (considered, invalid) — Derive XCK from the engine clock

Deriving the XCK enable from the engine's own clock (e.g. 14.318 MHz ÷ 7)
does not help: the bottleneck is the engine's **processing speed** (121
fabric clocks per tick), not the XCK *source*. Even at the correct 1.023 MHz
XCK rate, a 14.318 MHz fabric gives only 7 clocks per tick < 121 needed →
overrun. The fabric clock itself must be ≥ ~127 MHz.

## 5. Recommendation

**Option A with a 148.5 MHz (×2 of 74.25 MHz) PLL output.** It is the only
option that yields correct-speed speech, it uses a clean clock derivation, it
has *more* timing margin than the reference design, and the audio is
bit-identical to the already-verified 133 MHz behavior (with a cheap
re-verification step). The cost is one PLL output plus four standard CDC
paths.

If the PLL/CDC investment is judged too high for the value of the speech
feature, the fallback is to **defer SSI263** (Steps 0/1 remain valid and the
engine stays ported-but-uninstantiated, as it is today) rather than ship
slow-speech (Options B/C/D).

## 6. Other issues encountered during Step 2 investigation

These are resolved or tracked, listed for completeness:

1. **Quartus 17 minus-cast parse error** (fixed, commit `c16acb1`): a unary
   minus directly in front of a SystemVerilog cast (`-24'(expr)`) is Error
   10170. Replaced with a `localparam` (bit-identical). The other ~40 cast
   expressions and unsized `'0` fill literals parse fine — only the
   minus-cast combination is unsupported.
2. **SSI address decode** (resolved in favor of the golden): the plan's early
   "$C000–$C007" sketch was superseded by the AppleTini reference decode —
   **secondary socket = addr[5], primary = addr[6], register = addr[2:0]**,
   reads constrained to `!addr[4] && !addr[7] && (addr[6]||addr[5])`, read
   bit7 = selected socket's `ssi_d7`. This matches the physical card.
3. **`audio_tick` phase alignment** (design detail for Option A): derive the
   48 kHz `audio_tick` from `lrck` (edge-detected in the engine domain) so SSI
   samples stay phase-locked to the I2S framing; a machine-clock-derived tick
   would drift against `lrck`.
4. **Q3 / VIA-PCR availability** (resolved, no new ports needed): `CLK_2M`
   (= Q3) is already a `machine/apple2.v` output and is wired to top-level
   `m_clk2m`; `via6522_v2.pcr_out` already exists (currently unconnected in
   `phasor.v`).
5. **`xck_ce` min-spacing is a `localparam`** (tuning note): it is hardcoded to
   62. At 148.5 MHz it is correct as-is (72.6 > 62). If the PLL frequency is
   ever changed, the min-spacing must be re-checked against the new raw-Q3
   period.

## 7. Open questions for the expert

1. **148.5 MHz vs 133.333 MHz:** is the clean ×2 derivation (148.5 MHz, more
   margin, bit-identical audio, cheap re-verify) acceptable, or is exact
   133.333 MHz matching (fractional PLL) preferred for fidelity to the
   verified reference?
2. **PLL strategy:** new `altera_pll` instance vs an added output on the
   existing PLL — any preference given the device's 2 free PLLs?
3. **CDC for the 48 kHz audio sample** into the I2S domain: is the
   `lrck`-derived `audio_tick` + `speaker_i2s` valid-latch the right pattern,
   or is a different sample hand-off preferred?
4. **Resource budget:** the dual-tract engines are the main cost. Is a
   single-socket first ship (one engine active, the other empty) an acceptable
   fallback if the dual engine + PLL push the fit over budget?
5. **Anything in the engine's clocking assumptions** (XCK=Q3/2, 48 kHz
   audio_tick, 121-clock work interval) that I have misread?

## Appendix A — Verified facts and file references

- Engine work interval = **121 fabric clocks** per effective XCK tick
  (driver `max_tick_latency`, `<128` deadline). `verilog/ssi263/engine/`.
- `xck_ce` min-spacing = **62** (`ssi263_xck_ce.sv`, `localparam
  MIN_SPACING_MINUS_ONE = 61`), calibrated for a 133.333 MHz fabric.
- Pocket clocks: machine `clk_core_14318` = 14.318 MHz; `clk_74a` = 74.25 MHz
  (also the PLL reference); I2S `mclk` = 12.288 MHz, `lrck` = 48 kHz.
- Device `5CEBA4F23C8` (Cyclone V): 4 PLLs, 2 used (fit report "Total PLLs:
  2/4").
- Q3 = `machine/apple2.v` `CLK_2M` output (= internal `Q3` wire), wired to
  top `m_clk2m`.
- SSI decode (AppleTini golden, `hdl/apple/mockingboard.sv`): secondary
  `addr[5]`, primary `addr[6]`, register `addr[2:0]`.
- `via6522_v2.pcr_out` exists; unconnected in `phasor.v` today.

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
that same, verified engine on the Pocket's available clocks at correct speech
speed — which is what Option A addresses.
