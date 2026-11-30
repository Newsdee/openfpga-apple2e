#!/bin/sh
# One-shot pocket_boot rebuild + headless smoke for the joystick
# integration (2026-10-25). Mirrors run_pocket_boot.bat "build smoke"
# in a single MSYS chain (the AV-safe pattern on this host).
set -x
cd "$(dirname "$0")"
export PATH=/c/msys64/tmp/makeshim:/c/msys64/ucrt64/bin:/c/msys64/usr/bin:/ucrt64/bin:/usr/bin:$PATH
export TMP=/c/msys64/tmp TEMP=/c/msys64/tmp TMPDIR=/c/msys64/tmp
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
export SHELL=/c/msys64/usr/bin/sh
bash build.sh clean
bash build.sh
# +MODECHECK=1 (2026-11-30, steps 2-3): the 3-bit Joystick Mode decode chain - the
# path that silently aliased Fast/Spring to Absolute when only bit 0 was synced.
# Opt-in like the others, so the plain --smoke baseline is unchanged.
# +SWAPCHECK=1 (2026-11-30, step 1 of PLAN_JOYSTICK_RELATIVE_MODES): the paddle-swap
# integration check. Opt-in by design, like +PDLPROBE, so the plain --smoke baseline
# stays byte-identical; it only drives cont1_joy and the two write-only rows it names.
./obj_dir/Vtb_pocket_boot.exe --smoke --budget-ms 300000 +SWAPCHECK=1 +MODECHECK=1
echo "SMOKE_RC=$?"
