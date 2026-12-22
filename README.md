# Apple IIe for the Analogue Pocket

An Apple IIe for the [Analogue Pocket](https://www.analogue.com/pocket/), built on the
[openFPGA](https://github.com/open-fpga) / APF platform. Full dock support for keyboard and mouse.

> **New here?** Copy the `Cores/`, `Platforms/` and `Assets/` folders from this repo's
> `sd_root/` to the root of your Pocket's SD card, drop a `.woz` floppy image on the
> card, reboot into **Apple2e**, and select the floppy in Core Settings. It boots to the
> Apple logo and a `]#` prompt. Everything else you need is a one-line description
> further down.

## What it does

- **Apple IIe software** - Enhanced //e with a 65C02 CPU, 128K of RAM.
- **Floppy disk** - supports WOZ and DSK Disk II images. Currently **read-only**
- **Hard disk** - mount a ProDOS `.hdv` image (up to 32MiB). Readable **and writable**
  **Memories** - save states are supported through the Pocket's Memories framework
- **On-screen keyboard** — press **START** to open a full Apple II keyboard on screen.
- **Joystick & paddles** — the d-pad and face buttons drive the Apple II paddle port,
  so both digital and analog (paddle) games work; there are options to calibrate the analog stick.
  **Mockingboard Sound card** - you can run games with Mockingboard sound support (Berzap, Zaxxon, etc.)
  **Mouse** Apple II mouse is emulated 
- **Docked USB keyboard** — the Pocket dock's physical keyboard works as a PS/2 Apple
  keyboard.
- **Colour presets** — NTSC //e, Old TV, AppleWin, Muted Sharp, Monochrome, Green, Amber.
- **Joy2key profiles** — map the d-pad / face buttons to keystrokes for games that
  expect a specific keyboard layout (`.a2k` file).
- **Command overlays** — a game-specific **CMD page** on the on-screen keyboard
  (`.a2o` file): named actions that type literal Apple keys — one key, a two-key
  tap, a paced 3–8-key sequence (v3), or a display-only reference cell.

Video is a native 560×192 stream (no frame buffer), tuned for the Pocket's 10:9 panel.

## Install

1. Copy the `Cores/`, `Platforms/` and `Assets/` folders from this repo's `sd_root/`
   to the **root** of your Pocket's SD card. `Cores/Newsdee.Apple2e/` holds the
   bitstream (`bitstream.rbf_r`) and the core's JSON manifests — they ship as a pair.
2. Put your disk images on the card (a `.woz` for the floppy, a `.hdv` for the hard
   disk), then select each one in the Pocket's **Core Settings** — see
   [Media](#media-floppy--hard-disk--joy2key-overlay) below.
3. Reboot the Pocket into **Apple2e**.

That's the whole install. (Building the core from source is in
[`docs/DEVELOPMENT.md`](docs/DEVELOPMENT.md).)

## Media (floppy, hard disk, joy2key, overlay)

The core has four optional **data slots**. To use one, pick its image in the
Pocket's **Core Settings** menu — each slot shows a *"Reload …"* action that opens a
file browser filtered to that slot's file type (`.woz` / `.hdv` / `.a2k` / `.a2o`). The image
you select is what the machine sees in that slot. Nothing is pre-loaded: the floppy
and the HDV are read live from the card on every disk access, which is what makes the
HDV writable (0.3.5+).

| Slot | What | File | Notes |
|---|---|---|---|
| **disk** | **Floppy** (Disk II / WOZ) | `.woz` | Up to 4 MiB. Currently **read-only** (write-back is coming). Boots the machine like a real WOZ disk. |
| **hard disk** | **Hard disk** (ProDOS HDV) | `.hdv` | Up to 2 GiB (effectively any HDV). Streamed live from the card (not pre-loaded); readable **and writable** (0.3.5+). Shows up as the HD volume (ProDOS volume 2 / DOS "HD" drive). |
| **joy2key profile** | **Joy2key map** | `.a2k` | 16 bytes. Joystick-to-keyboard map (used by the DPad/Fire Keys options below). |
| **command overlay** | **Command overlay** | `.a2o` | Up to 2 KiB (v2 files: 512 B). A game-specific CMD page for the on-screen keyboard — direct load, no reboot, no media eject. |

To boot a particular floppy, it's the one you mount in the **disk** slot — or use the
**Boot Media** option to steer (boot both, floppy only, or hard disk only).

Disk images are widely available: WOZ (`.woz`) for floppies, raw ProDOS partition
images (`.hdv`) for the hard disk.

## Controls

### On-screen keyboard (OSK)

Press **START** to open or close the panel.

| Button | Action |
|---|---|
| D-pad | move the cursor |
| A | press the selected key |
| X | Space |
| Y | Backspace (hold to repeat) |
| L1 | move the panel top / bottom |
| R1 | Enter |
| SELECT | cycle panel transparency; with an overlay loaded: quick-switch between Keyboard, System and Game |
| START | OSK on / off |

The panel's Caps / Ctrl / Shift keys latch like the real machine, and the arrow keys
and the Apple-logo key behave as on the hardware.

### Command overlays (CMD page)

With a valid `.a2o` overlay loaded (see [Media](#media-floppy--hard-disk--joy2key-overlay)),
the on-screen keyboard gains a third panel — the **Game** page: a 3×3 grid (up to
9 actions per profile page, paging across profiles' pages).

| Button | Action (Game page) |
|---|---|
| D-pad | move the focus |
| A | run the focused action |
| SELECT | quick-switch Keyboard / System / Game |
| START | hide the panel (the Game page is preserved across close/open) |

- A **one-key** action sends exactly one key press; a **two-key** action types both
  keys in sequence; a **3–8-key sequence** (format v3) is paced — one proven
  press/release pair per character, nothing appended, case never converted.
- A **display-only** cell (v3) is focusable reference text; Confirm does nothing.
- If the machine doesn't consume a key in time, the sequence aborts: the rest is
  dropped, any held key is released, and the focused cell's border blinks for about
  a second (no retry, no faked acknowledgement).
- Without a valid overlay the keyboard behaves exactly as before.

Authoring: the offline editor `tools/a2o_editor.html` or `tools/a2o_pack.py`;
full guide in [`tools/A2O_README.md`](tools/A2O_README.md); shipped spares in
`sd_root/Assets/apple2e/common/Overlays/` - `Numpad.a2o` is the ready-to-use
default (a 12-key numeric keypad: load it and go, no authoring needed).

### Joystick / paddles

With the OSK **closed**, the d-pad and face buttons drive the Apple II paddle port:

| Button | Apple II |
|---|---|
| D-pad | paddle X / Y — snap to the extremes (Absolute) or accumulate (Relative) |
| A | fire 0 (`$C061`) |
| B | fire 1 (`$C062`) |
| X | centre both paddles |
| Y | second fire / IIe shift (`$C063`) |

**Joystick Mode** (Core Settings) picks how the d-pad and the analog stick drive the
paddles:

- **Absolute** (default) - snaps instantly to the d-pad extremes; good for
  digital-only games.
- **Relative** - the paddle position changes over time instead of snapping
- **Relative Fast** - as above at twice the speed 
- **Relative Ramp** - for the d-pad: the longer you hold one direction the
  faster the paddle goes. 
- **Relative Spring** - moves like plain Relative while you hold a direction, but a
  released direction eases back to centre. Choose it for games that expect a real paddle to return,
  such as flight or driving titles.
- **Mouse** - joystick movement maps to mouse, using a ramp-like approach (press longer for faster movement) _note: using Mouse mode disables joy2key mappings_

Many games will just work with Absolute mode; if you notice the joystick only moves your character/ship/paddle to extremes, try the other modes.

**Swap paddle X/Y** (Core Settings) exchanges the two paddle channels, so a game that
expects steering on the channel your stick moves sideways can read the other one
instead.

## Core Settings

The Pocket's **Core Settings** menu (the core's "OSD") exposes these options:

| Option | What it does |
|---|---|
| **Reboot on load** | Reset the machine when the core loads. On / Off (default **On**). |
| **Boot Media** | What the machine boots from, **plus** the hard disk's write state, in one pick: **Both, read-only** (default) · **Both, write** · **Floppy (no HD)** · **HDD, read-only** · **HDD, write**. |
| **Joystick Mode** | **Absolute** (snap to the extremes) / **Relative** (paddle accumulator) / **Relative Fast** (twice the step) / **Relative Ramp** (d-pad accelerates while held) / **Relative Spring** (released directions ease back to centre). |
| **Swap paddle X/Y** | Exchange the two paddle channels (On / Off). Applies to every joystick mode; transposes the routing, does not move the stored position. |
| **Color Preset** | NTSC //e · Old TV · AppleWin · Muted Sharp · Monochrome · Green · Amber. |
| **DPad Keys** | Map the d-pad to keys — Off / Cursor keys / IJKL / IJMK / A·Z·left·right — for joy2key profiles. |
| **Fire Keys** | Map the face buttons to keys — Off / U·O / Space·Return. |

## Disk format notes

- **Floppy:** `.woz` is the modern WOZ standard. It's currently **read-only**; write-back
  (saves to the image) is in development. Other formats are read-only too.
- **Hard disk:** `.hdv` is a raw ProDOS partition image. A `.2mg` image can be turned
  into an HDV by stripping its 64-byte header (`dd if=x.2mg of=x.hdv bs=64 skip=1`).

## Licensing

**GPL-3.0-or-later** (see [LICENSE](LICENSE)). The machine RTL derives from the Newsdee
`Apple-II_MiSTer` core (GPL-3); the APF shell is Analogue's `open-fpga/core-template`;
`hid_to_ps2.sv` is imported verbatim from `openfpga-PCXT`. Full provenance and the GPL
source-provision statement for the shipped bitstream are in the `LICENSE` and `NOTICE*`
files.

## Credits

This core builds on a long lineage of Apple IIe work:

- **Stephen Edwards** - the original Apple II+ core (Altera DE2); the root of the machine.
- **Gyurco** - the original MiST port, and many later improvements.
- **Sorgelig / Alexey Melnikov** - the MiSTer framework the machine was ported under.
- **Wsoltys** - original Mockingboard implementation
- **Kitrinx** - the 6502 / 65C02 CPU code and the NTSC colour encoding.
- **AlanSWX** - WOZ floppy support (the Disk II drive).
- **Steven A. Wilson** - the ProDOS hard-disk (HDV) interface.
- **Newsdee** - this Pocket port, on-screen keyboard, colour tuning and presets, and the main curator of the MiSTer FPGA Apple2 core.
- **Analogue** - the openFPGA `core-template` APF shell the core is built on.

The MiSTer core's Saturn RAM adapter, Super Serial Card, and Mouse cards are not part of
this core, so they are not credited here.

## For developers

- **Build, project layout, Verilator test harnesses, and the JSON-manifest rules:**
  [`docs/DEVELOPMENT.md`](docs/DEVELOPMENT.md).
- **Release and milestone history:** [`docs/CHANGELOG.md`](docs/CHANGELOG.md).
- **Operating guide for contributors and agents:** [`AGENTS.md`](AGENTS.md).
- Per-release notes: [`docs/RELEASE_NOTES_*`](docs/).

## AI usage disclosure

This core is a port of the Newsdee/MiSTer Apple IIe core: the 6502, NTSC colour,
Disk II/WOZ and ProDOS hard-disk logic are long-standing human-written RTL.
Newsdee sets the goals, architecture and priorities, and verifies every build;
**Qwen 3.8 (27B)** — occasionally **Qwen 3.8 Max** — did much of the day-to-day
work on the Pocket integration, the Verilator harnesses and the documentation.

Every build is run in Verilog simulation to confirm accuracy, and exercised on
a real Pocket before it ships. Regressions are root-caused and written up in
`docs/`, not quietly reverted.

Newsdee has curated the MiSTer FPGA Apple II core since 2021. We disclose this
because you should know how the core you're running was built.
