#!/bin/sh
# run_tb_versus_4b1.sh - Versus Stage 4B.1 HARDENING of the experimental shared
# SRAM scheduler: the 4B differential (candidate drives the real machine RAM
# inputs vs two golden oracle banks, compared at every consume edge) PLUS the
# expert-review hardening gates - TB-side per-write latency (F1), FIFO
# high-water (F2), per-player commit scoreboard addr/lane/data (F5), and a
# drain + full 262144-byte SRAM-vs-golden compare (F6).
#
# Environment facts: see run_tb_versus_4a.sh header (make.exe shim, in-shell
# TMP exports, VERILATOR_ROOT, CWD=verilog/ for CWD-relative $readmemh ROM
# paths, strip-before-exec for the endpoint layer). Run from MSYS2:
#   cd apple2e-pocket-versus/verilog && bash run_tb_versus_4b1.sh
# Acceptance scale (expert): CYC=5000000 bash run_tb_versus_4b1.sh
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

MD=obj_dir_tb_versus_4b1
rm -rf "$MD"
mkdir -p "$MD"
# Expert P1-1: persistent results OUTSIDE the disposable build dir. $MD is
# rm -rf'd on every build, so scale-specific names alone do NOT preserve prior
# logs; results live here instead. DEPTH must match the TB's compiled
# sram_scheduler FIFO_DEPTH (currently 8; P4 will parameterize it).
RESULTS=results_tb_versus_4b1
mkdir -p "$RESULTS"
DEPTH=${DEPTH:-8}
EX="$MD/obj_dir/Vtb_versus_4b1.exe"

if ! verilator_bin --binary --timing \
    --top tb_versus_4b1 \
    -GFIFO_DEPTH=$DEPTH \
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
    tb/sram_timing_checker.v \
    tb/tb_versus_4b1.sv > "$MD/build.log" 2>&1; then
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
    # Expert P1-1: persistent result names carrying depth + cycle count, in
    # RESULTS (outside the disposable build dir), so 500k / 5M / depth sweeps
    # all coexist and survive a rebuild.
    log="$RESULTS/run_${lbl}_depth${DEPTH}_cyc${CYC}.log"
    "$EX" "$@" +CYCLES=$CYC > "$log" 2>&1
    rc=$?
    # Expert P1-1: a config passes only on an explicit PASS banner AND exit 0
    # AND zero FAIL lines (absence of FAIL alone is not sufficient).
    npass=$(grep -c "^PASS" "$log")
    nfail=$(grep -c "^FAIL" "$log")
    if [ "$rc" -ne 0 ] || [ "$npass" -lt 1 ] || [ "$nfail" -ne 0 ]; then rc=1; fi
    stats=$(grep "^STATS" "$log" | head -1)
    writes=$(grep "^WRITES" "$log" | head -1)
    latency=$(grep "^LATENCY" "$log" | head -1)
    scoreboard=$(grep "^SCOREBOARD" "$log" | head -1)
    saturation=$(grep "^SATURATION" "$log" | head -1)
    gates=$(grep "^GATES" "$log" | head -1)
    verdict=$(grep -E "^PASS|^FAIL" "$log" | head -1)
    printf "## [%-14s] rc=%s\n   %s\n   %s\n   %s\n   %s\n   %s\n   %s\n   %s\n" "$lbl" "$rc" "$stats" "$writes" "$latency" "$scoreboard" "$saturation" "$gates" "$verdict"
    [ $rc -ne 0 ] && fail=1
    grep -E "first mismatch|MODE|%Error|FATAL" "$log" | head -3
}

echo "## Stage 4B.1 hardening sweep (CYCLES=$CYC)"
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
# FWDELAY=64 is an ARTIFICIAL forwarding stress that widens the pending window
# past a depth-4 FIFO's capacity (it overflows depth-4: lost writes); it is a
# depth-8 reference only, NOT production (production stress_delay=0). Run it
# only at DEPTH=8; skip with a note at depth 2/4 (4C correction #1).
if [ "$DEPTH" = "8" ]; then
    run_cfg fwstress-d4 +DELTA=4 +FWDELAY=64
else
    echo "## [fwstress-d4    ] SKIPPED (DEPTH=$DEPTH - FWDELAY=64 reference is depth-8 only)"
fi
# 4B.1-B F7: independent machine-A perturbations (cpu-wait/stall) mid-run;
# B must stay unaffected, the ce stagger must not be reapplied, mm/collide=0.
run_cfg perturb-d4 +DELTA=4 +PERTURB
# P5 (D4) F7: warm-reset machine A INDEPENDENTLY mid-run while B keeps running
# with pending/in-flight writes. The one-time ce stagger must NOT be reapplied,
# B must stay unaffected (consume rate >= 90% of its clean baseline), and A must
# resume (reboot to the ROM reset vector) after release. Scheduler integrity
# (mm/overflow/contention/scoreboard/FULLCMP) is covered by the shared gates.
run_cfg warmrst-d4 +DELTA=4 +WARMRST
# P6 (D5) timing-margin checker on real dual-machine traffic (dynamic Finding-8
# leg + numeric AS6C2016 margins). +TIMING gates the sram_timing_checker instance.
run_cfg timing-d4 +DELTA=4 +TIMING

echo "## summary: persistent logs in $RESULTS/ (build log: $MD/build.log)"
echo "## OVERALL: $([ $fail -eq 0 ] && echo PASS || echo FAIL)"
exit $fail
