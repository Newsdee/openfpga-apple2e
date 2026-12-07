# Expert review request — `.a2o` Game-panel right-column rendering

**Project:** `apple2e-pocket` (Analogue Pocket Apple IIe core), branch
`feature/a2o-command-overlay`, folder `E:\MiSTer\Apple-II_FPGAdev\apple2e-pocket-a2o`.
**Toolchain:** Quartus Prime 17.0.2 (Verilog-2001 parser), Cyclone V, Verilator 5.050
software model. **Do not** start a Quartus build or stage to the SD card while
reviewing.

---

## 1. What this feature is

`.a2o` is a "command overlay": a small profile file (≤512 B) that turns the
on-screen keyboard into a **Game page** with up to **9 named commands per page**
(3×3 grid) plus a PREV / NEXT / CMD footer. Each command maps a short label
("Climb ladder") to a single Apple II key. Selecting a command sends that key.

The feature is **functionally complete and all simulation gates are green**
(loader, text-cache, controller, render, visual, transparency — all PASS).
The remaining work is **visual parity**: the Game page's right-hand column of
chrome (the CMD button, the "running-man" button, the lozange/diamond button,
the Apple-logo badge) does not match the keyboard page, and the visual test
bench's pixel scale is wrong.

Everything below is about **rendering only** — no logic/behaviour change is
requested.

---

## 2. The two issues

### Issue A — visual TB pixel scale ("pixel doubled")

The on-screen keyboard overlay is drawn in a **560-px-wide** raster
(`virtual_keyboard_overlay.sv`, coordinates up to x≈539). The visual test bench
(`verilog/tb/tb_a2o_visual.sv`) rasterises the full 560×192 frame, so its PNGs
are 560 px wide.

The owner says: *"the output needs to be pixel doubled because in the core we
show 560 as 280."* The video top
(`src/fpga/core/apple2e/apf_stream_video_top.v`) documents two modes:

```
// DEC2X=0 (shipping): the proven 560-px native stream.
// (280-px 2:1 decimation) is the separate experiment -
// see the expert brief (EXPERT_BRIEF_PHASE2_280_SHIFT) for its fix status.
```

**Question A1.** In the shipping core, is the 560-px overlay stream displayed
**1:1** (each overlay pixel = 1 screen pixel) or **2:1** (each overlay pixel is
doubled, so 560 overlay px → 280 screen px)? If it is 2:1, the visual TB should
either (a) render at 280 px, or (b) keep 560 px but the reviewer must read the
PNGs as "half scale". Which is correct for what the owner actually sees on the
device?

**Question A2.** Should the fix live in the **test bench** (scale the raster) or
is there a real overlay-coordinate bug where the panel is drawn at the wrong
width? (The panel's right edge is at x≈539, which only makes sense in a 560-px
raster — so I believe the overlay itself is correct and only the TB scale is in
question, but please confirm.)

---

### Issue B — right-column chrome glyphs are wrong

The Game page's right column should look like the keyboard page's right column
(parity). It does not. From the owner's PNG review:

1. A **"Return"/Enter key is still visible** on the Game page (it should not be
   — the Game page has no Enter key).
2. The **lozange (diamond) button is missing**.
3. The **CMD** and **running-man** buttons show **wrong glyphs**.

#### B.1 Current geometry (Game page)

`machine/osk/virtual_keyboard_overlay.sv` (Game-page branch, ~line 554):

| element | col | x (abs) | y (abs, panel_y=94) | glyph |
|---|---|---|---|---|
| CMD button | 14 | [499,539) | [101,115) | "CMD" text (normal font) |
| running-man | 13 | [446,484) | [118,149) **tall** | `8'h4D`, `font_alternate=1` |
| lozange | 15 | [499,539) | [118,132) | `8'h46`, `font_alternate=1` |
| Apple logo | — | [499,539) | [165,185) | badge logic |

The Enter key (keyboard-page row4/col8, x[499,539) y[135,149)) is **deliberately
not drawn** on the Game page (comment at ~line 574).

#### B.2 Current glyph characters

`machine/osk/virtual_keyboard_overlay.sv` (~line 789):

```verilog
if(pixel_col == 4'd13) begin                 // running-man
    font_alternate = 1;
    if(video_x >= key_left + 15 && video_x < key_left + 23) begin
        requested_character = 8'h4D;         // glyph
        glyph_y = video_y - key_top - 11;
        ...
end else if(pixel_col == 4'd15) begin        // lozange
    font_alternate = 1;
    if(video_x >= key_left + 16 && video_x < key_left + 24) begin
        requested_character = 8'h46;         // glyph
        glyph_y = video_y - key_top - 3;
        ...
```

