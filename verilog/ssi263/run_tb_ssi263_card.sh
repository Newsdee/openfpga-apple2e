#!/usr/bin/env bash
# run_tb_ssi263_card.sh - build + run the Milestone-2 gate
# (verilog/ssi263/tb_ssi263_card.sv): production ssi263_card write mailbox and
# IFR ordered event channel, driven by the live timing_generator Q3 and read
# back through a real via6522_v2.
#
# Pure self-driving TB: verilator --binary --timing.
# Exits 0 iff the sim exits 0 and prints CARD_M2_PASS.
#
# The engine's parameter ROM is $readmemh'd from a bare filename, so the exe must
# run with CWD containing ssi263_sc02_rom.mem (workspace AGENTS.md, "ROM
# initialization"); we copy it next to the exe rather than into the repo root.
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
MDIR=verilog/ssi263/build/obj_card
rm -rf "$MDIR"
"$Q/verilator_bin.exe" --binary --timing -j 4 --top tb_ssi263_card \
    -Wno-fatal -Wno-undriven -Wno-unused -Wno-width -Wno-style -Wno-latch \
    --Mdir "$MDIR" \
    machine/timing_generator.v \
    src/fpga/core/phasor/via6522_v2.v \
    src/fpga/core/phasor/ssi/ssi263_xck_ce.sv \
    src/fpga/core/phasor/ssi/ssi263_parameter_rom.sv \
    src/fpga/core/phasor/ssi/ssi263_clock_core.sv \
    src/fpga/core/phasor/ssi/ssi263_control_core.sv \
    src/fpga/core/phasor/ssi/ssi263_source_control.sv \
    src/fpga/core/phasor/ssi/ssi263_native_source.sv \
    src/fpga/core/phasor/ssi/ssi263_native_pitch.sv \
    src/fpga/core/phasor/ssi/ssi263_native_tract.sv \
    src/fpga/core/phasor/ssi/ssi263_native_controller.sv \
    src/fpga/core/phasor/ssi/ssi263_native_engine.sv \
    src/fpga/core/phasor/ssi/ssi263_response_timing.sv \
    src/fpga/core/phasor/ssi/ssi263_bus_wrapper.sv \
    src/fpga/core/phasor/ssi/ssi263_voice.sv \
    src/fpga/core/phasor/ssi/ssi263_stereo_mixer.sv \
    src/fpga/core/phasor/ssi/ssi263_ifr_cdc.sv \
    src/fpga/core/phasor/ssi/ssi263_card.sv \
    verilog/ssi263/tb_ssi263_card.sv \
    > verilog/ssi263/build/build_card.log 2>&1
rc=$?
if [ "$rc" != 0 ]; then
    echo "BUILD-FAIL rc=$rc"
    grep -iE "^%Error" verilog/ssi263/build/build_card.log | head -20
    exit 1
fi
echo "build ok"
# parameter ROM must sit next to the run-time CWD
cp -f src/fpga/core/phasor/ssi/ssi263_sc02_rom.mem "$MDIR"/
# chain rm + link + run (host AV kills freshly linked PEs otherwise)
rm -f "$MDIR/Vtb_ssi263_card.exe"
make -C "$MDIR" -f Vtb_ssi263_card.mk -j 4 > verilog/ssi263/build/link_card.log 2>&1
rc=$?
if [ "$rc" != 0 ]; then
    echo "LINK-FAIL rc=$rc"
    tail -20 verilog/ssi263/build/link_card.log
    exit 1
fi
echo "link ok"
( cd "$MDIR" && ./Vtb_ssi263_card.exe ${SIM_ARGS:-} ) 2>&1 | tee verilog/ssi263/build/run_card.log
rc=${PIPESTATUS[0]}
if [ "$rc" = 0 ] && grep -q "CARD_M2_PASS" verilog/ssi263/build/run_card.log; then
    echo "TB-RESULT: PASS"
    exit 0
fi
echo "TB-RESULT: FAIL rc=$rc (full output in verilog/ssi263/build/run_card.log)"
exit 1
