#!/bin/sh
# run_tb_versus_4b1_ctl.sh - Versus Stage 4B.1 P2 CONTROLLED-STIMULUS harness
# for the experimental shared SRAM scheduler (expert Q1/Q2 verdict 2026-12-15).
# TWO real timing_generator instances provide realistic ss word5 consume timing;
# synthetic machine-facing we/addr/di/aux drive the scheduler DIRECTLY (no
# apple2, no ROMs). Tests: same-address newest-match forwarding (FWD),
# intentional full-boundary reject-at-full (FULL, the P3 RED feed), and
# continuous dual-machine capacity (CAP) at delta=3 AND delta=4.
#
# This harness is SEPARATE from the dual-machine differential
# (run_tb_versus_4b1.sh), which is preserved unchanged.
#
# Environment facts: see run_tb_versus_4a.sh header (make.exe shim, in-shell
# TMP exports, VERILATOR_ROOT, strip-before-exec for the endpoint layer). Run
# from MSYS2:  cd apple2e-pocket-versus/verilog && bash run_tb_versus_4b1_ctl.sh
# Depth sweep (P4):  DEPTH=4 bash run_tb_versus_4b1_ctl.sh   (compile-time -G)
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

# make.exe shim (verilated.mk's link step calls bare `make`)
if [ ! -f /c/msys64/tmp/makeshim/make.exe ]; then
    mkdir -p /c/msys64/tmp/makeshim
    cp -f /c/msys64/ucrt64/bin/mingw32-make.exe /c/msys64/tmp/makeshim/make.exe
fi

MD=obj_dir_tb_versus_4b1_ctl
rm -rf "$MD"
mkdir -p "$MD"
# Expert P1-1 convention: persistent results OUTSIDE the disposable build dir;
# names carry depth + delta + cycle count. DEPTH is a COMPILE-time FIFO_DEPTH
# override (-GFIFO_DEPTH) for the P4 sweep; it must match the elaborated depth.
RESULTS=results_tb_versus_4b1_ctl
mkdir -p "$RESULTS"
DEPTH=${DEPTH:-8}
EX="$MD/obj_dir/Vtb_versus_4b1_ctl.exe"

if ! verilator_bin --binary --timing \
    --top tb_versus_4b1_ctl \
    -GFIFO_DEPTH=$DEPTH \
    -Wno-fatal -Wno-undriven -Wno-unused -Wno-style -Wno-latch \
    -CFLAGS "-O2" \
    --Mdir "$MD/obj_dir" \
    "$M/timing_generator.v" \
    tb/sram_scheduler.v \
    tb/sram_model_2016.v \
    tb/tb_versus_4b1_ctl.sv > "$MD/build.log" 2>&1; then
    echo "## BUILD FAILED (see $MD/build.log)"
    grep -E "%Error|%Warning" "$MD/build.log" | head -30
    tail -20 "$MD/build.log"
    exit 1
fi
if [ ! -f "$EX" ]; then
    echo "## LINK FAILED (no exe; check $MD/build.log)"; tail -10 "$MD/build.log"; exit 1
fi
# Endpoint layer denies exec of freshly linked UNSTRIPPED large PEs (rc 126/127).
strip "$EX" 2>/dev/null || echo "## WARN: strip failed - exec may be endpoint-blocked"

CYC=${CYC:-200000}
fail=0

run_cfg() {
    # $1 = label, rest = plusargs
    lbl="$1"; shift
    log="$RESULTS/run_${lbl}_depth${DEPTH}_cyc${CYC}.log"
    "$EX" "$@" +CYCLES=$CYC > "$log" 2>&1
    rc=$?
    # Expert P1-1: pass requires an explicit PASS banner AND exit 0 AND no FAIL.
    npass=$(grep -c "^PASS" "$log")
    nfail=$(grep -c "^FAIL" "$log")
    if [ "$rc" -ne 0 ] || [ "$npass" -lt 1 ] || [ "$nfail" -ne 0 ]; then rc=1; fi
    harness=$(grep "^CTL harness" "$log" | head -1)
    fwd=$(grep -E "^PASS fwd|^FAIL fwd" "$log" | head -1)
    lane=$(grep -E "^PASS lane|^FAIL lane" "$log" | head -1)
    full=$(grep -E "^PASS full|^FAIL full" "$log" | head -1)
    wrap=$(grep -E "^PASS wrap|^FAIL wrap" "$log" | head -1)
    prio=$(grep -E "^PASS prio|^FAIL prio" "$log" | head -1)
    cap=$(grep "^CAP " "$log" | head -1)
    verdict=$(grep -E "^PASS versus|^FAIL versus" "$log" | head -1)
    printf "## [%-8s] rc=%s\n   %s\n   %s\n   %s\n   %s\n   %s\n   %s\n   %s\n   %s\n" \
        "$lbl" "$rc" "$harness" "$fwd" "$lane" "$full" "$wrap" "$prio" "$cap" "$verdict"
    [ $rc -ne 0 ] && fail=1
    grep -E "%Error|FATAL" "$log" | head -3
}

echo "## Stage 4B.1 P2 controlled-harness sweep (depth=$DEPTH CYCLES=$CYC)"
# Capacity is measured at BOTH deltas (expert: retain delta=4 provisionally,
# select the final offset from saturation/service data). CAP runs in its OWN
# invocation per delta: the RTL cwait_max is a MONOTONIC max register, so the
# FWD/FULL stress_delay tests (which climb cwait_cnt) would otherwise pollute
# CAP's starvation delta - each exe start begins with cwait_max=0. Directed
# FWD/FULL run separately (delta-insensitive, repeated for symmetry).
run_cfg ctl-d4-cap +DELTA=4 +CAPONLY
run_cfg ctl-d4-dir +DELTA=4 +NOCAP
run_cfg ctl-d3-cap +DELTA=3 +CAPONLY
run_cfg ctl-d3-dir +DELTA=3 +NOCAP

echo "## summary: persistent logs in $RESULTS/ (build log: $MD/build.log)"
echo "## OVERALL: $([ $fail -eq 0 ] && echo PASS || echo FAIL)"
exit $fail