For reference, the **keyboard page** uses the same characters
(`label_character` function, ~line 252): row1/col13 → `8'h4D` (running-man),
row2/col13 → `8'h46`/`8'h47` (lozange). So the Game page *intends* parity, but
the rendered result (below) shows the glyphs landing in the wrong rows / wrong
shapes.

#### B.3 Rendered evidence (ASCII, `@`=ink, `::`=key body, ` `=panel bg)

Right column x[440,545), y[100,155). **Game page** (`out_game0`):

```
                                                  ##############################
                                                  ###...###      <- CMD button
                                                  ###...###
                                                  ###...###
     @@@              @                           ###...@@@...###   <- "CMD" text
    @   @       @    @@                           ###...@:::@...###
    @  @@      @      @                           ###...@::::::@...###
    ...                                            ###...@::::::@...###
     @@@             @@@                          ###...@@@...###
                                                  ###...###
--------------------------------------------------###...###
::::::    ::::::::::::::@::::::@::::::::::::::    ###...###
::::::   :::::::::::::::@::@@@@@:::::::::::::::   ###...###
::::::   :::::::::::::::@@:@@@@@:::::::::::::::   ###...@::::::@:@@@...###
::::::   :::::::::::::::@@@@@@@:::::::::::::::   ###...@:@@@:@@@@@@...###
::::::   :::::::::::::::@@@@@@:@:::::::::::::::   ###...@@@:@@@@@:...###
::::::   :::::::::::::::@@@@@@:@:::::::::::::::   ###...@:@:@:@@@::@@@@@...###
::::::   :::::::::::::::@@@@@@:@:::::::::::::::   ###...@::::::@:@:@@...###
::::::   :::::::::::::::@@@@@@:@:::::::::::::::   ###...::::::::@:@@@@@@...###
::::::   :::::::::::::::@@@@@@:@:::::::::::::::   ###...::::::::::::::::...###
::::::   :::::::::::::::@@@@@@:@:::::::::::::::   ###...::::::::::::::::...###
```

The running-man key (x[446,484)) is **31 px tall** (y[118,149)). The glyph ink
(`@@@@@@:@`) sits in the **middle** of that tall key, and it reads as a vertical
bar with a dot — **not** a running-man figure. There is no lozange visible in
the x[499,539) column below the CMD button (the lozange key body at y[118,132)
is there, but its `8'h46` glyph is not clearly rendering).

**Keyboard page** (`out_kbd`) — the reference the Game page should match:

```
  ::::::::::::::::::::::::::::::::::::::::::::    ###...###
 ::::::::::::::::::::::::::::::::::::::::::::::   ###...###
 ::::::::::::::::::::::::::::::::::::::::::::::   ###...###
 ::::::::::::::::::::::::::::::::::::::::::::::   ###...###
 ::::::::::::::::::@@@@:::::::::::::@@:::::::::   ###...@@@...###
 ::::::::::::::::::@:::@:::::::::::::@:::::::::   ###...@:::@...###
 ::::::::::::::::::@:::@::::@@@::::::@:::::::::   ###...@::::::@...###
 ::::::::::::::::::@:::@:::@:::@:::::@:::::::::   ###...@::::::@...###
 ::::::::::::::::::@:::@:::@@@@@:::::@:::::::::   ###...@::::::@...###
 ::::::::::::::::::@:::@:::@:::::::::@:::::::::   ###...@:::@...###
 ::::::::::::::::::@@@@:::::@@@@::::@@@:::::::::   ###...@@@...###
 ::::::::::::::::::::::::::::::::::::::::::::::   ###...###
 ::::::::::::::::::::::::::::::::::::::::::::::   ###...###
 ::::::::::::::::::::::::::::::::::::::::::::::   ###...###
  ::::::::::::::::::::::::::::::::::::::::::::-   ###...###
--------------------------------------------------###...###
                                                  ###...###
::::::    ::::::::::::::::::::::::::::::::::::    ###...###
:::::::  ::::::::::::::::::::::::::::::::::::::   ###...###
:::::::  ::::::::::::::::::::::::::::::::::::::   ###...###
:::::::  :::::::::::::::::::::@::::::::::::::::   ###...@@@...###
:::::::  :::::::::::::::::::::@::::::::::::::::   ###...:@@::@@...###
:::::::  :::::::::::::::::::::@::::::::::::::::   ###...:@@@@@...###
@::::::  :::::::::::::::::@:::@::::::::::::::::   ###...:@:::@@...###
@::::::  ::::::::::::::::@@:::@::::::::::::::::   ###...:@::@@@@...###
@::::::  :::::::::::::::@@@@@@@::::::::::::::::   ###...:::@...###
@::::::  ::::::::::::::::@@::::::::::::::::::::   ###...:@@@@...###
@::::::  :::::::::::::::::@::::::::::::::::::::   ###...:@...###
@::::::  ::::::::::::::::::::::::::::::::::::::   ###...###
```

