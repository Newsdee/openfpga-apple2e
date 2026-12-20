#!/bin/sh
# run_tb_sram_frontend.sh - Versus Stage 2 differential TB (S2.5):
# apple2_memory_frontend SRAM backend (+ sram_model_2016) vs the shipping
# M10K bank, identical stimulus, per-cycle comparison, P0-P6 phases.
#
# Environment facts: see run_tb_ram_contract.sh header (make.exe shim, TMP
# exports inside the shell, VERILATOR_ROOT, CWD must be verilog/ for the
# CWD-relative $readmemh ROM paths, strip-before-exec for the endpoint
# layer). Run from MSYS2:  cd apple2e-pocket-versus/verilog &&
# bash run_tb_sram_frontend.sh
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

# make.exe shim (verilated.mk's link step calls bare `make`)
if [ ! -f /c/msys64/tmp/makeshim/make.exe ]; then
    mkdir -p /c/msys64/tmp/makeshim
    cp -f /c/msys64/ucrt64/bin/mingw32-make.exe /c/msys64/tmp/makeshim/make.exe
fi

# stage the CWD-relative ROMs (canonical source: src/fpga/rtl/roms/)
mkdir -p rtl/roms
for r in apple2e.hex video2.hex ram_zero_64k.hex; do
    if [ ! -f "rtl/roms/$r" ]; then
        cp -f "$ROOT/src/fpga/rtl/roms/$r" "rtl/roms/$r" || { echo "stage $r failed"; exit 1; }
    fi
done

MD=obj_dir_tb_sram_frontend
rm -rf "$MD"
mkdir -p "$MD"
EX="$MD/obj_dir/Vtb_sram_frontend.exe"

if ! verilator_bin --binary --timing -j 4 \
    --top tb_sram_frontend \
    -Wno-fatal -Wno-undriven -Wno-unused -Wno-style -Wno-latch \
    -CFLAGS "-O2" \
    --Mdir "$MD/obj_dir" \
    "$M/apple2.v" \
    "$M/apple2_font_rom.v" \
    "$M/ramcard.v" \
    "$M/rom.v" \
    "$M/timing_generator.v" \
    "$M/video_generator.v" \
    "$M/cpu/nmos6502/cpu_65c02.sv" \
    "$M/cpu/nmos6502/cpu_alu.sv" \
    "$M/cpu/wdc65c02/cpu_65c02.sv" \
    "$M/cpu/wdc65c02/cpu_alu.sv" \
    "$S/reboot_ctl.v" \
    "$S/ram_sweep_ctl.v" \
    "$S/apple2e_ram_bank.v" \
    "$S/sram_backend.v" \
    "$S/apple2_memory_frontend.v" \
    tb/sram_model_2016.v \
    tb/tb_sram_frontend.sv > "$MD/build.log" 2>&1; then
    echo "## BUILD FAILED (see $MD/build.log)"
    grep -E "%Error" "$MD/build.log" | head -20
    tail -15 "$MD/build.log"
    exit 1
fi

if [ ! -f "$EX" ]; then
    echo "## LINK FAILED (no exe; check $MD/build.log)"
    tail -10 "$MD/build.log"
    exit 1
fi

# Endpoint note (verified 2026-12-13): freshly linked UNSTRIPPED large PEs
# are denied exec (rc=126/127); the stripped exe runs fine. Always strip.
strip "$EX" 2>/dev/null || echo "## WARN: strip failed - exec may be endpoint-blocked"

"$EX" > "$MD/run.log" 2>&1
rc=$?
# Verilator 5.050 ignores the $finish(N) argument for the exit code - derive
# the verdict from the log so a FAIL never reports rc=0.
if grep -q "^FAIL" "$MD/run.log"; then rc=1; fi
echo "## run exit=$rc; log: $MD/run.log"
echo "## phase banners: $(grep -cE '^P[0-6]:' "$MD/run.log")"
grep -E "MISMATCH|FATAL|EXP-|SWEEP|readmem|%Error" "$MD/run.log" | head -12
echo "## METRIC lines:"
grep "^METRIC" "$MD/run.log"
echo "## verdict:"
grep -E "^PASS|^FAIL|^DONE" "$MD/run.log"
tail -8 "$MD/run.log"
exit $rc
