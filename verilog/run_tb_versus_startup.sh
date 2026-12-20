#!/bin/sh
# run_tb_versus_startup.sh - Versus Stage 4C Track 2b: functional verification of
# versus_startup (dual-machine cold-start pin-master) + sram_owner_wrapper
# (physical ownership mux). LIGHTWEIGHT: no apple2 machines, no ROM staging -
# pure SRAM pin control + sram_model_2016 chip. Machine clock 14.31818 MHz
# (69.8414 ns period) per the SRAM timing budget.
# Run from MSYS2:  cd apple2e-pocket-versus/verilog && bash run_tb_versus_startup.sh
set -u
export PATH=/c/msys64/tmp/makeshim:/c/msys64/ucrt64/bin:/c/msys64/usr/bin:$PATH
export TMP=/c/msys64/tmp
export TEMP=/c/msys64/tmp
export TMPDIR=/c/msys64/tmp
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
export SHELL=/c/msys64/usr/bin/sh

cd "$(dirname "$0")" || exit 1
S=../src/fpga/core/apple2e

# make.exe shim (verilated.mk's link step calls bare `make`)
if [ ! -f /c/msys64/tmp/makeshim/make.exe ]; then
    mkdir -p /c/msys64/tmp/makeshim
    cp -f /c/msys64/ucrt64/bin/mingw32-make.exe /c/msys64/tmp/makeshim/make.exe
fi

MD=obj_dir_tb_versus_startup
rm -rf "$MD"
mkdir -p "$MD"
RESULTS=results_tb_versus_startup
mkdir -p "$RESULTS"
EX="$MD/obj_dir/Vtb_versus_startup.exe"

if ! verilator_bin --binary --timing \
    --top tb_versus_startup \
    -Wno-fatal -Wno-undriven -Wno-unused -Wno-style -Wno-latch \
    -CFLAGS "-O2" \
    --Mdir "$MD/obj_dir" \
    "$S/versus_startup.v" \
    "$S/sram_owner_wrapper.v" \
    tb/sram_model_2016.v \
    tb/tb_versus_startup.sv > "$MD/build.log" 2>&1; then
    echo "## BUILD FAILED (see $MD/build.log)"
    grep -E "%Error" "$MD/build.log" | head -30
    tail -20 "$MD/build.log"
    exit 1
fi
if [ ! -f "$EX" ]; then
    echo "## LINK FAILED (no exe; check $MD/build.log)"; tail -10 "$MD/build.log"; exit 1
fi
# Endpoint layer denies exec of freshly linked UNSTRIPPED large PEs (rc 126/127).
strip "$EX" 2>/dev/null || echo "## WARN: strip failed - exec may be endpoint-blocked"

LOG="$RESULTS/run_startup.log"
"$EX" > "$LOG" 2>&1
rc=$?
cat "$LOG"
npass=$(grep -c "^PASS" "$LOG")
nfail=$(grep -c "^FAIL" "$LOG")
banner=$(grep -E "TB_VERSUS_STARTUP (PASS|FAIL)" "$LOG" | head -1)
echo "## summary: rc=$rc PASS_lines=$npass FAIL_lines=$nfail"
echo "## $banner"
if [ $rc -eq 0 ] && [ "$npass" -ge 1 ] && [ "$nfail" -eq 0 ] && echo "$banner" | grep -q PASS; then
    echo "## OVERALL: PASS"
    exit 0
else
    echo "## OVERALL: FAIL"
    exit 1
fi