#!/usr/bin/env bash
# lint_loadind.sh - verilator --lint-only over the full pocket_boot source set
# (same file list + environment as build.sh, no model compile). Used for
# PLAN_HDV_LOAD_INDICATOR step 3: zero new warnings vs baseline.
#
# Usage:
#   bash lint_loadind.sh [OUT_DIR]          # lint the working tree
#   bash lint_loadind.sh OUT_DIR BASELINE   # same, but replace the two
#                                           # indicator files with the copies
#                                           # of the same names found in
#                                           # BASELINE (e.g. a dir holding
#                                           # HEAD checkouts) - for the diff
set -u
cd "$(dirname "$0")"

export PATH=/c/msys64/tmp/makeshim:/c/msys64/ucrt64/bin:/c/msys64/usr/bin:/ucrt64/bin:/usr/bin:$PATH
export TMP=/c/msys64/tmp
export TEMP=/c/msys64/tmp
export TMPDIR=/c/msys64/tmp
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
export SHELL=/c/msys64/usr/bin/sh

VERILOG=..
ROOT=../..

OUT=${1:-lint_loadind}
BASE=${2:-}
mkdir -p "$OUT"

# Same prep as build.sh (q17 generation + timescale patches), no ROM staging
# needed for lint.
/c/msys64/ucrt64/bin/python.exe "$ROOT/tools/python/gen_video_q17.py" --check \
    || /c/msys64/ucrt64/bin/python.exe "$ROOT/tools/python/gen_video_q17.py"
perl -pe 's/`timescale\s*1\s*ps\s*\/\s*1\s*ps/`timescale 1ns\/1ps/' \
    "$ROOT/src/fpga/core/mf_pllbase.v" > mf_pllbase_sim.v
perl -pe 's/`timescale\s*1\s*ps\s*\/\s*1\s*ps/`timescale 1ns\/1ps/' \
    "$ROOT/src/fpga/apf/mf_datatable.v" > mf_datatable_sim.v

TOP=$ROOT/src/fpga/core/apple2e/apf_stream_video_top.v
OVL=$ROOT/src/fpga/core/apple2e/sdram_status_overlay.v
if [ -n "$BASE" ]; then
    [ -f "$BASE/apf_stream_video_top.v" ] && TOP="$BASE/apf_stream_video_top.v"
    [ -f "$BASE/sdram_status_overlay.v" ] && OVL="$BASE/sdram_status_overlay.v"
fi

