#!/usr/bin/env bash
# run_tb_a2o_game.sh - build + run the .a2o Milestone-C unit test (canonical
# controller hook + a2o_game_ctrl). Pure self-driving TB: verilator --binary
# --timing; CWD must be the apple2e-pocket repo root. Exits 0 iff A2O-GAME PASS.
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
rm -rf verilog/obj_tb_a2o_game
"$Q/verilator_bin.exe" --binary --timing --sched-zero-delay -j 4 \
    --top tb_a2o_game \
    -Wno-fatal -Wno-TIMESCALEMOD -Wno-WIDTH \
    machine/osk/virtual_keyboard_controller.sv \
    src/fpga/core/apple2e/a2o_game_ctrl.v \
    verilog/tb/tb_a2o_game.sv \
    -Mdir verilog/obj_tb_a2o_game > verilog/obj_tb_a2o_game.build.log 2>&1
rc=$?
if [ "$rc" != 0 ]; then
    echo "BUILD-FAIL rc=$rc"
    grep -iE "error" verilog/obj_tb_a2o_game.build.log | head -15
    exit 1
fi
echo "build ok"
./verilog/obj_tb_a2o_game/Vtb_a2o_game.exe > verilog/obj_tb_a2o_game.run.log 2>&1
rc=$?
grep -E "TB:" verilog/obj_tb_a2o_game.run.log
if [ "$rc" = 0 ] && grep -q "TB: A2O-GAME PASS" verilog/obj_tb_a2o_game.run.log; then
    echo "TB-RESULT: PASS"
    exit 0
fi
echo "TB-RESULT: FAIL rc=$rc"
exit 1