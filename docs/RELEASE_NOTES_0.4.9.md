# Release notes — 0.4.9 — 2026-12-01

**a2o command-overlay Game page (.a2o profiles: 3x3 key grid, labels,
two-key command sequences) + joystick relative modes (Fast/Ramp/Spring +
X/Y swap) + US video-ROM font bank + Sound Mix menu preset.**

Base: 0.4.8-final (raw floppy import) + `feature/a2o-command-overlay`
(merged as `b2d230e`) + the joystick relative-modes work
(`feature/joystick-relative-modes`, `feature/joystick-spring`).
Backfilled 2026-12-08 (the notes were missing from the docs index).

## What's new

- **a2o command-overlay Game page** — .a2o profiles gain a Game page:
  3x3 key grid with per-cell labels, two-key command sequences (key1,
  release, ~20 ms gap, key2 held ~10 ms), page navigation (8-page
  forward-paging fix: 4-bit can_page_fwd guard), OSK game page (label-only
  multi-key cells, PREV/BACK/NEXT footer, BACK exits to keyboard),
  editor/preview rework (3x3 preview grid, combo key cells, key1 append
  fix). .a2o v2 format. Existing Dungeon/Ultima1 profiles repacked
  byte-identical.
- **Joystick relative modes** — Joystick Mode list: Swap paddle X/Y
  (id 17 @0x01F00038), Relative Fast, Relative Ramp (HW-verified on Pocket
  2026-11-30, all four modes + swap), Relative Spring (menu value 4;
  sim-verified, compiled into the 0.4.9 build).
- **US video-ROM font bank by default** (ROMSWITCH=1) — donor parity;
  UK/US bank identification documented in the 2026-12-01 font-rendering
  docs.
- **a2o text-cache rework** — storage moved to indexed byte arrays:
  1,754 -> 611 ALUTs (the driver of the ALM drop between the two 0.4.9
  builds).
- **Joy2key profiles** — new Autobahn and Ultima1 .a2k game profiles.
- **Sound Mix menu preset** — 8 mixes of Mockingboard/floppy/beeper
  volumes + HDV seek sound in one menu entry.
- **M0 load-margin hardening** — storage load FIFO 512 / timeout 16384
  (response to the 2026-12-01 Sound-Mix load-margin incident) +
  load-slot renames (picker naming cleanup).

## Hardware status (2026-12-01, owner)

- a2o Game page (two-key sequences, paging, OSK game page): HW-verified
  on Pocket, build 20261201/00095827 (checkpoint r1) — PASS.
- Final 0.4.9 flow (a2o + US-font + Sound Mix + M0 hardening): full flow
  2026-12-01 23:22-23:34 — HW-verified.

## Release state

- Two 0.4.9 compiles:
  - first compile 20261201/00112155: 15,058 ALM (81%), 16,698 reg,
    1,573,824 mem bits / 205 RAM blk, 34 DSP, 2 PLL; clk_74a slack
    3.662 ns.
  - **shipped** 20261201/00232232 (post text-cache rework): 14,437 ALM
    (78%), 1,573,824 mem bits / 205 RAM blk.
- The 0.4.9 bitstream was staged to sd_root on 2026-12-01; it has since
  been superseded on the card by the 2026-12-05/06 builds (its rbf_r hash
  is no longer on record in the repo — cite build ID 20261201/00232232).
- Debug instrumentation: none beyond the 0.4.8 state (DEVKEY_DIAG=0
  retained).