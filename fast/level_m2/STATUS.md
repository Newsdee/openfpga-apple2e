# level_m2 status — COMPLETE 2026-12-06 (hardware smoke OK)

Reduced "barebones" Pocket build: motherboard + 64K RAM + Disk II/WOZ,
targeting ~5.2K ALMs. Base is a **clean `main` checkout** (owner decision:
"clean checkout, keep it simple"), NOT the dirty working tree.

## Location

- Worktree: `apple2e-pocket-levelm2` (branch `level_m2`, clean `main` @ `80a06af`).
- The dirty `apple2e-pocket` main tree is **untouched**.
- All level_m2 additions live under `fast/level_m2/` + `sd_root/Cores/Newsdee.Apple2eBareBone/`.

## Scope (PLAN v3.2)

Keep the **keyboard path** (USB HID → `hid_to_ps2` → `virtual_keyboard_controller`
→ `keyboard`) and `joy_to_key` — the core must be operable. Remove only the
**OSK on-screen video overlay** (the heavy part) + `a2o_loader` + `hdv_seek_sound`
+ `hdd`. Everything else (machine, RAM, video pipeline, WOZ/Disk II, SDRAM
transport, floppy sound, speaker, savestates, PDL, debug_key, bridge, PLLs) is
kept unchanged.

## Done

- [x] Worktree + `fast/level_m2/` structure.
- [x] **Source snapshot** (`capture_snapshot.sh` → `source_snapshot.txt`): branch/HEAD/
      status + SHA-256 of the integration top, QSF/QIP/SDC, retained ROM closure
      (apple2e.hex, ram_zero_64k.hex, video2.hex, build_id.mif), shipping manifests.
- [x] **Plan updated** (`docs/PLAN_level_m2_impl.md`): v3.1 (clean-checkout base) +
      v3.2 (scope change: keep keyboard + joy2key, remove only the OSK video).
- [x] **OSK structure mapped**: keyboard path (light, kept) vs. video overlay
      (`virtual_keyboard_overlay` + `apple2_font_rom` + `a2o_game_ctrl` +
      `a2o_text_cache`, heavy, dropped).
- [x] **Boundary audit** (`boundary_audit.md`): tie-off/preserve table for the
      machine/audio/video/SDRAM boundaries + the new `apple2e_kbd` design.
- [x] **Tie-off safety verified**: `mb_irq_n`/`mb_nmi_n` driven only by the
      MOCKINGBOARD; `cpu_wait_hdd` driven only by the HDD.
- [x] **`apple2e_kbd.v`** (add-only, 336 lines): the OSK keyboard path with the
      video overlay removed. **Verilator lint PASS** (`-DJOY_TO_KEY=1`, deps
      `hid_to_ps2.sv` + `virtual_keyboard_controller.sv` + `keyboard.v` + `rom.v`).
      a2o/game inputs tied to 0 (with `a2o_valid=0`, `game_page` stays 0 → the
      a2o/game logic is inert — verified at `virtual_keyboard_controller.sv:402`).
- [x] **`stream_video_core_top.v`** copied from `apf_stream_video_top.v` (3473 lines);
      **edit 1 applied**: `apple2e_osk` instance swapped for `apple2e_kbd` (reduced
      port list — no video/a2o ports; keeps K/akd/reads/open_apple/closed_apple/
      command_reset/joy_key_code/joy_key_press).
- [x] **All remaining top edits applied** (2026-12-06; derivative now 3254 lines,
      uniformly CRLF like the base):
  - [x] `a2o_loader u_a2o_loader` + all `a2o_*` machine-domain nets removed
        (74a datatable scan left untouched — its id==2/id==4 latches can never
        fire without declared slots).
  - [x] `hdv_seek_sound u_hdv_seek_sound` removed; `hdv_sample = 16'sd0`.
  - [x] `hdd u_hdd` removed; `hdv_bridge u_hdv_bridge` removed (missed by the
        original checklist — it is the 0x0180/0184 issuer); bridge outputs
        re-declared as inert constants feeding `ssh_snap_src`, `hd_dbg_74`,
        and the 0x01F01xxx host read-back.
  - [x] `MOCKINGBOARD mb_4` removed (PLAN §1 remove row; the STATUS scope
        sentence omitted it — boundary_audit table governs). Slot-4/7 PD-mux
        terms DELETED (`m_pd_mux` = slot 6 else `8'h00`); `u_mb_opt_sync`,
        `u_hdv_protect_sync`, `u_bridge_err_sync`, `u_hdd_wait_sync` deleted.
  - [x] `ovl.rgb_in` re-pointed `osk_rgb24` → `sel_rgb`; `apfv.rgb_in` stays
        `ovl_rgb` (status overlay kept in-circuit, chain shape unchanged).
  - [x] Tie-offs: machine `.CPU_WAIT(1'b0)`, `.IRQ_n(1'b1)`, `.NMI_n(1'b1)`;
        speaker `.mb_in_m(1'b0)`, `.mb_gain_m(2'd0)`, `mb_l_g/mb_r_g = 10'd0`.
  - [x] `osk_visible` pinned `1'b0` (consumers `joy_enable`/`j2k_en` must stay
        enabled — this was an unlisted dependency in the original plan).
  - [x] HDV watchdog/mount-reboot FSMs KEPT structurally inert (never arm:
        all sources constant-0; surgical deletion judged higher risk — see
        boundary_audit "Kept deliberately inert").
  - [x] Savestate coupling verified ZERO: `apple2.v` holds no MB/HDD state;
        blob is machine-internal `ss_*` only. No save-format fork.