/c/msys64/ucrt64/bin/verilator_bin --lint-only \
    --top stream_video_core_top \
    -Wno-fatal -Wno-undriven -Wno-unused -Wno-width -Wno-style -Wno-latch \
    -Wno-DECLFILENAME \
    -DJOY_TO_KEY=1 \
    -I"$ROOT/src/fpga/core/mouse/jt6805" \
    > "$OUT/lint.full" 2>&1 \
    "$OVL" \
    "$TOP" \
    "$ROOT/src/fpga/core/apple2e/a2o_loader.v" \
    "$ROOT/src/fpga/core/apple2e/a2o_text_cache.v" \
    "$ROOT/src/fpga/core/apple2e/a2o_game_ctrl.v" \
    "$ROOT/src/fpga/core/apple2e/apf_stream_video.v" \
    "$ROOT/src/fpga/core/apple2e/apple2e_osk.v" \
    "$ROOT/src/fpga/core/apple2e/joystick_input.sv" \
    "$ROOT/src/fpga/core/apple2e/joystick_input_ext.sv" \
    "$ROOT/src/fpga/core/apple2e/pdl_timer.v" \
    "$ROOT/src/fpga/core/apple2e/apf_stream_proto_pll.v" \
    "$ROOT/src/fpga/core/apple2e/apple2e_sdram_pll.v" \
    "$ROOT/src/fpga/core/apple2e/sdram_storage.v" \
    "$ROOT/src/fpga/core/apple2e/dsk_woz_conv.v" \
    "$ROOT/src/fpga/core/apple2e/dsk_track_encode.v" \
    "$ROOT/src/fpga/core/apple2e/sdram_word_owner.v" \
    "$ROOT/src/fpga/core/apple2e/sdram_sector_fetch.v" \
    "$ROOT/src/fpga/core/apple2e/sdram_woz_transport.v" \
    "$ROOT/src/fpga/core/apple2e/woz_mount_ctl.v" \
    "$ROOT/src/fpga/core/apple2e/woz_status_overlay.v" \
    "$ROOT/src/fpga/core/apple2e/slot_fifo.v" \
    "$ROOT/src/fpga/core/apple2e/disk_store.v" \
    "$ROOT/src/fpga/core/apple2e/disk_verifier.v" \
    "$ROOT/src/fpga/core/apple2e/reboot_ctl.v" \
    "$ROOT/src/fpga/core/apple2e/ram_sweep_ctl.v" \
    "$ROOT/src/fpga/core/apple2e/io_sdram_pocket.v" \
    "$ROOT/src/fpga/core/apple2e/speaker_i2s.v" \
    "$ROOT/src/fpga/core/apple2e/apple_mouse_in.sv" \
    "$ROOT/src/fpga/core/mouse/applemouse.v" \
    "$ROOT/src/fpga/core/mouse/applemouse_rom.v" \
    "$ROOT/src/fpga/core/mouse/applemouse_mcu_rom.v" \
    "$ROOT/src/fpga/core/mouse/pia6821.v" \
    "$ROOT/src/fpga/core/mouse/jt6805/jt6805.v" \
    "$ROOT/src/fpga/core/mouse/jt6805/jt6805_regs.v" \
    "$ROOT/src/fpga/core/mouse/jt6805/jt6805_ctrl.v" \
    "$ROOT/src/fpga/core/mouse/jt6805/jt6805_alu.v" \
    "$ROOT/src/fpga/core/mouse/jt6805/jtframe_6805mcu.v" \
    "$ROOT/src/fpga/core/apple2e/apple2e_ram_bank.v" \
    "$ROOT/src/fpga/core/apple2e/savestate_bridge.v" \
    "$ROOT/src/fpga/core/apple2e/savestate_slot.v" \
    "$ROOT/src/fpga/core/apple2e/savestate_manager.sv" \
    "$ROOT/src/fpga/core/sound/floppy_sound.sv" \
    "$ROOT/src/fpga/core/sound/hdv_seek_sound.sv" \
    "$ROOT/src/fpga/ip/debug_key.v" \
    "$ROOT/src/fpga/core/mockingboard/mockingboard.v" \
    "$ROOT/src/fpga/core/mockingboard/YM2149.sv" \
    "$ROOT/src/fpga/core/mockingboard/via6522.v" \
    "$ROOT/src/fpga/core/woz/disk_ii_rom.v" \
    "$ROOT/src/fpga/core/hdd.v" \
    "$ROOT/src/fpga/core/hdd_rom.v" \
    "$ROOT/src/fpga/core/hdv_bridge.sv" \
    "$ROOT/src/fpga/core/hid_to_ps2.sv" \
    "$ROOT/src/fpga/core/woz/disk_ii_woz.sv" \
    "$ROOT/src/fpga/core/woz/flux_drive.v" \
    "$ROOT/src/fpga/core/woz/woz_bram.sv" \
    "$ROOT/src/fpga/core/woz/woz_cell525.sv" \
    "$ROOT/src/fpga/core/woz/woz_floppy_controller.sv" \
    "$ROOT/src/fpga/core/core_bridge_cmd.v" \
    mf_pllbase_sim.v \
    "$ROOT/src/fpga/core/mf_pllbase/mf_pllbase_0002.v" \
    mf_datatable_sim.v \
    "$ROOT/src/fpga/apf/common.v" \
    "$ROOT/machine/apple2.v" \
    "$ROOT/machine/apple2_font_rom.v" \
    "$ROOT/machine/ramcard.v" \
    "$ROOT/machine/rom.v" \
    "$ROOT/machine/timing_generator.v" \
    "$ROOT/machine/keyboard.v" \
    "$ROOT/machine/video_generator.v" \
    "$ROOT/machine/cpu/nmos6502/cpu_65c02.sv" \
    "$ROOT/machine/cpu/nmos6502/cpu_alu.sv" \
    "$ROOT/machine/cpu/wdc65c02/cpu_65c02.sv" \
    "$ROOT/machine/cpu/wdc65c02/cpu_alu.sv" \
    "$ROOT/machine/osk/virtual_keyboard_controller.sv" \
    "$ROOT/machine/osk/virtual_keyboard_overlay.sv" \
    "$ROOT/machine/osk/joy_to_key.v" \
    "$ROOT/machine/video/video_pipeline_q17.sv" \
    "$ROOT/machine/video/apple_composite_q17.sv" \
    "$ROOT/machine/video/composite_decoder_q17.sv" \
    "$ROOT/machine/video/vga_controller.v" \
    "$VERILOG/stubs/altera_pll_sim.v" \
    "$VERILOG/stubs/altsyncram_sim.v"
rc=$?
echo "lint rc=$rc (warnings in $OUT/lint.full)"
# normalized warning summary for diffing (drop file paths/times)
grep -E "%(Error|Warning|Fatal)" "$OUT/lint.full" \
    | sed -E "s/^%[A-Za-z-]+-?[A-Za-z0-9]*//" \
    | sed -E -e "s/^.*\.[svh]*:[0-9]+:[0-9]+:/FILE:/" -e "s/^.*\.[svh]*:/FILE:/" \
    | sort | uniq -c | sort -k2 > "$OUT/lint.summary"
cat "$OUT/lint.summary"
exit $rc
