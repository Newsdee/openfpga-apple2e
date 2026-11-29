#!/bin/sh
# run_tb_dsk_storage.sh - build + run the storage-level DSK->WOZ integration
# TB (PLAN_DSK_WOZ_IMPORT_2026-11-27 §5.1).
#
# Run from MSYS2:  cd apple2e-pocket-dsk/verilog && bash run_tb_dsk_storage.sh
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

S=$ROOT/src/fpga/core/apple2e
MD=obj_dir_tb_dsk_storage
mkdir -p "$MD"
EX="$MD/Vtb_dsk_storage.exe"
build() {
    verilator_bin --binary --timing -j 4 \
        --top tb_dsk_storage \
        -Wno-fatal -Wno-undriven -Wno-unused -Wno-latch -Wno-width -Wno-style \
        -Wno-PINMISSING \
        -CFLAGS "-O2" \
        --Mdir "$MD" \
        $S/sdram_storage.v $S/dsk_woz_conv.v $S/dsk_track_encode.v \
        $S/sdram_word_owner.v $S/sdram_sector_fetch.v $S/woz_mount_ctl.v \
        $S/slot_fifo.v $S/disk_store.v $S/disk_verifier.v \
        $S/io_sdram_pocket.v \
        $ROOT/src/fpga/apf/common.v \
        tb/tb_dram_model.sv stubs/altsyncram_sim.v \
        tb/tb_dsk_storage.sv >> "$MD/build.log" 2>&1
}
: > "$MD/build.log"
if ! build; then
    echo "## BUILD FAILED (see $MD/build.log)"
    tail -25 "$MD/build.log"
    exit 1
fi

# run from the REPO ROOT (golden hex paths are CWD-relative)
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
