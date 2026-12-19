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
  (`!commands_page && !game_page`), so a System detour cannot clobber it.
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