#!/usr/bin/env bash
# lint_top.sh - level_m2 derivative lint (barebones core).
#
# Same closure as verilog/pocket_boot/lint_loadind.sh MINUS the removed
# modules (a2o_loader/text_cache/game_ctrl, apple2e_osk.v + the OSK video
# overlay + apple2_font_rom, mockingboard/, hdd.v, hdd_rom.v, hdv_bridge.sv,
# hdv_seek_sound.sv) PLUS the two add-only derivatives
# (stream_video_core_top.v, apple2e_kbd.v). Uses the QSF's _q17 controller
# variant (Quartus-17-parsable), not the harness-only plain .sv.
#
# Modes:
#   bash lint_top.sh                 -> derivative lint with the harness
#                                        suppression set (-Wno-* as in
#                                        lint_loadind.sh)
#   bash lint_top.sh --strict        -> same, but NO -Wno-WIDTH/-Wno-PINMISSING
#                                        (review item: dangling-net checks)
#   bash lint_top.sh --baseline      -> lint the SHIPPING apf_stream_video_top.v
#                                        with the same flags, for a
#                                        pre-existing-vs-new warning diff
set -u
cd "$(dirname "$0")/../.."
ROOT=$(pwd)

export PATH=/c/msys64/tmp/makeshim:/c/msys64/ucrt64/bin:/c/msys64/usr/bin:/ucrt64/bin:/usr/bin:$PATH
export TMP=/c/msys64/tmp TEMP=/c/msys64/tmp TMPDIR=/c/msys64/tmp
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator

OUT=fast/level_m2/sim
mkdir -p "$OUT"

# Same prep as verilog/pocket_boot/lint_loadind.sh: q17 generation check +
# timescale-patched sim copies of the Altera model wrappers.
/c/msys64/ucrt64/bin/python.exe tools/python/gen_video_q17.py --check \
    || /c/msys64/ucrt64/bin/python.exe tools/python/gen_video_q17.py
perl -pe 's/`timescale\s*1\s*ps\s*\/\s*1\s*ps/`timescale 1ns\/1ps/' \
    src/fpga/core/mf_pllbase.v > "$OUT/mf_pllbase_sim.v"
perl -pe 's/`timescale\s*1\s*ps\s*\/\s*1\s*ps/`timescale 1ns\/1ps/' \
    src/fpga/apf/mf_datatable.v > "$OUT/mf_datatable_sim.v"

MODE=${1:-}

STRICT=""
TOP="$ROOT/fast/level_m2/stream_video_core_top.v"
EXTRA=("$ROOT/fast/level_m2/apple2e_kbd.v")
if [ "$MODE" = "--strict" ] || [ "$MODE" = "--baseline-strict" ]; then
    STRICT=1
fi
if [ "$MODE" = "--baseline" ] || [ "$MODE" = "--baseline-strict" ]; then
    TOP="$ROOT/src/fpga/core/apple2e/apf_stream_video_top.v"
    EXTRA=("$ROOT/src/fpga/core/apple2e/apple2e_osk.v"
           "$ROOT/src/fpga/core/apple2e/a2o_loader.v"
           "$ROOT/src/fpga/core/apple2e/a2o_text_cache.v"
           "$ROOT/src/fpga/core/apple2e/a2o_game_ctrl.v"
           "$ROOT/machine/osk/virtual_keyboard_overlay_q17.sv"
           "$ROOT/machine/apple2_font_rom.v"
           "$ROOT/src/fpga/core/mockingboard/mockingboard.v"
           "$ROOT/src/fpga/core/mockingboard/via6522.v"
           "$ROOT/src/fpga/core/mockingboard/YM2149.sv"
           "$ROOT/src/fpga/core/hdd.v"
           "$ROOT/src/fpga/core/hdd_rom.v"
           "$ROOT/src/fpga/core/hdv_bridge.sv"
           "$ROOT/src/fpga/core/sound/hdv_seek_sound.sv"
           "$ROOT/src/fpga/core/apple2e/apple_mouse_in.sv"
           "$ROOT/src/fpga/core/mouse/applemouse.v"
           "$ROOT/src/fpga/core/mouse/pia6821.v"
           "$ROOT/src/fpga/core/mouse/applemouse_rom.v"
           "$ROOT/src/fpga/core/mouse/applemouse_mcu_rom.v"
           "$ROOT/src/fpga/core/mouse/jt6805/jt6805.v"
           "$ROOT/src/fpga/core/mouse/jt6805/jt6805_regs.v"
           "$ROOT/src/fpga/core/mouse/jt6805/jt6805_ctrl.v"
           "$ROOT/src/fpga/core/mouse/jt6805/jt6805_alu.v"
           "$ROOT/src/fpga/core/mouse/jt6805/jtframe_6805mcu.v")
fi

WARN=(-Wno-fatal -Wno-undriven -Wno-unused -Wno-style -Wno-latch -Wno-DECLFILENAME -Wno-WIDTH -Wno-PINMISSING)
[ -n "$STRICT" ] && WARN=(-Wno-fatal -Wno-undriven -Wno-unused -Wno-style -Wno-latch -Wno-DECLFILENAME)

