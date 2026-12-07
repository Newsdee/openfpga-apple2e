# SSI-263 Milestone 3 — audio integration plan (expert review brief)

Date 2026-12-06. Branch `feature/phasor-ssi263`, worktree `apple2e-pocket-ssi263`.
Successor to `EXPERT_REVIEW_SSI263_M1_M2.md` (items 1–5 all DONE there; Step 2
integrated 2026-12-06, documented in `SSI263_NEXT_SESSION_HANDOVER.md` §3a).
Same ground rules as M1/M2: evidence over probability, gates that can fail,
behavior-preserving edits, no silent CDC, no invented Apple-visible registers.

## 1. Purpose

Make speech **audible**. Today the card is structurally live (bus/IRQ/config/
IFR all gated at 124/0 and fitted clean) but its audio outputs are unconnected
and both voices have `audio_tick` tied `1'b0` (`ssi263_card.sv:406,421`), so
the engine datapath is pruned in the real build (+153 ALM delta; the
`native_engine/tract/source/parameter_rom` entities are absent from the fitter
hierarchy). M3 adds: LRCK-derived fabric `audio_tick`, the stereo mixer, and
one CDC hop into the existing I2S mix — with **bit-identical silence when the
card is absent or the engine idle**.

## 2. State of the pieces (verified, not assumed)

| Piece | State | Evidence |
|---|---|---|
| `ssi263_card` audio ports | `audio_a/b` signed 16 + `_valid` fabric pulses, EXPOSED but unconnected; `audio_tick` inputs MISSING (internal `1'b0` tie) | card.sv:406,421 |
| `ssi263_stereo_mixer` | complete module (ports, DSP-shared 4-lane job, gain ramp, signed-18 `speech_l/r` + `mix_valid`) but **never instantiated in any simulation** — dead source in harness builds | `grep -c ssi263_stereo_mixer tb_ssi263_card.sv` = 0; present only in runner file lists |
| `speaker_i2s` | machine-domain sources (`mb_l/r`, `fs_l/r`, `hdv_s`) each cross via a per-source valid/ack **toggle** handshake into mclk (12.288 MHz); saturating 19-bit sum; LRCK generated internally (negedge sclk) and exported (`audio_lrck`, top:176) | speaker_i2s.v; apf_stream_video_top.v:2241,2316 |
| Engine sample width | `tract_sample` is signed-16 BY CONSTRUCTION (no clamp needed at the port); mixer PUBLISH comment bounds `speech_l/r` at ±116,540 in signed-18 and says "caller performs the final clamp" | ssi263_native_engine.sv; mixer source |
| Host PCM reference | exists at `../appletini-one/scripts/render_ssi263.py` (+ `ssi263_host/`); calibration TB already writes `samples.csv` (fabric_cycle, audio[0], audio[1]) with fractional 48 kHz tick synthesis | calibration TB:82–159 |
| Clocks | fabric = 133.119993 MHz (mp2 g0), machine = 14.311905 (mp1 g0), audio mclk = 12.288 MHz (mp1 g1) — **audio mclk and fabric are different PLLs**; 133.119993/48000 = 2773.33 f (non-integer) | apf_apple2.sta/fit reports, SDC |

## 3. Proposed architecture (decisions to attack)

