#!/usr/bin/env bash
# run_tb_a2o_integration.sh - build + run the .a2o v2 ACCEPTANCE harness:
# real a2o_loader + a2o_text_cache + a2o_game_ctrl + canonical
# virtual_keyboard_controller, end to end (bridge DMA -> loader validate ->
# cache walk -> controller dispatch -> virtual_event). Verifies:
#   A1: page2 cell8 (the 9th command) dispatches its OWN key after paging
#       (the loader's pg_idx is wired to the selected page, exactly like the
#       shipping top; the cache gates its walk on the loader's registered
#       pg_idx_r).
#   A2: profile replacement: cache invalidates, a confirm held through the
#       refill produces ZERO virtual events, and a fresh confirm dispatches
#       exactly the NEW key.
# Controller integration result - reported separately from visual parity
# (run_tb_a2o_visual.sh). CWD must be the repo root.
set -u
cd "$(dirname "$0")/../.."     # repo root
Q=/c/msys64/ucrt64/bin
export PATH=/c/msys64/tmp/makeshim:$Q:/c/msys64/usr/bin:/usr/bin:$PATH
export TMP=/c/msys64/tmp TEMP=/c/msys64/tmp TMPDIR=/c/msys64/tmp
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
export SHELL=/c/msys64/usr/bin/sh
mkdir -p /c/msys64/tmp/makeshim
cp -f "$Q/mingw32-make.exe" /c/msys64/tmp/makeshim/make.exe

"$Q/verilator_bin.exe" --version 2>&1 | head -1
rm -rf verilog/obj_tb_a2o_integration
"$Q/verilator_bin.exe" --binary --timing --sched-zero-delay -j 4 \
    --top tb_a2o_integration \
    -Wno-fatal -Wno-TIMESCALEMOD \
    +incdir+verilog/tb \
    src/fpga/apf/common.v \
    src/fpga/core/apple2e/a2o_loader.v \
    src/fpga/core/apple2e/a2o_text_cache.v \
    src/fpga/core/apple2e/a2o_game_ctrl.v \
    machine/osk/virtual_keyboard_controller.sv \
    verilog/tb/tb_a2o_integration.sv \
    -Mdir verilog/obj_tb_a2o_integration > verilog/obj_tb_a2o_integration.build.log 2>&1
rc=$?
if [ "$rc" != 0 ]; then
    echo "BUILD-FAIL rc=$rc"
    grep -iE "error" verilog/obj_tb_a2o_integration.build.log | head -10
    exit 1
fi
echo "build ok"
./verilog/obj_tb_a2o_integration/Vtb_a2o_integration.exe > verilog/obj_tb_a2o_integration.run.log 2>&1
rc=$?
grep -E "TB:" verilog/obj_tb_a2o_integration.run.log
if [ "$rc" = 0 ] && grep -q "TB: A2O-INTEGRATION PASS" verilog/obj_tb_a2o_integration.run.log; then
    echo "TB-RESULT: PASS"
    exit 0
fi
echo "TB-RESULT: FAIL rc=$rc"
exit 1
