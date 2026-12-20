#!/bin/sh
# run_tb_ram_contract.sh - Stage 1 RAM-contract characterization (Versus).
#
# Environment facts (apple2e-pocket/AGENTS.md "Testbenches" + workspace
# AGENTS.md "Verilator harness builds"): native mingw32-make via the make.exe
# shim, TMP/TEMP/TMPDIR exported inside the shell, VERILATOR_ROOT exported,
# C:/msys64/usr/bin on PATH + SHELL=sh (verilated.mk POSIX recipes), pure
# self-driving TB -> --binary --timing. CWD must be verilog/ (the DUT's
# $readmemh ROM paths are CWD-relative: rtl/roms/*.hex).
#
# Run from MSYS2:  cd apple2e-pocket/verilog && bash run_tb_ram_contract.sh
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

MD=obj_dir_tb_ram_contract
rm -rf "$MD"
mkdir -p "$MD"
EX="$MD/obj_dir/Vtb_ram_contract.exe"

if ! verilator_bin --binary --timing -j 4 \
    --top tb_ram_contract \
    -Wno-fatal -Wno-undriven -Wno-unused -Wno-width -Wno-style -Wno-latch \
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
    tb/tb_ram_contract.sv > "$MD/build.log" 2>&1; then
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

# Endpoint note (verified 2026-12-13, owner disabled Defender same evening):
# the endpoint layer DENIES exec of freshly linked UNSTRIPPED large PEs
# (806 KB verilator exe -> rc=126 "Permission denied" at first exec, file
# then quarantined/deleted); the same exe STRIPPED (322 KB) runs fine and
# persists. Small fresh C++ PEs and older exes are unaffected. Always strip
# before exec; if a run dies with rc=126/127 and zero output, re-check this.
strip "$EX" 2>/dev/null || echo "## WARN: strip failed - exec may be endpoint-blocked"

"$EX" > "$MD/run.log" 2>&1
rc=$?
echo "## run exit=$rc; log: $MD/run.log"
echo "## STATS lines: $(grep -c 'STATS' "$MD/run.log")"
echo "## scenario headers: $(grep -c '===' "$MD/run.log")"
grep -E "MISMATCH|FATAL|readmem|SWEEP-ERR|SEED-WARN|%Error" "$MD/run.log" | head -10
echo "## METRIC lines:"
grep "^METRIC" "$MD/run.log"
tail -12 "$MD/run.log"
exit $rc