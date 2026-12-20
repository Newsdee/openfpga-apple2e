#!/bin/sh
# run_tb_versus_4b.sh - Versus Stage 4B DIFFERENTIAL: experimental shared
# SRAM scheduler (candidate, drives the real machine RAM inputs) vs two
# golden oracle banks, compared at every actual CPU/video consumption edge.
#
# Environment facts: see run_tb_versus_4a.sh header (make.exe shim, in-shell
# TMP exports, VERILATOR_ROOT, CWD=verilog/ for CWD-relative $readmemh ROM
# paths, strip-before-exec for the endpoint layer). Run from MSYS2:
#   cd apple2e-pocket-versus/verilog && bash run_tb_versus_4b.sh
# Acceptance scale (expert): CYC=5000000 bash run_tb_versus_4b.sh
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

MD=obj_dir_tb_versus_4b
rm -rf "$MD"
mkdir -p "$MD"
EX="$MD/obj_dir/Vtb_versus_4b.exe"

if ! verilator_bin --binary --timing \
    --top tb_versus_4b \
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
    tb/sram_model_2016.v \
    tb/sram_scheduler.v \
    tb/tb_versus_4b.sv > "$MD/build.log" 2>&1; then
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

CYC=${CYC:-500000}
fail=0

run_cfg() {
    # $1 = label, rest = plusargs
    lbl="$1"; shift
    log="$MD/run_${lbl}.log"
    "$EX" "$@" +CYCLES=$CYC > "$log" 2>&1
    rc=$?
    if grep -q "^FAIL" "$log"; then rc=1; fi
    stats=$(grep "^STATS" "$log" | head -1)
    writes=$(grep "^WRITES" "$log" | head -1)
    gates=$(grep "^GATES" "$log" | head -1)
    verdict=$(grep -E "^PASS|^FAIL" "$log" | head -1)
    printf "## [%-14s] rc=%s\n   %s\n   %s\n   %s\n   %s\n" "$lbl" "$rc" "$stats" "$writes" "$gates" "$verdict"
    [ $rc -ne 0 ] && fail=1
    grep -E "first mismatch|MODE|%Error|FATAL" "$log" | head -3
}

echo "## Stage 4B differential sweep (CYCLES=$CYC)"
# Provisional selection (4A.1): delta=4. Delta=3 is the parameterized
# alternative - run both for the report's delta recommendation.
run_cfg diff-d4 +DELTA=4
run_cfg diff-d3 +DELTA=3
# Lane divergence: B in the AUX bank exercises the upper chip lane + the
# aux oracle bank (both byte lanes carry live traffic).
run_cfg lane-d4 +DELTA=4 +LANEDIV
# Write-first forwarding stress: widen the pending-write window (+FWDELAY)
# so the readback LDA inside prog_a deterministically lands on a pending
# write of the same address - the forwarding path must then keep mm=0.
run_cfg fwstress-d4 +DELTA=4 +FWDELAY=64

echo "## summary: logs in $MD/run_*.log"
echo "## OVERALL: $([ $fail -eq 0 ] && echo PASS || echo FAIL)"
exit $fail
