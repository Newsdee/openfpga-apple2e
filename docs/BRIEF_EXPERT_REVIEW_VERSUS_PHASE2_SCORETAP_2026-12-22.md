# BRIEF: Expert review — Versus Phase 2: score tap + on-screen display + config channel (decisions P2-1…P2-8)

Date: 2026-12-22 · Author: coder session (Maki) · Review type: DESIGN · Status: for submission
Ground rules (same as the Phase 1c review): this review is READ-ONLY; every finding must be verified
against RTL before it is acted on; this brief is self-contained (quoted code + file:line refs, all
re-checked in-tree 2026-12-22).

## 1. Current state

Phase 1c (dual-play shared-disk boot + hold/release) is validated — all three sim regressions green:

- `WOZ=1 DP=1`: every dual-play gate PASS — G2 cross-engine 512/512 data match + observed overlap,
  G3 NOFILE code 2, G4 fwd=28/parked=0/resumed=27 (address-change metric), G5 clean park,
  G3F over-cap code 1 + fresh-valid-edge release.
- `WOZ=1` single-engine: exact green numbers (`actA=67160 actB=579997 c6xx=5533`).
- default shipping: PASS (all Phase-1c edits are `VERSUS_DUALPLAY`-gated; excluded from that build).

Committed: `0db491d` (expert-fix batch + WOZ passthrough orientation). Uncommitted pending the owner's
commit-scope decision: TB sim gates (`tb_versus_top_boot.sv` +428/−0), runner marker enforcement
(`run_tb_versus_top_boot.sh` +7/−1), plan rev 5 (§11.6).

Phase 2 adds (plan §5/§6): a per-machine PASSIVE write-capture score tap, a 4-byte capture window with
a format selector, a per-game config channel (bring-up LUT first, `.a2v` data slot second), on-screen
winner marker + numeric score, then Phase 3 game-over freeze via the existing STALL/hold path. This
brief asks for decisions P2-1…P2-8 BEFORE any implementation.

## 2. Verified grounding (file:line re-checked in-tree 2026-12-22)

### 2.1 Tap signals — available, machine domain; the §5.1 expression is implementable

`versus_core_top.v:786-787`:

```verilog
wire        a_we, b_we, a_aux, b_aux;
wire [17:0] a_addr, b_addr;
```

Driven from the machine instances (`:955-956` `.ram_addr(a_addr) ... .aux(a_aux) ... .ram_we(a_we)`;
B mirror `:988-989`). Domain: `clk_core_14318` (machine). Capture data byte: `a_di`/`b_di` (the `.D`
port, same lines) — valid on `we` cycles.

`machine/apple2.v` semantics:

- `:278` `ram_addr = (PHASE_ZERO == 1'b1) ? CPU_RAM_ADDR : {2'b00, VIDEO_ADDRESS};` → upper two bits
  are `00` on CPU cycles; `[15:0]` is the full logical address. The §5.1 compare on `[15:0]` is sound;
  there are no bank bits to qualify.
- `:280` `ram_we = machine_ce && (PHASE_ZERO == 1'b1) ? ((we & RAM_SELECT) | (we & (HRAM_WRITE_EN | ram_card_write))) : 1'b0;`
  → **`a_we` includes language-card / RAM-card writes**, not just main-RAM stores. Address+aux+format
  qualification filters these, but the expert should be aware (see §5).
- `:95` `aux` = "Write to MAIN or AUX RAM"; `aux_ctrl :408-419`: `aux = ALTZP` or
  `(STORE80 & PAGE2) | ... | (RAMWRT & we)` variants → `aux=1` selects the AUX bank (80-store / aux-ZP /
  hi-res / RAMWRT soft switches). `cfg_aux` picks the bank to tap.

### 2.2 Config channel — greenfield; the planned addresses are FREE in versus

