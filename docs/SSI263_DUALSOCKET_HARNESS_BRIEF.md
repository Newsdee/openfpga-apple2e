# SSI-263 Dual-Socket Harness — Approach Brief

**For expert review. v2 — incorporates the expert review of v1 (Q3 source,
phase sweep, PCM reference, audio handoff, module boundary, and the
recommended order).** Companion to `SSI263_CLOCK_DOMAIN_REVIEW.md` (v3,
architecture confirmed).

## Context

The SSI-263 engine is verified in isolation (Step 0 dry run, Step 1
engine-direct vs the frozen host reference — G2 PASS). The clock-domain
decision is confirmed: both engines + the shared `xck_ce` run on the existing
zero-phase **133.12 MHz `sdram_ctrl_clk`**. The remaining work is the
**dual-socket harness** that exercises the *integration* (the CDC around the
engines) with the **real Pocket Q3** and **LRCK**, feeding the same ordered
events and comparing PCM.

## v1 → v2 corrections (per expert review)

1. **Q3 does not depend on display mode.** The `timing_generator` equations
   show Q3 depends on the phase registers and, indirectly, the horizontal
   counter's low bit (`H0`). `TEXT_MODE`, hires, 80-column, and `VID7` affect
   *other* outputs; they do **not** feed back into the Q3 path. (v1 wrongly
   implied a video-mode-dependent Q3.)
2. **`ss_wdata[18]` is a savestate write, not an ordinary reset.** The Q3
   load from `ss_wdata[18]` happens on a savestate write (`ss_wren`), not on
   reset. Normal cadence starts from zero-initialized phase registers.
3. **Use the live timing generator, not a captured trace.** Instantiate the
   production `timing_generator` + production `ssi263_xck_ce` in the first
   test. **No display-mode matrix or permanent captured trace is needed.** One
   full-machine trace is useful later as an independent wiring check.
4. **Audio handoff is 18-bit L/R after the mixer, not 16-bit.** Each voice
   emits signed **16-bit mono**; the existing `ssi263_stereo_mixer` accepts the
   two mono samples and publishes signed **18-bit L/R** (headroom for the
   final mix). The crossing is **133.12 MHz → I2S audio domain** (not "→
   machine"). If the boundary is after the mixer, **carry 18-bit L/R**.

## Approach

### Milestone 1 — live Q3 gate (cheapest falsifiable result first)

Instantiate the **production `timing_generator`** (`CLK_14M` = the shipping
**14.311905 MHz** machine clock, `PALMODE` = NTSC, video inputs tied to fixed
values since they don't reach Q3, `ss_wren` = 0, `machine_ce` = 1) and the
**production `ssi263_xck_ce`** (on the 133.12 MHz fabric, `q3_raw` = the
generator's `Q3`). Run a full frame and report, in 133.12 MHz receiver
samples:

- the **rising-edge spacing** histogram,
- the **high** and **low dwell** histograms,
- **input rises vs emitted enables after drain** (no lost edges),
- the **minimum output spacing** (must be ≥ 62).

This is a **concrete prediction to disprove**, from the expert's independent
equation cross-check (not a Verilator result):

| Steady-state measurement | Prediction (machine clocks) |
|---|---:|
| Repeating interval | 912 |
| Rising-edge spacing | 129 intervals of 7; one of 9 |
| High dwell | 4 |
| Low dwell | 3 normally; 5 once per repeat |

At 14.311905 MHz machine / 133.12 MHz fabric that predicts a **shortest rise
interval of ≈ 65.1 fabric clocks** and **shortest dwell of ≈ 27.9** — the
exceptional interval is *longer*, not shorter. `machine_ce` pause/resume and
savestate load are tested **separately** from normal cadence.

### Milestone 2 — wrapper write / IFR tests

The `ssi263_card.sv` wrapper (below) write mailbox and IFR ordered-event
channel, tested with:
- **Transaction check:** record every legal write issued by the machine-side
  stimulus and compare with *actual engine delivery* — socket mask, register,
  data, order, count. **Do not** count only writes the mailbox says it
  accepted (that hides a dropped write while busy).
- **IFR check:** events delivered losslessly and in order — set-then-clear
  (two events), simultaneous set/clear (VIA set-wins), reset-with-event-in-
  flight (no stale IRQ after release). One IFR record must represent **both
  sockets firing on the same fast edge**, or the source retains both until
  serialized.
- **Dual-select write, immediate D7 read, same-edge IFR set/clear** through the
  **real card decode + VIA** (a thin integration test — direct wrapper
  stimulus alone cannot prove these reach the CPU correctly).

### Milestone 3 — per-socket PCM parity

Replay the verified engine-side event timeline into the **frozen C++ model
driven by the new schedule** (not the old Step-1 PCM file) and require **exact
signed samples per socket and frame**. Then check the **mixed pair at the
specified next I2S frame**. No best-fit audio alignment or arbitrary sample
tolerance. The two checks (transaction, PCM) stay **separate** so a broken CDC
cannot make its own golden result.

### Phase sweep (applies to all milestones)

Shifting Q3 by an **integer** number of 133.12 MHz cycles does **not** change
where its edge falls *within* the receiver cycle. Vary **fractions of a
receiver cycle**: offsets of **0, ¼, ½, ¾ period**, plus an edge one
simulation time step **before and after** a sampling edge. Keep machine writes
and Q3 on their common machine timeline; vary **LRCK independently** to place
a frame request just before, on, and just after an effective XCK tick. This
tests digital ordering and sampling boundaries, not analog metastability.

### Module boundary

A separate production **`ssi263_card.sv`** instantiated by **both** the
Phasor card and the harness. Keep Apple address decoding and VIA flags in
their existing owners. The audio handoff is **133.12 MHz → I2S audio domain**:
each voice emits 16-bit mono, the `ssi263_stereo_mixer` publishes 18-bit L/R,
and the crossing carries **18-bit L/R**. The mixer can publish on the frame
tick and again after a voice becomes valid — its first `mix_valid` is **not
necessarily the completed pair** for that frame. **Deliberately stagger the two
voice `valid`s** and verify the I2S frame contains **both new** contributions,
not one new and one stale.

### Recommended order

**live Q3 gate → wrapper write/IFR tests → per-socket PCM parity → mixed
next-frame I2S check → full fit and TimeQuest.** Cheapest falsifiable result
first; Quartus reserved for the questions simulation cannot answer.

## Gates

- **Q3 gate (the output contract):** one output enable per genuine rise after
  startup/drain, every output gap ≥ 62, both levels qualify through the
  8-sample filter, neither engine busy at its next effective tick.
- **Write gate:** every accepted write delivered exactly once, in order
  (transaction check).
- **IFR gate:** lossless, ordered (set-then-clear, simultaneous, reset-in-
  flight).
- **PCM:** exact signed samples per socket and frame vs the frozen model on the
  same schedule; mixed pair at the next I2S frame.
- Then the **full fit + TimeQuest** (SSI setup/hold + existing SDRAM paths).

## Notes

- No RTL written yet; the first deliverable is the **Milestone 1 live Q3
  gate** test (production `timing_generator` + `ssi263_xck_ce`).
- The `audio` port is `signed [15:0]` mono + `audio_valid`; the **mixer**
  output is 18-bit L/R — the crossing carries 18-bit L/R.
- The expert's Q3 prediction (912 / 129×7+1×9 / 4 / 3-5) is the target the
  Milestone 1 test must match (or disprove).
