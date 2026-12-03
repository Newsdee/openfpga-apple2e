# phasor/ - Pocket-local Phasor-compatible slot-4 sound card

`phasor.v` is a **Pocket-local** module (not a verbatim import). It is
built from the building blocks in this folder (`via6522_v2.v`,
`YM2149.sv`) plus Pocket-local glue for the Phasor card model
(PLAN_PHASOR_SLOT4_2026-11-29). Since 2026-12-02 the Phasor is the
UNCONDITIONAL slot-4 card (the legacy `MOCKINGBOARD` card was removed;
`YM2149.sv` moved here from the deleted `../mockingboard/` folder).

## Provenance

- **Building blocks:** `YM2149.sv` is the byte-pinned donor file formerly
  shared with the removed `MOCKINGBOARD` card (MikeJ / Sorgelig, per its
  header; sha256-pinned at `47bc1c7e7209dcb406ace197fa7b43dc20fa93ff11113c024bd789cc3d410675`).
  `via6522_v2.v` is the AppleTini-era 6522 (ported from appletini-one;
  timer reset 0xFFFF, N+1 slow-clock-captured timer reads, DDRA-aware
  Port A readback, `ifr_set/clr_ext` ports reserved for SSI263 speech IRQ).
- **Card model reference:** the mode-switch encoding, VIA address aliases,
  PSG chip-select / address-latch / data-phase readback, and interrupt
  combination follow the Appletini openFPGA card
  (`github.com/hasseily/appletini-one`, commit
  `a336cfcdb5dfc4d870c95fde6f61d2280a4412b6`, `hdl/apple/mockingboard.sv`,
  GPL-3.0-or-later). Only the *behavior* is referenced; the Appletini
  physical Apple-bus wrapper, IIgs policy, ARM menu, SSI-263 speech engine,
  and complete audio mixer are deliberately NOT imported. The Pocket-local
  wrapper (`apf_stream_video_top.v`) owns the bus decode, PD mux, IRQ/NMI
  merge, and audio mixing into `speaker_i2s.v`.

## What is and is not claimed

- **Mockingboard-compatible mode** (default): A7 selects one VIA; the left
  VIA drives psg0 and the right VIA drives psg1 (the legacy wiring).
- **Phasor native mode** (entered via the $C0C0-$C0CF device-select switch):
  A4 and A7 independently select the VIAs; Port-B bits 4/3 select the
  primary/secondary PSG active-low; four PSGs (12 channels) are addressable.
- **Interrupts:** both VIAs combine onto active-low IRQ; NMI is never driven
  (the top-level forces it inactive in this model). A disabled card drives
  neither the bus nor either interrupt.
- **NOT claimed:** Echo+ (its separate decode and readback are untested),
  SSI-263 speech (deferred), slot relocation, soft CPU.

Line endings: LF (new Pocket-local file).
