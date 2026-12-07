#!/usr/bin/env bash
# run_tb_a2o_render.sh - build + run the Milestone D Game-panel rendering
# gate: positions the overlay raster and samples rgb_out for the game panel
# geometry (pure self-driving TB: verilator --binary --timing; CWD must be
# the apple2e-pocket repo root). Exits 0 iff the TB prints A2O-RENDER PASS.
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
rm -rf verilog/obj_tb_a2o_render
"$Q/verilator_bin.exe" --binary --timing --sched-zero-delay -j 4 \
    --top tb_a2o_render \
    -Wno-fatal -Wno-TIMESCALEMOD \
    +incdir+verilog/tb \
    machine/osk/virtual_keyboard_overlay.sv \
    verilog/tb/tb_a2o_render.sv \
    -Mdir verilog/obj_tb_a2o_render > verilog/obj_tb_a2o_render.build.log 2>&1
rc=$?
if [ "$rc" != 0 ]; then
    echo "BUILD-FAIL rc=$rc"
    grep -iE "error|warning" verilog/obj_tb_a2o_render.build.log | head -10
    exit 1
fi
echo "build ok"
./verilog/obj_tb_a2o_render/Vtb_a2o_render.exe > verilog/obj_tb_a2o_render.run.log 2>&1
rc=$?
grep -E "TB:" verilog/obj_tb_a2o_render.run.log
if [ "$rc" = 0 ] && grep -q "TB: A2O-RENDER PASS" verilog/obj_tb_a2o_render.run.log; then
    echo "TB-RESULT: PASS"
    exit 0
fi
echo "TB-RESULT: FAIL rc=$rc"
exit 1