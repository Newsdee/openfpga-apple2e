#!/usr/bin/env bash
# run_tb_a2o_visual.sh - build + run the .a2o Game-panel VISUAL harness.
# Renders full 560x192 frames of virtual_keyboard_overlay with the real font
# ROM (video2.hex) and dumps one whitespace-separated pixel file per scenario;
# tools/ppm2png.py converts each to a PNG. CWD must be the apple2e-pocket
# repo root (font ROM $readmemh path: rtl/roms/video2.hex).
set -u
cd "$(dirname "$0")/../.."     # repo root
Q=/c/msys64/ucrt64/bin
export PATH=/c/msys64/tmp/makeshim:$Q:/c/msys64/usr/bin:/usr/bin:$PATH
export TMP=/c/msys64/tmp TEMP=/c/msys64/tmp TMPDIR=/c/msys64/tmp
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
export SHELL=/c/msys64/usr/bin/sh
mkdir -p /c/msys64/tmp/makeshim
cp -f "$Q/mingw32-make.exe" /c/msys64/tmp/makeshim/make.exe

# stage the font ROM where the DUT's $readmemh looks (CWD-relative)
mkdir -p rtl/roms
if [ ! -f rtl/roms/video2.hex ]; then
    cp -f verilog/u6/rtl/roms/video2.hex rtl/roms/ 2>/dev/null \
      || cp -f ../Apple-II-Verilog_MiSTer/verilator/rtl/roms/video2.hex rtl/roms/ \
      || { echo "FATAL: video2.hex not found (verilog/u6 or verilog repo)"; exit 1; }
fi

"$Q/verilator_bin.exe" --version 2>&1 | head -1
rm -rf obj_tb_a2o_visual
mkdir -p obj_tb_a2o_visual
"$Q/verilator_bin.exe" --binary --timing --sched-zero-delay -j 4 \
    --top tb_a2o_visual \
    -Wno-fatal -Wno-TIMESCALEMOD -Wno-UNUSEDSIGNAL -Wno-UNOPTFLAT \
    +incdir+verilog/tb \
    machine/osk/virtual_keyboard_overlay.sv \
    machine/apple2_font_rom.v \
    verilog/tb/tb_a2o_visual.sv \
    -Mdir obj_tb_a2o_visual > obj_tb_a2o_visual.build.log 2>&1
rc=$?
if [ "$rc" != 0 ]; then
    echo "BUILD-FAIL rc=$rc"
    grep -iE "error" obj_tb_a2o_visual.build.log | head -10
    exit 1
fi
echo "build ok"
./obj_tb_a2o_visual/Vtb_a2o_visual.exe > obj_tb_a2o_visual.run.log 2>&1
rc=$?
tail -3 obj_tb_a2o_visual.run.log
# pixel dumps -> PNG
for f in obj_tb_a2o_visual/out_*.txt; do
    [ -e "$f" ] || continue
    "$Q/python.exe" tools/ppm2png.py "$f" "${f%.txt}.png" 560 192
done
ls -la obj_tb_a2o_visual/out_*.png 2>/dev/null
if [ "$rc" = 0 ] && grep -q "TB: A2O-VISUAL DONE" obj_tb_a2o_visual.run.log; then
    echo "TB-RESULT: PASS"
    exit 0
fi
echo "TB-RESULT: FAIL rc=$rc"
exit 1
