#!/bin/sh
# run_tb_versus_4a.sh - Versus Stage 4A stagger/occupancy characterization.
# TWO real apple2 cores + independent golden banks; sweeps the machine_ce
# startup stagger delta and the reset-only negative control. ONE CONFIG PER
# RUN (the ce stagger is one-time and must not be reapplied per cold reset),
# so the exe is built once and run repeatedly with +DELTA / +NEGCTRL plusargs.
#
# Environment facts: see run_tb_ram_contract.sh header (make.exe shim, in-shell
# TMP exports, VERILATOR_ROOT, CWD=verilog/ for CWD-relative $readmemh ROM
# paths, strip-before-exec for the endpoint layer). Run from MSYS2:
#   cd apple2e-pocket-versus/verilog && bash run_tb_versus_4a.sh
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

# stage CWD-relative ROMs (canonical source: src/fpga/rtl/roms/)
mkdir -p rtl/roms
for r in apple2e.hex video2.hex ram_zero_64k.hex; do
    if [ ! -f "rtl/roms/$r" ]; then
        cp -f "$ROOT/src/fpga/rtl/roms/$r" "rtl/roms/$r" || { echo "stage $r failed"; exit 1; }
    fi
done

MD=obj_dir_tb_versus_4a
rm -rf "$MD"
mkdir -p "$MD"
EX="$MD/obj_dir/Vtb_versus_4a.exe"

if ! verilator_bin --binary --timing \
    --top tb_versus_4a \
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
    tb/tb_versus_4a.sv > "$MD/build.log" 2>&1; then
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

CYC=${CYC:-50000}
fail=0

run_cfg() {
    # $1 = label, rest = plusargs
    lbl="$1"; shift
    log="$MD/run_${lbl}.log"
    "$EX" "$@" +CYCLES=$CYC > "$log" 2>&1
    rc=$?
    if grep -q "^FAIL" "$log"; then rc=1; fi
    stats=$(grep "^STATS" "$log" | head -1)
    verdict=$(grep -E "^PASS|^FAIL|^INFO" "$log" | head -1)
    printf "## [%-14s] rc=%s\n   %s\n   %s\n" "$lbl" "$rc" "$stats" "$verdict"
    [ $rc -ne 0 ] && fail=1
    grep -E "XCHK|%Error|FATAL|MISMATCH" "$log" | head -3
}

echo "## Stage 4A.1 characterization sweep (CYCLES=$CYC)"
# F1 negative control: reset-only stagger must STILL collide
run_cfg neg-d3 +NEGCTRL +DELTA=3
# F1 fix: machine_ce startup stagger; map the collision-free offset region on
# REAL machines (PHI0 varies 13-16, so the idealized {0,7} prediction must be
# confirmed, not assumed). Expert: delta=3,4 first; sweep 1..8 to find offset 7.
run_cfg ce-d1 +DELTA=1
run_cfg ce-d2 +DELTA=2
run_cfg ce-d3 +DELTA=3
run_cfg ce-d4 +DELTA=4
run_cfg ce-d5 +DELTA=5
run_cfg ce-d6 +DELTA=6
run_cfg ce-d7 +DELTA=7
run_cfg ce-d8 +DELTA=8
# Robustness at delta=4 (PROVISIONAL selection; delta=3 is the parameterized
# alternative). Expert 4A.1: repeat robustness at delta=4 before final choice.
# mode-congruence (true DHGR/Text80/HGR/mixed) + stall isolation + write
# pressure + independent-reset/wait/stall + divergent write traffic.
run_cfg mode-d4  +MODETEST  +DELTA=4
run_cfg stall-d4 +STALLTEST +DELTA=4
run_cfg wwrite-d4 +WWRITE   +DELTA=4
run_cfg robust-d4 +ROBUST   +DELTA=4
run_cfg wtraffic-d4 +WTRAFFIC +DELTA=4

echo "## summary: logs in $MD/run_*.log"
echo "## OVERALL: $([ $fail -eq 0 ] && echo PASS || echo FAIL)"
exit $fail