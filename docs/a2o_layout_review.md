# A2O Game Panel — layout & controls review (2026-11-28)

For FPGA + UX expert review. Each open item is tagged `[FPGA]` or `[UX]` and
carries my proposed answer — confirm, correct, or veto.

## State of play

- **Repo layout (just switched):** `apple2e-pocket/` is now on `main` (0.4.7
  line, free for merges). The a2o feature lives in worktree
  `apple2e-pocket-a2o/` (branch `feature/a2o-command-overlay`, tip
  `06fc0f4` = full WIP commit: packer, loader, text cache, game controller,
  game-page rendering, TBs, fixtures, visual harness).
- **Rendering bugs fixed** (all reproduced in the visual TB before fixing):
  1. `text_slot` is 4 bits but the label region was 24 slots wide → slots
     16–23 wrapped and redrew the label prefix ("Climb la" ghost). Fixed:
     label region = 16 slots (128 px, the format max).
  2. Command-row block was gated on `pixel_row < 3`, but row/col default to
     0 → any y outside the row bands fell through and drew row-0's cell body
     + label in the top/bottom panel bands. Fixed: block gated on the y range.
  3. Keyboard ON-light box (Apple logo) rendered on the game page → suppressed.
  4. Middle bottom key was labelled CMD instead of NEXT, and NEXT was
     truncated ("NEX") → fixed.
- **Visual TB** (`verilog/tb/tb_a2o_visual.sv` + `run_tb_a2o_visual.sh` +
  `tools/python/ppm2png.py`): renders full 560×192 frames of
  `virtual_keyboard_overlay` with the **real font ROM** (same 1-clock-latency
  wiring as shipping `apple2e_osk.v`) to PNGs in ~1 s. Current images:
  `obj_tb_a2o_visual/out_{game0,game4,kbd,game_t2}.png`.
- Gates: `A2O-RENDER PASS (11)`, visual harness PASS.

## Owner requests (this round)

1. Keep the full-width footer, but each command row should **look like a key**
   (same layout as the keyboard keys, "with a shaded bit").
