# `.a2o` v2 — 9 commands/page + multi-key sequences (plan)

Status: **draft for review** (2026-11-28). Owner has approved redefining the
format. This is the design before touching packer / loader / cache / layout.

## 1. Background (current v1)

Format v1 (`tools/a2o_pack.py`, `a2o_loader.v`, 512-byte slot, no padding):

```
header   4 bytes : 41 32 01 pp        ("A2", version 1, pp = page count 1..8)
page     1+N+1   : name_len N (1..16), N printable ASCII bytes,
                   cmd_count (1..6)
command  1+1+L   : key (1 byte, 7-bit Apple code), label_len L (1..16), L bytes
```

- **One key per command** (single 7-bit byte). Keys: printable 0x20..0x7E,
  plus RETURN=0x0D, ESC=0x1B.
- **6 commands/page max**, 8 pages max.
- Text cache holds **6 slots**: `cmd_key_b[47:0]` (6×8), `cmd_len_b[29:0]`
  (6×5), `cmd_lbl_b[767:0]` (6×128).
- Controller dispatches **exactly one** literal key press + release
  (`a2o_key`/`a2o_press`).
- Layout: 2-col (3×2) or 3-col (2×3, 6 commands).

## 2. Goals (v2)

1. **9 commands/page** (3×3 grid).
2. **Multi-key sequences** in the *format* (extensibility), e.g. BASIC
   `CATALOG` + Return. **For now only the first key is sent** — the rest of
   the sequence is stored but not dispatched (single-tap behaviour preserved).
3. A **special character** in the sequence tells the framework to press
   Return/Enter (carriage return) or not.
4. Keep the 512-byte slot, no padding, deterministic parse.

## 3. Format design (v2)

```
header   4 bytes : 41 32 02 pp        ("A2", version 2, pp = page count 1..8)
page     1+N+1   : name_len N (1..16), N printable ASCII bytes,
                   cmd_count (1..9)
command  1+K+1+L : key_len K (1..8), K key bytes, label_len L (1..16), L bytes
```

### Key sequence semantics

- Each key byte is a 7-bit Apple key code (0x20..0x7E, plus 0x0D, 0x1B).
- **First byte = primary key** → the one sent today (single-tap).
- **0x0D (RETURN) as a sequence element = "press Return"** marker. Placing it
  at the end of the sequence means "send Return after the keys" (e.g.
  `CATALOG` + 0x0D). This is the "special character" the owner asked for.
- **Today:** only the first byte is dispatched; the remainder (including any
  0x0D) is parsed, validated, and stored but **not sent**. When multi-key
  dispatch is implemented later, the controller walks the sequence and sends
  each byte in order (0x0D → Return).

Example (BASIC):

```
[Basic]
CATALOG = CATALOG RETURN     ; key sequence "CATALOG" + RETURN marker
```

Packed command: `key_len=8`, keys `43 41 54 41 4C 4F 47 0D`, label `CATALOG`.
Sent today: `C` only. Sent in the future: `C A T A L O G` then Return.

### Why 0x0D in-sequence rather than a separate flag

- 0x0D *is* the Apple RETURN key code, so it reads naturally as "press Return".
- No extra flag byte per command (saves space in the 512-byte budget).
- A lone `RETURN` command is just `key_len=1, key=0x0D` (same as v1).
- The marker is unambiguous: it is a key code in the sequence, not a control
  flag. If a future use needs "literal 0x0D but no Return", that is a v3
  concern (not expected — 0x0D *is* Return).

### Max sequence length

- **K = 8** (covers `CATALOG`+Return = 8 bytes). Bump to 16 later if needed;
  the loader/cache widths are parameterisable.

## 4. Component changes

