#!/usr/bin/env bash
# run_tb_ssi263_mixer.sh - M3 gate T0: ssi263_stereo_mixer unit TB.
# Mirrors the card runner conventions (make shim, TMP export, AV relink
# chain, ROM not needed - mixer has no $readmemh).
set -u
cd "$(dirname "$0")/../.."
Q=/c/msys64/ucrt64/bin
export PATH=/c/msys64/tmp/makeshim:$Q:/c/msys64/usr/bin:/usr/bin:$PATH
export TMP=/c/msys64/tmp TEMP=/c/msys64/tmp TMPDIR=/c/msys64/tmp
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
export SHELL=/c/msys64/usr/bin/sh
MDIR=verilog/ssi263/build/obj_mixer
mkdir -p /c/msys64/tmp/makeshim verilog/ssi263/build
cp -f "$Q/mingw32-make.exe" /c/msys64/tmp/makeshim/make.exe
rm -rf "$MDIR"
"$Q/verilator_bin.exe" --binary --timing -j 4 --top tb_ssi263_mixer \
    -Wno-fatal -Wno-undriven -Wno-unused -Wno-width -Wno-style \
    --Mdir "$MDIR" \
    src/fpga/core/phasor/ssi/ssi263_stereo_mixer.sv \
    verilog/ssi263/tb_ssi263_mixer.sv \
    > "$MDIR".build.log 2>&1 || { echo "BUILD-FAIL"; grep -E "%Error" "$MDIR".build.log | head -8; exit 1; }
rm -f "$MDIR/Vtb_ssi263_mixer.exe"
make -C "$MDIR" -f Vtb_ssi263_mixer.mk -j 4 > "$MDIR".link.log 2>&1 || { echo "LINK-FAIL"; tail -6 "$MDIR".link.log; exit 1; }
echo "build ok"
( cd "$MDIR" && ./Vtb_ssi263_mixer.exe ${SIM_ARGS:-} ) 2>&1 | tee verilog/ssi263/build/run_mixer.log
rc=${PIPESTATUS[0]}
if [ "$rc" = 0 ] && grep -q "MIXER_T0_PASS" verilog/ssi263/build/run_mixer.log; then echo "TB-RESULT: PASS"; exit 0; fi
# NEGCTRL mode is EXPECTED to abort: the gate is proven healthy when it
# detects the suppressed pair and stops with MIXER_NEGCTRL_FAIL.
if echo "${SIM_ARGS:-}" | grep -q NEGCTRL && \
   grep -q "NEGCTRL detected" verilog/ssi263/build/run_mixer.log; then
    echo "TB-RESULT: NEGCTRL-OK (gate can fail, as designed)"; exit 0
fi
echo "TB-RESULT: FAIL rc=$rc"; exit 1
