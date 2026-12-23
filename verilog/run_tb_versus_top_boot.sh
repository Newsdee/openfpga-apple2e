#!/bin/sh
# run_tb_versus_top_boot.sh - Phase C integrated boot gate for versus_core_top.
#
# Boots the FULL Versus dual-machine top in sim (fake APF host bridge +
# sram_model_2016 on the shared SRAM pins) and gates the things the piece-level
# TBs cannot see: startup self-test completion, Reset Exit -> machine
# liveness, raster activity, and a noise-vs-structure video metric. Written
# after hardware boot #2 (garbled screen) to discriminate RTL-integration bug
# vs real-chip interface issue.
#
# Environment facts: same as run_tb_versus_4b1.sh (make.exe shim, in-shell TMP
# exports, VERILATOR_ROOT, CWD=verilog/ for CWD-relative $readmemh ROM paths,
# strip-before-exec for the endpoint layer). Run from MSYS2:
#   cd apple2e-pocket-versus/verilog && bash run_tb_versus_top_boot.sh
set -u
export PATH=/c/msys64/tmp/makeshim:/c/msys64/ucrt64/bin:/c/msys64/usr/bin:$PATH
export TMP=/c/msys64/tmp
export TEMP=/c/msys64/tmp
export TMPDIR=/c/msys64/tmp
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
export SHELL=/c/msys64/usr/bin/sh

cd "$(dirname "$0")" || exit 1
ROOT=..
M=../machine
S="$ROOT/src/fpga/core/apple2e"
A="$ROOT/src/fpga/apf"

# VERSUS_WOZ variant (WOZ=1): +define+VERSUS_WOZ plus the M0 storage + M1
# engine file set (same modules as run_tb_woz_machine_only.sh) and the SDRAM
# chip model. The default build is untouched: no define, no extra files.
WOZ_EXTRA=""
if [ "${WOZ:-0}" = "1" ]; then
    W="$ROOT/src/fpga/core/woz"
    WOZ_EXTRA="+define+VERSUS_WOZ \
        $S/sdram_storage.v $S/dsk_woz_conv.v $S/dsk_track_encode.v \
        $S/sdram_word_owner.v $S/sdram_sector_fetch.v $S/sdram_woz_transport.v \
        $S/woz_mount_ctl.v $S/slot_fifo.v $S/disk_store.v $S/disk_verifier.v \
        $S/io_sdram_pocket.v \
        $W/disk_ii_rom.v $W/disk_ii_woz.sv $W/flux_drive.v $W/woz_bram.sv \
        $W/woz_cell525.sv $W/woz_floppy_controller.sv \
        tb/tb_dram_model.sv"
fi

# VERSUS_DUALPLAY variant (DP=1, requires WOZ=1): +define+VERSUS_DUALPLAY plus
# the fetch arbiter file. The dual-play block inside versus_core_top lives in
# the VERSUS_WOZ section, so DP without WOZ will not elaborate the B engine.
DP_EXTRA=""
if [ "${DP:-0}" = "1" ]; then
    DP_EXTRA="+define+VERSUS_DUALPLAY $S/vs_sector_arbiter.v"
fi
# Hard guard (expert review 2026-12-21 Q5): the dual-play glue (B engine,
# arbiter, hold FSM) lives in the VERSUS_WOZ section of versus_core_top;
# DP without WOZ is invalid (the RTL ties hold_a/b low as a backstop).
if [ "${DP:-0}" = "1" ] && [ "${WOZ:-0}" != "1" ]; then
    echo "ERROR: DP=1 requires WOZ=1 (dual-play glue lives in the VERSUS_WOZ section)" >&2
    exit 1
fi

# VERSUS_SCORE variant (SCORE=1, expert P2-5): +define+VERSUS_SCORE plus the
# score sources (unconditional modules; instantiations in versus_core_top are
# gated). The overlay file is inert without VERSUS_SBS (the display block is
# SBS-nested), so SCORE-only builds simply compile it uninstantiated.
# Composes with WOZ/DP/SBS: the Phase-2b integration combo is
# WOZ=1 DP=1 SCORE=1 VS_EXTRA="+define+VERSUS_SBS"; the overlay unit TB has
# its own runner (run_tb_versus_score_ov.sh).
# TB score gates require the SCORE GATES RAN marker (enforced below).
SCORE_EXTRA=""
if [ "${SCORE:-0}" = "1" ]; then
    SCORE_EXTRA="+define+VERSUS_SCORE $S/versus_score_tap.v $S/versus_score_overlay.v"
fi

# make.exe shim (verilated.mk's link step calls bare `make`)
if [ ! -f /c/msys64/tmp/makeshim/make.exe ]; then
    mkdir -p /c/msys64/tmp/makeshim
    cp -f /c/msys64/ucrt64/bin/mingw32-make.exe /c/msys64/tmp/makeshim/make.exe
fi