- The versus bridge map is small: `versus_core_top.v:516-521` latches exactly three words on
  `posedge clk_74a` — `0x01F00020`→`kb_mode`, `0x01F00024`→`j2k_disable`, `0x01F00028`→`pad_mode`.
  Readback `:1343-1346`: `32'hF8xxxxxx`→`core_bridge_cmd` (the WOZ load protocol), `32'h01F02xxx`→
  `versus_status_word = {30'd0, vs_fail_74a, clear_done_74a}` (`:1341`), default 0.
- The single-machine 0x00–0x40 option map (`apf_stream_video_top.v:1638-1710`) does NOT exist in the
  versus build — `versus_core_top` is a drop-in replacement for `apf_stream_video_top`
  (`apf_top_apple2.v:380`: "SAME port map, SAME parameters").
- ⇒ **`0x01F0002C` / `0x01F00030` (plan §7.1's proposal) are unassigned in versus** — and retired in
  single-machine too (`apf_stream_video_top.v:1669-1670,1689`: "retired: ... 0x01F0002C beeper vol ...
  0x01F00030 HDV [id 15]"; "the arms 0x01F00020-24-28/2C/30 are gone; nothing external writes them").
- Host side: `sd_root_versus/Cores/Newsdee.Apple2eVersus/interact.json` (magic APF_VER_1) declares
  three variables — id 20 `list` @0x20 (Keyboard), id 21 `check` @0x24 (Joy2Key, defaultval 1,
  value 1, value_off 0), id 22 `list` @0x28 (D-pad); all `writeonly`+`persist`. The repo-wide type
  vocabulary is `"list"` and `"check"` only. Ids 23+ are free in this file.
- CDC precedent (74a → machine domain): `versus_core_top.v:409-410`
  `synch_3 #(.WIDTH(2)) s_pad_mode (.i(pad_mode), .o(pad_mode_m), .clk(clk_core_14318));` and
  `:525-528` (`j2k_disable_m` → `j2k_en_m = ~j2k_disable_m`).
- `data.json` (versus) slots: woz id1 (4 MiB, parameters 9), hdv id2 (deferload), a2k id3 @0x01F10000
  (16 B, parameters 5), a2o id4 @0x01F20000 (512 B, parameters 5), dsk id5 @0x00040000. A stage-2
  `.a2v` slot (§7.1.2) would be id 6 — deferred (no-recompile path for new games). a2k slot RTL
  precedent: `apf_stream_video_top.v:1797-1849` (byte-reversed word writes into `a2k_map`).

### 2.3 Display infrastructure — dline/dpl/mono_src confirmed; gf() is reference code (not instantiated in versus)

- Video chain (`versus_core_top.v`): SBS ping-pong line buffers, two 280-px panes A-left/B-right
  (`:1035-1081`, `ifdef VERSUS_SBS`), `base_px` mux by `disp_mode` (0=SBS, 1=Full A, 2=Full B;
  `:1181-1182`), then:

```verilog
wire       mono_src = diag_zone ? diag_sq : base_px;                  // :1183 (diag build)
wire [23:0] mono_rgb = mono_src ? 24'hFFFFFF : 24'h000000;            // :1188
wire [23:0] apf_rgb  = vs_fail_74a ? {24{fail_flash_cnt[23]}} : mono_rgb;  // :1192
```

  → `apf_stream_video #(.DEC2X(0))` (`:1194`). **A score display inserts as a new layer in the
  `mono_src` mux.**
- Diagnostic overlay v2 (`:1086-1180`): `dline` line counter (vbl-anchored, `:1100-1106`) + `dpl`
  pane-local pixel counter (`:1153`: `sbs_widx < 280 ? sbs_widx : sbs_widx - 280`); 8-px indicator
  squares drawn in BOTH panes at pane-local columns c0..c7 (`:1156-1163`); rows `drow1`
  (lines 1-8: VIEW×3 / SEL×2 / J2K×2) and `drow2` (lines 10-17: PAD×3 / INJA / INJB / KA / KB / ACKB);
  `diag_zone = (drow1 || drow2) && (dpl < 9'd84)` (`:1180`). This is §5.4's "existing square overlay"
  — the winner-marker candidate.
- `gf()` 5×7 font: `woz_status_overlay.v:107-142` (+`hexg` `:167-172`), glyph-cell mechanics
  `ch = px/6; rem; ccol` (`:309-329`, 6-px pitch); duplicated at `sdram_status_overlay.v:197`.
  **Neither overlay is instantiated in versus** ("floppy sound + status overlay: not in Versus (taps
  open)", `versus_core_top.v:1359`) — `gf()`/cell mechanics are reference code to COPY into the score
  display, not a live instance to rewire.
- Plan §5.4's "dline/dpl/mono_src path": all three confirmed in `versus_core_top.v` (`dline :1100`,
  `dpl :1153`, `diag_zone :1180`, `mono_src :1183-1190`). The plan's gf() refs
  (`woz_status_overlay.v:107` / `sdram_status_overlay.v:197`) are exact.

### 2.4 Phase 3 reuse hooks (context only — not decided here)

- The hold/STALL path exists and is validated: `safe_a/safe_b` (`:1739-1740`), `st_a_r/st_b_r`
  (`:1733`), `hold_a/hold_b` gated under `VERSUS_WOZ && VERSUS_DUALPLAY` with a `1'b0` backstop
  (`:873-882`). A freeze ORs into the same STALL; video + scheduler stay alive (machine_ce domain);
  auto-clear on `stor_new_load_m` follows the hold-FSM precedent (`:1756-1760`).
- TB: the `progA/progB` address-change counters (uncommitted `tb_versus_top_boot.sv`) prove "CPU held"
  non-vacuously (fwd>0 / parked==0 / resumed>0) — reuse for freeze gates. Lesson recorded: RAM-write
  counters are blind to read-only loops.

## 3. Proposed design (for review — NOTHING implemented yet)

### 3.1 Config channel, bring-up stage (§7.1.1)

Two new write-only + persist bridge words latched on 74a in `versus_core_top` (pattern `:516-521`):

- **Game Profile @ 0x01F0002C** — interact id 23, `"list"`: value 0 = Off; 1..N = known-game LUT index.
- **Match Reset @ 0x01F00030** — interact id 24; momentary semantics per P2-1b.

RTL LUT (parameterized `case`): profile → `{score_addr[15:0], score_aux, format[1:0], gameover_val[7:0]}`.
CDC: `synch_3` per field to the machine domain (precedent `:409-410`) — strategy per P2-2.
Clears: Match Reset pulse and `stor_new_load_m` (disk swap) clear the capture regs + freeze latches
(Phase 3).

### 3.2 Tap + capture (per machine, machine domain)

```verilog
wire tap_a = a_we && !a_we_d && (a_aux == cfg_aux_m) && (a_addr[15:0] == cfg_addr_m);
```

(§5.1 as written; B mirrored.) On a tap at `cfg_addr+k`: `cap[k] <= a_di`. Format selector (2 bits),
decode timing per P2-3: 0 = unsigned LE (4 bytes → 32-bit), 1 = unsigned BE, 2 = packed BCD
(4 bytes → 8 digits), 3 = ASCII digits. Per-machine score value regs (32-bit + digit decode), cleared
on Match Reset / `stor_new_load_m`. Cost: ~32 FF capture per side + ~40 FF decode/state (plan §5.2
estimated ~32 FF/side for capture only).

### 3.3 Display (§5.4 order: winner marker first, numeric score second)

- Winner marker: reuse the diag-square infrastructure — a per-pane winner square (new column, or
  repurposed indicator; placement per P2-4).
- Numeric score: glyph row — copy the `gf()`/cell mechanics from `woz_status_overlay.v:309-329` into
  a new score-display block; digit → `gf(code)` → pixel; composite into the `mono_src` mux:
  `mono_src = diag_zone ? diag_sq : (score_zone ? score_px : base_px)` (gated; define off ⇒ shipping
  path bit-identical).
- Placement budget: SBS pane 280 px; diag zone currently `dpl < 84` with rows 1-17 / columns c0-c7
  occupied — new row/column per P2-4.

### 3.4 Gating / shipping identity

All Phase-2 RTL under a define (P2-5). The default + WOZ-only + DP regression trio must stay green /
byte-identical when the feature is off (same discipline as Phase 1c).

## 4. Decisions needed

**P2-1a — Register/id allocation.** (a) §7.1 as written: Game Profile @0x01F0002C id 23 + Match Reset
@0x01F00030 id 24 (addresses verified unassigned in versus; retired in single-machine). (b) fresh
contiguous slots after 0x28 (e.g. 0x01F00034/0x38, ids 23/24) to avoid any confusion with the
single-machine retired ids. Recommendation: **(a)** — §7.1 was already approved, and the versus and
single-machine interact.json files are separate cores (no cross-core id collision); versus currently
uses 3 of the ≤16-variable budget, so ids 23/24 fit comfortably.

**P2-1b — Match Reset semantics.** The repo vocabulary is list/check only. Proposal: `"check"`,
writeonly+persist, defaultval 0; RTL treats a 0→1 write as a momentary pulse (host writes 1, may write
0 after). Confirm against Pocket host behavior whether a check can express a momentary action, or
whether RTL should pulse on ANY write.

**P2-2 — CDC for the cfg fields.** (a) Quasi-static: `synch_3` per bit, no handshake — profile changes
only between matches; worst case a mid-compare glitch needs a profile change simultaneous with a score
write (harmless: a missed/extra tap is corrected by the next write + Match Reset). (b) Config-update
strobe: 74a asserts a synchronized "cfg valid" pulse; the machine domain samples addr/aux/format into
local regs on the pulse (glitch-free). Recommendation: **(b)** is cheap and removes the argument; (a)
matches the existing pad_mode precedent. Expert's call.

**P2-3 — Decode timing.** (a) Decode at capture: store decoded digits/value on each tap (display is a
pure glyph row; BCD/ASCII nibble unpack runs on the tap edge). (b) Decode at display: store the raw
4 bytes (minimal tap logic; display decodes every frame). Recommendation: **(a)** — decode once per
write.

**P2-4 — Display vehicle + placement.** (a) Extend diag overlay v2 in place: winner square in a new
column (c8/c9 if the zone budget allows — currently `dpl < 84` ≈ 10 columns) + score glyph row as
`drow3` (lines 19-26) pane-local. (b) A new standalone score-overlay module instantiated in
`versus_core_top` (cleaner separation; more plumbing). (c) Split: winner marker in the existing square
rows, score glyphs in a new row. Constraints: SBS pane 280 px; rows 1-17 / columns c0-c7 occupied in
diag builds; must not collide in any `disp_mode`; shipping (define off) bit-identical. Recommendation:
**(a) or (c)** — reuse the proven dline/dpl/pane-local machinery.

**P2-5 — Define gating.** (a) New `VERSUS_SCORE` (explicit; composes with WOZ/DUALPLAY/SBS). (b)
Reuse `VERSUS_DUALPLAY`. (c) `VERSUS_WOZ` (wrong dependency — the tap needs no WOZ). Recommendation:
**(a)** — the tap is passive and WOZ-independent; the display needs only the video chain (present in
all builds); a dedicated define keeps the regression matrix clean (off ⇒ byte-identical in all three).

**P2-6 — Bring-up LUT contents.** Which games first? Verified score addresses are needed (or a
synthetic fixture). Proposal: one user-named real title + one synthetic TB fixture (P2-7); the LUT is
a parameterized `case`, so adding games is cheap. Owner to supply title/address, or expert to suggest
known titles (scores commonly live in page-0 / $0200-$03FF or the hi-res page 1).

**P2-7 — TB strategy.** Options: (i) a purpose-built WOZ test image running a small program that
writes score-like bytes (LE/BCD/ASCII variants) at `cfg_addr` — most realistic, exercises boot+play+tap;
(ii) direct SRAM-model pokes + bridge config writes in `tb_versus_top_boot` — NOTE: this alone CANNOT
validate the tap, because the tap qualifies on the CPU's `ram_we` cycles (a model poke never fires it);
(iii) hybrid: a config/LUT/CDC unit TB (bridge writes → machine-domain cfg fields) + an integration
gate in `tb_versus_top_boot` using (i). Recommendation: **(iii)**. Phase-3 freeze gates reuse
progA/progB.

**P2-8 — Scope split.** (a) 2a = config channel + tap + capture + unit/integration TB (no display) →
2b = winner marker + score glyphs → 3 = freeze. (b) 2a+2b together, then 3. (c) all at once.
Recommendation: **(a)** — 2a is independently verifiable in sim (tap counts observable via TB
hierarchical peek or an optional status readback), keeps each review cycle small, and display (2b) is
the part that needs eyeball/hardware validation.

## 5. Minor items (awareness, not decisions)

- `a_we` includes `HRAM_WRITE_EN`/`ram_card_write` (`apple2.v:280`): language-card / RAM-card writes
  share the tap's observation point. Address+aux+format qualification makes false positives unlikely;
  an LC write to the score address would be captured (arguably correct — it IS a write to that logical
  address).
- `ram_addr[17:16] = 00` on CPU cycles (`apple2.v:278`) — no bank qualification needed; `aux` covers
  MAIN/AUX selection.
- The diag zone is crowded (rows 1-17, columns c0-c7, `dpl < 84`): score-row placement must not
  collide; the pane-local column derivation used for squares can be reused for glyphs.
- `versus_status_word` (`{vs_fail_74a, clear_done_74a}` @0x01F02xxx) could optionally expose captured
  score bytes for host debugging — not required; keep the word stable unless decided otherwise.
- The a2o slot (id 4) is declared in the versus data.json even though the a2o ports are unused
  (`versus_core_top.v:365-366`) — unused declared slots are tolerated; a stage-2 `.a2v` slot follows
  suit.
- persist+writeonly is the established pattern for config words (ids 20-22); Game Profile / Match Reset
  should follow (profile survives reboots).
- The uncommitted Phase-1c work (TB gates +428, runner marker +7/−1, plan rev 5) should be committed
  before Phase-2 edits stack on top (owner scope decision pending) — keep validated Phase-1c artifacts
  separate from new work.

## 6. Reference (verified signal paths, 2026-12-22)

- Tap: `versus_core_top.v:786-787, 955-956, 988-989`; `apple2.v:92, 95, 278, 280, 282, 408-419`.
- Config/CDC: `versus_core_top.v:501-521` (74a latches), `:409-410` (synch_3 pad_mode precedent),
  `:525-528` (j2k_disable_m), `:1341-1346` (status word + readback casex); `apf/common.v` (synch_3).
- Bridge/cmd (WOZ protocol, unchanged by Phase 2): `core_bridge_cmd.v` (608 lines; host_4/host_20
  `:134-137`, ST_* `:170-175`, target side `:181-198`, param decode `:274-314`, target_24 `:549`).
- Display: `versus_core_top.v:1035-1081` (SBS buffers), `:1086-1180` (diag overlay v2),
  `:1181-1192` (base_px/mono_src/mono_rgb/apf_rgb), `:1194` (apf_stream_video);
  `woz_status_overlay.v:76-91, 107-142, 167-172, 309-329`; `sdram_status_overlay.v:197`.
- Host side: `sd_root_versus/Cores/Newsdee.Apple2eVersus/interact.json` (ids 20/21/22), `data.json`
  (slots id 1-5); single-machine map `apf_stream_video_top.v:1638-1710, 1689`; a2k slot RTL
  `apf_stream_video_top.v:1797-1849`; drop-in replacement note `apf_top_apple2.v:380`.
- Phase 1c hooks: `versus_core_top.v:873-882` (hold gating), `:1733-1776` (hold FSM), `:1756-1760`
  (new_load auto-clear); `tb_versus_top_boot.sv` progA/progB (uncommitted).