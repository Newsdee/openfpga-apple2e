# .a2o command overlays (Pocket) — author & player guide

A `.a2o` file gives the on-screen keyboard a game-specific **CMD page**:
named actions that type literal Apple II keys. It is independent of
`.a2k` joy2key profiles — both can be active at once.

Two packed formats ship together:

- **v2** (the legacy format, byte-identical output preserved): 1..2 keys per
  command, 512-byte packed maximum.
- **v3** (M3/M4, 2026-12): the same record layout with version byte `03`,
  0..8 keys per command — 3..8 are **paced dispatch sequences**, K=0 is a
  **display-only** reference cell — the full 2048-byte slot capacity, and
  quoted literals in the author syntax. NUL is legal at any key position.

## Player workflow

1. Put the profile in `Assets/apple2e/common/Overlays/` (spares ship there:
   `Dungeon.a2o`, `Ultima1.a2o`, `UltimaMulti.a2o`, `Wizardry1.a2o`,
   `Wizardry1v3.a2o`).
2. Load it through the core's **Command Overlay** media option (data slot,
   direct load — no reboot, no media eject).
3. In game, open the keyboard and reach the **Game** page: highlight **CMD**
   and tap confirm twice with a release between taps (Keyboard → System →
   Game), or use **SELECT** for direct quick-switching between the three
   panels. Pick an action, confirm once, return to the game.
4. What Confirm does, per cell type:
   - **one key**: exactly one key press + release;
   - **two keys**: both keys in sequence (key1, an imperceptible gap, then
     key2 held ~10 ms and released) — the v2 timing, unchanged;
   - **3..8 keys (v3)**: a **paced sequence** — one proven press/release
     pair per character with a ~20 ms gap, the guest's keyboard handshake
     acknowledging each key before the next goes down. One Confirm runs one
     sequence; nothing is ever appended (no implicit RETURN), case is never
     converted, and repeated characters go through as individual pairs;
   - **display-only (v3, K=0)**: focusable reference text — Confirm does
     nothing (no key, release, command, repeat or panel change).
5. If the machine does not consume a key in time (~250 ms per dispatch
   phase), the sequence **aborts**: the suffix is dropped, any held key is
   released, and the focused cell's border **blinks for ~1 s** so the abort
   is visible. There is no retry and no faked acknowledgement. Closing the
   panel, resetting, ejecting, replacing the profile or an invalid cache
   cancels a running sequence safely (held key released, no replay).
6. Without a valid overlay loaded, CMD behaves exactly as before (System
   page only; SELECT is the legacy transparency cycle).

Navigation (d-pad) and Confirm are ignored while a paced sequence runs, so
input cannot interleave with it.

## Author syntax

Plain text, one page per `[Header]`, one command per `Label = keys` line:

```ini
[Town]
Leave = RETURN

[Spells]
Dios heal = "DIOS"
Dumapic map = "DUMAPIC"

[Casting]
Dios + submit = "DIOS" RETURN

[Help]
Reference line =
```

- Blank lines and whole-line `#` comments are ignored; a `;` is an ordinary
  key character.
- Split is at the **first** `=`; surrounding whitespace is trimmed; label
  and key case are preserved. Different labels may send the same key.
- **Key tokens** (whitespace-separated): one printable ASCII character
  (case matters: `k` ≠ `K`), a named key `SPACE` / `RETURN` / `ESC`, or a
  **Ctrl code in caret notation** `^A`-`^Z` / `^@` (e.g. `^C` = Ctrl+C =
  `0x03`; the IIe numbers row doubles as QWERTYUIOP under Ctrl, so
  `Ctrl+1` = `^Q`).
- **Quoted literals** `"..."`: a run of printable ASCII typed as individual
  keys with spaces, case and punctuation preserved. `"GOTO "` keeps its
  trailing space; `"RETURN"` types six letters while the bare `RETURN`
  token sends one `0x0D`; named/caret rules never apply inside quotes.
  Literals mix freely with tokens: `"LIST" RETURN` is five keys.
