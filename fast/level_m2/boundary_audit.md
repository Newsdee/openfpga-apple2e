# level_m2 removal-boundary audit (Step A.2) - v3.2 scope

Base: clean `main` @ 80a06af. Scope per v3.2: KEEP the keyboard path
(hid_to_ps2 + virtual_keyboard_controller + keyboard, via new `apple2e_kbd.v`)
and `joy_to_key`; REMOVE the OSK video overlay, `a2o_loader`, `hdv_seek_sound`,
`hdd`. This is the tie-off/preserve table the generator and QSF derive from.

## Removed blocks (top-level instances in apf_stream_video_top.v)

APPLIED in `stream_video_core_top.v` (2026-12-06) - the removal set is
bigger than the original four rows; PLAN §1 frozen-scope table governs:

| block | shipping line | reason | follow-through |
|---|---|---|---|
| `apple2e_osk` video overlay | 1380 | heavy; replaced by `apple2e_kbd` (keyboard path only) | `osk_video`/`osk_rgb24` wires deleted; `osk_visible` pinned `1'b0` (its consumers `joy_enable`/`j2k_en` must stay enabled); `apfv.rgb_in` stays `ovl_rgb`; `ovl.rgb_in` re-pointed `osk_rgb24`→`sel_rgb` |
| `a2o_loader` | ~1924 | feeds the removed OSK game panel | all `a2o_*` machine-domain nets deleted; `a2o_size_q` scan branch left in (bridge-domain scan untouched - BareBone data.json declares no a2o slot so it never latches) |
| `hdv_seek_sound` | ~2306 | HDD seek sound (HDD removed) | `s_hdv_snd` sync deleted; `hdv_sample` = `16'sd0` constant into `speaker_i2s.hdv_s` (exact zero-idle) |
| `hdd` | ~3257 | HDD (not in barebones scope) | `m_pd_mux` slot-7/slot-4 terms DELETED (not tie-0'd) - reads return `8'h00` on slot 7/4 addresses |
| `hdv_bridge` | ~3296 | **missed by the original table** - the real HDV host-transfer FSM (0x0180/0184 issuer) | bridge outputs (`hdv_state/fault/fetch_cnt/wrcnt/oobcnt/bridge_err_74/hdv_ram_word`) re-declared as inert constants feeding `ssh_snap_src`, `hd_dbg_74`, and the 0x01F01xxx read-back; `u_hdv_protect_sync` + `u_bridge_err_sync` + `u_hdd_wait_sync` deleted; machine `.CPU_WAIT(1'b0)` |
| `MOCKINGBOARD` | ~2633 | **missed by the original table** - PLAN §1 remove row ("Mockingboard and its YM2149/VIA stack") | `u_mb_opt_sync`/`mb_inslot_m`/`mb_gain_m` deleted; `mb_data/mb_oe/mb_irq_n/mb_nmi_n/mb_audio_l/r` deleted; speaker `.mb_in_m(1'b0)`, `.mb_gain_m(2'd0)`, `mb_l_g`/`mb_r_g` = `10'd0`; machine `.IRQ_n(1'b1)`, `.NMI_n(1'b1)` |

## Kept deliberately inert (decision 2026-12-06)

- The whole HDV mount/watchdog/reboot machinery (stability gate, settle,
  indicator FSM, `hdv_load_act`, `hdv_retry_cold`, SIM_TAP block, `reboot_ctl
  .force_cold_req`): left structurally untouched. All its sources
  (`hdv_size_q`, `hdv_mounted_74/m`, `hd_dbg_74`) can never assert because
  BareBone's data.json declares no HDV slot - the FSMs hold reset forever.
  Surgical deletion (~350 interdependent lines) was judged higher-risk than
  inert retention (counters only, Quartus constant-prunes them; the
  shipping pre-HDV builds behaved identically to `hdv_load_act=0`).
- `media_m`/`hd_off_m`/`cfg_hdd_word`/`cfg_mb_word`/`cfg_hdv_snd_word` decode
  in the bridge domain: kept (no consumers except the woz eject path); the
  BareBone interact.json audit must drop those options.
- Savestates: verified zero MB/HDD impact - `apple2.v` contains no Mockingboard
  or HDD state (grep clean), and the blob is captured from machine-internal
  `ss_*` ports only. No layout fork; level_m2 saves self-consistent.

## Kept blocks (top-level)

`apple2`, `apple2e_ram_bank`, `video_pipeline_q17`, `pdl_timer`,
`apf_stream_video`, `floppy_sound`, `speaker_i2s`, `sdram_storage`,
`sdram_woz_transport`, `woz_mount_ctl`, `disk_ii_woz`, `reboot_ctl`,
`debug_key`, `savestate_bridge`/`savestate_slot`, `core_bridge_cmd`,
PLLs (`mp1`/`mp2`/`s01`), joystick/paddle syncs, `joy_to_key`, and the new
`apple2e_kbd` (keyboard path).

## Machine (`apple2 d1`) boundary

| machine port | current driver | action in derivative |
|---|---|---|
| `.K` `.akd` `.reads` | `apple2e_osk` (m_K/m_akd/m_read_key) | PRESERVE - now driven by `apple2e_kbd` |
| `.GAMEPORT` open/closed apple bits | `apple2e_osk` (osk_open_apple/osk_closed_apple) | PRESERVE - now driven by `apple2e_kbd`'s `keyboard` outputs |
| `.CPU_WAIT` (cpu_wait_hdd_m) | `hdd` (u_hdd_wait_sync) | TIE OFF `1'b0` (HDD removed) |
| `.IRQ_n` (mb_irq_n) | `MOCKINGBOARD` | TIE OFF `1'b1` (MB removed) |
| `.NMI_n` (mb_nmi_n) | `MOCKINGBOARD` | TIE OFF `1'b1` (MB removed) |
| `.AN` `.STB` `.PDL_STROBE` | `apple2` outputs | PRESERVE (machine-driven; paddle/PDL consumers) |

## Audio (`speaker_i2s u_spk_i2s`) boundary

| speaker port | current driver | action |
|---|---|---|
| `.mb_l` (mb_l_g) `.mb_r` (mb_r_g) | `MOCKINGBOARD` audio sum | TIE OFF `0` (MB removed) |
| `.mb_in_m` (mb_inslot_m) `.mb_gain_m` (mb_gain_m) | MB option sync | TIE OFF `0` |
| `.hdv_s` (hdv_sample) | `hdv_seek_sound` | TIE OFF `0` (seek sound removed) |
| `.spk_bit` (m_spk_g) `.fs_l`/`.fs_r` | machine beeper / floppy sound | PRESERVE |

## Video (`apf_stream_video apfv`) boundary

| current path | action |
|---|---|
| `sel_rgb` -> `apple2e_osk` -> `osk_rgb24` -> `sdram_status_overlay` -> `ovl_rgb` -> `apfv.rgb_in` | REMOVE the OSK block; KEEP the status overlay in-circuit: `ovl.rgb_in` = `sel_rgb`, `apfv.rgb_in` stays `ovl_rgb` (single re-point, chain shape unchanged) |

`sel_rgb`/`sel_hbl`/`sel_vbl` (lines 1367-1369) are the machine's native
RGB/blanks (NTSC or mono) - PRESERVE. The OSK compositing (lines 3390, 3429-3431)
is removed.

## SDRAM boundary

| block | action |
|---|---|
| `sdram_storage` `sdram_woz_transport` `woz_mount_ctl` `disk_ii_woz` | PRESERVE (WOZ/Disk II) |
| `hdd` SDRAM client (line 3257) | REMOVE (HDD removed) |

## New add-only module: `apple2e_kbd.v`

Wires the keyboard path (from `apple2e_osk.v`, unmodified shipping modules):
- `hid_to_ps2` (USB HID type-4 -> PS/2, `ps2_usb[10:0]`)
- `virtual_keyboard_controller` (PS/2 + APF buttons -> `kb_ps2`/`kb_active`/
  `kb_commands`/`kb_row`/`kb_col`/`kb_shift`/`kb_ctrl`/`kb_caps`/
  `kb_open_apple`/`kb_closed_apple`/`kb_v_event`/`kb_v_pressed`/`kb_v_code`)
- `keyboard` (PS/2 + virtual keys -> machine `K`/`akd`/`reads`/
  `open_apple`/`closed_apple`/`soft_reset`/`joy_key_code`/`joy_key_press`)

OMITS the video overlay (`virtual_keyboard_overlay`, `apple2_font_rom`,
`a2o_game_ctrl`, `a2o_text_cache`). The controller's video-only outputs
(`overlay_top`, `transparency_cycle`, `a2o_*`) are left unconnected.

CONTROLLER VARIANT (found 2026-12-06): two files define module
`virtual_keyboard_controller` - `machine/osk/virtual_keyboard_controller.sv`
(uses `parameter bit`, Verilator-only) and `..._q17.sv` (Quartus-17-parsable,
diff is ONLY the `bit` qualifier). The derivative QSF MUST use the _q17 file
(same as the shipping QSF); the level_m2 lint wrapper already does.

## Lint gate results (2026-12-06)

`fast/level_m2/lint_top.sh` (modes: default = harness suppression set,
`--strict` = no -Wno-WIDTH/-Wno-PINMISSING, `--baseline[-strict]` = shipping
top for pre-existing-vs-new diff):

- derivative default: rc=0. baseline default: rc=0.
- derivative --strict: every remaining top-file warning maps 1:1 to a
  pre-existing shipping-top warning (synch_3 rise/fall PINMISSING style,
  a2k-scan WIDTH, HDV_* DIV WIDTH). Gone with the removals: `cmd_key2`,
  `pg_count`, 2 synch pairs, `target_dataslot_done` MULTIDRIVEN.
  NEW: none.
- UNDRIVEN comparison (both tops, suppression removed): 0 vs 0 - no dangling
  nets introduced.

## Open items (remaining)

1. Derivative QSF/QPF: exclude `apf_stream_video_top.v` (module name IS
   `stream_video_core_top` - a same-module-name collision with the
   derivative), `apple2e_osk.v`, `a2o_loader.v`, `a2o_game_ctrl.v`,
   `a2o_text_cache.v`, `virtual_keyboard_overlay_q17.sv`,
   `apple2_font_rom.v`, `core/mockingboard/*`, `core/hdd.v`, `core/hdd_rom.v`,
   `core/hdv_bridge.sv`, `core/sound/hdv_seek_sound.sv`; include
   `fast/level_m2/stream_video_core_top.v` + `fast/level_m2/apple2e_kbd.v`;
   keep `JOY_TO_KEY=1` macro.
2. ROM staging + `tools/python/check_datatable_scan.py` reconciliation against the
   BareBone data.json slot list (the 74a scan still wraps at 5 entries -
   either keep 5 declared slots or adjust BOTH together).
3. APF manifests (see PLAN §5; drop MB/HDD/Boot-Media/seek-sound/OSK options).
4. Build wrapper + `db/` isolation.

## Open items to verify before writing the generator

(2026-12-06: ALL RESOLVED - kept as the verification record.)

1. `m_K`/`m_akd`/`m_read_key` drivers: CONFIRMED only the OSK keyboard path
   drove them; `apple2e_kbd` owns them now (instance swap + strict lint clean).
2. `cpu_wait_hdd_m`: CONFIRMED fed ONLY by the HDD sync (line 3333 shipping);
   tied `1'b0` at the machine.
3. `mb_irq_n`/`mb_nmi_n`: CONFIRMED fed ONLY by MOCKINGBOARD (lines 2662-2663);
   tied `1'b1` at the machine.
4. j2k seam: CONFIRMED wired through the kbd instance (`j2k_key_code`/
   `j2k_key_press` pass through unchanged; `j2k_en` stays active via the
   `osk_visible = 1'b0` pin).
5. a2o_loader consumers: CONFIRMED only the OSK game panel + its own nets;
   removed together (the 74a scan branch is write-only dead state, kept).
6. hdd SDRAM client: CONFIRMED the hdv_bridge used the BRIDGE data-slot
   channel, not `sdram_storage`'s client arbitration (no `sdram_word_owner`
   port for it); removal cannot starve the WOZ transport.
7. Savestate vs MB/HDD (NEW, added during review): CONFIRMED zero coupling -
   no MB/HDD state exists in `apple2.v` and the blob comes from machine-
   internal `ss_*` ports only. No savestate-layout fork from these removals.
