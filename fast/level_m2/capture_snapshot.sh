#!/usr/bin/env bash
# capture_snapshot.sh - Step A.1 source snapshot for the level_m2 derivative.
# Records branch/HEAD/status and SHA-256 of the integration top, project files,
# the retained ROM closure and the APF manifests. Run from the repo root.
# Output: fast/level_m2/source_snapshot.txt (reproducible; re-run after any
# input change per the plan's "unexpected change => new snapshot" rule).
set -u
cd "$(dirname "$0")/../.."     # repo root
OUT=fast/level_m2/source_snapshot.txt
mkdir -p fast/level_m2

# The retained ROM closure (HDD/keyboard ROMs dropped - those cards are removed).
ROMS="src/fpga/rtl/roms/apple2e.hex src/fpga/rtl/roms/ram_zero_64k.hex src/fpga/rtl/roms/video2.hex src/fpga/apf/build_id.mif"
KEY="src/fpga/core/apple2e/apf_stream_video_top.v src/fpga/apf_apple2.qsf src/fpga/apf/apf_stream.qip src/fpga/core/apple2e/apple2e_core_constraints.sdc src/fpga/apf/apf_top_apple2.v src/fpga/apf/build_id_gen.tcl"
MAN="sd_root/Cores/Newsdee.Apple2e/core.json sd_root/Cores/Newsdee.Apple2e/data.json sd_root/Cores/Newsdee.Apple2e/interact.json sd_root/Cores/Newsdee.Apple2e/video.json sd_root/Cores/Newsdee.Apple2e/input.json sd_root/Cores/Newsdee.Apple2e/audio.json sd_root/Cores/Newsdee.Apple2e/variants.json"

{
  echo "# level_m2 source snapshot"
  echo "generated: $(date -u +'%Y-%m-%dT%H:%M:%SZ')"
  echo "branch: $(git branch --show-current)"
  echo "head: $(git rev-parse HEAD)"
  echo "head_subject: $(git log --oneline -1)"
  echo ""
  echo "=== git status --short ==="
  git status --short
  echo ""
  echo "=== SHA-256 (key files) ==="
  for f in $KEY; do
    if [ -f "$f" ]; then echo "$(sha256sum "$f")"; else echo "MISSING $f"; fi
  done
  echo ""
  echo "=== SHA-256 (retained ROM closure) ==="
  for f in $ROMS; do
    if [ -f "$f" ]; then echo "$(sha256sum "$f")"; else echo "MISSING $f"; fi
  done
  echo ""
  echo "=== SHA-256 (shipping APF manifests, for derivation) ==="
  for f in $MAN; do
    if [ -f "$f" ]; then echo "$(sha256sum "$f")"; else echo "MISSING $f"; fi
  done
} > "$OUT"

echo "snapshot written to $OUT"
echo "--- summary ---"
sed -n '1,12p' "$OUT"
