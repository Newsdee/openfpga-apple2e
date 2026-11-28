#!/usr/bin/env bash
# run_loadind.sh - HDV load-indicator sim checks (PLAN_HDV_LOAD_INDICATOR
# step 4). Runs on the existing HDV harness, +HDV_LOAD_CHK opt-in:
#
#   li1 pwrwin    default mount (inside the power-on MOUNT_BLANK_MAX window)
#                 -> hdv_load_act must NEVER rise (no blank flash at boot)
#   li2 latemount --mount-ms 300 (after blank_done) -> act must RISE after
#                 the 0x008A and CLEAR on the first bridge fetch activity
#   li3 eject     --mount-ms 300 +HDV_EJECT_MS=900 -> host re-sends 0x008A
#                 size=0 mid-window -> act must CLEAR on the mounted-fall
#                 (pre-fetch)
#
# OFFICIAL VERDICT = the [SIMTAP] lines printed from INSIDE the DUT
# (sdram_status_overlay SIM_TAP, enabled by the TB's #(.SIM_TAP(1'b1))).
# The harness's reads of DUT-internal refs AND top-level video ports
# freeze unstably per build (observed: video_rgb frozen at 0x191919 across
# the whole indicator window; ovl_rgb/sel_* likewise; dut.hdv_load_act
# internal reg frozen at 0) - a $display at the source is immune to all of
# it. The TB's HDVLOAD frame-pattern lines are secondary diagnostics only.
#
# Budgets are ceilings; li2's must cover the worst case (settle 203 ms +
# 4 s timeout + margin). Run from verilog/pocket_boot/ (MSYS2 UCRT64 bash);
# build first: build.sh
set -u
cd "$(dirname "$0")"
HDV="../../sd_root/Assets/apple2e/common/Total Replay v6.1.hdv"
EXE=obj_dir/Vtb_pocket_boot.exe
[ -x "$EXE" ] || { echo "FATAL: $EXE missing - run build.sh first"; exit 2; }

# extract the t_ms of the first matching SIMTAP line
tms() { # $1=log $2=pattern
    awk -v pat="$2" '$0 ~ pat { for (i = 1; i <= NF; i++) if ($i ~ /^t_ms=/) { print substr($i, 6); exit } }' "$1"
}

judge() { # $1=scenario $2=log
    local name=$1 log=$2 rise fall txt
    rise=$(tms "$log" "ACT_RISE")
    fall=$(tms "$log" "ACT_FALL")
    txt=$(grep -c "SIMTAP.*TXTPIX rgb=ffffff win=1" "$log")
    case "$name" in
        li1_pwrwin)
            if [ -n "$rise" ]; then
                echo "LOADIND-VERDICT: FAIL (ACT_RISE at ${rise} ms inside the power-on window)"
            else
                echo "LOADIND-VERDICT: OK (no ACT_RISE - no power-on blank flash)"
            fi
            ;;
        li3_eject)
            if [ -n "$rise" ] && [ -n "$fall" ] && [ "$txt" -gt 0 ] && \
               awk -v r="$rise" -v f="$fall" 'BEGIN { exit !(r > 250 && r < 800 && f > 850 && f < 1400) }'; then
                echo "LOADIND-VERDICT: OK (rise=${rise} ms fall=${fall} ms txt_px=$txt - cleared on eject, pre-fetch)"
            else
                echo "LOADIND-VERDICT: FAIL (rise=${rise:-none} fall=${fall:-none} txt_px=$txt; want rise~1507 fall 1750-2600 (eject or fast fetch) txt_px>0)"
            fi
            ;;
        li2_late)
            if [ -n "$rise" ] && [ -n "$fall" ] && [ "$txt" -gt 0 ] && \
               awk -v r="$rise" -v f="$fall" 'BEGIN { exit !(r > 250 && r < 800 && f > 1000 && f < 4500) }'; then
                echo "LOADIND-VERDICT: OK (rise=${rise} ms fall=${fall} ms txt_px=$txt - cleared on first fetch activity)"
            else
                echo "LOADIND-VERDICT: FAIL (rise=${rise:-none} fall=${fall:-none} txt_px=$txt; want rise~1507 fall 2500-7000 txt_px>0)"
            fi
            ;;
    esac
}

run_one() {
    local name=$1; shift
    local dir="loadind_${name}"
    rm -rf "$dir"; mkdir -p "$dir"
    rm -rf pocket_boot_shots
    echo "=== ${name}: $* ==="
    "$EXE" --hdv "$HDV" --budget-ms "$1" "${@:2}" > "$dir/run.log" 2>&1
    local rc=$?
    echo "--- SIMTAP lines ---"
    grep "SIMTAP" "$dir/run.log" | head -12 || echo "(none!)"
    echo "--- HDVLOAD lines (secondary) ---"
    grep -E "^HDVLOAD|^TB: HDVLOAD" "$dir/run.log" | head -8 || echo "(none!)"
    echo
    local verdict
    verdict=$(judge "$name" "$dir/run.log")
    echo "$verdict"
    echo
    if grep -q "LOADIND-VERDICT: FAIL" <<< "$verdict"; then
        echo "=== ${name}: FAIL (verdict, rc=$rc) ==="
    else
        echo "=== ${name}: PASS (rc=$rc; rc=5 = expected budget-ceiling code) ==="
    fi
    echo
}

case "${1:-all}" in
    all)
        run_one li1_pwrwin   1500 +HDV_LOAD_CHK +NO_EDGEPROBE
        run_one li2_late     8000 +HDV_LOAD_CHK +NO_EDGEPROBE --mount-ms 1500
        run_one li3_eject   3000 +HDV_LOAD_CHK +NO_EDGEPROBE --mount-ms 1500 +HDV_EJECT_MS=2400
        ;;
    *)
        for v in "$@"; do
            case "$v" in
                li1_pwrwin) run_one li1_pwrwin   1500 +HDV_LOAD_CHK +NO_EDGEPROBE ;;
                li2_late)   run_one li2_late     8000 +HDV_LOAD_CHK +NO_EDGEPROBE --mount-ms 1500 ;;
                li3_eject)  run_one li3_eject   3000 +HDV_LOAD_CHK +NO_EDGEPROBE --mount-ms 1500 +HDV_EJECT_MS=2400 ;;
                *) echo "unknown variant: $v" ;;
            esac
        done
        ;;
esac
