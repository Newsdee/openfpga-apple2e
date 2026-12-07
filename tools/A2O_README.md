# .a2o command overlays (Pocket) — author & player guide

A `.a2o` file gives the on-screen keyboard a game-specific **CMD page**:
named actions ("Climb ladder") that send one literal Apple key each.
It is independent of `.a2k` joy2key profiles — both can be active at once.

## Player workflow

1. Put the profile in `Assets/apple2e/common/Overlays/` (spares ship there:
   `Dungeon.a2o`, `Ultima1.a2o`).
2. Load it through the core's **Command Overlay** media option (data slot,
   direct load — no reboot, no media eject).
3. In game, open the keyboard, highlight **CMD**, tap confirm **twice with a
   release between taps**: Keyboard → System → Game. Pick an action, confirm
   once, return to the game. A single-key command delivers exactly one key
   press. A two-key command types both keys in sequence (key1, an
   imperceptible gap, then key2 held ~10 ms and released).
4. Without a valid overlay loaded, CMD behaves exactly as before (System page).

## Author syntax

Plain text, one page per `[Header]`, one command per `Label = key` line.
A second, whitespace-separated key makes the command two-key:

```ini
[Dungeon]
Climb ladder = K
Open coffin = O
Talk to guard = T B        ; two-key: taps T, then B (imperceptible gap)
```

On the device a two-key command's cell shows the **label only** (no key
badge) — the on-screen shortcut is hidden when a command uses more than
one key. The editor's per-command **multi** checkbox toggles this.

```ini
[Dungeon]
Climb ladder = K
Open coffin = O
Search = I
Attack = A
Unlock chest = U
Cast spell = C
```

- Blank lines and whole-line `#` comments are ignored.
- Split is at the **first** `=`; surrounding whitespace is trimmed; label and
  key case are preserved. Different labels may send the same key.
- Key: one printable ASCII character (case matters: `k` ≠ `K`), or a named
  key `SPACE`, `RETURN`, `ESC`, or a **Ctrl code in caret notation**
  `^A`-`^Z` (e.g. `^C` = Ctrl+C = `0x03`). The IIe has no separate Ctrl key
  — Ctrl+<letter> produces exactly these control bytes (the numbers row
  doubles as QWERTYUIOP under Ctrl, so `Ctrl+1` = `^Q`). `^@` (NUL) may be
  the first key only: `0x00` as the second key marks "no second key" and is
  rejected. In `a2o_editor.html` a Ctrl code is set by holding **Ctrl** and
  typing the key, via the `^A`-`^Z` row, or the custom box (`^C`); NUL is
  not representable in the editor (its key field uses 0 = empty).
- Limits (rejected, never truncated): 1..8 pages, 1..9 commands per page,
  page names and labels 1..16 printable ASCII chars, **512 bytes packed max**.

Pack with the MSYS2 UCRT64 python (stdlib only):

```bash
/c/msys64/ucrt64/bin/python.exe tools/a2o_pack.py MyGame.ini      # -> MyGame.a2o
/c/msys64/ucrt64/bin/python.exe tools/a2o_pack.py --unpack MyGame.a2o
/c/msys64/ucrt64/bin/python.exe tools/test_a2o_pack.py            # format gate tests
```

No python? Open `tools/a2o_editor.html` in a browser (no dependencies, works
offline): build pages/commands visually, load existing `.a2o`/`.ini`, save
`.a2o` or `.ini`. Its packer is a port of `a2o_pack.py` and rejects exactly
what the core rejects.

Errors report the source line and reason; no partial file is written.

## Packed format v2 (file order, no padding, ≤512 bytes)

| Order | Bytes | Meaning |
|---|---:|---|
| Header | 4 | `41 32 02 pp` — ASCII `A2`, version 2, page count `pp` = 1..8 |
| Each page | 1+N+1 | name length N = 1..16, N printable bytes, command count 1..9 |
| Each command | 1+K+1+L | key length K, K key bytes, label length L = 1..16, L printable bytes |

The format DEFINES a key sequence of 1..8 keys per command; **this release
executes up to two per command** — `K=1` sends the key, `K=2` sends the two
keys sequentially (`K=0` or `K>8` is malformed; `K=3..8` is rejected as
unsupported, never silently truncated). A key byte of `0x0D` is the literal
Apple RETURN key; it is never appended implicitly.

