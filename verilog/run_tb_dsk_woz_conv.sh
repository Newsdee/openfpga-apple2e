#!/bin/sh
# run_tb_dsk_woz_conv.sh - build + run the DSK->WOZ container-builder TB
# (PLAN_DSK_WOZ_IMPORT_2026-11-27 §3 pass gate).
#
# Golden files come from the host oracle:
#   node tools/dsk2woz/gen_marker.cjs tools/dsk2woz/out
# Run from MSYS2:  cd apple2e-pocket-dsk/verilog && bash run_tb_dsk_woz_conv.sh
set -u
export PATH=/c/msys64/tmp/makeshim:/c/msys64/ucrt64/bin:/c/msys64/usr/bin:$PATH
export TMP=/c/msys64/tmp
export TEMP=/c/msys64/tmp
export TMPDIR=/c/msys64/tmp
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
export SHELL=/c/msys64/usr/bin/sh

cd "$(dirname "$0")" || exit 1
ROOT=..

if [ ! -f /c/msys64/tmp/makeshim/make.exe ]; then
    mkdir -p /c/msys64/tmp/makeshim
    cp -f /c/msys64/ucrt64/bin/mingw32-make.exe /c/msys64/tmp/makeshim/make.exe
fi

if [ ! -f "$ROOT/tools/dsk2woz/out/marker_woz.hex" ]; then
    echo "## generating oracle goldens..."
    (cd "$ROOT" && node tools/dsk2woz/gen_marker.cjs tools/dsk2woz/out) || exit 1
fi

MD=obj_dir_tb_dsk_woz_conv
mkdir -p "$MD"
EX="$MD/obj_dir/Vtb_dsk_woz_conv.exe"
build() {
    verilator_bin --binary --timing -j 4 \
        --top tb_dsk_woz_conv \
        -Wno-fatal -Wno-undriven -Wno-unused -Wno-latch -Wno-width -Wno-style \
        -CFLAGS "-O2" \
        --Mdir "$MD/obj_dir" \
        "$ROOT/src/fpga/core/apple2e/dsk_woz_conv.v" \
        "$ROOT/src/fpga/core/apple2e/dsk_track_encode.v" \
        tb/tb_dsk_woz_conv.sv >> "$MD/build.log" 2>&1
}
: > "$MD/build.log"
if ! build; then
    echo "## BUILD FAILED (see $MD/build.log)"
    tail -25 "$MD/build.log"
    exit 1
fi

cd "$ROOT" || exit 1
"verilog/$EX"
RC=$?
if [ $RC -eq 127 ]; then
    echo "## exit 127 (AV relink window) - relinking and rerunning"
    ( cd verilog && rm -f "$EX" && build ) || exit 1
    "verilog/$EX"
    RC=$?
fi
exit $RC
