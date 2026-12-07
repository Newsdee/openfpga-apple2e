#!/bin/sh
# Run the joystick/paddle unit suites (J1/J2, 2026-10-25) with the same
# Verilator --binary --timing recipe as run_ovl_suites.sh.
#
#   tb_joystick_input    - donor-parity probe of the byte-pinned import
#   tb_paddle_gameport   - Apple II $C07x one-shot contract (pdl_timer)
#
# Usage:  run_joy_suites.sh   (from verilog/, MSYS2 shell)
export VERILATOR_ROOT=C:/msys64/ucrt64/share/verilator
export PATH="/c/msys64/tmp/makeshim:/c/msys64/ucrt64/bin:/c/msys64/usr/bin:/ucrt64/bin:/usr/bin:$PATH"
export SHELL=/c/msys64/usr/bin/sh
export TMP=/c/msys64/tmp
export TEMP=/c/msys64/tmp
export TMPDIR=/c/msys64/tmp
HERE="$(cd "$(dirname "$0")" && pwd)"
S="$HERE/../src/fpga/core/apple2e"
M="$HERE/../machine"
MISROOT="$HERE/../../Apple-II_MiSTer"
VERILATOR=/c/msys64/ucrt64/bin/verilator_bin
MAKE=/c/msys64/ucrt64/bin/mingw32-make.exe
WARN_FLAGS="-Wno-fatal -Wno-undriven -Wno-unused -Wno-width -Wno-style -Wno-latch"

overall=0

# ---------------------------------------------------------------------------
# Routing-parity gate (2026-11-30): tb_joy_swap replicates the top's paddle
# routing lines, and tb_pocket_boot reads the real ones.  If someone edits the
# glue in apf_stream_video_top.v without re-syncing the replica, the unit TB
# would keep passing while the shipping RTL changed - so compare the two texts
# here, before any build.  Whitespace-normalised, exact otherwise.
# ---------------------------------------------------------------------------
parity_gate() {
    top="$S/apf_stream_video_top.v"
    tb="tb/tb_joy_swap.sv"
    [ -f "$top" ] && [ -f "$tb" ] || { echo "NOTE parity gate skipped (run from verilog/)"; return 0; }
    norm() { tr -d '\r' < "$1" | grep -oE "joy_an_route = [^;]+;" | head -1 | tr -s ' '; }
    a="$(norm "$top")"
    b="$(norm "$tb")"
    if [ -z "$a" ] || [ -z "$b" ]; then
        echo "PARITY-FAIL: could not extract the joy_an_route assignment (renamed?)"
        return 1
    fi
    # the TB replica names its inputs differently (swap/x_raw); compare structure
    if [ "$(echo "$a" | sed 's/joy_swap_m/SWAPBIT/g')" != "$(echo "$b" | sed 's/swap/SWAPBIT/g')" ]; then
        echo "PARITY-FAIL: top and tb_joy_swap disagree on the swap mux"
        echo "  top: $a"
        echo "  tb : $b"
        return 1
    fi
    # the mux must actually feed pdl_timer in the real top
    if ! tr -d '\r' < "$top" | grep -qE "\.joy_an\(joy_an_route\)"; then
        echo "PARITY-FAIL: pdl_timer is not fed by joy_an_route in the top"
        return 1
    fi
    echo "=== parity gate: swap replica matches the top's routing"

    # Mode path (steps 2-4). These checks are what stop the suite passing while
    # the top still throws away bits 1-2 of the menu value: mode 2 (Fast) and
    # mode 4 (Spring) both have bit0 = 0, so a 1-bit sync silently means
    # Absolute. Assert the whole chain, not just that something is connected.
    tp="$(tr -d '\r' < "$top")"
    if ! echo "$tp" | grep -qE 'joystick_input_ext #\(\.RELATIVE_UPDATE_CYCLES'; then
        echo "PARITY-FAIL: u_joy is not joystick_input_ext (derivative not in the build)"
        return 1
    fi
    if echo "$tp" | grep -qE '^joystick_input #\('; then
        echo "PARITY-FAIL: donor still instantiated in the top (plan allows one handler)"
        return 1
    fi
    if ! echo "$tp" | grep -qE 'synch_3 #\(\.WIDTH\(3\)\) s_joy_mode'; then
        echo "PARITY-FAIL: mode is not synced as a coherent WIDTH(3) word"
        return 1
    fi
    if ! echo "$tp" | grep -qE '\.mode\(joy_mode_m\)'; then
        echo "PARITY-FAIL: handler .mode is not driven by joy_mode_m"
        return 1
    fi
    echo "=== parity gate: mode chain OK (ext instantiated, WIDTH(3) sync, .mode driven)"

    # Menu <-> RTL coherence. The original defect was exactly this class: the menu
    # offered a value the hardware could not honour (Fast/Spring aliased to Absolute).
    # So pin the two lists against each other rather than trusting either alone:
    # every offered option name must exist, and the COUNT must match the values the
    # derivative actually decodes (MODE_ABSOLUTE..MODE_SPRING = 5).
    mj="$HERE/../sd_root/Cores/Newsdee.Apple2e/interact.json"
    if [ -f "$mj" ]; then
        nopts=$(tr -d '\r' < "$mj" | awk '
            /"name": "Joystick Mode"/ {f=1}
            f && /"value":/           {c++}
            f && /^        \]$/       {print c; exit}')
        nspring=$(tr -d '\r' < "$mj" | grep -cE '"name": "Relative (Fast|Ramp|Spring)"')
        nmode=$(grep -c "^localparam \[2:0\] MODE_" "$S/joystick_input_ext.sv" 2>/dev/null || echo 0)
        if [ "$nopts" != "5" ] || [ "$nspring" != "3" ]; then
            echo "PARITY-FAIL: menu offers $nopts options / $nspring relative variants, expected 5 / 3"
            return 1
        fi
        if [ "$nmode" != "5" ]; then
            echo "PARITY-FAIL: handler decodes $nmode MODE_* values, menu advertises $nopts"
            return 1
        fi
        echo "=== parity gate: menu<->RTL coherent (5 options == 5 decoded modes)"
    fi
    return 0
}
build_run() {
    t="$1"; shift
    obj="$HERE/obj_dir_joy_$t"
    log="$obj.log"
    rm -rf "$obj"
    ( "$VERILATOR" --binary --timing -j 4 --top "$t" $WARN_FLAGS \
        --Mdir "$obj" "$@" ) >"$log" 2>&1
    vr=$?
    if [ $vr -ne 0 ] || grep -qE "%Error" "$log"; then
        echo "BUILD-FAIL $t (rc=$vr)"; grep -E "%Error" "$log" | head -5; overall=1; return
    fi
    ( cd "$obj" && "$MAKE" -f "V$t.mk" "V$t" ) >>"$log" 2>&1
    if [ $? -ne 0 ] || [ ! -x "$obj/V$t.exe" ]; then
        echo "LINK-FAIL $t"; tail -5 "$log"; overall=1; return
    fi
    out="$( "$obj/V$t.exe" 2>&1 )"; runrc=$?
    echo "$out" | grep -E "PASS|FAIL" | tail -4
    if [ $runrc -eq 0 ] && ! echo "$out" | grep -qE "FAIL"; then
        echo "=== $t: OK"
    else
        echo "=== $t: FAIL (rc=$runrc)"; overall=1
    fi
}

