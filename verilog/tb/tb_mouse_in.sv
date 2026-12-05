// tb_mouse_in.sv - unit test for apple_mouse_in.sv (PLAN_MOUSE step 5)
//
// Self-driving SystemVerilog TB, --binary --timing build (repo unit-test
// ladder: the converter lints clean). No $readmemh anywhere, so the
// process CWD is unconstrained.
//
// Card protocol fact this TB encodes: applemouse.v latches
// `pressed <= BUTTON` ONLY on STROBE - so the converter also pulses a
// one-clock STROBE with X=Y=0 on any button-level change (a stationary
// click must still reach the 6805). Those button-only strokes are
// expected here and carry zero motion.
//
// Checks:
//   T1 idle: no strobe ever, zeros
//   T2 USB report: one strobe on the report-counter edge, x/y passed
//   T3 repeated report: no second strobe
//   T4 clamp: +-500 / -999 -> +-255
//   T5 button: level (no re-strobe while held) + edge strokes (press
//      and release each strobe exactly once, with x=y=0)
//   T6 gamepad Mouse-mode tick: strobe + signed delta + fire button
//   T7 priority: USB report beats a simultaneous gamepad tick
//   T8 OSK open (joy_enable=0): gamepad tick is dead
//
// Build (recorded in PLAN_MOUSE §8):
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

        // T2: USB report +37/-12, no button
        cont4_type_r = 4'd5;
        cont4_dx_r = 16'd37;
        cont4_dy_r = -16'd12;
        cont4_buttons_r = 16'd0;
        settle(1);
        cont4_report_r = 16'd1;    // edge: 0 -> 1
        settle(2);
        if (strobe_cnt !== 1) begin
            $display("FAIL T2: strobe count %0d (want 1)", strobe_cnt);
            errors = errors + 1;
        end
        if ($signed(x) !== 9'sd37 || $signed(y) !== -9'sd12) begin
            $display("FAIL T2: x=%0d y=%0d (want +37/-12)", $signed(x), $signed(y));
            errors = errors + 1;
        end
        if (button !== 1'b0) begin
            $display("FAIL T2: button live without a USB button bit");
            errors = errors + 1;
        end
        $display("T2 usb-report OK (x=%0d y=%0d b=%b)", $signed(x), $signed(y), button);

        // T3: same report again -> no new strobe
        settle(4);
        if (strobe_cnt !== 1) begin
            $display("FAIL T3: repeated report re-strobed (cnt=%0d)", strobe_cnt);
            errors = errors + 1;
        end
        $display("T3 repeat-no-strobe OK");

        // T4: clamp +500 / -999
        cont4_dx_r = 16'd500;
        cont4_dy_r = -16'd999;
        settle(1);
        cont4_report_r = 16'd2;
        settle(2);
        if (strobe_cnt !== 2) begin
            $display("FAIL T4: strobe count %0d (want 2)", strobe_cnt);
            errors = errors + 1;
        end
        if ($signed(x) !== 9'sd255) begin
            $display("FAIL T4: x=%0d (want +255 clamp)", $signed(x));
            errors = errors + 1;
        end
        if ($signed(y) !== -9'sd255) begin
            $display("FAIL T4: y=%0d (want -255 clamp)", $signed(y));
            errors = errors + 1;
        end
        $display("T4 clamp OK (x=%0d y=%0d)", $signed(x), $signed(y));

        // T5: button level + edge strokes
        // press: level 0->1 edges exactly one button-only strobe (x=y=0)
        cont4_buttons_r = 16'h0200;
        settle(3);
        if (strobe_cnt !== 3) begin
            $display("FAIL T5: press edge not strobed (cnt=%0d, want 3)", strobe_cnt);
            errors = errors + 1;
        end
        if (button !== 1'b1) begin
            $display("FAIL T5: button level not held after press");
            errors = errors + 1;
        end
        // held: no re-strobe while the level is stable
        settle(6);
        if (strobe_cnt !== 3) begin
            $display("FAIL T5: held button re-strobed (cnt=%0d)", strobe_cnt);
            errors = errors + 1;
        end
        if ($signed(x) !== 9'sd0 || $signed(y) !== 9'sd0) begin
            $display("FAIL T5: button-only strobe carried motion x=%0d y=%0d",
                     $signed(x), $signed(y));
            errors = errors + 1;
        end
        // release: level 1->0 edges one more button-only strobe
        cont4_buttons_r = 16'd0;
        settle(3);
        if (strobe_cnt !== 4) begin
            $display("FAIL T5: release edge not strobed (cnt=%0d, want 4)", strobe_cnt);
            errors = errors + 1;
        end
        if (button !== 1'b0) begin
            $display("FAIL T5: button level stuck after release");
            errors = errors + 1;
        end
        $display("T5 button-level+edge OK");

        // T6: gamepad Mouse-mode tick (USB undocked)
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
        if ($signed(x) !== -9'sd5 || $signed(y) !== 9'sd9) begin
            $display("FAIL T6: x=%0d y=%0d (want -5/+9)", $signed(x), $signed(y));
            errors = errors + 1;
        end
        if (button !== 1'b1) begin
            $display("FAIL T6: fire button not passed");
            errors = errors + 1;
        end
        $display("T6 gamepad-tick OK (x=%0d y=%0d b=%b)", $signed(x), $signed(y), button);

        // T7: priority - USB report and gamepad tick in the SAME cycle
        fire_btn_r = 1'b0;      // fire release edges one button-only strobe...
        settle(3);              // ...let it settle
        strobe_cnt = 0;
        mouse_dx_r = 9'sd77;
        mouse_dy_r = 9'sd77;
        mouse_tick_r = 1'b1;
        cont4_type_r = 4'd5;
        cont4_dx_r = 16'd11;
        cont4_dy_r = -16'd22;
        cont4_buttons_r = 16'd0;
        cont4_report_r = 16'd3;
        @(negedge clk);
        mouse_tick_r = 1'b0;
        settle(1);
        if (strobe_cnt !== 1) begin
            $display("FAIL T7: double strobe on simultaneous sources (cnt=%0d)",
                     strobe_cnt);
            errors = errors + 1;
        end
        if ($signed(x) !== 9'sd11 || $signed(y) !== -9'sd22) begin
            $display("FAIL T7: USB did not win (x=%0d y=%0d)", $signed(x), $signed(y));
            errors = errors + 1;
        end
        if (button !== 1'b0) begin
            $display("FAIL T7: USB button level should win, got %b", button);
            errors = errors + 1;
        end
        $display("T7 priority OK (x=%0d y=%0d)", $signed(x), $signed(y));

        // T8: OSK open kills the gamepad path
        joy_enable_r = 1'b0;    // OSK open: fire button level drops too...
        settle(3);              // ...let that edge settle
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
