# Release notes — 0.5.0 — 2026-12-08

**Apple Mouse II card (slot-selectable: Off / “Slot 4 (sound card off)” /
“Slot 5”) with docked USB mouse + gamepad “Mouse” mode — plus WOZ/DSK
fidelity fixes and new a2o game overlays (Ultima1 / UltimaMulti / Wizardry
I).**

Base: 0.4.9-final (main `d4abd00`, bitstream of the 2026-12-06 owner
compile).

## What's new

- **Apple Mouse II card** — new “Mouse Slot” option (id 19 @0x01F00040):
  Off (default) / Slot 4 (sound card off) / Slot 5. Donor port of the
  MiSTer card (6805 + PIA glue, byte-identical sources with NOTICE
  SHA-256 pin); card-side scaling x1/x2/x4/x8. Input sources: docked USB
  mouse (Player-4 pad slot, type-checked) takes priority; else the
  gamepad in Joystick Mode “Mouse” (Ramp response, 40-80 tick x2 band);
  else idle. Slot-4 placement displaces the Mockingboard (optionally off).
  joy2key DPad/Fire Keys are muted while Joystick Mode is “Mouse”
  (2026-12-08: the d-pad/fire are the mouse's motion/buttons, so
  double-duty keystrokes must not fire on the same controls; docked
  USB mouse + joy2key is unaffected).
- **Raw-disk conversion: P_DETECT sector-order fix** — VDH evidence now
  outranks boot-signature priority, fixing ProDOS-signed images that
  also carry a DOS VDH marker (the ID2 / MousePaint-class failures).
- **WOZ engine: cross-track angular rescale on track load** (AppleWin
  GH#1022) — per-track angular correction for non-uniform WOZ track
  timing; uniform-timing disks are unaffected.
- **Video: NCST 40-column text right-shift fix** — EARLY_VIDEO's DHGR
  term is gated on text mode, removing the right shift of 40-column text
  screens.
- **Joystick while typing** — PDL/direction reads return CENTRE while the
  on-screen keyboard is visible (Space Quest 2 report), so gamepad drift
  no longer injects paddle input during OSK typing.
- **WOZ status overlay (debug builds)** — a 2-line sticky fault-flag line
  for on-screen diagnosis of floppy read faults; the shipping build is
  pure passthrough (WOZ_DBG=0, zero-cost). This is the instrument for the
  flag-line bisection of the open Winnie disk issue below.
- **a2o command overlays** — new profiles: Ultima1 + UltimaMulti
  (5 pages) and Wizardry I (5-page DRAFT: Dungeon/Combat/Town/Roster/
  Menu, ships with its profile .ini); editor layout/UX overhaul + New
  Profile; command keys now accept IIe Ctrl codes (0x00-0x1F).
- **Internal (no user-visible change)** — machine-level WOZ read sim
  harness (fullboot + Winnie golden); level_m2 `Newsdee.Apple2eBareBone`
  fast-iteration core (development vehicle — not included in this
  package); manifest cleanup (unused interact_beeper_swap.json removed).

## Hardware status (2026-12-06..07, owner — on this bitstream)

- **Mouse card: PASS** — trial 2 owner-confirmed 2026-12-06: buttons
  (A/B) press & release with and without motion (fire-button mapping +
  button-edge STROBE fixes hold on hardware); ramp feel accepted.
  Donor card + USB/gamepad input + slot select + Mockingboard
  displacement all HW-verified (PLAN_MOUSE step 8b closed).
- **DSK P_DETECT fix: PASS** — HW-verified in the same session.
- WOZ rescale / NCST fix / OSK-CENTRE: no regression observed across the
  2026-12-05..07 sessions (Total Replay, disk loads, 40-col text).

## Known issues

- **Winnie the Pooh in the Hundred Acre Wood, disk 1 (.woz)** fails to
  read on this core (deterministic; the same image boots on MiSTer and
  AppleWin). Pre-existing in 0.4.9 — not a regression from this
  release's floppy changes. Root cause under active investigation via
  the WOZ status flag overlay (level_m2 debug build).
- The current design state is placement-lottery sensitive on the
  storage/WOZ/SDRAM paths (docs/TASK_winnie_backward_trace.md §7.3);
  this bitstream's placement passed the full HW matrix above.

## Release state

- **Shipped bitstream**: owner compile 2026-12-06 (commit lineage
  `13baeb8`; on-screen build ID 20261206/00015512); rbf_r SHA-256
  `eade176864a7a10d5a94f45b3256aa661878ed7e3565bf5c1e438ceb0bd8cfc7`
  (1,942,892 B), staged to sd_root + K: card, hash-verified;
  HW-exercised since 2026-12-06.
- Pre-compile trial build (2026-12-05 20:18): 15,607 ALM (84%), zero
  negative slack.
- Package: `sd_root_release/Apple2e_Pocket_0.5.0.zip` — Cores/
  Newsdee.Apple2e + Assets/apple2e/common + Platforms/apple2e.json
  (layout matches the 0.4.x zips); the BareBone dev core is excluded.
- core.json: version 0.5.0, date_release 2026-12-08.