| Component | Change |
|---|---|
| `tools/a2o_pack.py` | `MAX_CMDS` 6→9; `VERSION` 1→2; command RHS parses a **key sequence** (space-separated tokens, each a printable char or `SPACE`/`RETURN`/`ESC`); emits `key_len` + K bytes; `--unpack` updated. |
| `a2o_loader.v` | Accept `version==2`; per command read `key_len` (1..8), then K key bytes (validate each), **store byte 0 as `cmd_key`**, skip bytes 1..K-1; then `label_len`+label. `pg_count` 1..9. Reject v1 (or accept both — see §5). |
| `a2o_text_cache.v` | **9 slots**: `cmd_key_b[71:0]` (9×8), `cmd_len_b[44:0]` (9×5), `cmd_lbl_b[1151:0]` (9×128). `cmd_count` 1..9. |
| `virtual_keyboard_overlay.sv` | 3×3 grid: 3 rows (y+23/y+41/y+59) × 3 cols; cells 0..8. `game_cell` 0..8. (2-col 3×3 kept as the alternate.) |
| `a2o_game_ctrl.v` | **Unchanged for now** — still dispatches the first key (`cmd_key`). Future: walk the sequence. |
| `tb_a2o_{loader,game,text,render,visual}.sv` | Update fixtures + gates for 9 slots, key-sequence parsing, 3×3 geometry. |

### Resource impact

- Text cache: 6→9 slots. `cmd_lbl_b` 768→1152 bits, `cmd_key_b` 48→72,
  `cmd_len_b` 30→45. Still small (a few M10Ks / register file).
- Loader: +1 byte read per command (key_len) + up to 7 extra key bytes;
  validator FSM grows slightly.
- Layout: 3×3 grid (already previewed via `game_3col`; zero cost in synthesis
  until adopted).
- Net: negligible ALM/M10K delta; verify in the next map.

## 5. Backward compatibility

- v1 files (single key byte) **will not parse as v2** (the key byte is
  misread as `key_len`). Options:
  1. **Bump to v2, migrate fixtures** (recommended): `Dungeon.a2o` /
     `Ultima1.a2o` re-packed as v2. Loader accepts only v2. Simplest, no
     dual-path logic.
  2. **Dual-path loader**: accept `version==1` (single key) and `version==2`
     (sequence). More logic, keeps old files working.
- Recommendation: **option 1** (bump + migrate). v1 is pre-hardware; only the
  two fixtures exist. If old files must keep working, fall back to option 2.

## 6. Open questions (for expert / owner)

1. **Max sequence length K**: 8 (covers CATALOG+Return) or 16 (headroom)?
2. **Backward compat**: bump-to-v2-and-migrate (rec.) vs dual-path loader?
3. **0x0D marker placement**: only valid as the *last* byte (a "suffix"
   Return), or allowed anywhere in the sequence? (Rec: allow anywhere = a
   Return press at that point in the sequence; simplest future dispatch.)
4. **First-key-only today**: confirm the controller sends *only* byte 0 and
   ignores the rest (rec. yes — single-tap preserved).
5. **9-slot cache width**: `cmd_lbl_b` 1152 bits — confirm it fits the target
   memory (vs. splitting labels into a smaller RAM).
6. **Grid**: 3×3 confirmed? Row y-positions y+23/y+41/y+59, cols as in the
   current 3-col preview.

## 7. Implementation order

1. Packer: v2 emit + `--unpack` (pure Python, test against fixtures).
2. Loader: v2 parse + validator (update `tb_a2o_loader`).
3. Text cache: 9 slots (update `tb_a2o_text`).
4. Layout: 3×3 grid + `game_cell` 0..8 (update `tb_a2o_render` + visual).
5. Fixtures: re-pack `Dungeon.a2o` / `Ultima1.a2o` as v2.
6. Gates: loader, text, render, game, visual, transparency, full-top smoke.
7. Quartus: A&S (interface) → fit (resource delta) → user full compile.

## 8. Out of scope (deferred)

- **Multi-key dispatch** (sending the full sequence + Return): format-ready,
  controller unchanged. Implement later as a small FSM in
  `a2o_game_ctrl.v` (walk K bytes, send each, 0x0D→Return).
- Modifier+key combos (Shift/Ctrl/Cmd + key): separate feature.
- >8 pages, >16-char labels: unchanged.
