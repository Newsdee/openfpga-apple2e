# Release 0.4.7 — 2026-11-29

**HDV load indicator + procedural HDV seek sound (off by default).**

0.4.6 (video window alignment, unchanged here) plus two HDV features.
(1) An on-screen **LOADING HD** indicator while the host serves a freshly
selected HDV — including SAME-SIZE swaps, which the 0x008A (re)mount
watch catches because the file size never changes. (2) A synthesized
ST-225-class **seek voice** (no samples, no ROM, no card assets, ~500
ALMs) behind the new "Hard disk sound" option, off by default.

## What's new over 0.4.6

### HDV seek sound (`hdv_seek_sound.sv`)

- **Trigger**: observes the ACCEPTED guest command pulses `hdd.v` already
  emits (`hdd_read`/`hdd_write` + `sector`) — never the DMA path, so status
  polls, rejected writes, protected writes and unmounted requests can't
  trigger it. Distance = unsigned absolute difference of 16-bit block
  numbers (no wraparound: `0xFFFF -> 0x0000` is a LONG seek, not adjacent).
  - distance 0..1: silent (sequential access stays silent by design)
  - distance 2..63: short seek, 52 ms
  - distance >= 64: long seek, 134 ms
  - history updates on EVERY accepted command, including mid-playback;
    triggers during a sound are dropped (never queued or restarted)
- **Voice** (owner-tuned "preset Q"): flat 3040 Hz triangle body, light
  LFSR grit through a two-pole shift/add lowpass, slow amplitude swells
  (70 Hz short / 55 Hz long) with deterministic jitter, shallow envelope
  (1500/900) so peaks never mute, 16 ms attack / 30 ms release inside the
  duration, exact digital zero at idle and at the end. Signed bounded
  arithmetic, no lookup tables. Peak ~1550 signed (4.7% FS) after the
  owner's "a bit less loud" hardware pass (OUT_SHIFT -5 -> -4).
- **Tuning method**: the timbre was found by ear in `verilog/hdv_snd/
  tone_lab.html`, a browser parameter lab that mirrors the RTL integer-
  exact (verified: peak within 1%, onsets within the trigger latency),
  against a real Seagate ST-225 recording (dominant 2616 Hz tonal peak
  + 200-720 Hz mechanical cluster informed the first candidates; the
  shipped voice is the owner's sweet spot, not a copy).

### Option: Interact -> Hard disk sound (default OFF)

- `interact.json` id 15, persist, writeonly, bridge `0x01F00030`
  (next free slot; map documented in `apf_stream_video_top.v`).
- **Off is bit-identical to 0.4.6 audio**: the voice outputs exact zeros,
  and `tb_speaker_i2s` proves the I2S words unchanged with the term tied
  to zero. The signed mono term enters the existing 19-bit saturating sum
  equally on L/R (sign-extended by bit replication — not the zero-prefix
  that caused the 2026-11-19 negative-flip bug); worst-case headroom
  keeps the saturator's bit18 sign test valid.
- CDC follows the mixer's proven held-sample valid/ack pattern (complete
  samples cross coherently; disable/reset propagates a zero, never a
  stale sample).

### HDV load indicator ("LOADING HD")

Mounting/re-selecting an HDV used to show the core's black screen for an
unbounded, unexplained time (the host needs ~1 s to prepare the image,
and the first cold reboot can miss it entirely). The indicator now
tells the user the machine is waiting, reboots it when the HDV is ready,
and bounds every failure path:

- **Power-on**: a 74a-domain 1 s window suppresses the indicator at boot
  (no flash); the framework's power-on double-mount (initial 0x008A + 
  post-reboot re-arm) is absorbed there.
- **Mount detection**: the HDV size must hold ~500 ms (stability gate) —
  flapping/transient sizes cannot arm it. Eject clears immediately.
