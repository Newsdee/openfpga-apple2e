// tb_mouse_in.sv - unit test for apple_mouse_in.sv (PLAN_MOUSE step 5)
//
// Self-driving SystemVerilog TB, --binary --timing build (repo unit-test
// ladder: the converter lints clean). No $readmemh anywhere, so the
// process CWD is unconstrained. Tests the SHIPPED configuration
// (USB_SHIFT=1 decimation).
//
// Firmware word encoding (round-5, 2026-12-14 owner HW evidence chain):
//   dx = cont4_joy word: the USB HID SIGNED-8 X delta sits in [15:8];
//        [7:0] is NOT the delta (round-4 HW: a low-byte read killed X
//        completely - pinned at the software origin). Round 3's signed-16
//        read of a 0xFB00-type word gave -1280 -> clamp -255 -> the card
//        flipped it to a big RIGHT step, proving the card/MCU stack
//        expects the OPPOSITE sign on both axes (P=-1).
//   dy = cont4_trig word: same high-byte signed-8 encoding.
//   DUT: sign-extends [15:8], halves via USB_SHIFT=1 with a signed
//   remainder carry. Polarity (round 6, 2026-12-15 HW): X is NOT flipped
//   (firmware X = HID convention; the gamepad-no-flip path on the same
//   card is correct, proving the card wants HID-direction deltas), Y IS
//   flipped (firmware packs Y sign-inverted). USB X output therefore
//   matches the HID delta sign; USB Y is opposite the firmware Y word.
//   Carry registers are written ONLY by the USB path - the gamepad
//   passthrough does not touch them (verified by round-4 T7 behavior).
//
// Card protocol fact this TB encodes: applemouse.v latches
// `pressed <= BUTTON` ONLY on STROBE - so the converter also pulses a
// one-clock STROBE with X=Y=0 on any button-level change (a stationary
// click must still reach the 6805). Those button-only strokes are
// expected here and carry zero motion.
//
// x/y are combinational and valid only DURING the strobe clock (the card
// latches on that same edge), so the checks sample strobe-synchronized
// latch registers, not the raw wires.
//
// Checks:
//   T1 idle: no strobe ever, zeros
//   T2 USB report: one strobe on the report-counter edge; dx=+36
//      (0x2400) -> x_in=+36 -> x=+18 (halve, carry 0; X unflipped);
//      dy=-12 (0xF400) -> y_in=+12 -> y=+6 (carry 0; Y flipped)
//   T3 repeated report: no second strobe
//   T4 high-byte regressions: 0x0080 -> x=0 (proves [7:0] is ignored:
//      round 3 read +128 runaway, round 4 read -64); 0xFB00 (-5) ->
//      x_in=-5 -> x=-3 (floor halving, carry +1; X unflipped); 0x8000
//      (-128) -> y_in=+128 -> y=+64 (extreme; clamp9 is now a pure guard
//      - an 8-bit source cannot reach it; Y flipped)
//   T5 button: level (no re-strobe while held) + edge strokes (press
//      and release each strobe exactly once, with x=y=0)
//   T6 gamepad Mouse-mode tick: strobe + signed delta + fire button
//      (gamepad path passes through: no decimation, no flip)
//   T7 priority: USB report beats a simultaneous gamepad tick
//      (dx=+12 (0x0C00) -> x_in=+12 -> x=+6; dy=-22 (0xEA00) ->
//      y_in=+22 -> y=+11)
//   T8 OSK open (joy_enable=0): gamepad tick is dead
//
// Build (recorded in PLAN_MOUSE section 8):
//   $ verilator_bin --binary --timing -sv --top tb_mouse_in \
//       --Mdir /tmp/mi_obj verilog/tb/tb_mouse_in.sv \
//       src/fpga/core/apple2e/apple_mouse_in.sv
//   /tmp/mi_obj/Vtb_mouse_in.exe        # want TB_MOUSE_IN_PASS

