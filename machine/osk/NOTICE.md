# `machine/osk/` — byte-pinned donor import + .a2o hook divergence

`virtual_keyboard_controller.sv`, `virtual_keyboard_overlay.sv` and
`joy_to_key.v` are imported from the pinned MiSTer donor
(`Apple-II_MiSTer/rtl/osk/`, `rtl/joy_to_key.v`) so the donor remains the
executable reference for the differential test.

## Deliberate divergence: `.a2o` command-overlay hook (2026-11-27)

`virtual_keyboard_controller.sv` carries a **minimal, default-off** extension
for the Pocket `.a2o` command overlay (plan
`docs/PLAN_A2O_COMMAND_OVERLAY_2026-11-27.md`, Milestone C). It is intended to
be **backported to the MiSTer donor** and re-pinned afterwards; until then
`check_machine_sync.sh` (tools/dev/) reports this file DIFFERS.

Contract:
- New input `a2o_valid`. When **0**, every new branch is gated off and the
  controller is behaviour-identical to the donor (the donor differential
  harness applies with the new inputs tied off).
- When **1**, CMD cycles `Keyboard -> System -> Game -> Keyboard`; a new
  `game_page` mode exposes debounced navigation/confirm pulses
  (`game_nav_*`, `game_confirm_pressed/released`) and accepts single-key
  dispatch requests (`a2o_key/a2o_press/a2o_release`) - one press/release per
  key, so a two-key command arrives as two pairs sequenced by `a2o_game_ctrl`
  - through the existing
  `press_virtual_key`/`release_virtual_key` — the controller stays the sole
  `virtual_event` owner (no second toggle).
- The game-page focus graph, prev/next paging and key selection live in the
  Pocket-local `src/fpga/core/apple2e/a2o_game_ctrl.v`, not here. The
  controller consumes its `game_on_cmd` focus flag to cycle Game -> Keyboard
  on a BACK-cell confirm (footer exit; the v1 release used the CMD key).
- **Option A (Start preserves the panel):** `Start` toggles overlay visibility
  as before, but `close_overlay` saves `game_page` and `open_overlay` restores
  it (gated on `a2o_valid`), so hiding/showing the overlay mid-game returns to
  the Game panel; the footer BACK key remains the explicit return to the
  keyboard.
- **SELECT quick switch (v3 M1, 2026-12-19):** with `a2o_valid=1` the SELECT
  button pages `Keyboard <-> Game` directly and `System -> Game` instead of
  cycling opacity; it is ignored while the new `game_seq_busy` input (from
  `a2o_game_ctrl.seq_busy`) is high or a virtual key is held, with no replay.
  `close_overlay` now saves the keyboard cursor only on the keyboard page
  (`!commands_page && !game_page`), so a System detour cannot clobber it. **(2026-12-23: this two-way contract is authoritative again - the 2026-12-22 one-way interim below is superseded; the BACK direction needs no profile.)**
  With `a2o_valid=0` every new branch is dead: donor-identical.

## Deliberate divergence: `.a2o` Game-panel rendering (2026-11-27, Milestone D)

`virtual_keyboard_overlay.sv` carries a default-off Game-panel branch:
new `game_*` inputs (page, focus cell, page index/count, cached page name
and command key/label arrays). With `game_page=0` the branch is dead and the
overlay is behaviour-identical to the donor (keyboard/system pages untouched;
the no-profile parity check in `tb_a2o_render.sv` T11 covers it). With
`game_page=1` it draws the 3x3 command grid, header (page name + `n/N` over
the well, no key box) and the PREV/BACK/NEXT footer row; the right-column
CMD key is decorative on the Game page. Like the controller hook,
it is intended to be backported to the donor and re-pinned; until then
`check_machine_sync.sh` reports this file DIFFERS as well.

**v3 M3 (2026-12-19) display-only cells:** new input `game_cmd_klen_b`
(9 x 4-bit key counts). A cell with `klen == 0` (a v3 display-only record)
draws a subdued flat background + thin border ring - no key bevel, no
corner notches, no shadow, no key badge - and the palette **inverts** when
focused (light bg / dark text), so the focus cue does not rely on color
alone. The key-badge rule changes from `key2 == 0` to `klen == 1`: v3 makes
`key2 == 0` legal inside a two-key command, so klen is the classifier.
Both changes live in the game branch only; with `game_page=0` the new input
is dead and donor identity holds.

The `_q17` copies are generated (`tools/python/gen_osk_q17.py`); do not hand-edit.
**v3 M4c (2026-12-19) eject releases a held dispatch key:** the profile-eject
branch (`active && !a2o_valid && game_page`) now calls `release_virtual_key()`
when `virtual_key_down && virtual_key_source == SOURCE_SELECT`. Reason: a paced
dispatch (or a v2 key2 hold / single-key confirm) can have a key down when the
profile is ejected; `game_active` falls on the same edge, so the game
controller's `a2o_release` pulse is ignored by the dispatch gate and the held
key would stay down (swallowing the next user press until its release). On the
Game page the only SOURCE_SELECT holder is the a2o dispatch (enter/space/back
hold their own sources and are untouched). With `game_page=0` (donor and
no-profile parity) the branch is dead: donor-identical.

