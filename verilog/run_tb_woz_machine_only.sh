#!/usr/bin/env bash
# run_tb_woz_machine_only.sh - build + run tb_woz_machine (WOZ engine DUT)
# Same env/build recipe as run_m0m1_regress.sh, single TB.
set -uo pipefail

export PATH=/c/msys64/tmp/makeshim:/c/msys64/ucrt64/bin:/c/msys64/usr/bin:/usr/bin:$PATH
export TMP=/c/msys64/tmp TEMP=/c/msys64/tmp TMPDIR=/c/msys64/tmp
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
export SHELL=/c/msys64/usr/bin/sh
mkdir -p /c/msys64/tmp/makeshim
cp -f /c/msys64/ucrt64/bin/mingw32-make.exe /c/msys64/tmp/makeshim/make.exe 2>/dev/null || true

VERILATOR=/c/msys64/ucrt64/bin/verilator_bin
MAKE=/c/msys64/ucrt64/bin/mingw32-make.exe

HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/.." && pwd)"
cd "$HERE"

S=../src/fpga/core/apple2e
W=../src/fpga/core/woz
APF=../src/fpga/apf/common.v
APFDAT=../src/fpga/apf/mf_datatable.v
CBR=../src/fpga/core/core_bridge_cmd.v
DRAM=tb/tb_dram_model.sv
SYNC=stubs/altsyncram_sim.v
SUP="$S/sdram_storage.v $S/dsk_woz_conv.v $S/dsk_track_encode.v $S/sdram_word_owner.v $S/sdram_sector_fetch.v $S/sdram_woz_transport.v $S/woz_mount_ctl.v $S/slot_fifo.v $S/disk_store.v $S/disk_verifier.v $S/io_sdram_pocket.v $S/sdram_status_overlay.v $W/disk_ii_rom.v $W/disk_ii_woz.sv $W/flux_drive.v $W/woz_bram.sv $W/woz_cell525.sv $W/woz_floppy_controller.sv $CBR $APF $APFDAT $DRAM $SYNC"

WARN_FLAGS="-Wno-fatal -Wno-undriven -Wno-unused -Wno-width -Wno-style -Wno-latch"

top=tb_woz_machine
obj=obj_dir_wovl_$top
log="$obj.log"
exe="$obj/V$top.exe"
rm -rf "$obj"

( "$VERILATOR" --binary --timing -j 4 --top "$top" $WARN_FLAGS --Mdir "$obj" $SUP tb/$top.sv ) >"$log" 2>&1
vr=$?
if [ $vr -ne 0 ] || grep -qE "%Error" "$log"; then
    echo "BUILD-FAIL $top (rc=$vr)"; grep -E "%Error" "$log" | head -5; exit 2
fi
( cd "$obj" && "$MAKE" -f "V$top.mk" "V$top" ) >>"$log" 2>&1
mr=$?
if [ $mr -ne 0 ] || [ ! -x "$exe" ]; then
    echo "LINK-FAIL $top (make rc=$mr)"; tail -5 "$log"; exit 3
fi
out="$( cd "$ROOT" && "$exe" 2>&1 )"; runrc=$?
if [ $runrc -eq 127 ] || [ -z "$out" ]; then
    rm -f "$exe"
    ( cd "$obj" && "$MAKE" -f "V$top.mk" "V$top" ) >>"$log" 2>&1
    [ -x "$exe" ] || { echo "RELINK-FAIL $top"; exit 4; }
    out="$( cd "$ROOT" && "$exe" 2>&1 )"; runrc=$?
fi
if echo "$out" | grep -qiE "fatal:|Assertion failed|%Error|Simulation halted|\$stop"; then
    echo "FAIL $top (hard)"; echo "$out" | grep -iE "fatal|Assertion|%Error|halted|stop" | head -4; exit 1
fi
if [ $runrc -eq 0 ] && echo "$out" | grep -qF "ALL PASS"; then
    echo "PASS $top"
    echo "$out" | tail -6
    exit 0
fi
echo "FAIL $top (rc=$runrc)"; echo "$out" | tail -8; exit 1
