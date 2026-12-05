#!/bin/sh
# 3 critical M0 TBs against the hardened sdram_storage (FIFO 512, timeout 16384)
set -u
export PATH=/c/msys64/tmp/makeshim:/c/msys64/ucrt64/bin:/c/msys64/usr/bin:/usr/bin:$PATH
export TMP=/c/msys64/tmp TEMP=/c/msys64/tmp TMPDIR=/c/msys64/tmp
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
export SHELL=/c/msys64/usr/bin/sh
mkdir -p /c/msys64/tmp/makeshim
cp -f /c/msys64/ucrt64/bin/mingw32-make.exe /c/msys64/tmp/makeshim/make.exe 2>/dev/null || true
HERE=/e/MiSTer/Apple-II_FPGAdev/apple2e-pocket/verilog
cd "$HERE" || exit 1
VERILATOR=/c/msys64/ucrt64/bin/verilator_bin
MAKE=/c/msys64/ucrt64/bin/mingw32-make.exe
S=../src/fpga/core/apple2e
W=../src/fpga/core/woz
APF=../src/fpga/apf/common.v
APFDAT=../src/fpga/apf/mf_datatable.v
CBR=../src/fpga/core/core_bridge_cmd.v
DRAM=tb/tb_dram_model.sv
SYNC=stubs/altsyncram_sim.v
SUP="$S/sdram_storage.v $S/dsk_woz_conv.v $S/dsk_track_encode.v $S/sdram_word_owner.v $S/sdram_sector_fetch.v $S/sdram_woz_transport.v $S/woz_mount_ctl.v $S/slot_fifo.v $S/disk_store.v $S/disk_verifier.v $S/io_sdram_pocket.v $S/sdram_status_overlay.v $W/disk_ii_rom.v $W/disk_ii_woz.sv $W/flux_drive.v $W/woz_bram.sv $W/woz_cell525.sv $W/woz_floppy_controller.sv $CBR $APF $APFDAT $DRAM $SYNC"
WARN_FLAGS="-Wno-fatal -Wno-undriven -Wno-unused -Wno-width -Wno-style -Wno-latch"
overall=0
for entry in "tb_slot_fifo|SLOT FIFO PASS" "tb_disk_store|DISK STORE PASS" "tb_top_storage|TOP STORAGE PASS"; do
  top="${entry%%|*}"; marker="${entry##*|}"
  obj=obj_dir_${top}_hardened
  rm -rf "$obj"; mkdir -p "$obj"
  ( "$VERILATOR" --binary --timing -j 4 --top "$top" $WARN_FLAGS --Mdir "$obj" $SUP "tb/$top.sv" ) >"$obj.bld" 2>&1
  vr=$?
  if [ $vr -ne 0 ] || grep -q "%Error" "$obj.bld"; then
    echo "BUILD-FAIL $top (rc=$vr)"; grep "%Error" "$obj.bld" | head -4; overall=1; continue
  fi
  ( cd "$obj" && "$MAKE" -f "V${top}.mk" "V${top}" ) >>"$obj.bld" 2>&1 || { echo "LINK-FAIL $top"; overall=1; continue; }
  out="$( cd "$obj" && "./V${top}.exe" 2>&1 )"; rc=$?
  if [ $rc -eq 127 ] || [ -z "$out" ]; then
    rm -f "$obj/V${top}.exe"
    ( cd "$obj" && "$MAKE" -f "V${top}.mk" "V${top}" ) >>"$obj.bld" 2>&1
    out="$( cd "$obj" && "./V${top}.exe" 2>&1 )"; rc=$?
  fi
  if [ $rc -eq 0 ] && echo "$out" | grep -qF "$marker"; then
    echo "PASS $top [$marker]"; echo "$out" | grep -iE "pass|checks|rows" | tail -3
  else
    echo "FAIL $top (rc=$rc)"; echo "$out" | tail -5; overall=1
  fi
done
echo "HARDENED3 SUITE: $( [ $overall -eq 0 ] && echo ALL-PASS || echo FAILURES )"
