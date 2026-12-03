#!/usr/bin/env bash
# run_tb_ssi263.sh - build + run the SSI263 dual-socket calibration TB
# (verilog/ssi263/tb_ssi263_calibration.sv, ported from appletini-one @
# a336cfc) against the Pocket-copied modules in core/phasor/ssi/.
#
# STEP-0 DRY RUN (docs/PLAN_PHASOR_SSI263.md): synthetic-trace replay
# (synth/config.txt + synth/stimulus.txt) - proves the ported modules
# compile, reset, accept bus writes (latch check), generate XCK, tick at
# 48 kHz and emit resolved outputs. The full physical-calibration replay
# (G1) needs the tester package SSI263-CAL-PAL-01.zip (not in the repo).
#
# Pure self-driving TB: verilator --binary --timing. Fabric = 133.33 MHz
# (matches AppleTini's documented 133 MHz; see the TB header).
#
# Exits 0 iff the sim exits 0 and prints CALIBRATION_REPLAY_PASS.
# Sim output is retained in verilog/ssi263/build/run.log; the TB's own
# CSV outputs land in verilog/ssi263/synth/.
set -u
cd "$(dirname "$0")/../.."     # repo root
Q=/c/msys64/ucrt64/bin
export PATH=/c/msys64/tmp/makeshim:$Q:/c/msys64/usr/bin:/ucrt64/bin:/usr/bin:$PATH
export TMP=/c/msys64/tmp TEMP=/c/msys64/tmp TMPDIR=/c/msys64/tmp
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
export SHELL=/c/msys64/usr/bin/sh
mkdir -p /c/msys64/tmp/makeshim
cp -f "$Q/mingw32-make.exe" /c/msys64/tmp/makeshim/make.exe

# sim-side ROM copy ($readmemh resolves from the exe CWD = synth/)
cp -f src/fpga/core/phasor/ssi/ssi263_sc02_rom.mem verilog/ssi263/synth/

"$Q/verilator_bin.exe" --version 2>&1 | head -1
mkdir -p verilog/ssi263/build
MDIR=verilog/ssi263/build/obj_ssi263
rm -rf "$MDIR"
"$Q/verilator_bin.exe" --binary --timing -j 4 --top tb_ssi263_calibration \
    -Wno-fatal -Wno-undriven -Wno-unused -Wno-width -Wno-style -Wno-latch \
    --Mdir "$MDIR" \
    src/fpga/core/phasor/ssi/ssi263_bus_wrapper.sv \
    src/fpga/core/phasor/ssi/ssi263_clock_core.sv \
    src/fpga/core/phasor/ssi/ssi263_control_core.sv \
    src/fpga/core/phasor/ssi/ssi263_native_controller.sv \
    src/fpga/core/phasor/ssi/ssi263_native_engine.sv \
    src/fpga/core/phasor/ssi/ssi263_native_pitch.sv \
    src/fpga/core/phasor/ssi/ssi263_native_source.sv \
    src/fpga/core/phasor/ssi/ssi263_native_tract.sv \
    src/fpga/core/phasor/ssi/ssi263_parameter_rom.sv \
    src/fpga/core/phasor/ssi/ssi263_response_timing.sv \
    src/fpga/core/phasor/ssi/ssi263_source_control.sv \
    src/fpga/core/phasor/ssi/ssi263_stereo_mixer.sv \
    src/fpga/core/phasor/ssi/ssi263_voice.sv \
    src/fpga/core/phasor/ssi/ssi263_xck_ce.sv \
    verilog/ssi263/tb_ssi263_calibration.sv \
    > verilog/ssi263/build/build.log 2>&1
rc=$?
if [ "$rc" != 0 ]; then
    echo "BUILD-FAIL rc=$rc"
    grep -iE "error" verilog/ssi263/build/build.log | head -10
    exit 1
fi
echo "build ok"
# chain rm + link + run (host AV kills freshly linked PEs otherwise)
rm -f "$MDIR/Vtb_ssi263_calibration.exe"
make -C "$MDIR" -f Vtb_ssi263_calibration.mk -j 4 > verilog/ssi263/build/link.log 2>&1
rc=$?
if [ "$rc" != 0 ]; then
    echo "LINK-FAIL rc=$rc"
    tail -10 verilog/ssi263/build/link.log
    exit 1
fi
echo "link ok"
# the TB reads config.txt/stimulus.txt from the CWD and writes its CSVs there
cd verilog/ssi263/synth
../../../verilog/ssi263/build/obj_ssi263/Vtb_ssi263_calibration.exe 2>&1 | tee ../build/run.log
rc=${PIPESTATUS[0]}
if [ "$rc" = 0 ] && grep -q "CALIBRATION_REPLAY_PASS" ../build/run.log; then
    echo "TB-RESULT: PASS"
    exit 0
fi
echo "TB-RESULT: FAIL rc=$rc (full output in ../build/run.log)"
exit 1
