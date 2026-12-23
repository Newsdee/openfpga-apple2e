#!/bin/sh
# run_tb_versus_score_tap.sh - Phase 2a unit verification for
# versus_score_tap.v (config channel CDC + score tap capture/decode).
#
# Pure self-driving SystemVerilog TB (no C++ main) -> verilator --binary
# (unit-ladder fact 3). No machine boot, no ROMs, no WOZ stack: the cfg
# module sees synthetic bridge writes and the tap module sees synthetic
# we/addr/di/aux vectors directly (expert P2-7).
#
# Environment facts: same preamble as run_tb_versus_top_boot.sh (make.exe
# shim, in-shell TMP exports, VERILATOR_ROOT, UCRT64 PATH, strip-before-exec
# for the endpoint layer). Run from MSYS2:
#   cd apple2e-pocket-versus/verilog && bash run_tb_versus_score_tap.sh
set -u
export PATH=/c/msys64/tmp/makeshim:/c/msys64/ucrt64/bin:/c/msys64/usr/bin:$PATH
export TMP=/c/msys64/tmp
export TEMP=/c/msys64/tmp
export TMPDIR=/c/msys64/tmp
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
export SHELL=/c/msys64/usr/bin/sh

cd "$(dirname "$0")" || exit 1
ROOT=..
S="$ROOT/src/fpga/core/apple2e"
A="$ROOT/src/fpga/apf"

# make.exe shim (verilated.mk's link step calls bare `make`)
if [ ! -f /c/msys64/tmp/makeshim/make.exe ]; then
    mkdir -p /c/msys64/tmp/makeshim
    cp -f /c/msys64/ucrt64/bin/mingw32-make.exe /c/msys64/tmp/makeshim/make.exe
fi

MD=${MD:-obj_dir_tb_versus_score_tap}
RESULTS=${RESULTS:-results_tb_versus_score_tap}
mkdir -p "$MD" "$RESULTS"
rm -rf "$MD/obj_dir"
EX="$MD/obj_dir/Vtb_versus_score_tap.exe"

if ! verilator_bin --binary --timing \
    --top tb_versus_score_tap \
    -Wno-fatal -Wno-undriven -Wno-unused -Wno-style -Wno-latch \
    -CFLAGS "-O2" \
    --Mdir "$MD/obj_dir" \
    "$S/versus_score_tap.v" \
    "$A/common.v" \
    tb/tb_versus_score_tap.sv > "$MD/build.log" 2>&1; then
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

LOG="$RESULTS/run_unit.log"
"$EX" > "$LOG" 2>&1
rc=$?
tail -40 "$LOG"
echo "rc=$rc log=$LOG"
if [ "$rc" -ne 0 ]; then
    echo "OVERALL FAIL (exe rc=$rc)"
    exit 1
fi
if ! grep -q "SCORE TAP UNIT PASS" "$LOG"; then
    echo "OVERALL FAIL (missing SCORE TAP UNIT PASS marker)"
    exit 1
fi
echo "OVERALL PASS"
exit 0