/c/msys64/ucrt64/bin/verilator_bin.exe --lint-only --top stream_video_core_top \
    "${WARN[@]}" -DJOY_TO_KEY=1 \
    -I"$ROOT/src/fpga/core/mouse/jt6805" \
    "$TOP" "${EXTRA[@]}" \
    "$ROOT/src/fpga/core/apple2e/apf_stream_video.v" \
    "$ROOT/src/fpga/core/apple2e/apf_stream_proto_pll.v" \
    "$ROOT/src/fpga/core/apple2e/apple2e_sdram_pll.v" \
    "$ROOT/src/fpga/core/apple2e/sdram_storage.v" \
    "$ROOT/src/fpga/core/apple2e/dsk_woz_conv.v" \
    "$ROOT/src/fpga/core/apple2e/dsk_track_encode.v" \
    "$ROOT/src/fpga/core/apple2e/sdram_word_owner.v" \
    "$ROOT/src/fpga/core/apple2e/sdram_sector_fetch.v" \
    "$ROOT/src/fpga/core/apple2e/sdram_woz_transport.v" \
    "$ROOT/src/fpga/core/apple2e/woz_mount_ctl.v" \
    "$ROOT/src/fpga/core/apple2e/slot_fifo.v" \
    "$ROOT/src/fpga/core/apple2e/disk_store.v" \
    "$ROOT/src/fpga/core/apple2e/disk_verifier.v" \
    "$ROOT/src/fpga/core/apple2e/reboot_ctl.v" \
    "$ROOT/src/fpga/core/apple2e/ram_sweep_ctl.v" \
    "$ROOT/src/fpga/core/apple2e/io_sdram_pocket.v" \
    "$ROOT/src/fpga/core/apple2e/speaker_i2s.v" \
    "$ROOT/src/fpga/core/apple2e/apple2e_ram_bank.v" \
    "$ROOT/src/fpga/core/apple2e/savestate_bridge.v" \
    "$ROOT/src/fpga/core/apple2e/savestate_slot.v" \
    "$ROOT/src/fpga/core/apple2e/savestate_manager.sv" \
    "$ROOT/src/fpga/core/apple2e/joystick_input.sv" \
    "$ROOT/src/fpga/core/apple2e/joystick_input_ext.sv" \
    "$ROOT/src/fpga/core/apple2e/pdl_timer.v" \
    "$ROOT/src/fpga/core/apple2e/devkey_uart.v" \
    "$ROOT/src/fpga/core/apple2e/sdram_status_overlay.v" \
    "$ROOT/src/fpga/core/apple2e/woz_status_overlay.v" \
    "$ROOT/src/fpga/core/sound/floppy_sound.sv" \
    "$ROOT/src/fpga/ip/debug_key.v" \
    "$ROOT/src/fpga/core/woz/disk_ii_rom.v" \
    "$ROOT/src/fpga/core/woz/disk_ii_woz.sv" \
    "$ROOT/src/fpga/core/woz/flux_drive.v" \
    "$ROOT/src/fpga/core/woz/woz_bram.sv" \
    "$ROOT/src/fpga/core/woz/woz_cell525.sv" \
    "$ROOT/src/fpga/core/woz/woz_floppy_controller.sv" \
    "$ROOT/src/fpga/core/core_bridge_cmd.v" \
    "$ROOT/src/fpga/core/mf_pllbase/mf_pllbase_0002.v" \
    "$OUT/mf_pllbase_sim.v" \
    "$OUT/mf_datatable_sim.v" \
    "$ROOT/src/fpga/core/hid_to_ps2.sv" \
    "$ROOT/src/fpga/apf/common.v" \
    "$ROOT/machine/apple2.v" \
    "$ROOT/machine/ramcard.v" \
    "$ROOT/machine/rom.v" \
    "$ROOT/machine/timing_generator.v" \
    "$ROOT/machine/keyboard.v" \
    "$ROOT/machine/video_generator.v" \
    "$ROOT/machine/cpu/nmos6502/cpu_65c02.sv" \
    "$ROOT/machine/cpu/nmos6502/cpu_alu.sv" \
    "$ROOT/machine/cpu/wdc65c02/cpu_65c02.sv" \
    "$ROOT/machine/cpu/wdc65c02/cpu_alu.sv" \
    "$ROOT/machine/osk/virtual_keyboard_controller_q17.sv" \
    "$ROOT/machine/osk/joy_to_key.v" \
    "$ROOT/machine/video/video_pipeline_q17.sv" \
    "$ROOT/machine/video/apple_composite_q17.sv" \
    "$ROOT/machine/video/composite_decoder_q17.sv" \
    "$ROOT/machine/video/vga_controller.v" \
    "$ROOT/verilog/stubs/altera_pll_sim.v" \
    "$ROOT/verilog/stubs/altsyncram_sim.v" \
    > "$OUT/lint.$(echo "${MODE#--}" | sed 's/^$/deriv/').full" 2>&1
rc=$?
echo "lint rc=$rc (warnings in $OUT)"
grep -E "%(Error|Warning|Fatal)" "$OUT"/lint.*.full 2>/dev/null | head -0
tail -5 "$OUT"/lint.*.full 2>/dev/null | head -0
exit $rc
