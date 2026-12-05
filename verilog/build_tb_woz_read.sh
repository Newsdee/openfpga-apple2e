#!/usr/bin/env bash
# Build + run tb_woz_read (Winnie WOZ Disk II read capture).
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
cd "$HERE"
S=../src/fpga/core/apple2e
W=../src/fpga/core/woz
APF=../src/fpga/apf/common.v
APFDAT=../src/fpga/apf/mf_datatable.v
CBR=../src/fpga/core/core_bridge_cmd.v
DRAM=tb/tb_dram_model.sv
SYNC=stubs/altsyncram_sim.v
SUP="$S/sdram_storage.v $S/dsk_woz_conv.v $S/dsk_track_encode.v $S/sdram_word_owner.v $S/sdram_sector_fetch.v $S/sdram_woz_transport.v $S/woz_mount_ctl.v $S/slot_fifo.v $S/disk_store.v $S/disk_verifier.v $S/io_sdram_pocket.v $S/sdram_status_overlay.v $W/disk_ii_rom.v $W/disk_ii_woz.sv $W/flux_drive.v $W/woz_bram.sv $W/woz_cell525.sv $W/woz_floppy_controller.sv $CBR $APF $APFDAT $DRAM $SYNC"
WARN="-Wno-fatal -Wno-undriven -Wno-unused -Wno-width -Wno-style -Wno-latch"
OBJ=obj_dir_tb_woz_read
rm -rf "$OBJ"
echo "=== verilator (lint+gen) ==="
( "$VERILATOR" --binary --timing -j 4 --top tb_woz_read $WARN --Mdir "$OBJ" $SUP tb/tb_woz_read.sv ) > "$OBJ.log" 2>&1
vr=$?
if [ $vr -ne 0 ] || grep -qE "%Error" "$OBJ.log"; then echo "BUILD-FAIL (verilator rc=$vr)"; grep -E "%Error" "$OBJ.log" | head -20; exit 2; fi
echo "=== link ==="
( cd "$OBJ" && "$MAKE" -f "Vtb_woz_read.mk" "Vtb_woz_read" ) >> "$OBJ.log" 2>&1
mr=$?
if [ $mr -ne 0 ] || [ ! -x "$OBJ/Vtb_woz_read.exe" ]; then echo "LINK-FAIL (make rc=$mr)"; tail -8 "$OBJ.log"; exit 3; fi
echo "=== run (from repo root, CWD-relative ROM paths) ==="
ROOT="$(cd "$HERE/.." && pwd)"
( cd "$ROOT" && "$HERE/$OBJ/Vtb_woz_read.exe" 2>&1 )