`timescale 1ns/1ps

module tb_mouse_in;

    reg clk = 1'b0;
    reg reset = 1'b1;

    // converter inputs
    reg [3:0] cont4_type_r = 4'd0;
    reg [15:0] cont4_report_r = 16'd0;
    reg [15:0] cont4_dx_r     = 16'd0;
    reg [15:0] cont4_buttons_r= 16'd0;
    reg [15:0] cont4_dy_r     = 16'd0;
    reg        mouse_mode_r   = 1'b0;
    reg        joy_enable_r   = 1'b1;
    reg        mouse_tick_r   = 1'b0;
    reg signed [8:0] mouse_dx_r = 9'sd0;
    reg signed [8:0] mouse_dy_r = 9'sd0;
    reg        fire_btn_r     = 1'b0;

    // converter outputs
    wire       strobe;
    wire [8:0] x, y;
    wire       button;

    apple_mouse_in dut (
        .clk(clk),
        .reset(reset),
        .cont4_type(cont4_type_r),
        .cont4_report(cont4_report_r),
        .cont4_dx(cont4_dx_r),
        .cont4_buttons(cont4_buttons_r),
        .cont4_dy(cont4_dy_r),
        .mouse_mode(mouse_mode_r),
        .joy_enable(joy_enable_r),
        .mouse_tick(mouse_tick_r),
        .mouse_dx(mouse_dx_r),
        .mouse_dy(mouse_dy_r),
        .fire_btn(fire_btn_r),
        .strobe(strobe),
        .x(x),
        .y(y),
        .button(button)
    );

    integer errors = 0;
    integer strobe_cnt = 0;

    // strobe-synchronized motion capture: x/y are combinational and only
    // valid during the strobe clock (the card latches on that same edge)
    reg signed [8:0] x_l = 9'sd0;
    reg signed [8:0] y_l = 9'sd0;
    always @(posedge clk)
        if (strobe) begin
            x_l <= x;
            y_l <= y;
        end

    always #5 clk = ~clk;

    // count strobe cycles (the strobe is combinational, one clk wide)
    always @(posedge clk)
        if (!reset && strobe) strobe_cnt <= strobe_cnt + 1;

    task pulse_strobe(input signed [8:0] dx, input signed [8:0] dy);
        begin
            mouse_dx_r = dx;
            mouse_dy_r = dy;
            mouse_tick_r = 1'b1;
            @(negedge clk);
            mouse_tick_r = 1'b0;
        end
    endtask

    task settle(input integer n);
        integer i;
        begin
            for (i = 0; i < n; i = i + 1) @(negedge clk);
        end
    endtask

    initial begin
        // T1: idle
        settle(5);
        reset = 1'b0;
        settle(5);
        if (strobe_cnt !== 0) begin
            $display("FAIL T1: strobe while idle (cnt=%0d)", strobe_cnt);
            errors = errors + 1;
        end
        if (button !== 1'b0 || x !== 9'sd0 || y !== 9'sd0) begin
            $display("FAIL T1: nonzero idle outputs x=%0d y=%0d b=%b",
                     $signed(x), $signed(y), button);
            errors = errors + 1;
        end
        $display("T1 idle OK");

        // T2: USB report, round-5 firmware encoding: dx=+36 -> word
        // 0x2400 (signed-8 in [15:8]). DUT (round 6: X unflipped):
        // x_in = +36, x = 36>>>1 = +18 (carry 0). dy=-12 -> word 0xF400:
        // y_in = -(-12) = +12, y = +6 (carry 0). Y flipped (firmware Y
        // sign-inverted); X unflipped (firmware X = HID convention).
        cont4_type_r = 4'd5;
        cont4_dx_r = 16'h2400;
        cont4_dy_r = 16'hF400;
        cont4_buttons_r = 16'd0;
        settle(1);
        cont4_report_r = 16'd1;    // edge: 0 -> 1
        settle(2);
        if (strobe_cnt !== 1) begin
            $display("FAIL T2: strobe count %0d (want 1)", strobe_cnt);
            errors = errors + 1;
        end
        if (x_l !== 9'sd18 || y_l !== 9'sd6) begin
            $display("FAIL T2: x=%0d y=%0d (want +18/+6)", $signed(x_l), $signed(y_l));
            errors = errors + 1;
        end
        if (button !== 1'b0) begin
            $display("FAIL T2: button live without a USB button bit");
            errors = errors + 1;
        end
        $display("T2 usb-report OK (x=%0d y=%0d b=%b)", $signed(x_l), $signed(y_l), button);

        // T3: same report again -> no new strobe
        settle(4);
        if (strobe_cnt !== 1) begin
            $display("FAIL T3: repeated report re-strobed (cnt=%0d)", strobe_cnt);
            errors = errors + 1;
        end
        $display("T3 repeat-no-strobe OK");

        // T4: high-byte encoding regressions. Each sub-case is its own
        // report edge.
        // T4a: dx word = 0x0080 - the low byte carries 0x80 but [15:8]
        //   is 0, so the delta is 0: x_in=0, x=0. This word read +128
        //   (runaway) in round 3 and -64 in round 4; round 5 MUST read 0.
        cont4_dx_r = 16'h0080;
        cont4_dy_r = 16'd0;
        settle(1);
        cont4_report_r = 16'd2;
        settle(2);
        if (x_l !== 9'sd0) begin
            $display("FAIL T4a: x=%0d (want 0 - [7:0] must be ignored)", $signed(x_l));
            errors = errors + 1;
        end
        // T4b: dx word = 0xFB00 = signed-8 -5 in [15:8]. DUT (X unflipped):
        //   x_in = -5, -5>>>1 = -3 (floor), carry_x +1.
        cont4_dx_r = 16'hFB00;
        settle(1);
        cont4_report_r = 16'd3;
        settle(2);
        if (x_l !== -9'sd3) begin
            $display("FAIL T4b: x=%0d (want -3 from high-byte -5)", $signed(x_l));
            errors = errors + 1;
        end
        // T4c: dy word = 0x8000 = signed-8 -128 (extreme). y_in = +128
        //   (Y flipped), out = +64 (exact), carry_y 0. clamp9 is now a pure
        //   guard: an 8-bit source can never exceed +-64 after halving. This
        //   report also carries dx = 0xFB00 (x_in = -5, X unflipped) with
        //   carry_x +1: sum = 1+(-5) = -4, out = -2, carry_x returns to 0.
        cont4_dy_r = 16'h8000;
        settle(1);
        cont4_report_r = 16'd4;
        settle(2);
        if (strobe_cnt !== 4) begin
            $display("FAIL T4: strobe count %0d (want 4: T2 + 3 sub-cases)", strobe_cnt);
            errors = errors + 1;
        end
        if (y_l !== 9'sd64 || x_l !== -9'sd2) begin
            $display("FAIL T4c: x=%0d y=%0d (want -2/+64)", $signed(x_l), $signed(y_l));
            errors = errors + 1;
        end
        $display("T4 high-byte regressions OK");

        // T5: button level + edge strokes (counts continue: 4 after T4)
        // press: level 0->1 edges exactly one button-only strobe (x=y=0)
        cont4_buttons_r = 16'h0200;
        settle(3);
        if (strobe_cnt !== 5) begin
            $display("FAIL T5: press edge not strobed (cnt=%0d, want 5)", strobe_cnt);
            errors = errors + 1;
        end
        if (button !== 1'b1) begin
            $display("FAIL T5: button level not held after press");
            errors = errors + 1;
        end
        // held: no re-strobe while the level is stable
        settle(6);
        if (strobe_cnt !== 5) begin
            $display("FAIL T5: held button re-strobed (cnt=%0d)", strobe_cnt);
            errors = errors + 1;
        end
        if (x_l !== 9'sd0 || y_l !== 9'sd0) begin
            $display("FAIL T5: button-only strobe carried motion x=%0d y=%0d",
                     $signed(x_l), $signed(y_l));
            errors = errors + 1;
        end
        // release: level 1->0 edges one more button-only strobe
        cont4_buttons_r = 16'd0;
        settle(3);
        if (strobe_cnt !== 6) begin
            $display("FAIL T5: release edge not strobed (cnt=%0d, want 6)", strobe_cnt);
            errors = errors + 1;
        end
        if (button !== 1'b0) begin
            $display("FAIL T5: button level stuck after release");
            errors = errors + 1;
        end
        $display("T5 button-level+edge OK");

        // T6: gamepad Mouse-mode tick (USB undocked). Gamepad deltas pass
        // through untouched: no decimation, no flip. (The passthrough
        // does NOT write the USB carry registers - round-4 T7 proved it.)
        cont4_type_r = 4'd0;
        mouse_mode_r = 1'b1;
        joy_enable_r = 1'b1;
        fire_btn_r = 1'b1;      // fire press edges one button-only strobe...
        settle(3);              // ...let it settle
        strobe_cnt = 0;
        pulse_strobe(-9'sd5, 9'sd9);
        settle(2);
        if (strobe_cnt !== 1) begin
            $display("FAIL T6: gamepad tick not strobed (cnt=%0d)", strobe_cnt);
            errors = errors + 1;
        end
        if (x_l !== -9'sd5 || y_l !== 9'sd9) begin
            $display("FAIL T6: x=%0d y=%0d (want -5/+9)", $signed(x_l), $signed(y_l));
            errors = errors + 1;
        end
        if (button !== 1'b1) begin
            $display("FAIL T6: fire button not passed");
            errors = errors + 1;
        end
        $display("T6 gamepad-tick OK (x=%0d y=%0d b=%b)", $signed(x_l), $signed(y_l), button);

        // T7: priority - USB report and gamepad tick in the SAME cycle.
        // Carry state entering T7: acc_x=0, acc_y=0 (T4c consumed both;
        // T5/T6 wrote no USB carry). dx=+12 (0x0C00): x_in=+12 (X unflipped),
        // sum +12 -> out +6. dy=-22 (0xEA00): y_in=+22 (Y flipped), sum 22 ->
        // out +11. Gamepad 77/77 must lose.
        fire_btn_r = 1'b0;      // fire release edges one button-only strobe...
        settle(3);              // ...let it settle
        strobe_cnt = 0;
        mouse_dx_r = 9'sd77;
        mouse_dy_r = 9'sd77;
        mouse_tick_r = 1'b1;
        cont4_type_r = 4'd5;
        cont4_dx_r = 16'h0C00;
        cont4_dy_r = 16'hEA00;
        cont4_buttons_r = 16'd0;
        cont4_report_r = 16'd5;
        @(negedge clk);
        mouse_tick_r = 1'b0;
        settle(1);
        if (strobe_cnt !== 1) begin
            $display("FAIL T7: double strobe on simultaneous sources (cnt=%0d)",
                     strobe_cnt);
            errors = errors + 1;
        end
        if (x_l !== 9'sd6 || y_l !== 9'sd11) begin
            $display("FAIL T7: USB did not win (x=%0d y=%0d, want +6/+11)",
                     $signed(x_l), $signed(y_l));
            errors = errors + 1;
        end
        if (button !== 1'b0) begin
            $display("FAIL T7: USB button level should win, got %b", button);
            errors = errors + 1;
        end
        $display("T7 priority OK (x=%0d y=%0d)", $signed(x_l), $signed(y_l));

        // T8: OSK open kills the gamepad path
        joy_enable_r = 1'b0;    // (fire_btn already 0 from T7 - no edge)
        settle(3);
        strobe_cnt = 0;
        cont4_type_r = 4'd0;
        pulse_strobe(9'sd4, 9'sd4);
        settle(3);
        if (strobe_cnt !== 0) begin
            $display("FAIL T8: OSK-open tick still strobed (cnt=%0d)", strobe_cnt);
            errors = errors + 1;
        end
        if (button !== 1'b0) begin
            $display("FAIL T8: fire button live with OSK open");
            errors = errors + 1;
        end
        $display("T8 osk-gate OK");

        if (errors == 0)
            $display("TB_MOUSE_IN_PASS");
        else
            $display("TB_MOUSE_IN_FAIL errors=%0d", errors);
        $finish;
    end

    initial begin
        #200000;
        $display("TB_MOUSE_IN_TIMEOUT");
        $finish;
    end

endmodule