On the keyboard page the running-man (x[446,484)) renders a **clear figure**
(head + limbs, the `@@@`/`@:::@` cluster at y[123,132)) and the lozange
(x[499,539)) renders a **clear diamond** at y[123,132). The Game page's
running-man glyph is shifted down into the middle of the tall key and does not
read as a figure; the lozange is not clearly present.

#### B.4 What I believe is wrong (please confirm/correct)

- **Running-man vertical position.** The Game-page running-man key is *tall*
  (y[118,149)) but the glyph is offset by `-11` from `key_top`, putting the ink
  in the middle. On the keyboard page the same key's glyph sits in the **top**
  third. The `-11` offset (and the tall-key body) need reconciling so the figure
  lands where the keyboard page puts it.
- **Lozange.** The `8'h46` glyph at x[515,523) y[121,129) is either not
  rendering or is being overwritten. It needs to show the diamond like the
  keyboard page.
- **"Return" key.** The owner sees a Return/Enter key on the Game page. The
  Enter key is *not* in the geometry, so the likely cause is that the **tall
  running-man key body** (y[118,149)) visually occupies the same slot where the
  keyboard page's Enter key lives (y[135,149)), and/or the running-man glyph
  reads as an arrow. Need to decide: (a) make the Game-page running-man key
  **short** (y[118,132)) to free the y[135,149) slot, or (b) accept the tall key
  and ensure no Enter-looking ink appears there.
- **CMD glyph.** The owner says the CMD button's glyph is wrong. It currently
  renders "CMD" text (normal font, 3 chars, centred). Confirm whether "CMD"
  text is intended or a specific glyph is wanted.

---

## 3. Specific questions for the expert

1. **(A1/A2)** 560-px overlay vs 280-px display: is the shipping core 1:1 or 2:1?
   Should the fix be in the test bench (scale the raster) or is there a real
   overlay width bug?
2. **(B)** For the Game page's right column, what is the **intended** layout and
   glyph set? Specifically:
   - Should the running-man key be **short** (y[118,132)) or **tall**
     (y[118,149))?
   - What exact glyph (character + font + offset) should the running-man and
     lozange show, to match the keyboard page?
   - Is the Enter/Return key **intentionally absent** on the Game page (confirm),
     and does the tall running-man key body need to be shortened so it doesn't
     occupy the Enter slot?
   - Is the CMD button meant to show "CMD" **text** or a **glyph**?
3. Should the fix be made in the **canonical** `machine/osk/virtual_keyboard_overlay.sv`
   (then regenerated to `_q17` via `tools/python/gen_osk_q17.py`), or is the Game-page
   right column a **divergence** that should stay out of the byte-pinned donor?
   (See `machine/osk/NOTICE.md` — the `_q17` copies are generated, never
   hand-edited.)

---

## 4. Relevant files

| file | role |
|---|---|
| `machine/osk/virtual_keyboard_overlay.sv` | overlay raster; Game-page right column (~line 554) + glyph rendering (~line 789) |
| `machine/osk/virtual_keyboard_overlay_q17.sv` | generated Quartus-17 copy (do not hand-edit) |
| `machine/osk/NOTICE.md` | byte-pinning / divergence notes for the OSK donor files |
| `tools/python/gen_osk_q17.py` | regenerates the `_q17` copies from the canonical sources |
| `verilog/tb/tb_a2o_visual.sv` | the visual test bench (560×192 raster, PNG dumps) |
| `verilog/tb/tb_a2o_render.sv` | render gate (geometry, SELECT highlight, text regions) |
| `src/fpga/core/apple2e/apf_stream_video_top.v` | video top; DEC2X 560-px vs 280-px note (~line 2016) |
| `obj_tb_a2o_visual/out_game0.png`, `out_kbd.png` | the rendered frames the owner reviewed |