## Lint gate results (2026-12-06)

`bash fast/level_m2/lint_top.sh` — modes: default (harness suppression set),
`--strict` (no -Wno-WIDTH/-Wno-PINMISSING), `--baseline[-strict]` (shipping top,
same closure, for pre-existing-vs-new diff). All rc=0.

- Strict derivative: every remaining warning maps 1:1 to a pre-existing
  shipping-top warning; nothing new. Removals retired `cmd_key2`/`pg_count`
  PINMISSING/WIDTH and one MULTIDRIVEN.
- UNDRIVEN check (suppression removed, both tops): 0 new dangling nets.

## Re-derivation onto current main (2026-12-06, `level_m2_next`)

The derivative inside `fast/level_m2/` was a snapshot of the `80a06af`-era
top and had since fallen behind main by 7 feature commits (WOZ overlay +
status line, Apple Mouse II card, DSK P_DETECT sector-order fix, sim
harness, docs). Re-derived today; the derivative now tracks the current
shipping top plus the level_m2 reduction set.

- **Method**: re-copied the current shipping `apf_stream_video_top.v`,
  re-applied the level_m2 reduction edit set (Mockingboard, HDD/HDV bridge,
  a2o, OSK video, `apple2e_kbd` keyboard swap, PD mux to WOZ slot 6 only,
  tie-offs) PLUS a scope decision: **mouse removed** (the barebones core is
  keyboard + WOZ disk path; the mouse card is a shipping-core feature).
  The re-derivation therefore carries: WOZ status overlay (`woz_status_overlay`
  in the video chain, `WOZ_DBG` top parameter defaulting to 0 = pure
  pass-through, `disk_ii_woz` DBG taps, data-port read counter) so the fast
  core can be built with `WOZ_DBG=1` for Winnie-style mid-game diagnostics
  (supersedes the old "overlay absent from clean base" note).
- **Mouse removal plumbing**: `joystick_input_ext`'s mouse outputs
  (`mouse_tick/dx/dy`) drain to named sink wires (the ext module is shared
  and its MODE_MOUSE outputs cannot be dropped); `u_joy` keeps `.mode`/
  `.joy_an` (gamepad/paddle paths unaffected).
- **QSF**: `gen_qsf.pl` gains the 10 mouse source removals (apple_mouse_in.sv,
  applemouse.v, pia6821.v, applemouse_rom.v, applemouse_mcu_rom.v, jt6805 x5);
  header note now says "no mouse". `woz_status_overlay.v` stays registered
  (instantiated by the derivative top). Regenerated `level_m2.qsf` clean.
- **Lint** (`lint_top.sh`): overlay added to the derivative file list; the 10
  mouse files + `hdv_seek_sound.sv` added to the BASELINE-mode EXTRA list;
  `-I` for the jt6805 include dir. Gate results:
  - `--strict` derivative: 263 warnings, 0 errors.
  - `--baseline-strict` shipping top: 586 warnings, 0 errors.
  - Diff (warning code + file): **zero new** in the derivative; exactly one
    warning retired (UNSIGNED in the removed `virtual_keyboard_overlay_q17.sv`).
- **Snapshot**: `capture_snapshot.sh` re-run against the current base
  (`ce761c9` merge tip; shipping-top + APF-manifest hashes refreshed).
- **Still owed**: owner-compile (`build_level_m2.bat`) + hardware smoke
  (boot, WOZ, DSK DO/PO) on the re-derived tree; ALM/timing re-check vs the
  5.2K baseline (expect ~same: the overlay at WOZ_DBG=0 is pass-through and
  the mouse was never in the derivative).

