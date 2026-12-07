# Phasor native-mode PSG clock: 14x -> 2x (hardware-confirmed fix)

Date: 2026-12-06/07. Hardware-verified by the owner 2026-12-07 (native
4-chip music correct, metallic edge gone, compat unchanged).

## Symptom (owner, hardware)

- Mockingboard-compat mode (MB software on the Phasor): "same or very close
  to original".
- Phasor native mode: higher pitch on many notes + metallic timbre.

## Root cause

`phasor.v` PSG clock-enable (pre-fix):

    wire psg_ce_primary = (native_mode ? 1'b1 : PHASE_ZERO_F) & I_ENA_H;

The `1'b1` came from the AppleTini donor, whose "machine clock" for the PSG
was ~1 MHz. On the Pocket, `YM2149` instances are clocked at
`CLK_14M = 14.318 MHz` and CE is a clock-ENABLE. CE held at level 1 therefore
drives the PSG divider at 14.318 MHz = **14x the compat rate, not the
intended 2x**: tones ~3.5 octaves sharp (mid notes shoved toward ultrasonic,
"many notes higher"), noise generator at 14x = the metallic hiss riding on
sustained notes. Compat (CE = `PHASE_ZERO_F` = 1.023 MHz, ~2.3% off the real
MB 1 MHz crystal) sounded right - which is exactly the asymmetry reported.

## Signal facts (from `machine/timing_generator.v`)

PHI0 toggles every 7 CLK_14M cycles (1.023 MHz square). The exported
qualifiers are **one-clock-wide pulses**:

- `PHASE_ZERO_R = ~PHI0 & PHI0_PRE` - fires 1 clock before PHI0 rises (1.023 MHz)
- `PHASE_ZERO_F =  PHI0 & ~PHI0_PRE` - fires 1 clock before PHI0 falls (1.023 MHz, 7 clocks apart from R)

So `R | F` is an interleaved two-pulses-per-CPU-cycle train =
**2.046 MHz = exactly 2x compat CE**, matching the AppleTini developer's
statement ("the native phasor uses a clock that is twice as fast as the mb",
2026-12).

## Fix (implemented)

    wire native_psg_ce  = PHASE_ZERO_R | PHASE_ZERO_F;   // 2.046 MHz pulse train
    wire psg_ce_primary = (native_mode ? native_psg_ce : PHASE_ZERO_F) & I_ENA_H;
    wire psg_ce_extra   = native_mode & I_ENA_H & native_psg_ce;

`psg_ce_extra` (psg2/psg3, native-only) had the same level-1 bug; both
corrected. The CE-qualified chip-select latch (`l_psg*_sel_q`) is sampled on
`psg_ce_primary`: 2.046 MHz sampling remains far faster than any 6502 Port-B
protocol edge, so latch semantics are unaffected. Compat path is untouched
(bit-identical CE expression when `native_mode=0`).

## Verification

- `tb_phasor_modeswitch`: ALL CHECKS PASSED (fix-neutral).
- `tb_phasor`: compat T0/T1/T4 unchanged; T2/T3 (native audio) still FAIL -
  see TB contract gap below. Failure set identical pre/post fix.
- Full Quartus flow 2026-12-07 01:21-01:38: Successful, 0 critical warnings,
  16,319/18,480 ALM (+34: the R|F mux + CE gating), all STA slacks positive
  (worst +0.311 ns). Staged to card `Newsdee.Apple2eSSI` (sha `5bf292fa...`).
- **Owner ears-test on hardware: native music correct, metallic gone.**

## Known TB contract gap (open)

`tb_phasor.sv` models the phases as 50%-duty LEVELS (`R = ~PHASE_ZERO`,
`F = PHASE_ZERO`) - a donor-era simplification that is not the machine's
pulse semantics. Under that model `R | F` degenerates to constant 1 (the
original bug shape) and compat CE runs at 7.159 MHz, 7x hardware. The T2/T3
sim failures are a harness artifact, not the fix; T2/T3 never passed for
this reason. Follow-up: give the TB a 14-clock PHI0-cycle counter with
1-clock R/F pulses (count==6 / count==13) and widen bus-task windows to a
full CPU cycle. Any future differential/native-mode audio work must use the
pulse contract - the level model cannot express 2x at all.

## Design divergence note (not a bug)

Real Phasor silicon used a 1.8432 MHz crystal for the native PSGs;
AppleTini (our reference) chose machine x 2 = 2.046 MHz. Against
AppleTini-authored software, 2x is correct (what we implement). A/B against
genuine-Phasor recordings may show ~11% sharpness - that is the donor's
design decision, not our error. If a "real-card mode" is ever wanted, it is
a divider parameter on `native_psg_ce`, nothing else.

## MiSTer port note (planned later)

When this Phasor+SSI design is merged to `Apple-II_MiSTer` (owner roadmap),
port the PULSE contract (`phi2_en`-style one-clock enables), not the level
model - MiSTer's apple2 timing generator provides the same one-clock enables,
so the fixed expressions translate 1:1. Speech must work on Pocket first.
