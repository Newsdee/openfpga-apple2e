#!/usr/bin/env bash
# run_tb_phasor_modeswitch.sh - build + run the slot-4 PHASOR mode-switch
# gate (tb_phasor_modeswitch.sv). Pure self-driving TB: verilator --binary
# --timing; CWD must be the apple2e-pocket repo root.
#
# NOTE: this TB instantiates only the PHASOR card (the legacy MOCKINGBOARD
# card was removed 2026-12-02); the expected Port-B readback values are
# derived from the via6522_v2 reset state.
#
# Exits 0 iff the sim exits 0 and prints PHASOR-MODESWITCH ALL CHECKS PASSED.
# Full simulator output is retained in obj_tb_phasor_modeswitch.run.log.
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
rm -rf obj_tb_phasor_modeswitch
"$Q/verilator_bin.exe" --binary --timing -j 4 --top tb_phasor_modeswitch \
    -Wno-fatal -Wno-undriven -Wno-unused -Wno-width -Wno-style -Wno-latch \
    '+define+SSI_ENABLE' \
    '+define+SSI_ROM_PATH="src/fpga/core/phasor/ssi/ssi263_sc02_rom.mem"' \
    --Mdir obj_tb_phasor_modeswitch \
    src/fpga/core/phasor/phasor.v \
    src/fpga/core/phasor/via6522_v2.v \
    src/fpga/core/phasor/YM2149.sv \
    src/fpga/core/phasor/ssi/ssi263_bus_wrapper.sv \
    src/fpga/core/phasor/ssi/ssi263_card.sv \
    src/fpga/core/phasor/ssi/ssi263_clock_core.sv \
    src/fpga/core/phasor/ssi/ssi263_control_core.sv \
    src/fpga/core/phasor/ssi/ssi263_ifr_cdc.sv \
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
    verilog/tb/tb_phasor_modeswitch.sv \
    > obj_tb_phasor_modeswitch.build.log 2>&1
rc=$?
if [ "$rc" != 0 ]; then
    echo "BUILD-FAIL rc=$rc"
    grep -iE "error" obj_tb_phasor_modeswitch.build.log | head -10
    exit 1
fi
echo "build ok"
# chain rm + link + run (host AV kills freshly linked PEs otherwise)
rm -f obj_tb_phasor_modeswitch/Vtb_phasor_modeswitch.exe
make -C obj_tb_phasor_modeswitch -f Vtb_phasor_modeswitch.mk -j 4 > obj_tb_phasor_modeswitch.link.log 2>&1
rc=$?
if [ "$rc" != 0 ]; then
    echo "LINK-FAIL rc=$rc"
    tail -10 obj_tb_phasor_modeswitch.link.log
    exit 1
fi
echo "link ok"
./obj_tb_phasor_modeswitch/Vtb_phasor_modeswitch.exe 2>&1 | tee obj_tb_phasor_modeswitch.run.log
rc=${PIPESTATUS[0]}
if [ "$rc" = 0 ] && grep -q "PHASOR-MODESWITCH ALL CHECKS PASSED" obj_tb_phasor_modeswitch.run.log; then
    echo "TB-RESULT: PASS"
    exit 0
fi
echo "TB-RESULT: FAIL rc=$rc (full output in obj_tb_phasor_modeswitch.run.log)"
exit 1