2. **3 columns** of commands — "can we fit?"
3. **Repurpose the "Running Man" button** (Pocket physical panel button) to
   open the overlay/game panel instead of panel up/down ("which we can do
   pressing L anyway").

## Design A — key-style command rows (2 columns, current grid)

Keyboard keys render as: flat `KEY_COLOR` body, corner notches (top-left,
top-right, bottom-left pixels removed via the shared `horizontal_edge`
cutout logic), and a bottom-right shadow notch (`key_shadow_pixel` →
`LINE_COLOR`). The command cells currently fill their 18 px row slot
edge-to-edge, so rows read as flat strips, not keys.

Proposed: inset each cell body **1 px** inside its slot:

| element        | now (2-col)              | proposed (2-col)            |
|----------------|--------------------------|-----------------------------|
| row slot       | y [22,40) [40,58) [58,76) | unchanged                   |
| cell body (x)  | [14,240) / [250,476)    | [15,239) / [251,475) (224 px) |
| cell body (y)  | full 18 px slot          | [slot+1, slot+16) = 15 px (1 px gap above, 2 px below carrying the shadow) |
| corner notches | already applied (shared cutout logic uses `key_top`/`key_height`) | follow automatically once `key_top`/`key_height` describe the body rect |
| bottom-right shadow notch | already applied | unchanged |
| label          | `key_left+4`, 16 slots   | unchanged (shifts +1 px with body) |
| key badge      | `key_left+210..218`      | unchanged                   |

Implementation: set `key_top = slot+1`, `key_height = 15`,
`key_left = slot_left+1`, `key_width = 224` for command rows; `key_pixel`
gated on the body rect. The shared cutout/shadow logic (lines ~654–664) then
does the key styling with no new code.

- `[FPGA]` **Q1:** Confirm the shared cutout/shadow logic is safe to reuse
  for the game cells. It is inside the same `always @(*)` block, after the
  layout section, and applies to any `key_pixel` (the condition at line 654
  already special-cases `game_page`). Keyboard page is untouched because the
  game geometry block only runs when `game_page`. Any objection?
- `[FPGA]` **Q2:** `key_left`/`key_width`/`pixel_col` are **not** reset to
  defaults at the top of the always block (only `key_pixel`,
  `key_shadow_pixel`, `badge_pixel`, colors are) — they retain last values
  for x in the gaps between columns. The `key_pixel` gate
  (`video_x >= key_left && video_x < key_left+key_width`) evaluates false for
  gap x against either adjacent column's values, so no spurious body.
  Confirm this reasoning (2-state sim: regs start at 0; Quartus: same).
- `[UX]` **Q3:** 1 px inset + corner notches + shadow notch — is that enough
  to read as "keys", or do you want 2 px gaps and/or a lighter top bevel
  (a `KEY_TOP`-style highlight row)? The keyboard keys themselves only have
  the notch+shadow treatment (no bevel), so matching them exactly seems
  right, but the cells are 10× wider than a keyboard key, which may make the
  subtlety less visible.

## Design B — 3 columns × 2 rows (preview)

`[UX]` **Q4: "can we fit 3 columns?" — yes, with a 14-char label limit.**
Panel well interior is [14,476) = 462 px. Three 148 px slots with 8 px
gaps:

| column | slot x      | body x      |
|--------|-------------|-------------|
| 0      | [14,162)    | [15,161)    |
| 1      | [170,318)   | [171,317)   |
| 2      | [326,474)   | [327,473)   |

Rows: [22,40) and [40,58) (2 rows × 3 = 6 cells = the format max). Row slot
[58,76) becomes empty well. Bottom row (PREV/NEXT/CMD) stays at [76,88).
Body inset as Design A (146×15). Label: `key_left+4`, **14 slots (112 px)**;
key badge at `key_left+130..138` (8 px from body right edge). 16-char labels
(some games) truncate to 14 — acceptable?

Cell index differs per layout: 2-col `cell = row*2+col` (current);
3-col `cell = row*3+col` (max 5, fits 4 bits). Cache fields
(`cmd_key_b[8c]`, `cmd_len_b[5c]`, `cmd_lbl_b[128c]`) are indexed by cell,
so only the index expression changes.

- `[FPGA]` **Q5:** Preview mechanism. My proposal: an **internal reg**
  `game_3col = 1'b0` in the overlay (not a port): the visual TB forces
  `dut.game_3col = 1` for a preview scenario; in synthesis it is a constant 0
  so the 3-col path is optimized out (zero resource cost). Once the owner
  picks a layout, we either wire a real input/parameter or delete the other
  path. Alternatives: (a) `parameter` (needs a clean rebuild to switch),
  (b) new module input (port change → `apple2e_osk.v` wiring + `_q17`
  regen). I prefer the internal reg for the preview phase — confirm.
- `[FPGA]` **Q6:** In 3-col, row slot [58,76) has no cells: `pixel_row=2`
  but `key_pixel=0` (y-gated to [22,58)); the text block is gated on
  `key_pixel` so nothing renders there. Confirm no fall-through path draws
  row-2 content (the y-gate I added for the fall-through bug is the guard).
- `[UX]` **Q7:** 3-col × 2-row vs 2-col × 3-row: which reads better for
  fast command lookup during gameplay? 3-col has shorter rows (labels ≤14
  chars) but an empty third row band; 2-col has taller labels (≤16) and no
  dead band. I'll render both for the owner to pick.
- `[UX]` **Q8:** In 3-col, should the empty [58,76) band instead show
  something (e.g. the game name centered, or a dimmed "page 1/N"), or stay
  empty well?

## Running Man button → open the game panel

Goal: the Pocket's physical panel button (Running Man icon) opens the
overlay/game panel instead of sliding the panel up/down; panel up/down
remains available via "L" (owner: "which we can do pressing L anyway").

What I've found so far:

- The panel button is **framework-handled**: no `panel_up`/panel-button
  signal exists in `src/fpga/` core RTL. `apf_top.v` exposes `user1`
  (output) / `user2` (input) as the APF user-button pair.
- I have **not yet confirmed** what the user means by "L" (gamepad L
  shoulder? on-screen keyboard L key? a keymap entry?) or whether the
  framework routes the panel button to the core at all on this device
  revision.
- `[FPGA]` **Q9:** Is the Running Man button visible to the core at all in
  this APF framework version, or is it consumed entirely by the framework
  (panel slide)? If framework-consumed, repurposing means either (a)
  framework change (out of this core's control — openFPGA APF), or (b)
  keeping the panel slide AND adding an in-core gesture (e.g. the existing
  CMD double-tap, or a new on-screen/System-page button) as the entry.
- `[UX]` **Q10:** If the button can't be repurposed cleanly, the fallback I
  proposed earlier was an **EXTRA on-screen button on the System page**
  (BACK/TEST/COLD row) that enters the Game panel directly. Owner preference?

## Open owner decisions (not expert questions)

1. **Layout:** Design A only, Design B only, or both rendered for picking
   (my plan: render both, owner picks from images).
2. **Commands → Overlays** folder rename on the card
   (`Assets/apple2e/common/Commands/` → `Overlays/`) — DONE 2026-11-30
3. **Hardware re-test** after the layout settles: recompile in
   `apple2e-pocket-a2o/src/fpga` (`quartus_sh --flow compile apf_apple2`)
   and `stage_a2o_047.ps1` (now points at the new folder).

## Right-column chrome fix (2026-11-28, added)

The game page originally bypassed the keyboard's right column, so the
CMD / running-man / lozange / dark-key / Apple-logo chrome (x[446,539))
was missing, and the game's CMD cell was relocated to the bottom row.
Fixed:

- Grids shrunk to the main area x[14,444): 2-col cells 208 px
  ([15,223) [235,443)), 3-col cells 138 px ([15,153) [160,298) [305,443)).
- Right column rendered on the game page at the keyboard positions:
  CMD y[7,21)×x[499,539) = the game's CMD cell (game_cell 8, shows "CMD",
  SELECT when focused); running-man y[24,55)×x[446,484) stepped, lozange
  y[24,38)×x[499,539), dark key y[41,55)×x[499,539) = panel chrome.
- Apple-logo badge `!game_page` gate removed (shown on all pages).
- Bottom row now PREV + NEXT only (relocated CMD removed).

`[UX]` **Q11:** the chrome keys (running-man / lozange / dark key) render
as plain dark keys on the game page — the keyboard page's ⌧ / ◇ symbols
are not drawn. Add them for parity? (They are special glyphs, not
single-char labels.)

## Reproduce

```bat
cd /d E:\MiSTer\Apple-II_FPGAdev\apple2e-pocket-a2o
bash verilog/tb/run_tb_a2o_visual.sh     rem PNGs in obj_tb_a2o_visual\
bash verilog/tb/run_tb_a2o_render.sh     rem geometry gate (11 checks)
```