## Key decisions

- **Clean `main` base** (not the dirty tree) — no mouse, no `woz_status_overlay`
  (both were untracked WIP in the main folder).
- **`apple2e_kbd.v` is add-only** — the shipping `apple2e_osk.v` is unmodified;
  the derivative instantiates the new keyboard-only module.
- **`JOY_TO_KEY=1`** must be defined in the derivative QSF (keep joy2key; the
  shipping QSF sets it at `apf_apple2.qsf:810`).
- **Derivative QSF uses `virtual_keyboard_controller_q17.sv`** (NOT the plain
  `.sv` from the earlier kbd-only lint): both define the same module; only the
  _q17 file parses under Quartus 17 (`parameter bit`). Files differ ONLY in
  the `bit` qualifier.
- **`sdram_status_overlay` kept** (SDRAM diagnostic, not the OSK); input re-pointed
  to `sel_rgb`.
- **HDD removal = the whole HDV subsystem** (hdd + hdv_bridge + slot-7 presence +
  seek sound + protect/debug fanout), not just the `hdd` instance.
- **Watchdog kept inert rather than deleted** (see boundary_audit); Quartus
  constant-prunes it; behavior identical to the pre-HDV shipping builds.
- **Approach**: copy the top + apply targeted verifiable edits + full Verilator lint
  (simpler/more robust than a fragile text generator). The edit set is the
  reproducible "generator".

## Open / next

1. ~~Finish the `stream_video_core_top.v` edits + full Verilator lint.~~ DONE (see gate results above).
2. ~~Derivative QSF/QPF~~ **DONE 2026-12-06** — generated by
   `fast/level_m2/gen_qsf.pl` (deterministic rewrite of the shipping QSF;
   regeneration verified byte-identical):
   - `level_m2.qsf` / `level_m2.qpf` in `fast/level_m2/` → `db/`,
     `incremental_db/` and `output_files_levelm2/` are all private to the
     derivative; the shipping `src/fpga/db` is never touched.
   - Source list = retained closure (59 file assignments, ALL verified to
     resolve from the project dir) − 14 removed sources (apple2e_osk.v,
     a2o_loader/game_ctrl/text_cache.v, virtual_keyboard_overlay_q17.sv,
     apple2_font_rom.v, mockingboard×3, hdd.v, hdd_rom.v, hdv_bridge.sv,
     hdv_seek_sound.sv, sdram_woz_transport_mb.v [multi-block variant, not
     instantiated]) + `stream_video_core_top.v` + `apple2e_kbd.v`.
   - `JOY_TO_KEY=1` preserved; parser types (VERILOG vs SYSTEMVERILOG) and
     all pin/instance assignments preserved verbatim; `../../machine/...`
     paths unchanged (same directory depth); qip reused unmodified per PLAN §4
     (`quartus(qip_path)` anchoring works). `sdram_woz_transport_mb.v` omitted
     per PLAN ("omit its unused source").
   - Pre-flow re-anchored to `../../src/fpga/apf/build_id_gen.tcl`; it writes
     `apf/build_id.mif` relative to CWD, so the build wrapper creates
     `fast/level_m2/apf/` first and verifies the SHIPPING mif hash is
     unchanged after the flow.
   - ROM staging: `rtl/roms/{apple2e,keyboard,ram_zero_64k,video2}.hex` copied
     hash-verified (`STAGED.sha256` manifest; hddrom.hex NOT staged — HDD out
     of scope). `WOZ_DBG` override skipped per v3.1 note (overlay absent from
     clean base).
   - Build wrapper `build_level_m2.bat`: preflight (quartus path, python,
     derivative sources, ROM closure, mif hash) → `quartus_sh --flow compile
     level_m2` → `ram_bank_map_check.py` gate → rbf→rbf_r conversion →
     manifest-soft staging into `sd_root/Cores/Newsdee.Apple2eBareBone` (non-
     fatal until manifests exist). Label-based flow, no parens in echo text
     (MSYS batch-parser rule); CRLF, delayed expansion enabled.
