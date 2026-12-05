#!/usr/bin/env bash
# run_tb_ssi263_q3gate.sh - build + run the Milestone-1 live Q3 gate
# (verilog/ssi263/tb_ssi263_q3gate.sv). Instantiates the production
# timing_generator (14.311905 MHz machine clock) + the production
# ssi263_xck_ce (133.119993 MHz fabric) and reports the Q3 interval/dwell
# histograms, input-rise vs emitted-enable counts, and the minimum enable
# spacing (>= 62). See docs/SSI263_DUALSOCKET_HARNESS_BRIEF.md v2.
#
# Pure self-driving TB: verilator --binary --timing.
# Exits 0 iff the sim exits 0 and prints Q3GATE_PASS.
set -u
cd "$(dirname "$0")/../.."     # repo root
Q=/c/msys64/ucrt64/bin
export PATH=/c/msys64/tmp/makeshim:$Q:/c/msys64/usr/bin:/ucrt64/bin:/usr/bin:$PATH
export TMP=/c/msys64/tmp TEMP=/c/msys64/tmp TMPDIR=/c/msys64/tmp
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
export SHELL=/c/msys64/usr/bin/sh
mkdir -p /c/msys64/tmp/makeshim
cp -f "$Q/mingw32-make.exe" /c/msys64/tmp/makeshim/make.exe

"$Q/verilator_bin.exe" --version 2>&1 | head -1
mkdir -p verilog/ssi263/build
MDIR=verilog/ssi263/build/obj_q3gate
rm -rf "$MDIR"
"$Q/verilator_bin.exe" --binary --timing -j 4 --top tb_ssi263_q3gate \
    -Wno-fatal -Wno-undriven -Wno-unused -Wno-width -Wno-style -Wno-latch \
    --Mdir "$MDIR" \
    machine/timing_generator.v \
    src/fpga/core/phasor/ssi/ssi263_xck_ce.sv \
    verilog/ssi263/tb_ssi263_q3gate.sv \
    > verilog/ssi263/build/build_q3gate.log 2>&1
rc=$?
if [ "$rc" != 0 ]; then
    echo "BUILD-FAIL rc=$rc"
    grep -iE "error" verilog/ssi263/build/build_q3gate.log | head -20
    exit 1
fi
echo "build ok"
# chain rm + link + run (host AV kills freshly linked PEs otherwise)
rm -f "$MDIR/Vtb_ssi263_q3gate.exe"
make -C "$MDIR" -f Vtb_ssi263_q3gate.mk -j 4 > verilog/ssi263/build/link_q3gate.log 2>&1
rc=$?
if [ "$rc" != 0 ]; then
    echo "LINK-FAIL rc=$rc"
    tail -10 verilog/ssi263/build/link_q3gate.log
    exit 1
fi
echo "link ok"
# the TB is self-driving (no CWD-relative files)
"$MDIR/Vtb_ssi263_q3gate.exe" 2>&1 | tee verilog/ssi263/build/run_q3gate.log
rc=${PIPESTATUS[0]}
if [ "$rc" = 0 ] && grep -q "Q3GATE_PASS" verilog/ssi263/build/run_q3gate.log; then
    echo "TB-RESULT: PASS"
    exit 0
fi
echo "TB-RESULT: FAIL rc=$rc (full output in verilog/ssi263/build/run_q3gate.log)"
exit 1