- **Same-size swaps** (fix #7b, owner-reported: Total Replay /
  Total Replay II / Instant Replay are all EXACTLY 33,553,920 bytes):
  a size change never occurs, so the framework's explicit 0x008A
  dataslot write is watched as a mount event too — but only when no
  session is active (a mid-session framework re-arm would otherwise
  restart the recovery chain forever). User selection during a stuck
  session is ignored until it ends (worst ~10.5 s); re-select or OSK
  Reset recovers.
- **Settle reboot**: ~2.03 s after a confirmed mount the machine cold-
  reboots once, so its ROM slot-scan sees the HDV on the bus.
- **Bounded recovery**: 1 s no-activity timeout retries (cold reboot),
  10 s hard session deadline, total automatic-reboot budget 5 (settle +
  retries). A broken/absent HDV stops at ~10.5 s — no unbounded LOADING
  HD, no reboot storm. Manual OSK Reset always works as before.
- **Diagnostics**: while shown, a second line prints `T=<age s>
  R=<reboots> F=<fetch count> M=<size moves>` — slow host (R/F low),
  saturated fetch counter (F=FF), and size flapping (M climbing) are
  distinguishable on screen without serial debug.
- **Audio**: beeper + Mockingboard are muted at the I2S mixer inputs
  during the window (machine untouched); floppy sound stays live; the
  HDV seek voice cannot play while the HDV is not yet on the bus.
- RTL: `apf_stream_video_top.v` (stability gate, 0x008A watch, settle
  FSM, session FSM — one single-driver block per signal, Quartus 10028/
  10240 clean) + `sdram_status_overlay.v` (two-line glyphs).

## Validation

- `hdv_seek_sound` events TB: ALL PASS (12 checks: silent seed/dist-0/1,
  fwd+rev dist 2/63/64, 0xFFFF->0x0000 long, 200-step sequential silence,
  mid-play drop (no queue), eject silence, remount re-seed, reset to exact
  zero, disabled silence).
- Audio regressions: `tb_speaker_i2s` PASS (bit-identical baseline),
  `tb_floppy_sound_chain` PASS, `tb_mb_audio` PASS, `tb_floppy_sound` PASS.
- Full stack: `pocket_boot` SMOKE BOOT OK (frames=10, fb=560x191).
- Quartus: Fitter Successful, TNS 0.000, worst slack 1.315; RAM-bank gate
  PASS (2 x 64KiB M10K); 11,771 ALM / 64% (+~500 for voice+mixer),
  13,220 registers, memory bits unchanged at 50%.
- Load indicator: `pocket_boot` matrix (li1 power-on suppression,
  li2 late-mount, li3 eject, li4 retry-chain, li5 same-size swap) — all
  verdicts OK after fix #7b; every failure mode is bounded in sim. Full
  stack SMOKE BOOT OK. Quartus (final v6 roll): Fitter/Assembler
  Successful, all slacks positive, TNS 0.
- Hardware (owner, Pocket): HDV indicator rounds v1-v6 accepted 2026-11-28/
  29 — fresh boot, swap, eject, power-on, broken-HDV bound, and same-size
  Total Replay switching all behave as documented. Final deployed
  bitstream (v6) sha256 `962f654ad3b890d443745210b18e56b632c4e230b34c868d238b34f8b8b5151a`.
- Hardware (owner, Pocket): two listening rounds — round 1 exposed the
  rising-sweep "bird chirp" (the approved lab sound was actually a flat
  tone; fixed to flat 3040), round 2 halved the level. Final build
  accepted 2026-11-28. Deployed bitstream sha256
  `96bf16970c944445a651e3d4d56c838a7c39d23c581cca16d0f85511c840eff9`.

## Known boundaries

- The seek voice reacts to guest COMMANDS, not to successful transfers —
  a failing/faulted transfer still "seeks" audibly. This matches the plan
  (the pulses are accepted-command indications) and real drives, which
  make noise on the physical seek regardless of the data outcome.
- Level granularity: OUT_SHIFT is integer steps (~x2 each). Finer trim,
  if ever wanted, needs a small multiplier (deferred).