3. ~~APF manifests~~ **DONE 2026-12-06** — all seven JSONs + icon.bin in
   `sd_root/Cores/Newsdee.Apple2eBareBone/` (CRLF like the shipping set,
   JSON-validated, field limits checked — `description` kept within the
   documented 63-char limit; note the SHIPPING core.json overshoots that
   limit today, latent, worth a separate look).
   - `core.json`: shortname `Apple2eBareBone` (matches folder), version
     `0.1.0-dev`, date 2026-12-06, `version_required 2.0`, `sleep_supported
     true`, platform `apple2e`, bitstream `bitstream.rbf_r`.
   - `data.json`: slots **1** (woz @0x00000000) + **5** (dsk @0x00040000)
     only, protocol fields verbatim (params 9, size_maximums). Declaring
     FEWER slots than the 74a scan samples (0..4) is the safe direction:
     every declared slot is polled; the id-2/3/4 latches can never fire
     (no garbage — the datatable table is zero beyond the declaration).
   - `interact.json` audited decoder-by-decoder against the derivative RTL:
     dropped id 8 Boot Media (its one live downstream is
     `woz_mount_ctl.eject_req = media_m[1]`, and the dead-HDD presets 3/4
     would eject the core's ONLY drive; the cfg default 0 leaves floppy
     enabled — unambiguous per PLAN); pruned DPad value 5 / Fire value 3
     ("Custom .a2k" — slot gone; presets decode straight to `cfg_j2k_*`
     words per joy_to_key.v:256-306, unaffected); pruned Sound Mix values
     5/6 (bit-identical to Default once MB/HDV are removed); KEPT values
     0/1/2/3/4/7 with their ORIGINAL numeric values; kept Reboot-on-load
     (0x01F00000), Color Preset (0x01F00004 — decoder verified in the
     derivative), Joystick Mode (0x01F00014), Paddle X Center (0x01F0001C),
     Swap Paddle X/Y (0x01F00038).
   - `video.json`/`input.json`/`audio.json`/`variants.json` copied verbatim
     (nothing in them references removed features; scaler modes are the
     same 560x192 stream); icon = shipping copy (distinct art = later
     nicety — same icon shows in the picker for both cores meanwhile).
4. ~~Build wrapper + `db/` isolation~~ DONE (item 2). Verified on the real
   build: pre-flow wrote the PRIVATE `fast/level_m2/apf/build_id.mif`, the
   SHIPPING `src/fpga/apf/build_id.mif` is byte-unchanged; db lives entirely
   under the derivative project dir.
5. ~~Compile~~ DONE (owner, 2026-12-06 09:30): A&S/fit/STA/asm all Successful.
   **10,447 ALM (57%) vs 15,626 (85%) shipping** (-33%), core-clock setup
   +0.754 ns, 0 critical warnings, 2×64KiB M10K RAM gate PASS, hierarchy
   proves every removed module absent, `apple2e_kbd`/`disk_ii_woz` present.
   `bitstream_level_m2.rbf_r` converted (sha256 b18543c4…) and staged into
   the BareBone core dir.