- **Escaping**: `\"` and `\\` are the only escapes, valid inside *and*
  outside quotes (the quote / backslash character keys — a bare `"` would
  start a literal). Any other backslash sequence inside a literal is an
  unknown-escape error; an unterminated literal is an error.
- **Limits count DECODED key bytes, not source characters**: `"ABRACADA"`
  is one token but eight keys.
- **v2 rules**: 1..2 keys per command; `^@` (NUL) may be the first key only
  (`key2 == 0` is the format's "no second key" marker); 512 bytes packed
  maximum.
- **v3 rules (`--v3`)**: 0..8 keys — 3..8 are paced sequences and an
  explicitly **empty right-hand side** (`Label =`) is a display-only cell;
  NUL is legal at any position (K classifies, ASCII zero never marks
  "empty"); 2048 bytes maximum (the slot capacity; the largest legal
  structure is 2020 bytes).
- Page names and labels: 1..16 printable ASCII chars; 1..8 pages, 1..12
  commands per page. Everything is rejected, never truncated.

Pack with the MSYS2 UCRT64 python (stdlib only):

```bash
/c/msys64/ucrt64/bin/python.exe tools/a2o_pack.py MyGame.ini             # -> MyGame.a2o (v2)
/c/msys64/ucrt64/bin/python.exe tools/a2o_pack.py --v3 MyGame.ini        # -> v3 file
/c/msys64/ucrt64/bin/python.exe tools/a2o_pack.py --unpack MyGame.a2o    # inspect/verify
/c/msys64/ucrt64/bin/python.exe tools/test_a2o_pack.py                   # format gate tests
```

`--v2` (the default) and `--v3` are mutually exclusive and the output
version is **never switched silently**: a v2 pack that needs a v3 feature
(more than two keys, an empty RHS) is rejected with a pointer to `--v3`.
Errors report the source line and reason; no partial file is written.

## Editor — `tools/a2o_editor.html`

No python? Open the editor in a browser (no dependencies, works offline).
It is a port of `a2o_pack.py` — the pack/unpack/author-text rules are kept
message-for-message, and Python↔JS **byte parity** was verified on a shared
corpus (accept/reject plus identical packed bytes). The editor saves v3
only: the shipped v3 fixture re-exports byte-identically, while v2
fixtures import and re-export as v3.

- **Format**: the editor always creates and saves **v3** (2048-byte
  capacity) - the sequence and display-only action types are always
  available. v2 `.a2o`/`.ini` files load fine and save as v3; the CLI
  packer keeps both formats (`--v2`/`--v3`) for the shipped v2 fixtures
  and old cores. The hex/size panel shows the live byte count against
  the v3 limit.
- **Per-command action type**: `tap` (the legacy one/two key cells + multi
  checkbox), `sequence` (3..8 keys typed as `.ini` tokens or quoted
  literals in a live-parsed field, with a per-command key-count chip), or
  `display-only` (v3 K=0 cell; exports as an explicitly empty RHS).
- Keys can be assigned by clicking the key grid, typing on the physical
  keyboard (Ctrl+letter = the IIe Ctrl code, Ctrl+@ = NUL in a v3
  sequence), the custom box, or the sequence field; DEL/BACKSPACE clears
  (tap) or pops the last key (sequence). Mode switches keep the data, so a
  round trip never loses keys.
- Save `.a2o` or `.ini`; load either back. The `.ini` export carries the
  format version and the right `--v3` pack hint; a quote character key
  exports as `\"`.
- The on-screen preview mirrors the Game page geometry, including the
  subdued display-only cell and the sequence key-count badge. It is also a selection surface: clicking a cell selects that command (its row below highlights and scrolls into view), and the band's PREV / NEXT buttons switch pages (BACK is a device mirror only).

## Packed format (v2 and v3)

File order, no padding; the stream must end exactly at the file size.

| Order | Bytes | Meaning |
|---|---:|---|
| Header | 4 | `41 32 vv pp` — ASCII `A2`, version `vv` = 2 or 3, page count `pp` = 1..8 |
| Each page | 1+N+1 | name length N = 1..16, N printable bytes, command count 1..12 |
| Each command | 1+K+1+L | key length K, K key bytes, label length L = 1..16, L printable bytes |

Printable = `0x20..0x7E`; keys additionally allow the 32 control codes
`0x00..0x1F` (IIe Ctrl codes — an IIe Ctrl+<key> produces exactly these
bytes and the key path is a raw 7-bit passthrough to the K bus). Bit 7 is
never set — the Apple keyboard path supplies its own strobe.

Version-conditional rules (the RTL loader and the reference model enforce
the same set):

| Rule | v2 | v3 |
|---|---|---|
| key length K | 1..2 (0 malformed, 3..8 UNSUPPORTED) | 0..8 (0 = display-only, 3..8 = paced sequence) |
| NUL key byte | first key only (key2 == 0 = "no second key") | any position (K classifies) |
| packed size | ≤ 512 bytes | ≤ 2048 bytes (slot capacity; max legal structure 2020) |

Golden example — one page `D`, key `K` labelled `Up`, exactly 12 bytes
(version byte `02` for v2, `03` for the v3 twin):

```
41 32 02 01 01 44 01 01 4B 02 55 70
```

A key byte of `0x0D` is the literal Apple RETURN key; it is never appended
implicitly. `tools/a2o_pack.py::unpack` is the executable reference model;
the RTL validator is tested against the same literal bytes.

## Fixtures

- `sd_root/Assets/apple2e/common/Overlays/Dungeon.a2o` — 88 bytes, v2,
  1 page, 6 single-key commands (the plan's first-playable fixture).
- `Ultima1.a2o` — 504 bytes, v2, 5 pages, two-key commands. Command
  letters follow the Ultima I reference card — owner to confirm the exact
  list. (The `ultima1.hex` RTL vector is a frozen 239-byte 4-page profile;
  the shipped asset was rebased on main without regenerating it — see the
  generator's freeze comment.)
- `UltimaMulti.a2o` — 504 bytes, v2, 5 pages.
- `Wizardry1.a2o` — 511 bytes, v2, 5 pages (Town / Dungeon / Combat /
  Training / Spells L1). **Pre-existing drift, do not "fix"**: the shipped
  `Wizardry1.ini` labels were edited after the `.a2o` was packed (both
  files last changed together in `d4abd00`); repacking the current `.ini`
  now yields 525 bytes — over the v2 limit — under the old and the new
  packer alike. The `.a2o` is the shipped artifact; re-authoring the `.ini`
  against it is an owner decision.
- `Wizardry1v3.a2o` — 886 bytes, **v3**, 6 pages (Town / Dungeon / Combat /
  Spells Level 1 / Casting / Help). The Wizardry-style v3 example: quoted
  literals type exact spell names (`"DIOS"`, `"DUMAPIC"`), the Casting page
  pairs each spell with the named RETURN key (`"DUMAPIC" RETURN` is the
  8-key case), and the Help page is display-only reference cells. Pack with
  `--v3` (the `.ini` header says so). The `.a2o` carries an owner content
  edit (854 -> 886 bytes) that the `.ini` does NOT reflect - the `.a2o` is
  the shipped artifact (same drift precedent as Wizardry1 above).
- `Numpad.a2o` — 62 bytes, **v3**, 1 page, 12 single-tap commands
  (row-major `7 8 9 / 4 5 6 / 1 2 3 / 0 . ENT`; ENT types RETURN 0x0D).
  **Recommended default starter**: a ready-to-use numeric keypad for the
  many games that need number input - load it and go, no authoring needed.
  `Numpad.ini` + the editor's "Load Numpad sample" button mirror this
  profile (the embedded sample packs byte-identically to the `.a2o`).

## Hardware integration

- **Data slot**: `data.json` id **4**, "Command Overlay", extension `a2o`,
  direct load to **`0x01F20000`** — a **2048-byte** write-only window since
  M2 (decode `[31:11] == 21'h03E40`, word index `[10:2]` 9-bit; outside
  the `0x01F0xxxx` read wildcard and the `.a2k` `0x01F1xxxx` window).
  `size_maximum` 2048, `parameters` 5 (bit0 user-reloadable + bit2
  nonvolatile filename cloned from the disk slot; bit1 clear →
  platform-common Assets folder). Loading never reboots the machine or
  ejects media.
- **Loader** (`src/fpga/core/apple2e/a2o_loader.v`, registered in
  `apf_apple2.qsf`): captures the host DMA big-endian words (file byte 0 in
  `[31:24]`). Completion is anchored on the **offset-0 write** plus word
  count `>= ceil(size/4)` — a nonzero polled size alone is not proof of a
  finished transfer. Two 512×32 BRAM banks ping-pong (a new transfer always
  targets the bank that is neither published nor being validated);
  validation walks the frozen length; only a fully valid file atomically
  publishes the bank, page table (8×{start,len,count}) and command table
  (48×{key,off,len}). Version-conditional rules (table above) are checked
  during the walk: v2 >512 and any >2048 reject `RJ_SIZE`; v2 K=3..8
  rejects `RJ_UNSUPPORTED`; trailing bytes reject `RJ_JUNK` (capacity is
  not permission). Reject keeps the previous profile and exposes a 3-bit
  reason (1=magic/version/pages, 2=bounds, 3=printability/key,
  4=truncated, 5=junk tail). Size 0 (eject) disables the profile
  immediately. The published profile survives guest reset; only FSM
  progress resets.
- **Text cache** (`a2o_text_cache.v`): bounded **current-page** cache fed
  by the loader byte port (one address cycle + one latch cycle per byte,
  refetch on page/profile change). Since M4b each cell stores its **full
  key sequence** (12 cells × 8 keys) plus the per-cell key length — the
  justification vs on-demand byte-port fetch: on-demand needs a byte-port
  arbiter + fetch-wait states + stale-identity logic to save ~576 FF; the
  bounded cache reuses the walker's already-general K walk and has no
  stale-fetch path. Packed text ports (Quartus 17 rejects unpacked array
  ports — Error 10773): `name_b[127:0]`, `cmd_key_b[71:0]` (first keys),
  `cmd_key2_b[71:0]`, `cmd_klen_b[35:0]` (9×4), `cmd_keyseq_b[575:0]`
  (9×8 full sequences), `cmd_len_b`, `cmd_lbl_b` — layouts per the port
  declarations in the file.
- **Game controller** (`a2o_game_ctrl.v`): owns the Game-page focus graph,
  paging and key selection; the OSK controller
  (`machine/osk/virtual_keyboard_controller.sv`) stays the **sole
  `virtual_event` owner** — the game controller only requests dispatch via
  `a2o_key/a2o_press/a2o_release`. Mode cycle with a valid profile:
  `Keyboard -> System -> Game -> Keyboard`, each transition landing on a
  highlighted CMD target and only a fresh confirm edge after release
  advancing; SELECT quick-switches between the panels (M1). No profile →
  the donor 2-cycle `Keyboard <-> System` is preserved bit-for-bit.
  Confirm on a command dispatches per the cell type above; the M4c paced
  FSM proves delivery per key (press → guest `kbd_key_ready` accepted →
  guest `reads` strobe consumed it → release → ~20 ms gap), with bounded
  ~250 ms phase timeouts, the visible `game_abort` indication, and cancel
  safety on close/reset/eject/replacement/invalid cache. The v2 two-key
  timing (20 ms gap + 10 ms hold) is unchanged and still tested.
- **OSK wiring** (M4d): `apple2e_osk.v` threads the keyboard instance's
  `kbd_key_ready` (K[7], the latched-press strobe) and `reads` (the
  `$C010`-class guest acknowledge) into the game controller; the overlay
  draws the Game page (4×3 grid, header, PREV/BACK/NEXT top band) with the
  M3 display-only styling (subdued flat bg/border, contrasting text, no
  key badge), the badge rule (klen == 1 shows the key badge, klen >= 2
  label only), and the M4d **abort blink** (focused cell border ring,
  ~1 s at ~3.4 Hz on `game_abort`).
- The `_q17` overlay/controller copies are regenerated with
  `tools/python/gen_osk_q17.py` (never hand-edited); `machine/osk/NOTICE.md`
  and `src/fpga/core/apple2e/NOTICE.md` record the divergences.
- **Gate evidence** (M4e full sweep, 2026-12-19/20, all PASS):
  `run_tb_a2o_loader.sh` 4139 checks (golden, fixtures, max counts/strings,
  511/512/513, malformed classes, replacement/eject/reset, 2048 capacity,
  v3 accepts K=0..8 incl. the 8-key walk, v3 rejects);
  `run_tb_a2o_text.sh` 2264 (cache vs the real loader, full-sequence
  storage incl. v3klen3/v3seq8); `run_tb_a2o_game.sh` 197 (parity, mode
  cycling, single/two-key dispatch, paging, Start preservation, eject,
  SELECT quick-switch, paced sequences T24-T28: order, gaps, handshake,
  timeouts, abort, cancel); `run_tb_a2o_render.sh` 34 (geometry, cells,
  header/label/key regions, display-only styling, abort blink);
  `run_tb_a2o_visual.sh` 26 (pixel dumps); `run_tb_a2o_integration.sh` 56
  (loader+cache+game+controller end-to-end incl. the A4 paced walk);
  `tb_wrapper_kbd` PASS; transparency PASS; `tb_osk_ctrl` PASS;
  q17 parity OK; datatable scan OK. Vectors regenerate with
  `tools/gen_a2o_vectors.py`; format gates with `tools/test_a2o_pack.py`
  (97 checks: v2 byte-identity, v3 packer, quoted literals, escapes,
  boundaries, shipped-fixture validity).
- **Still open (owner hardware gate):** owner Quartus compile (M10K/ALM/
  CDC/slack/warning deltas vs baseline), on-device load of a `.a2o`
  through the Command Overlay option, live CMD-cycle/paging/dispatch
  exercise (incl. a v3 paced sequence and an abort), visual capture of the
  Game panel at both overlay positions and transparency levels, and the
  no-profile regression on hardware.

## v3 milestone record (2026-12-19/20)

- **M1** SELECT quick-switching (Keyboard ↔ System ↔ Game, independent kbd
  cursor memory, release-before-retrigger; donor parity without a profile).
- **M2** 2048-byte storage (window/bank/width audit, `RJ_SIZE` now
  reachable, data.json 2048).
- **M3** format v3 (version-conditional rules, K=0..2 accept with K=3..8
  deferred, NUL-anywhere, display-only cells + inverted focus palette,
  klen classifier).
- **M4a** loader accept of v3 K=3..8 (walk consumes all K key bytes;
  descriptor keeps the first two; v2 keeps RJ_UNSUPPORTED).
- **M4b** cache stores the full 12×8 key sequences + walker key index
  (+576 FF, justified above).
- **M4c** game_ctrl paced dispatch FSM (handshake-gated, bounded timeouts,
  visible abort, cancel safety; v2 timing verbatim).
- **M4d** osk wiring (`kbd_key_ready`/`kbd_reads`) + overlay abort blink +
  q17 regeneration.
- **M4e** fixtures (v3klen3/v3seq8) + full gate sweep.
- **M5** 12-command pages + Game page redesign (2026-12-20): MAX_CMDS 9->12
  (v2+v3), a 4x3 command grid, PREV/BACK/NEXT in a top band, and CMD as a
  focusable cell; loader/cache/ctrl/overlay widths + geometry, game_ctrl
  ring rewrite, editor + Python-JS parity, full TB gate sweep. Hardware
  re-test pending (owner Quartus compile).

Spec: `docs/PROMPT_A2O_V3_2026-12-19.md` (main worktree, gitignored);
session handover: `E:/MiSTer/Apple-II_FPGAdev/HANDOFF_a2o_v3_2026-12-19.md`
(workspace root).