for t in tb_joystick_input tb_paddle_gameport tb_joy_swap; do
    build_run "$t" "$S/joystick_input.sv" "$S/pdl_timer.v" "tb/$t.sv"
done

# Response modes (PLAN_JOYSTICK_RELATIVE_MODES steps 2-4): the pinned donor and
# the derivative run side by side on identical stimulus, so "mode 1 == today's
# Relative" is a bit-exact comparison against shipping behaviour rather than a
# restatement of the code under test.
build_run tb_joy_modes "$S/joystick_input.sv" "$S/joystick_input_ext.sv" "tb/tb_joy_modes.sv"

# gate TB: needs the OSK + machine osk + font ROM; run with CWD at the
# Apple-II_MiSTer root (font ROM $readmemh is CWD-relative)
obj="$HERE/obj_dir_joy_tb_joy_gate"
log="$obj.log"
rm -rf "$obj"
# -DJOY_TO_KEY=1 is REQUIRED: apple2e_osk drives keyboard's joy_key_code /
# joy_key_press ports, which exist only inside the `ifdef JOY_TO_KEY blocks of
# the pinned machine/keyboard.v (the production QSF sets the macro, apf_apple2.qsf:806).
# Without it Verilator reports PINNOTFOUND on those two ports (rot found
# 2026-11-30; same define as run_kbd_suites.sh / pocket_boot/build.sh).
( "$VERILATOR" --binary --timing -j 4 --top tb_joy_gate -DJOY_TO_KEY=1 $WARN_FLAGS \
    --Mdir "$obj" \
    "$S/apple2e_osk.v" \
    "$HERE/../src/fpga/core/hid_to_ps2.sv" \
    "$M/osk/virtual_keyboard_controller.sv" \
    "$M/osk/virtual_keyboard_overlay.sv" \
    "$M/keyboard.v" \
    "$M/rom.v" \
    "$M/apple2_font_rom.v" \
    "$S/joystick_input.sv" \
    "$S/a2o_game_ctrl.v" \
    "$S/a2o_text_cache.v" \
    "tb/tb_joy_gate.sv" ) >"$log" 2>&1
vr=$?
if [ $vr -ne 0 ] || grep -qE "%Error" "$log"; then
    echo "BUILD-FAIL tb_joy_gate (rc=$vr)"; grep -E "%Error" "$log" | head -5; overall=1
else
    ( cd "$obj" && "$MAKE" -f "Vtb_joy_gate.mk" "Vtb_joy_gate" ) >>"$log" 2>&1
    if [ $? -ne 0 ] || [ ! -x "$obj/Vtb_joy_gate.exe" ]; then
        echo "LINK-FAIL tb_joy_gate"; tail -5 "$log"; overall=1
    else
        out="$( cd "$MISROOT" && "$obj/Vtb_joy_gate.exe" 2>&1 )"; runrc=$?
        echo "$out" | grep -E "PASS|FAIL|T[1-5]" | tail -8
        if [ $runrc -eq 0 ] && ! echo "$out" | grep -qE "FAIL"; then
            echo "=== tb_joy_gate: OK"
        else
            echo "=== tb_joy_gate: FAIL (rc=$runrc)"; overall=1
        fi
    fi
fi
if ! parity_gate > /dev/null; then overall=1; fi

exit $overall
