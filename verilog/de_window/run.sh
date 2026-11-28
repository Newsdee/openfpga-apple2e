#!/usr/bin/env bash
# run.sh - build + run tb_de_window (pure self-driving SV TB, no C++ main).
# Environment facts per AGENTS.md "Verilator harness builds" (pocket_boot recipe):
#  - native mingw32-make via make.exe shim
#  - TMP exported, VERILATOR_ROOT exported, SHELL=sh for verilated.mk
#  - --binary (not --exe): pure SV testbench
set -euo pipefail
cd "$(dirname "$0")"

export PATH=/c/msys64/tmp/makeshim:/c/msys64/ucrt64/bin:/c/msys64/usr/bin:/usr/bin:$PATH
export TMP=/c/msys64/tmp
export TEMP=/c/msys64/tmp
export TMPDIR=/c/msys64/tmp
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
export SHELL=/c/msys64/usr/bin/sh

# make.exe shim (verilated.mk's link step calls bare `make`)
if [ ! -f /c/msys64/tmp/makeshim/make.exe ]; then
    mkdir -p /c/msys64/tmp/makeshim
    cp -f /c/msys64/ucrt64/bin/mingw32-make.exe /c/msys64/tmp/makeshim/make.exe
fi

MODULE=../../src/fpga/core/apple2e/apf_stream_video.v

rm -rf obj_dir
/c/msys64/ucrt64/bin/verilator_bin.exe --binary --timing -sv -Wno-fatal \
    -Wno-UNOPTFLAT -Wno-UNUSEDSIGNAL \
    --top tb_de_window \
    tb_de_window.sv "$MODULE"

./obj_dir/Vtb_de_window
