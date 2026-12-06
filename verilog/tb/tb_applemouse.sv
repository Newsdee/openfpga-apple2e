// ============================================================================
// tb_applemouse.sv - donor Apple Mouse II card (src/fpga/core/mouse/)
//
// PLAN_MOUSE_2026-12-05 §5.1: prove the donor is simulatable in this tree and
// capture/verify its host-visible protocol (the 341-0269 PIA port map).
// The donor is byte-pinned (NOTICE.md) - this TB drives it as-is.
//
// Protocol model under test (from applemouse.v, verified by reading):
//   - STROBE adds the signed 9-bit X/Y (x SCALE) to a 32-bit backlog.
//   - Each host read of PIA Port B (A[1:0]=2'b10) advances the backlog by
//     ONE step and exposes: pb[0]=X sign (1=+), pb[1]=X step active,
//     pb[2]=Y sign (1=+), pb[3]=Y step active.
//   - IRQ_N (active low) reflects pending motion / button.
//   - Button state is sampled on STROBE (pressed).
//
// Self-driving (no C++ main) -> build with `verilator --binary --timing`
// (repo unit-test-ladder convention; make-shim needed for the link step).
//
// Modes:
//   (default)        structural checks T1-T3 + IRQ behavior, with port dumps
//   +EXPLORE         additionally walks the full PIA port map and dumps the
//                    button/overflow sequences so the golden can be frozen
// ============================================================================
`timescale 1ns/1ps

module tb_applemouse;

    // ---- clocks: 14M free-running; CLK_2M = Q3 of a /8 counter on clk14
    //      (mirrors the machine's `assign CLK_2M = Q3` timing-generator bit;
    //      an FF-on-clk14 output is what the card's `CLK_2M && !clk_2m_d`
    //      edge detector expects - a free-running #350 TB toggle raced it) ----
    reg clk14 = 1'b0;
    reg [2:0] clk2m_cnt = 3'd0;
    wire clk2m = clk2m_cnt[2];
    always #50 clk14 = ~clk14;   // 100 ns = 10 MHz (ratio-only, 10x fast)
    always @(posedge clk14) clk2m_cnt <= clk2m_cnt + 3'd1;

    // ---- DUT ports ---------------------------------------------------------
    reg         RESET        = 1'b1;
    reg         IO_SELECT    = 1'b0;
    reg         IO_STROBE    = 1'b0;
    reg         DEVICE_SELECT= 1'b0;
    reg  [15:0] A            = 16'h0000;
    reg  [7:0]  D_IN         = 8'h00;
    reg         RNW          = 1'b1;
    wire [7:0]  D_OUT;
    wire        OE;
    wire        IRQ_N;
    reg         STROBE       = 1'b0;
    reg  [8:0]  X            = 9'sd0;
    reg  [8:0]  Y            = 9'sd0;
    reg  [1:0]  SCALE        = 2'b00;
    reg         BUTTON       = 1'b0;

    applemouse dut (
        .CLK_14M       ( clk14 ),
        .CLK_2M        ( clk2m ),
        .PHASE_ZERO    ( 1'b0 ),   // port present for MiSTer parity; not consumed
        .IO_SELECT     ( IO_SELECT ),
        .IO_STROBE     ( IO_STROBE ),
        .DEVICE_SELECT ( DEVICE_SELECT ),
        .RESET         ( RESET ),
        .A             ( A ),
        .D_IN          ( D_IN ),
        .D_OUT         ( D_OUT ),
        .RNW           ( RNW ),
        .OE            ( OE ),
        .IRQ_N         ( IRQ_N ),
        .STROBE        ( STROBE ),
        .X             ( X ),
        .Y             ( Y ),
        .SCALE         ( SCALE ),
        .BUTTON        ( BUTTON )
    );

    integer errors = 0;

    // ---- liveness probes (sim-only hierarchical refs into the DUT) -------
    integer cen_pulses = 0;
    always @(posedge clk14) if (dut.clk_2en) cen_pulses = cen_pulses + 1;
    always #20000 begin
        $display("DIAG t=%0t cen=%0d rom_addr=%h mcu_rd=%b mcu_wr=%b pa=%h pb=%h",
                 $time, cen_pulses, dut.mcu_rom_addr, dut.mcu_rd, dut.mcu_wr,
                 dut.mcu_pa_out, dut.mcu_pb_out);
    end

    // ---- host access (Apple-II side: slot-5 PIA window).
    // Signals are set on the negedge so they are stable for a full cycle
    // before the PIA's posedge latch (the 6502 holds them too - setting at
    // the posedge raced the PIA in Verilator and lost the access). -------
    task automatic host_read(input [1:0] a, output [7:0] d);
        begin
            @(negedge clk14);
            DEVICE_SELECT = 1'b1;
            A[1:0] = a;
            RNW     = 1'b1;
            D_IN    = 8'h00;
            @(negedge clk14);
            d = D_OUT;   // comb read data, stable during the cycle
            DEVICE_SELECT = 1'b0;
        end
    endtask

    task automatic host_write(input [1:0] a, input [7:0] d);
        begin
            @(negedge clk14);
            DEVICE_SELECT = 1'b1;
            A[1:0] = a;
            RNW     = 1'b0;
            D_IN    = d;
            @(negedge clk14);   // PIA latched on the posedge in between
            D_IN    = 8'h00;
            DEVICE_SELECT = 1'b0;
            RNW     = 1'b1;
        end
    endtask

    // One motion report: STROBE high for one 14M cycle with the given delta.
    task automatic report(input signed [8:0] dx, input signed [8:0] dy,
                          input button);
        begin
            @(negedge clk14);
            STROBE = 1'b1;
            X      = dx;
            Y      = dy;
            BUTTON = button;
            @(negedge clk14);
            STROBE = 1'b0;
            BUTTON = 1'b0;
            X      = 9'sd0;
            Y      = 9'sd0;
        end
    endtask

    // Drain the motion port: returns the per-axis step counts + signs.
    // x_steps/y_steps = number of reads with that axis active; sign = last-seen.
    task automatic drain_motion(input [1:0] port, output integer x_steps,
                                output integer y_steps, output x_pos,
                                output y_pos, output [7:0] first,
                                output [7:0] last);
        integer i;
        reg [7:0] pb;
        begin
            x_steps = 0; y_steps = 0; x_pos = 1'b0; y_pos = 1'b0;
            first = 8'h00; last = 8'h00;
            for (i = 0; i < 1024; i = i + 1) begin
                host_read(port, pb);
                if (i == 0) first = pb;
                last = pb;
                if (pb[1]) begin x_steps = x_steps + 1; x_pos = pb[0]; end
                if (pb[3]) begin y_steps = y_steps + 1; y_pos = pb[2]; end
                if (!pb[1] && !pb[3]) begin
                    // one extra read to confirm stable zero
                    host_read(port, pb);
                    if (!pb[1] && !pb[3]) break;
                end
            end
        end
    endtask

    task automatic check(input string what, input bit cond);
        begin
            if (!cond) begin
                errors = errors + 1;
                $display("FAIL: %0s", what);
            end
        end
    endtask

    initial begin
        $display("tb_applemouse: start");
        // ---------------- T1: reset + idle ---------------------------------
        RESET = 1'b1;
        repeat (20) @(posedge clk14);
        RESET = 1'b0;
        repeat (100) @(posedge clk14);
        $display("T1 idle: IRQ_N=%b", IRQ_N);
        check("T1: IRQ_N high when idle", IRQ_N === 1'b1);
        begin : t1_drain
            integer xs, ys; reg xp, yp; reg [7:0] f, l;
            drain_motion(2'b00, xs, ys, xp, yp, f, l);
            check("T1: no motion after reset (0 steps)", xs === 0 && ys === 0);
            $display("T1 drain: xs=%0d ys=%0d first=%h last=%h", xs, ys, f, l);
        end

        // ---------------- PIA init (host writes the control registers; the
        // 6805 firmware only drives the PIA pins - without input-mode the
        // port reads return the (zeroed) data registers) ------------------
        begin : init
            reg [7:0] d;
            // 6821 handshake pattern: CA2-out + PA/PB input + IRQ-enable
            host_write(2'b01, 8'h24);
            host_write(2'b11, 8'h24);
            repeat (100) @(posedge clk14);
            host_read(2'b00, d); $display("init port[0] = %h", d);
            host_read(2'b01, d); $display("init port[1] = %h", d);
            host_read(2'b10, d); $display("init port[2] = %h", d);
            host_read(2'b11, d); $display("init port[3] = %h", d);
        end

        // ---------------- T2: small +X motion (5 counts) --------------------
        report(9'sd5, 9'sd0, 1'b0);
        begin : t2
            integer xs, ys; reg xp, yp; reg [7:0] f, l;
            integer xs2, ys2; reg xp2, yp2; reg [7:0] f2, l2;
            integer req;
            reg irq_low_seen;
            reg [7:0] d;
            // IRQ must go active-low at some point while motion is pending
            // (window widened: the 2 MHz-ish MCU takes tens of us to notice)
            irq_low_seen = 1'b0;
            for (i = 0; i < 5000; i = i + 1) begin
                if (IRQ_N === 1'b0) irq_low_seen = 1'b1;
                if (i % 200 == 0) begin
                    reg [7:0] d2;
                    host_read(2'b00, d);
                    host_read(2'b10, d2);
                    $display("T2 t=%0t IRQ=%b p0=%h p2=%h pa=%h pb=%h pc=%h",
                             $time, IRQ_N, d, d2,
                             dut.mcu_pa_out, dut.mcu_pb_out, dut.mcu_pc_out);
                end
                @(posedge clk14);
            end
            check("T2: IRQ asserted while motion pending", irq_low_seen);
            // 6821 handshake: the firmware only sees host bytes on its own PA
            // when PA is in OUTPUT mode (DDr-gated pin output); it polls via
            // LDA $00. Write candidate request bytes, watch the MCU react.
            host_write(2'b01, 8'h00);          // PA: output mode
            foreach_req : for (req = 0; req < 8; req = req + 1) begin
                host_write(2'b00, req[7:0]);
                repeat (2000) @(posedge clk14);
                host_read(2'b11, d);
                $display("T2 req=%h IRQ=%b pb=%h pc=%h pa=%h port3=%h",
                         req[7:0], IRQ_N, dut.mcu_pb_out, dut.mcu_pc_out,
                         dut.mcu_pa_out, d);
            end
            drain_motion(2'b00, xs, ys, xp, yp, f, l);
            drain_motion(2'b10, xs2, ys2, xp2, yp2, f2, l2);
            // the carrier port is whichever shows the motion (protocol discovery)
            check("T2: +X5 -> 5 steps, sign + (port0 or port2)",
                  ((xs === 5 && xp === 1'b1 && ys === 0) ||
                   (xs2 === 5 && xp2 === 1'b1 && ys2 === 0)));
            $display("T2 +X5 port0: xs=%0d sign=%b ys=%0d first=%h last=%h",
                     xs, xp, ys, f, l);
            $display("T2 +X5 port2: xs=%0d sign=%b ys=%0d first=%h last=%h IRQ_N=%b",
                     xs2, xp2, ys2, f2, l2, IRQ_N);
            // after the drain the backlog is empty -> IRQ returns high
            repeat (200) @(posedge clk14);
            check("T2: IRQ deasserted after drain", IRQ_N === 1'b1);
        end

        // ---------------- T3: negative Y motion (3 counts) ------------------
        report(9'sd0, -9'sd3, 1'b0);
        begin : t3
            integer xs, ys; reg xp, yp; reg [7:0] f, l;
            integer xs2, ys2; reg xp2, yp2; reg [7:0] f2, l2;
            drain_motion(2'b00, xs, ys, xp, yp, f, l);
            drain_motion(2'b10, xs2, ys2, xp2, yp2, f2, l2);
            check("T3: -Y3 -> 3 steps, sign - (port0 or port2)",
                  ((ys === 3 && yp === 1'b0 && xs === 0) ||
                   (ys2 === 3 && yp2 === 1'b0 && xs2 === 0)));
            $display("T3 -Y3 port0: xs=%0d ys=%0d sign=%b first=%h last=%h", xs, ys, yp, f, l);
            $display("T3 -Y3 port2: xs=%0d ys=%0d sign=%b first=%h last=%h", xs2, ys2, yp2, f2, l2);
        end

        // ---------------- EXPLORE: button + overflow capture ----------------
        if ($test$plusargs("EXPLORE")) begin
            $display("EXPLORE: full PIA port map (idle)");
            for (p = 0; p < 4; p = p + 1) begin
                reg [7:0] d;
                host_read(p[1:0], d);
                $display("  port[%0d] = %h", p, d);
            end
            $display("EXPLORE: button press (STROBE with BUTTON=1)");
            report(9'sd0, 9'sd0, 1'b1);
            repeat (500) @(posedge clk14);
            for (p = 0; p < 4; p = p + 1) begin
                reg [7:0] d;
                host_read(p[1:0], d);
                $display("  post-button port[%0d] = %h", p, d);
            end
            $display("  IRQ_N=%b", IRQ_N);
            $display("EXPLORE: +255 X then +45 X (300 total) - 64 port-2 reads");
            report(9'sd255, 9'sd0, 1'b0);
            report(9'sd45, 9'sd0, 1'b0);
            repeat (200) @(posedge clk14);
            for (p = 0; p < 64; p = p + 1) begin
                reg [7:0] d;
                host_read(2'b10, d);
                $display("  step[%02d] = %h", p, d);
            end
        end

        repeat (100) @(posedge clk14);
        if (errors == 0)
            $display("TB_APPLEMUSE_PASS checks-OK errors=0");
        else
            $display("TB_APPLEMUSE_FAIL errors=%0d", errors);
        $finish;
    end

    integer i, p;
endmodule