**v3 M4d (2026-12-19) abort blink:** new input `game_abort` (one-shot pulse
from `a2o_game_ctrl` when a paced sequence times out). A new sequential
counter (`game_abort_cnt`, ~1 s @ 14.318 MHz) gates a ~3.4 Hz blink of the
focused grid cell's border ring: a normal focused cell gains a light
`TEXT_COLOR` ring on its dark `SELECT_COLOR` body; a display-only focused cell
hides its dark border ring by painting it with the light body color. Footer
cells are excluded (`game_cell < 9`). With `game_abort=0` (every existing TB
and the donor parity paths) the counter stays 0 and the ring is dead: pixels
are identical to pre-M4d (`tb_a2o_render.sv` T15 covers the blink; the 28
visual dumps are unchanged).

**2026-12-20 face-B hold-shift (Pocket):** the controller `joystick` bus
widens `[10:0]` -> `[11:0]`; bit 11 is the Pocket face-B button, wired as a
HOLD level in `apple2e_osk.v` (btn_raw[11], debounced + ~30 ms release-
latched) and OR-ed into `shift_active` beside the physical shift keys of the
docked keyboard: B acts as Shift while held (letters and shifted
punctuation; the on-screen SHIFT highlight follows because the overlay is
fed `shift_active`). Caps defaults on, so hold-B + letter yields lowercase
(pre-existing case model `shift_active ^ caps_latched`). Donor backport:
tie bit 11 to 0 and the file is donor-identical again. `tb_osk_ctrl.sv`
covers the level semantics (held / released / no stuck state).

**v3 M5 (2026-12-20) Game-panel geometry:** the command grid is 4 x 3 (cells
0..11, row-major; band [20,88) = 4 rows at 17 px pitch, 14 px bodies, 1 px
top + 2 px bottom gap). PREV/BACK/NEXT moved from the footer into the top
band [7,19) at the old footer x positions (render markers pixel_row=5,
cols 0..2; the header keeps marker 3/3 for name + n/N). The right-column CMD
key is now FOCUSABLE: game_cell 15 draws the SELECT body and Confirm on it
exits to the keyboard (on_cmd from a2o_game_ctrl). The M4d abort-blink ring
now excludes game_cell >= 12 (band + CMD; dispatch always lives on a grid
cell). With game_page=0 every branch stays dead: donor identity holds.

**2026-12-22 Pocket SELECT + right-column walk (owner):** SELECT no longer
cycles opacity and no longer quick-switches Keyboard<->Game: closed, it opens
the overlay on the Game page (built-in Numpad default profile replayed by
`apf_stream_video_top.v` once after reset through the loader capture path);
open, it always switches to the Game page. Opacity stays on the Diamond key
(row4/col8). Keyboard vertical walk through the right column now includes the
tall Return/running-man key: down (0,14)->(1,13)->(2,13)->(4,8) (was
(0,14)->(2,13)->(4,8), skipping running-man); up mirrors ((2,13)->(1,13)->
(0,14)). `saved_game` resets to 1 so the first open lands on the Game page.
Donor backport: restore the opacity cycle + old quick-switch branches; the nav
change is Pocket-only ergonomics and the replay is glue-side (loader untouched).

**2026-12-23 Pocket SELECT toggle restoration + walk v2 + Numpad default
(owner HW; review_LY76UAMKT3T2FSBGWIYYTR6TTL APPROVED):** the 2026-12-22
one-way SELECT regressed the v3-M1 contract (owner hardware: SELECT on the
Game page did not go back). Restored two-way: the BACK arm (Game -> Keyboard,
restores the saved keyboard cursor) needs NO profile; the ENTRY arms
(Keyboard/Commands -> Game, snapshot the cursor) keep `a2o_valid=1` +
`!game_seq_busy` + `!virtual_key_down`; closed-open still lands on Game with
a profile. Opacity stays Diamond-only (`transparency_cycle` not re-added to
SELECT). Right-column walk v2 (supersedes the 2026-12-22 description above):
down (0,14)->(2,13)->(4,8); up mirrors; RETURN (1,13) keeps its own chain
down (1,13)->(3,12)->(4,7), reachable via right (2,12)->(1,13) and generic
up (1,13)->(0,13). data.json slot 4 gains default `filename: "Numpad"`
(host-side auto-mount; the RTL built-in Numpad replay in
`apf_stream_video_top.v` stays the primary no-card mechanism - a real mount
publishes over the built-in profile and cancels the replay). TB: tb_a2o_game
T16 (toggle rounds), T29 (walk v2 chains), T30 (snapshot-restore proof,
opacity isolation with profile, Diamond cycle, closed-open with profile).
