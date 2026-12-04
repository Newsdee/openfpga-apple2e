#!/usr/bin/env bash
# run_engine_replay.sh - Step 1 gate: isolated ssi263_native_engine vs the
# frozen host reference (Pocket port of appletini-one @ a336cfc).
#
# Builds:
#   1. g++ standalone host executable (all host cpp files, "frozen renderer").
#   2. Verilator --cc --exe harness: 6 engine RTL files + engine_replay.cpp
#      (driver) + the 3 host-model cpp files (in-process oracle). Linked
#      LAST so the AV grace window covers the run loop.
# Runs, per case (hello_four / stress / amp_zero_hold, from gen_cases.py):
#   - driver: per-frame DUT-vs-host-model sample compare + timed contracts;
#     any mismatch/fault exits nonzero (require() throws).
#   - frozen renderer: standalone host exe on the same tables/events; its
#     PCM must be BYTE-IDENTICAL to the driver's RTL PCM.
#
# CASES env var overrides the case list (e.g. CASES=stress for quick runs;
# hello_four is the long one, ~4.3M ticks).
#
# Environment facts (repo AGENTS.md): native make shim, TMP export,
# VERILATOR_ROOT, sh recipe shell, AV-chained link+run in one shell.
set -u
cd "$(dirname "$0")/../../.."     # repo root (this script is one level deeper than the synth runner)
Q=/c/msys64/ucrt64/bin
ENG=$PWD/verilog/ssi263/engine
RTL=$PWD/src/fpga/core/phasor/ssi
export PATH=/c/msys64/tmp/makeshim:$Q:/c/msys64/usr/bin:/ucrt64/bin:/usr/bin:$PATH
export TMP=/c/msys64/tmp TEMP=/c/msys64/tmp TMPDIR=/c/msys64/tmp
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
export SHELL=/c/msys64/usr/bin/sh
mkdir -p /c/msys64/tmp/makeshim
cp -f "$Q/mingw32-make.exe" /c/msys64/tmp/makeshim/make.exe

echo "=== [1/4] tables + traces ==="
(cd verilog/ssi263/engine && /c/msys64/ucrt64/bin/python.exe gen_cases.py) || { echo "GEN-FAIL"; exit 1; }

echo "=== [2/4] standalone host exe (frozen renderer) ==="
(cd verilog/ssi263/engine && g++ -O2 -std=c++17 -Wall -Wextra \
    host/main.cpp host/native_control.cpp host/native_source.cpp host/prototype_tract.cpp \
    -o host_exe) || { echo "HOST-BUILD-FAIL"; exit 1; }
echo "host build ok"

echo "=== [3/4] Verilator engine harness (--cc --exe, linked last) ==="
# -Wno-WIDTHTRUNC: VOICE_TRIM_NEG_24 (the Quartus minus-cast fix) is the
# constant -16384 which fits the 24-bit target exactly; the 32->24 negate
# truncation Verilator flags is benign. Kept at harness level so the RTL
# stays clean for Quartus. The -I path goes through cygpath because g++
# (launched by make) needs a Windows path; Verilator converts its own file
# args but CFLAGS pass through verbatim.
MDIR=$ENG/obj_engine
rm -rf "$MDIR"
"$Q/verilator_bin.exe" --cc --exe --build -j 4 --top-module ssi263_native_engine \
    --Mdir "$MDIR" \
    -Wno-WIDTHTRUNC \
    -CFLAGS "-O2 -std=c++17 -I$(cygpath -m "$ENG/host")" \
    "$RTL/ssi263_parameter_rom.sv" "$RTL/ssi263_native_controller.sv" \
    "$RTL/ssi263_native_pitch.sv" "$RTL/ssi263_native_source.sv" \
    "$RTL/ssi263_native_tract.sv" "$RTL/ssi263_native_engine.sv" \
    "$ENG/engine_replay.cpp" "$ENG/sc_stub.cpp" \
    "$ENG/host/native_control.cpp" "$ENG/host/native_source.cpp" "$ENG/host/prototype_tract.cpp" \
    > $ENG/build_engine.log 2>&1
rc=$?
if [ "$rc" != 0 ]; then
    echo "BUILD-FAIL rc=$rc"; grep -iE "error" $ENG/build_engine.log | head -10; exit 1;
fi
echo "engine build ok"

echo "=== [4/4] replay cases ==="
CASES="${CASES:-hello_four stress amp_zero_hold}"
cd "$ENG"
overall=0
for name in $CASES; do
    ev=cases/$name/events.txt
    ./obj_engine/Vssi263_native_engine.exe cases/tables.txt "$ev" cases/$name/rtl.pcm \
        > cases/$name/driver.log 2>&1
    rc=$?
    if [ "$rc" != 0 ]; then
        echo "CASE-FAIL $name rc=$rc"; tail -5 cases/$name/driver.log; overall=1; continue
    fi
    echo "case $name driver: $(tail -1 cases/$name/driver.log)"
    ./host_exe cases/tables.txt "$ev" cases/$name/host.pcm prototype 8 2 16384 \
        > cases/$name/host.log 2>&1 || { echo "CASE-FAIL $name host rc=$?"; overall=1; continue; }
    if ! cmp -s cases/$name/rtl.pcm cases/$name/host.pcm; then
        echo "CASE-FAIL $name: frozen renderer PCM differs from RTL PCM"
        overall=1; continue
    fi
    size=$(stat -c %s cases/$name/rtl.pcm)
    echo "case $name: frozen-renderer byte-identical (pcm bytes=$size)"
done
if [ "$overall" = 0 ]; then
    echo "ENGINE-REPLAY PASS cases=$CASES"
    exit 0
fi
echo "ENGINE-REPLAY FAIL (logs in cases/<name>/{driver,host}.log)"
exit 1
