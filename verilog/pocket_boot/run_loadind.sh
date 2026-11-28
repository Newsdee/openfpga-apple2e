#!/usr/bin/env bash
# run_loadind.sh - HDV load-indicator sim checks (PLAN_HDV_LOAD_INDICATOR
# step 4; fix #7 rework 2026-11-29). Runs on the existing HDV harness,
# +HDV_LOAD_CHK opt-in:
#
#   li1 pwrwin    default mount (inside the power-on 74a 1 s window)
#                 -> hdv_load_act must NEVER rise (no blank flash at boot)
#   li2 latemount --mount-ms 1500 (after the 74a 1 s power-on window) -> act
#                 must RISE after the 0x008A and CLEAR on the first bridge
#                 fetch activity (settle reboot -> ROM slot-scan -> fetch)
#   li3 eject     --mount-ms 1500 +HDV_EJECT_MS=2400 -> host re-sends 0x008A
#                 size=0 mid-window -> act must CLEAR on the mounted-fall
#                 (pre-fetch)
#   li4 retry     --mount-ms 1500 +HDV_BOOT_FLOPPY -> HD card off the bus
#                 (sim shape of "first reboot misses the HDV"): the machine
#                 never fetches the HDV -> the 1 s no-activity timer must
#                 issue exactly FOUR chained forced cold reboots
#                 (TOP_RETRY_COLD; the settle pulse adds a fifth, ~20 ms
#                 after the mount), then the 10 s session deadline (scaled
#                 100 ms) final-clears. fix #7 (2026-11-29): stability-
#                 gated mount event, ONE reboot budget covering settle +
#                 retries, hard session cap (no size movement can extend it).
#                 fix #7b: same-size swaps (Total Replay family: identical
#                 33,553,920-byte images) are caught by the 0x008A (re)mount
#                 watch, since a size change never occurs.
#
# OFFICIAL VERDICT = the [SIMTAP] lines printed from INSIDE the DUT
# (sdram_status_overlay SIM_TAP, enabled by the TB's #(.SIM_TAP(1'b1))).
# The harness's reads of DUT-internal refs AND top-level video ports
# freeze unstably per build (observed: video_rgb frozen at 0x191919 across
# the whole indicator window; ovl_rgb/sel_* likewise; dut.hdv_load_act
# internal reg frozen at 0) - a $display at the source is immune to all of
# it. The TB's HDVLOAD frame-pattern lines are secondary diagnostics only.
#
# Budgets are ceilings. THE HARNESS RUNS AT HDV_TSCALE=100 (TB DUT
# parameter): stable confirm 5 ms, settle 20 ms, no-activity retry 10 ms,
# session deadline 100 ms - the 74a 1 s power-on window is NOT scaled
# (scenario mounts sit on the right side of its real 1 s boundary). The
# production constants are hand-verified (bit-width fit, PLL-derived
# rates) and hardware-accepted; the sim validates the FSM STRUCTURE.
# Run from verilog/pocket_boot/ (MSYS2 UCRT64 bash); build first: build.sh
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
               awk -v r="$rise" -v f="$fall" 'BEGIN { exit !(r > 1400 && r < 2000 && f > 2350 && f < 2800) }'; then
                echo "LOADIND-VERDICT: OK (rise=${rise} ms fall=${fall} ms txt_px=$txt - cleared on eject, pre-fetch)"
            else
                echo "LOADIND-VERDICT: FAIL (rise=${rise:-none} fall=${fall:-none} txt_px=$txt; want rise~1505 fall 2350-2800 (eject at 2400) txt_px>0)"
            fi
            ;;
        li2_late)
            if [ -n "$rise" ] && [ -n "$fall" ] && [ "$txt" -gt 0 ] && \
               awk -v r="$rise" -v f="$fall" 'BEGIN { exit !(r > 1400 && r < 2000 && f > 2000 && f < 6000) }'; then
                echo "LOADIND-VERDICT: OK (rise=${rise} ms fall=${fall} ms txt_px=$txt - cleared on first fetch activity)"
            else
                echo "LOADIND-VERDICT: FAIL (rise=${rise:-none} fall=${fall:-none} txt_px=$txt; want rise~1505 fall 2000-6000 (settle 1525 + ROM scan) txt_px>0)"
            fi
            ;;
        li4_retry)
            local retry retry_n
            retry=$(tms "$log" "TOP_RETRY_COLD")
            retry_n=$(grep -c "SIMTAP.*TOP_RETRY_COLD" "$log")
            # fix #7: 1 s (scaled 10 ms) no-activity retries, budget 5
            # TOTAL auto reboots including the settle -> exactly 4
            # TOP_RETRY_COLD (~1515/1525/1535/1545 ms, mount 1500 + 5 ms
            # confirm), the settle tap ~1525, then the 100 ms session
            # deadline final-clears at ~1605 ms.
            if [ -n "$rise" ] && [ -n "$fall" ] && [ "$txt" -gt 0 ] && [ "$retry_n" -eq 4 ] &&                awk -v r="$rise" -v f="$fall" -v y="$retry" 'BEGIN { exit !(r > 1400 && r < 2000 && y > 1480 && y < 1560 && f > 1550 && f < 1700) }'; then
                echo "LOADIND-VERDICT: OK (rise=${rise} ms fall=${fall} ms first_retry=${retry} ms retry_n=${retry_n} txt_px=$txt - four chained retries, session-cap clear)"
            else
                echo "LOADIND-VERDICT: FAIL (rise=${rise:-none} fall=${fall:-none} first_retry=${retry:-none} retry_n=${retry_n:-0} txt_px=$txt; want rise~1505, FOUR TOP_RETRY_COLD (first ~1515), fall~1605)"
            fi
            ;;
        li5_swap)
            local rise_n swap_rise
            rise_n=$(grep -c "SIMTAP.*ACT_RISE" "$log")
            swap_rise=$(awk '/SIMTAP.*ACT_RISE/ { for (i = 1; i <= NF; i++) if ($i ~ /^t_ms=/) { print substr($i, 6); exit } }' "$log" | tail -1)
            # fix #7b: first session (mount 1500) clears on fetch; the
            # same-size 0x008A at 8000 must produce a SECOND ACT_RISE
            # (~8000) + settle reboot; the session then clears on the next
            # fetch (8500-19000 window, real machine ROM-scan time).
            if [ "$rise_n" -eq 2 ] && [ -n "$fall" ] && [ "$txt" -gt 0 ] && \
               awk -v r="$swap_rise" -v f="$fall" 'BEGIN { exit !(r > 7800 && r < 8300 && f > 8500 && f < 19000) }'; then
                echo "LOADIND-VERDICT: OK (rise_n=${rise_n} swap_rise=${swap_rise} ms fall=${fall} ms txt_px=$txt - same-size swap re-armed the indicator)"
            else
                echo "LOADIND-VERDICT: FAIL (rise_n=${rise_n:-0} swap_rise=${swap_rise:-none} fall=${fall:-none} txt_px=$txt; want TWO ACT_RISE, second~8000, fall 8500-19000)"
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
        run_one li2_late     9000 +HDV_LOAD_CHK +NO_EDGEPROBE --mount-ms 1500
        run_one li3_eject   4000 +HDV_LOAD_CHK +NO_EDGEPROBE --mount-ms 1500 +HDV_EJECT_MS=2400
        run_one li4_retry   4000 +HDV_LOAD_CHK +NO_EDGEPROBE +HDV_BOOT_FLOPPY --mount-ms 1500
        run_one li5_swap      20000 +HDV_LOAD_CHK +NO_EDGEPROBE --mount-ms 1500 +HDV_SWAP_MS=8000
        ;;
    *)
        for v in "$@"; do
            case "$v" in
                li1_pwrwin) run_one li1_pwrwin   1500 +HDV_LOAD_CHK +NO_EDGEPROBE ;;
                li2_late)   run_one li2_late     9000 +HDV_LOAD_CHK +NO_EDGEPROBE --mount-ms 1500 ;;
                li3_eject)  run_one li3_eject   4000 +HDV_LOAD_CHK +NO_EDGEPROBE --mount-ms 1500 +HDV_EJECT_MS=2400 ;;
                li4_retry)  run_one li4_retry   4000 +HDV_LOAD_CHK +NO_EDGEPROBE +HDV_BOOT_FLOPPY --mount-ms 1500 ;;
                li5_swap)   run_one li5_swap      20000 +HDV_LOAD_CHK +NO_EDGEPROBE --mount-ms 1500 +HDV_SWAP_MS=8000 ;;
                *) echo "unknown variant: $v" ;;
            esac
        done
        ;;
esac