# stage CWD-relative ROMs (canonical source: src/fpga/rtl/roms/)
mkdir -p rtl/roms
for r in apple2e.hex video2.hex ram_zero_64k.hex; do
    if [ ! -f "rtl/roms/$r" ]; then
        cp -f "$ROOT/src/fpga/rtl/roms/$r" "rtl/roms/$r" || { echo "stage $r failed"; exit 1; }
    fi
done

MD=${MD:-obj_dir_tb_versus_top_boot}
RESULTS=${RESULTS:-results_tb_versus_top_boot}
mkdir -p "$MD" "$RESULTS"
rm -rf "$MD/obj_dir"
EX="$MD/obj_dir/Vtb_versus_top_boot.exe"

if ! verilator_bin --binary --timing \
    --top tb_versus_top_boot \
    ${VS_EXTRA:-} \
    ${WOZ_EXTRA} \
    ${DP_EXTRA} \
    ${SCORE_EXTRA} \
    +define+JOY_TO_KEY=1 \
    -Wno-fatal -Wno-undriven -Wno-unused -Wno-style -Wno-latch \
    -CFLAGS "-O2" \
    --Mdir "$MD/obj_dir" \
    "$M/apple2.v" \
    "$M/apple2_font_rom.v" \
    "$M/ramcard.v" \
    "$M/rom.v" \
    "$M/timing_generator.v" \
    "$M/video_generator.v" \
    "$M/keyboard.v" \
    "$M/osk/joy_to_key.v" \
    "$M/osk/virtual_keyboard_controller_q17.sv" \
    "$M/osk/virtual_keyboard_overlay_q17.sv" \
    "$M/cpu/nmos6502/cpu_65c02.sv" \
    "$M/cpu/nmos6502/cpu_alu.sv" \
    "$M/cpu/wdc65c02/cpu_65c02.sv" \
    "$M/cpu/wdc65c02/cpu_alu.sv" \
    "$S/versus_core_top.v" \
    "$S/sram_scheduler.v" \
    "$S/versus_startup.v" \
    "$S/sram_owner_wrapper.v" \
    "$S/apf_stream_video.v" \
    "$S/apf_stream_proto_pll.v" \
    "$S/apple2e_osk.v" \
    "$S/a2o_game_ctrl.v" \
 "$S/a2o_text_cache.v" \
    "$ROOT/src/fpga/core/hid_to_ps2.sv" \
    "$S/apple2e_sdram_pll.v" \
    "$A/common.v" \
    "$ROOT/src/fpga/core/core_bridge_cmd.v" \
    pocket_boot/mf_datatable_sim.v \
    stubs/altera_pll_sim.v \
    stubs/altsyncram_sim.v \
    tb/sram_model_2016.v \
    tb/tb_versus_top_boot.sv > "$MD/build.log" 2>&1; then
    echo "## BUILD FAILED (see $MD/build.log)"
    grep -E "%Error" "$MD/build.log" | head -25
    tail -20 "$MD/build.log"
    exit 1
fi
if [ ! -f "$EX" ]; then
    echo "## LINK FAILED (no exe; check $MD/build.log)"; tail -10 "$MD/build.log"; exit 1
fi
# Endpoint layer denies exec of freshly linked UNSTRIPPED large PEs (rc 126/127).
strip "$EX" 2>/dev/null || echo "## WARN: strip failed - exec may be endpoint-blocked"

LOG="$RESULTS/run_boot.log"
"$EX" "$@" > "$LOG" 2>&1
rc=$?
tail -30 "$LOG"
echo "rc=$rc log=$LOG"
# expert review #2 §7: the runner must PROPAGATE failures - a non-zero exe
# rc or a missing PASS marker is a hard failure (exit 1), not a printed
# opinion. kbdtest runs additionally require the KBDTEST PASS marker, and
# DP=1 runs additionally require the DUALPLAY GATES RAN marker (expert
# verdict 2026-12-21: the dual-play gates must fail the runner explicitly).
KBD=0
for a in "$@"; do
    case "$a" in *kbdtest*) KBD=1 ;; esac
done
if [ "$rc" -ne 0 ]; then
    echo "OVERALL FAIL (exe rc=$rc)"
    exit 1
fi
if ! grep -q "TB_VERSUS_TOP_BOOT PASS" "$LOG"; then
    echo "OVERALL FAIL (missing TB_VERSUS_TOP_BOOT PASS marker)"
    exit 1
fi
if [ "$KBD" -eq 1 ] && ! grep -q "KBDTEST PASS" "$LOG"; then
    echo "OVERALL FAIL (missing KBDTEST PASS marker)"
    exit 1
fi
if [ "${DP:-0}" = "1" ] && ! grep -q "DUALPLAY GATES RAN" "$LOG"; then
    echo "OVERALL FAIL (missing DUALPLAY GATES RAN marker)"
    exit 1
fi
if [ "${SCORE:-0}" = "1" ] && ! grep -q "SCORE GATES RAN" "$LOG"; then
    echo "OVERALL FAIL (missing SCORE GATES RAN marker)"
    exit 1
fi
echo "OVERALL PASS"
exit 0