6. **DEPLOYED TO CARD 2026-12-06**
   (K:): `K:\Cores\Newsdee.Apple2eBareBone\` — all 9 files hash-verified
   ON THE CARD against `SHA256SUMS.txt` (bitstream b18543c4… OK);
   `K:\Platforms\apple2e.json` confirmed content-identical and deliberately
   LEFT UNTOUCHED; the card's shipping `Newsdee.Apple2e` was not written
   (delta-only package). Note: the card also carries `Newsdee.Apple2eSSI`
   (a separate experimental variant) — untouched.
   Rebuild loop: compile in fast/level_m2/ ->
   /c/msys64/ucrt64/bin/python.exe fast/level_m2/make_sd_root_fast.py ->
   re-copy -> re-hash on the card (stale rbf_r = silent old core).

7. **HARDWARE RESULT (owner, 2026-12-06):** boots and runs —
   **WOZ and DSK/DO/PO disk paths CONFIRMED working on hardware** (mount,
   boot, conversion — the level_m2 headline feature). Rest not extensively
   tested: savestate round-trip, eject/remount cycles, Sound Mix presets,
   paddles, docked video remain UNTESTED rather than passed; nothing in
   the skill KB is promoted beyond the floppy-path observation.
   level_m2 task state: COMPLETE through hardware smoke.
8. **RE-DERIVATION (2026-12-06, `level_m2_next`):** the derivative now
   tracks the current shipping top (see "Re-derivation" section): carries
   the WOZ status overlay (`WOZ_DBG` parameter, 0 = pass-through) so the
   fast core can serve Winnie-style diagnostics; mouse excluded from
   scope. Lint gate green (zero new warnings vs baseline). **Owed:**
   owner-compile via `build_level_m2.bat` + hardware smoke + ALM re-check
   vs the 10,447-ALM baseline.

## 2026-12-07 — canonical Winnie image on card + WOZ_DBG=1 debug build staged

- **Image-mismatch finding (owner):** the K: card carried a *different* disk-1
  capture (`b58e9e02…`, Dec 3 07:26) than the investigated image (`22d0c774…`,
  `E:\MiSTer\a2\Disks\Winnie\...disk 1.woz`). Same size, 361 bytes / 1416 flux
  bits differ: 3 bits track 18, 1198 bits track 27 (track tail, from bit 48708
  of 51112), 215 bits track 28 (track head), + 4 WOZ-header reserved bytes
  (parser-ignored). Same Applesauce v1.36.1, same TMAP/TRKS structure/META.
  Every investigation golden (`tools/python/winnie_iwm.py` idealized-IWM run,
  `winnie1_full.hex`, the MiSTer + AppleWin passes) was built from `22d0c774…`.
  Stale card image backed up at `.validation-tmp/winnie1_kcard_old_b58e9e.woz`
  and replaced on the card, hash-verified (disk 2 was already identical,
  `b0cdc08…`).
- **HW result (owner, `K:/Memories/Screenshots/20261207_112744.png`):** the
  CANONICAL image fails identically ("There is a problem with your disk drive."
  during the title scroll) — the image confound is ruled out. The shot shows no
  overlay lines because the deployed BareBone bitstream (`21b0e7e1…`, Dec 6
  20:21) predates the WOZ_DBG flip and is WOZ_DBG=0.
- **WOZ_DBG=1 flip staged** (`stream_video_core_top.v:2409`, uncommitted; the
  qsf diff is only a 2-line Quartus save-reorder from the 20:21 compile, and
  the build preflight only checks qsf existence). Overlay closure verified
  in-tree: `woz_status_overlay.v` present + qsf-registered (line 770); taps
  `DBG_TRACK_ID`/`DBG_CACHED_TRACK`/`DBG_CTRL_STATE`/`SD_BLK_CNT0` are committed
  ports of `disk_ii_woz.sv`; `cpu_reads` counter is top-local (no DUT edit).
- **Lint gate post-flip (`lint_top.sh --strict`):** rc=0, 0 errors. Exactly 10
  width warnings appear in `woz_status_overlay.v` that the WOZ_DBG=0 run did
  not show (dead-code elimination hid the render path) — the same 10 pre-
  existing shipping patterns catalogued in
  `docs/TASK_winnie_backward_trace.md` §7.5, which the shipping WOZ_DBG=1
  builds carried and were pixel-verified. Pre-flip output preserved at
  `sim/lint.strict.full.dec6.bak`.
- **Owed (owner):** compile the flipped tree, stage, copy to K: and re-hash
  (stale rbf_r loads the old core silently):
  ```bat
  cd /d E:\MiSTer\Apple-II_FPGAdev\apple2e-pocket-levelm2\fast\level_m2
  build_level_m2.bat          rem preflight + compile + gates + staging
  ```
  then `python fast/level_m2/make_sd_root_fast.py`, copy `sd_root_fast/` onto
  K:, verify `SHA256SUMS.txt`. Run Winnie (canonical disk 1) and read the flag
  line; expected first signature: same as the 20261205 flag run (LIT X/F/E/5,
  DIM L/K/D/M) — any difference on the canonical image is itself a finding.
  ALM/timing re-check vs the 10,447-ALM baseline is still owed from the
  re-derivation (the overlay at WOZ_DBG=1 adds ~40 display ALMs).

## Reproduce

```bash
cd /e/MiSTer/Apple-II_FPGAdev/apple2e-pocket-levelm2
# regenerate the derivative QSF (deterministic; fails loudly on drift):
perl fast/level_m2/gen_qsf.pl src/fpga/apf_apple2.qsf fast/level_m2/level_m2.qsf
# full-top lint (derivative, baseline, or strict variants of both):
bash fast/level_m2/lint_top.sh                # harness suppression set
bash fast/level_m2/lint_top.sh --strict       # +WIDTH/PINMISSING enforced
bash fast/level_m2/lint_top.sh --baseline-strict   # shipping top, same flags
# apple2e_kbd lint:
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
export PATH="/c/msys64/ucrt64/bin:$PATH"
verilator_bin.exe --lint-only -sv -Wno-fatal -Wno-WIDTH -Wno-PINMISSING -DJOY_TO_KEY=1 \
  fast/level_m2/apple2e_kbd.v src/fpga/core/hid_to_ps2.sv \
  machine/osk/virtual_keyboard_controller.sv machine/keyboard.v machine/rom.v
```