**A1 — audio_tick generation (LRCK-derived, fabric domain).**
Route `spk_lrck` (mclk domain, exactly 48 kHz, same PLL as the I2S consumer)
into `PHASOR` as a new input; 2FF-sync to `CLK_FAB`; rising-edge pulse =
`tick_f` for the mixer AND for the card (card gains a new `audio_tick` input
replacing both `1'b0` ties). Rejected: a fabric free-running 2773/2774
divider — fabric and audio mclk are separate PLL outputs, so a free-run drifts
against the true frame rate; drift slips become `audio_tick && sample_pending`
schedule faults in `ssi263_voice` (line ~"if (audio_tick && sample_pending_q)
schedule_fault_q <= 1") within seconds to minutes depending on ppm error.
The LRCK-derived tick is self-correcting: each real frame produces exactly one
tick, so slips are impossible by construction.
*Questions:* is the 2FF+edge on a 48 kHz square wave airtight (max skew
irrelevant at 2773 f period)? Any failure mode where an I2S reconfig or
mclk stop (OSD/audio disabled) leaves a stuck tick or repeated tick? Should the
tick be gated by `lrck` sanity (e.g. no ticks unless card enabled)?

**A2 — where the mixer lives.**
`PHASOR` (phasor.v), fabric domain, consuming the card's `audio_a/b` +
`_valid`, per the M2 review decision "mixer stays outside ssi263_card".
Volume/pan hardwired (0 dB, pan center defaults — constants at instance);
no OSD this milestone.
*Question:* phasor.v is the Phasor card; the SSI sample stream is a card
output, so the mixer belongs with the card, not the sink — agree, or prefer a
top-level instance next to `speaker_i2s`?

**A3 — the fabric→mclk audio CDC.**
Add a **third independent toggle handshake inside `speaker_i2s`**
(producer side: fabric — payload `speech_l/r`+`mix_valid` latched on publish;
consumer side: mclk — existing mb/fs/hdv pattern). Payload changes only at
48 kHz publish; mclk round trip ≈ 2–3 mclk (≈ 250 ns) ≪ 20.8 µs frame; fabric
payload stable across the capture window by ≥2 orders of magnitude — same
argument class as the MB S1 fix (quasi-static payload + toggle, not plain
multi-bit 2FF).
Rejected alternative: register the pair into the machine domain inside
phasor.v, then reuse the existing machine→mclk hdv pattern verbatim. Cost: a
second hop, two more CDC chains, and 2× latency; benefit: reuses a
hardware-proven direction unchanged. **Pick one — this is the brief's main
architecture question.**
*Question:* fabric→mclk toggle has no precedent in this core (mb/fs/hdv are
machine→mclk). Is the pattern-direction argument sufficient, or do you want
the machine-domain hop (precedent) plus a documented reason?

**A4 — DC blocker decision.**
No tracker on the SSI term. Rationale: SSI samples are already zero-centered
(signed engine output; silence publishes 0 or crosses 0 on disable via the
publish-silence rule in A5) and **zero-idle by construction** — unlike `mb_*`
which is an unsigned AY sum carrying V/2 DC. The hdv signed-zero-idle path is
the precedent (no tracker there either).
*Question:* agree, or does the held-pair semantics (same sample repeated ≤2×
at frame boundaries under load) interact badly with anything downstream?

**A5 — silence/gating contract (bit-identical-off).**
Mix term forced to 0 (exact `18'sd0` payload published, and handshake keeps
crossing 0) when: `~I_ENA_H`, compat mode (card_mode != PHASOR), or card
`m_rstn` low. Rule: **the fabric side publishes, the machine side gates.**
With `audio_tick` derived from LRCK and the card's own `card_enabled`
snapshot (`cfg_en_s`) already coherent, gating = mixer `rstn`/tick gate from
the card's snapshot-domain enables, so a card-disable mid-speech fades via the
held-pair path to 0 rather than a step — no click. The `speaker_i2s` ssi term
then adds exactly 0 → bit-identical to today's build when the card is absent
or idle (G3 requirement).
*Question:* is mixer-rstn = `f_rstn & cfg_v` (fabric + snapshot-valid) enough,
or must the gate also hold during the coordinated channel flush (item-4) so a
half-drained pipeline can't publish a stale non-zero pair post-reset?

**A6 — width/sum budget in the mix.**
`speech_l/r` signed-18 (bounded ±116,540) + existing 19-bit saturator:
worst |sum| = 16,384(spk) + 12,240(mb) + 16,368(fs) + 32,767(hdv) +
116,540(ssi) ≈ 194,299 < 262,143 = 2^18−1 — **the 19-bit sum + existing
sign-magnitude saturator remain valid with one added term**; no width surgery.
SSI is mixed pre-saturation like the others; final clamp inside
speaker_i2s. *Question:* confirm the arithmetic and that you want SSI inside
the existing saturator rather than a private pre-clamp.

## 4. Explicitly OUT of scope (M3 fence)

- OSD volume/pan controls (mixer inputs stay constants; interact.json unchanged).
- Votrax/SC-01 (`HAS_SC01=0` remains).
- Compat-mode SSI via the VIA-port handshake (real Phasor's chip-side protocol
  behind Port-A/B) — the $C020–$C02F native window stays the only write path;
  stock Phasor disks remain non-speech-working until a documented mapping.
- Any change to card mailbox/IFR/cfg channels (M2 is closed and gated; audio
  must not perturb it — regression gate below).
- Savestate capture of SSI engine state (known open item, separate).

## 4b. Owner decisions recorded (2026-12-06, post-hardware test)

Merged build on hardware: WOZ+DSK load (merge fixes confirmed), Phasor
4-chip music works, speech silent exactly as designed.

1. **Speech must be build-toggleable.** A compile-time switch (proposed
   `+define+SSI_ENABLE`, default ON in this branch) removes the card
   instance, decode, mixer and CPU-wait contribution from synthesis
   entirely when OFF — restoring the pre-SSI netlist, not a gated one
   (ALM budget: engine un-prune is low-thousands vs 2,195 headroom).
   Review angle: the OFF build doubles as the bit-identical-off negative
   control for every future regression. Runtime gating (`card_enabled`,
   `mb_active_m`) already exists and stays separate.
2. **MiSTer port is the follow-on milestone, not M3** — Phasor+speech
   moves to the MiSTer core after Pocket speech is auditioned. For this
   brief: avoid baking Pocket-only assumptions into the engine/mixer/CDC
   decisions where cheap to do (clock names already neutral; keep the
   toggle and mixer free of APF-bridge-specific dependencies).

## 5. Validation ladder (each rung can fail)

**T0 — mixer unit TB** (`verilog/ssi263/tb_ssi263_mixer.sv`, new,
`--binary --timing`). First-ever run of the module. Directed checks:
single-socket publish pair coherency; both-sockets at max +5 dB → bound
±116,540; gain ramp takes effect only at audio_tick boundaries; job-in-progress
arrival → held+re-published (no lost sample); rstn mid-job → next publish is
0. Negative control: force `pan` to a torn-value pattern and prove the check
catches it (gate-must-fail discipline).

**T0 finding #1 — RETRACTED within the same session (kept as method audit trail).** Initial code read claimed pan nibble 8 silences both lanes. Wrong: `pan_coefficient` returns `gain` UNATTENUATED for balance 16 (the non-fractional default branch), and `pan_left(8)`/`pan_right(8)` both = 16 — exactly the documented "both sides full level". Table outputs {0,2,4,5,6,7,8,9,10,11,12,14,16} are fully covered by the function. Lesson held: the claim was checked against the code with a python model BEFORE trusting it, and the ladder proceeds with table-derived expectations (X1 pre-tick held unity; X2 one tick = +1 64-unit ramp step; X5 needs ~110 tick edges for the +5 dB ramp).

**T1 — card audio extension** (change + regression):
card gains `input audio_tick` (fabric), wired to both voices replacing
`1'b0`; audio ports unchanged. Re-run full M2 gate: **must stay 124/0 with
identical measurements** (S5a service 28.0 f, Q3/calib unchanged) — audio must
not perturb the bus contract; any change is a bug in this step.

**T2 — integrated speech smoke** (extend `tb_phasor` with the new ports):
drive `$C020-$C02F` window writes (CTTRAMP power-on, DURPHON…), assert:
audio_a_valid cadence = one-per-tick; d7 sets after completion; CA1 IFR record
reaches the correct VIA (ifr_sock routing — first in-core test of that path);
`O_SSI_WAIT` behaves (one launch per access); zero engine faults
(wrapper `native_fault` → add a VERIFY tap or observer).
Also: card OFF (ena=0) → mixer publishes nothing / silence path exact 0.

**T3 — PCM parity vs the frozen host reference** (the real M3 gate):
port `render_ssi263.py` + host from `../appletini-one` per that repo's
provenance (appletini-one@a336cfc; verify SHA); run the SAME stimulus the
calibration TB uses (config.txt + stimulus.txt); compare mixer output stream
against host-rendered PCM: zero-error match on the first N frames, and
document any bounded delta with cause. A parity FAIL is a result, not a
blocking condition — but shipping audio without parity (or an explicit
accepted-delta note) is not allowed.

**T4 — compile + resources + timing:** expect the engine tree to materialize
(+~2–3k ALM class; headroom is 3,405); **watch M10K**: `parameter_rom` (512×8)
returns; check RAM-block delta (208/308 today). STA: new fabric paths
(multiply job) + the LRCK tick ingress must not eat the 0.497 ns fabric worst
slack further; if the mixer job becomes the critical path, that is new
information about the "fabric clock" decision (revisit DIV2/pipeline, not
false-path).

**T5 — hardware audition** (user): flash the built rbf, run the T2 speech
test program (window-mapped), listen for intelligible speech, correct onset/
decay, no click at card gate, no degradation of existing MB/floppy/seek audio.

## 6. Where I expect you to push hardest (invite the damage)

1. **A3** — the CDC choice is the one structural decision with two defensible
   answers; I lean direct fabric→mclk (fewer hops, one payload, huge timing
   margin) but the machine-hop reuses a hardware-proven direction.
2. **A1 tick source honesty** — `spk_lrck` is generated on **negedge sclk**
   inside `speaker_i2s`; does consuming its synchronized edge in the fabric
   domain interact with the shift-out schedule (sample loaded on the same
   lrck edge)? Could a tick land a mixer job so a sample updates mid-word?
   (The held-pair latch is designed for exactly this; argue it, don't assume.)
3. **A5 flush-window publish** — item-4 coordinated reset says channels flush;
   audio has no channel. Is a gate during flush required, or is "tick stops +
   held value crosses 0 via gate" already loss-free?
4. **schedule_fault semantics** — engine faults if a tick arrives while
   `sample_pending`; LRCK-derived ticks are one-per-frame by construction, so
   faults should be structurally impossible… unless a fabric reset / tick
   race re-arms pending. T2 asserts zero faults; is that the right place, and
   should the fault signal become a VERIFY tap (it currently dangles in the
   wrapper)?
5. **PCM parity tolerance** — the mixer adds gain/pan DSP; the host renders
   engine PCM pre-mixer. Parity must be defined at the mixer **input**
   (samples.csv already exists) and the mixer's arithmetic verified separately
   in T0 — is splitting parity like this acceptable, or do you want an
   end-to-end golden that includes the mixer's exact rounding?
6. **What I'm not asking about** — anything in §3/§4 you consider under-
   specified for a build-ready plan.

## 7. File inventory (planned diff)

- `src/fpga/core/phasor/ssi/ssi263_card.sv` — +`audio_tick` input; voices
  `.audio_tick(audio_tick)` (2 lines + port decl)
- `src/fpga/core/phasor/phasor.v` — +`LRCK_RAW` input, 2FF+edge tick, mixer
  instance (gated rstn/gate per A5), silence-gate mux
- `src/fpga/core/apple2e/speaker_i2s.v` — +`ssi_l/r` (signed 18), `ssi_valid`
  + third toggle handshake + 19-bit sum term (A4/A6)
- `src/fpga/core/apple2e/apf_stream_video_top.v` — route `spk_lrck` →
  `PHASOR.LRCK_RAW`; mixer outputs → `speaker_i2s` (single batched edit per
  AGENTS.md — one cache invalidation for this file)
- `verilog/ssi263/tb_ssi263_mixer.sv` (new) + runner; `verilog/tb/tb_phasor.sv`
  extension (T2 stimulus); `scripts/` renderer port
- docs: this file gets a §"review verdict" appended, not rewritten
