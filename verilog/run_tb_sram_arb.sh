#!/bin/sh
# run_tb_sram_arb.sh - Versus Stage 4 SRAM arbitration feasibility study.
# Standalone: two access-pattern generators share one sram_model_2016 through a
# candidate arbiter; sweeps the phase stagger delta and checks collision-free
# scheduling + service correctness. No machine core, no ROMs (the TB seeds the
# chip model directly), so the build is light.
#
# Environment facts: see run_tb_sram_frontend.sh header (make.exe shim, TMP
# exports inside the shell, VERILATOR_ROOT, strip-before-exec for the endpoint
# layer). Run from MSYS2:  cd apple2e-pocket-versus/verilog &&
# bash run_tb_sram_arb.sh
set -u
export PATH=/c/msys64/tmp/makeshim:/c/msys64/ucrt64/bin:/c/msys64/usr/bin:$PATH
export TMP=/c/msys64/tmp
export TEMP=/c/msys64/tmp
export TMPDIR=/c/msys64/tmp
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
export SHELL=/c/msys64/usr/bin/sh

cd "$(dirname "$0")" || exit 1

# make.exe shim (verilated.mk's link step calls bare `make`)
if [ ! -f /c/msys64/tmp/makeshim/make.exe ]; then
    mkdir -p /c/msys64/tmp/makeshim
    cp -f /c/msys64/ucrt64/bin/mingw32-make.exe /c/msys64/tmp/makeshim/make.exe
fi

MD=obj_dir_tb_sram_arb
rm -rf "$MD"
mkdir -p "$MD"
EX="$MD/obj_dir/Vtb_sram_arb.exe"

if ! verilator_bin --binary --timing \
    --top tb_sram_arb \
    -Wno-fatal -Wno-undriven -Wno-unused -Wno-style -Wno-latch \
    -CFLAGS "-O2" \
    --Mdir "$MD/obj_dir" \
    tb/sram_model_2016.v \
    tb/tb_sram_arb.sv > "$MD/build.log" 2>&1; then
    echo "## BUILD FAILED (see $MD/build.log)"
    grep -E "%Error" "$MD/build.log" | head -20
    tail -20 "$MD/build.log"
    exit 1
fi

if [ ! -f "$EX" ]; then
    echo "## LINK FAILED (no exe; check $MD/build.log)"
    tail -10 "$MD/build.log"
    exit 1
fi

# Endpoint note: freshly linked UNSTRIPPED large PEs are denied exec (rc 126/127);
# the stripped exe runs fine. Always strip.
strip "$EX" 2>/dev/null || echo "## WARN: strip failed - exec may be endpoint-blocked"

"$EX" > "$MD/run.log" 2>&1
rc=$?
# Verilator 5.050 ignores the $finish(N) argument for the exit code - derive the
# verdict from the log so a FAIL never reports rc=0.
if grep -q "^FAIL" "$MD/run.log"; then rc=1; fi
echo "## run exit=$rc; log: $MD/run.log"
echo "## phases run: $(grep -c '^PHASE' "$MD/run.log")"
echo "## PHASE table:"
grep "^PHASE" "$MD/run.log"
echo "## verdict:"
grep -E "^PASS|^FAIL|ARBITRATION STUDY RESULT|aligned baseline|delta=7|unexpected-collision|service/data|RR conflict" "$MD/run.log"
tail -6 "$MD/run.log"
exit $rc