Printable = `0x20..0x7E`; keys additionally allow the 32 control codes
`0x00..0x1F` (IIe Ctrl codes — an IIe Ctrl+<key> produces exactly these
bytes and the key path is a raw 7-bit passthrough to the K bus). `0x00`
(NUL) is legal as the FIRST key only: `key2 == 0` is the format's "no second
key" marker. Bit 7 is never set — the Apple keyboard path supplies its own
strobe. The parser must end **exactly** at the file
size; trailing junk, truncation, out-of-range counts/lengths and non-printable
bytes all reject the whole file (game commands disabled, never stale ones).

Golden example — one page `D`, key `K` labelled `Up`, exactly 12 bytes:

```
41 32 02 01 01 44 01 01 4B 02 55 70
```

`tools/a2o_pack.py::unpack` is the executable reference model; the RTL
validator is tested against the same literal bytes.

## Fixtures

- `sd_root/Assets/apple2e/common/Overlays/Dungeon.ini` → `Dungeon.a2o`
  (88 bytes; the plan's first-playable fixture, 6 commands, one page).
- `sd_root/Assets/apple2e/common/Overlays/Ultima1.ini` → `Ultima1.a2o`
  (239 bytes; 21 commands over 4 pages, ≤6 per page, includes
  `Wait / Eat = SPACE`, `Save & Quit = Q`, `Stats = Z`). Command letters
  follow the Ultima I reference card — owner to confirm the exact list.

## Hardware integration (Milestone B)

- **Data slot**: `data.json` id **4**, "Command Overlay", extension `a2o`,
  direct load to **`0x01F20000`** (512-byte write-only window; outside the
  `0x01F0xxxx` read wildcard and the `.a2k` `0x01F1xxxx` window — no bridge
  read-mux arm added). `size_maximum` 512, `parameters` 5 (bit0
  user-reloadable + bit2 nonvolatile filename cloned from the disk slot,
  same convention as `.a2k`; bit1 clear → platform-common Assets folder).
  Loading never reboots the machine or ejects media.
- **Presence/size**: the existing datatable poller in
  `apf_stream_video_top.v` now scans four entries (0–3) and latches
  `a2o_size_q` by matching slot **id 4** (not list position). `.a2k` and
  HDV polling are unchanged.
- **Loader**: `src/fpga/core/apple2e/a2o_loader.v` (registered in `apf_apple2.qsf`). Captures the host DMA
  big-endian words (file byte 0 in `[31:24]`, same convention as `.a2k`).
  Completion is anchored on the **offset-0 write** plus word count
  `>= ceil(size/4)` — a nonzero polled size alone is not proof of a
  finished transfer (same-size replacements keep the size constant).
  Two 128×32 BRAM banks ping-pong: a new transfer always targets the bank
  that is neither published nor being validated. Validation walks the
  frozen length; only a fully valid file atomically publishes the bank,
  page table (8×{start,len,count}) and command table (48×{key,off,len}).
  Reject keeps the previous profile and exposes a 3-bit reason
  (1=magic/version/pages, 2=bounds, 3=printability/key, 4=truncated,
  5=junk tail). Size 0 (eject) disables the profile immediately. The
  published profile survives guest reset; only FSM progress resets.
- **Gate B evidence**: `verilog/tb/run_tb_a2o_loader.sh` →
  `TB: A2O-LOADER PASS (nfail=0 checks=2957)` — golden 11-byte vector,
  both fixtures, max counts/strings, exactly 512/513, 18 malformed
  classes, same-size replacement, eject/reload, replacement while busy,
  reset survival, request issued during reset. Vectors regenerate with
  `tools/gen_a2o_vectors.py` (expectations derived from `a2o_pack.unpack`).
- **Rendering (Milestone D, sim-complete):** the Game panel is drawn in the
  canonical overlay (`machine/osk/virtual_keyboard_overlay.sv`, `game_page`
  branch: 2x3 command grid, header page name + `n/N`, Prev/Next/CMD row,
  SELECT highlight; header text renders over the well without a key box). The
  page text is cached by `a2o_text_cache.v` (loader byte port, one address
  cycle + one latch cycle per byte, refetch on page/profile change).
  - **Packed text interface (Quartus 17):** the cache/overlay text ports are
    *packed* vectors, not unpacked array ports (Quartus 17's Verilog parser
    rejects unpacked array module ports - Error 10773; internal unpacked
    arrays are fine). Layout: `name_b[127:0]` byte i at `[8i +: 8]`;
    `cmd_key_b[47:0]` cmd c at `[8c +: 8]`; `cmd_len_b[29:0]` at `[5c +: 5]`;
    `cmd_lbl_b[767:0]` cmd c label byte j at `[128c + 8j +: 8]` (16 label
    bytes per command slot). The overlay reads them with the matching indexed
    part-selects. The `_q17` overlay carries the same packed ports.
  - **Gate D evidence:** `verilog/tb/run_tb_a2o_render.sh` ->
    `TB: A2O-RENDER PASS (nfail=0 checks=11)` (panel geometry, present/absent
    cells, header/label/key text regions, CMD-row highlight, no-profile
    parity); `verilog/tb/run_tb_a2o_text.sh` -> `TB: A2O-TEXT PASS
    (nfail=0 checks=362)` (cache vs the real loader); transparency
    regression `verilog/verilate_osk_transparency.sh` PASS; full-top Pocket
    boot smoke `run_pocket_boot.bat build smoke` -> `SMOKE BOOT OK`
    (2026-11-27, `pb_a2o_smoke_047.log`). The overlay's game-page branch is
    a deliberate Pocket divergence from the donor (see
    `machine/osk/NOTICE.md`); `_q17` copies regenerated with
    `tools/python/gen_osk_q17.py`.
- **Still open (Milestone E, owner hardware gate):** owner Quartus compile
  (M10K/ALM/CDC/slack vs baseline), on-device load of a `.a2o` through the
  Command Overlay option, live CMD-cycle/paging/dispatch exercise, visual
  capture of the Game panel at both overlay positions and transparency
  levels, and the no-profile regression on hardware.

## Command-overlay control (Milestone C)

The CMD key and the Game page are wired through the canonical OSK controller
plus a Pocket-local game controller; the loader descriptor ports are consumed
(no longer tied off).

- **Seam (split ownership):** `machine/osk/virtual_keyboard_controller.sv`
  carries a minimal, default-off hook (see `machine/osk/NOTICE.md`); the new
  `src/fpga/core/apple2e/a2o_game_ctrl.v` owns the Game-page focus graph,
  paging and key selection. The controller stays the **sole `virtual_event`
  owner** — the game controller only requests dispatch via
  `a2o_key/a2o_press/a2o_release`, reusing `press_virtual_key`/`release_virtual_key`.
- **Mode cycle:** with a valid profile, CMD cycles
  `Keyboard -> System -> Game -> Keyboard`; each transition lands on a
  highlighted CMD target and only a fresh confirm edge after release advances
  (no double-click timeout). With **no** profile the donor 2-cycle
  `Keyboard <-> System` is preserved bit-for-bit (`a2o_valid=0`).
- **Game page:** 2 columns × 3 rows row-major (cells 0–5), then
  Prev/Next/CMD. Only present entries are reachable; a direction from CMD
  reaches the first action. Prev/Next change the *profile page* (disabled on
  a one-page profile) and stay focused while paging; the last page is
  remembered within a profile and reset to page one on replacement. Confirm
  on a command dispatches **exactly one** literal key press + release (no
  modifiers); confirm on CMD cycles back to the keyboard.
- **Option A (Start):** `Start` toggles overlay visibility but preserves the
  Game panel across close/open (`saved_game`), so hiding mid-game returns to
  the panel; CMD is the explicit return to the keyboard.
- **Wiring:** `apple2e_osk.v` instantiates `a2o_game_ctrl` and threads the
  hook; `apf_stream_video_top.v` connects `u_a2o_loader`'s `pg_idx/cmd_idx`
  read ports to the game controller and feeds `profile_valid/page_count/
  pg_count/cmd_key` to the OSK. OSK and loader share `clk_core_14318`, so the
  descriptor reads are synchronous (no extra CDC). `a2o_game_ctrl.v` is
  registered in `apf_apple2.qsf`; the controller `_q17` copy is regenerated
  with `tools/python/gen_osk_q17.py`.
- **Gate C evidence**: `verilog/tb/run_tb_a2o_game.sh` →
  `TB: A2O-GAME PASS (nfail=0 checks=29)` — no-overlay parity, mode cycling,
  single-key dispatch (one press+release), paging + last-page memory,
  Option A Start preservation, and eject. Full-top Verilator lint is clean.
  The Game panel is not yet *drawn* (Milestone D); until then game mode is
  functional but renders the keyboard page.