### Test status (all green)

```
tb_a2o_loader   PASS
tb_a2o_text     PASS
tb_a2o_game     PASS
tb_a2o_render   PASS
tb_a2o_visual   PASS
osk_transparency PASS
```

`verilog/tb/tb_a2o_integration.sv` (real loader + cache + controller + canonical
controller, end-to-end acceptance) is written but **not yet run**.

---

## 5. Constraints (do not violate)

- Quartus 17 Verilog-2001: no unpacked-array module ports, no double-index
  part-selects, no `wire` inside `always` blocks.
- `machine/osk/` files are byte-pinned to the donor; deliberate divergences are
  documented in `machine/osk/NOTICE.md`. `_q17` copies are generated, never
  hand-edited.
- Do **not** commit, stage to the SD card, or start a Quartus build.
- Preserve line endings (mixed LF/CRLF); do not normalise whole files.

---

## 6. Resolution (2026-11-29) — supersedes the key table in §2.B

The §2.B key table was **wrong**: the tall row1/col13 key at x[446,484) is
the keyboard's **RETURN** key (sends `0x0D`, glyph `0x4D` = the Return
symbol, not a running-man), and the right column at x[499,539) is CMD
(0/14), **Panel-move** (2/13, two-part alternate glyphs `0x46`+`0x47`) and
**Diamond** (4/8, geometric `rendered_diamond_pixel`). There is no
running-man key and no separate "lozange at col15" — the review's col15
geometry did not exist in the RTL. The intended Game-page right column is
CMD + Panel-move + Diamond at the keyboard page's positions, with the
Return key **not drawn** (corrected table in
`docs/HANDOVER_a2o_rightcolumn.md` §1).

What shipped (this branch, uncommitted):

1. **One canonical icon renderer.** The Game-page right-column keys keep the
   keyboard page's row/col identities, so the render dispatch routes them
   through the keyboard text path (`label_character` +
   `rendered_diamond_pixel` + `font_alternate`) — no second copy of the icon
   renderer, and a future layout move cannot silently change which font
   logic a key uses. A malformed `else`-after-`else` introduced by the
   right-column edit (135/135 begin/end, so a count check could not catch
   it) was removed with the duplicated block. The grid+footer lost their
   shared glyph-render tail in the same edit; it was restored (grid labels
   were silently not rendering — render gate T6/T7).
2. **Diamond latch parity.** The keyboard page latches the diamond
   (transparency) key (`LATCH_COLOR`) while `transparency > 1`; the Game
   geometry now does the same (visual-state only, no behaviour change).
3. **Shipping page-wiring fix.** The top had the loader's `pg_idx` tied to
   0 ("no longer used" comment) while the text cache follows the controller's
   selected page — on page N>0 the cache refetched from **page 0's start**.
   `apple2e_osk` now exports `a2o_page_idx` and takes `a2o_pg_idx_r`, the
   top feeds `a2o_loader.pg_idx` from the export and `a2o_pg_idx_r` back
   into the OSK, and the loader exposes registered `pg_idx_r`; the cache
   gates its S_WAIT on `pg_idx_r == page_idx` because the descriptors
   settle one machine cycle after the page change (a plain rewire races).
4. **Visual test can now fail.** 9-command fixture with a distinctive
   bottom-right command ("Zap troll", badge Z); raw-pixel comparisons in
   the TB assert **zero differing pixels** in the CMD / panel-move / diamond
   / badge rectangles against the keyboard page with matched focus,
   background, panel position and transparency (transparency 0 and 2; CMD
   selected and unselected), plus the former-Return footprint must be plain
   game well + separator. Coordinates are dump-frame (1-sample column shift):
   right column x[502,542), former Return x[449,487). 560x504 (10:9) dumps
   are viewing previews; 560x192 remains the assertion image.
5. **Integration test corrected.** `run_tb_a2o_integration.sh` (new); the
   bench now wires the loader's `pg_idx` to the selected page with the
   `pg_idx_r` gate (mirroring the shipping top) and the replacement check
   counts `virtual_event` edges across a press-and-hold window spanning the
   refill (the old one-cycle `a2o_press` sample could miss a stray pulse).

Gate state: tb_a2o_{loader,text,game,render,visual,integration} + OSK
transparency all PASS; `_q17` regenerated (`tools/python/gen_osk_q17.py --check`
clean). Quartus compile + hardware check remain for the owner.
