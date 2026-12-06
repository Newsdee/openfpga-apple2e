// tb_phasor_modeswitch.sv - executable mode-switch gate for the slot-4
// PHASOR card (PLAN_PHASOR_SLOT4 2026-11-29).
//
// Before ANY PSG is programmed, probes the card through the slot-4 selects:
//   - $C410 with IO-select: compat mode returns the legacy left-VIA Port-B
//     value with OE asserted; native mode still selects VIA0 (OE asserted).
//   - $C400 with IO-select (the mode discriminator): compat mode selects
//     VIA0 (OE asserted); native mode selects NEITHER VIA, so OE must drop.
//
// Sequence: $C400 after reset (compat), $C400 after the $C0C5 device-select
// switch (native), $C400 again after the $C0C8 switch (compat). A short
// trace around the $C0C5 access records, on every falling edge: the reset at
// the DUT pin, the address, the device select, the card enable, the phase
// qualifier, and the mode state (including the falling edge after the
// switch).
//
// The mode switch uses the standard 2-clock strobe (same as tb_phasor's
// mb_w): two machine posedges guarantee exactly one posedge with
// PHASE_ZERO_R high, which is when the mode register samples. The strobe is
// NOT widened. Mode is judged by the bus (OE/data) and the mode register -
// never from audible output.
//
// Expected Port-B value: 0xFF on BOTH cards. The $C410/$C400 read hits
// addr[3:0]=0 (PORTB); the 6522 readback mux is
// (prb & ddrb) | (irb & ~ddrb). After reset ddrb=0 (Port-B is INPUT
// direction), so the readback is irb = portb_in, which both cards tie to
// 8'hFF (mockingboard.v and phasor.v). Note the Port-B OUTPUT register
// (prb, the PSG control bits) resets to 0x00 - do not confuse the two.
// (The legacy MOCKINGBOARD card is not instantiated here: its source
// file's directory entry is currently unreachable on this host, and the
// probe is the first access after reset, so the expected value is the
// deterministic readback above - identical on both cards. A dual-card
// comparison (tb_phasor style) is the stronger check once that file is
// reachable again.)
//
// Clocking model: pure 2-phase PHI0 (same contract as tb_phasor):
// PHASE_ZERO toggles every clock, PHASE_ZERO_R = ~PHASE_ZERO,
// PHASE_ZERO_F = PHASE_ZERO.
//
// Exit status: 0 iff every assertion passes; nonzero ($fatal) on assertion
// failure or on the global watchdog. The runner retains the full simulator
// output in obj_tb_phasor_modeswitch.run.log.

`timescale 1ns / 1ps

module tb_phasor_modeswitch;

    // ------------------------------------------------------------------
    // clocks / phases
    // ------------------------------------------------------------------
    localparam integer HALF = 35;   // half of a 70 ns machine clock

    reg clk_14m = 1'b0;
    reg PHASE_ZERO = 1'b0;
    always #(HALF) clk_14m = ~clk_14m;
    always @(posedge clk_14m) PHASE_ZERO <= ~PHASE_ZERO;
    wire PHASE_ZERO_R = ~PHASE_ZERO;
    wire PHASE_ZERO_F = PHASE_ZERO;

    // SSI card fabric domain (Step 2): 133.119993 MHz + Q3 at 14.318/7.
    reg clk_fab = 1'b0;
    always #3.756 clk_fab = ~clk_fab;
    reg  q3 = 1'b0;
    integer q3cnt = 0;
    always @(posedge clk_14m) begin
        if (q3cnt == 2) begin q3cnt <= 0; q3 <= ~q3; end
        else q3cnt <= q3cnt + 1;
    end

    // ------------------------------------------------------------------
    // shared bus
    // ------------------------------------------------------------------
    // The IO-select and device-select are slot-qualified signals supplied by
    // the top-level (low = active), NOT derived from the low address byte.
    //   iosel window $C400-$C4FF: VIA registers.
    //   devsel window $C000-$C0FF: the mode switch at 0xC0-0xCF.
    reg         rst_l, ena_h, rw_l;
    reg  [7:0]  addr, data;
    reg         iosel_l  = 1'b1;
    reg         devsel_l = 1'b1;

    // ------------------------------------------------------------------
    // DUT (Phasor model)
    // ------------------------------------------------------------------
    wire [7:0]  ps_data;
    wire        ps_oe, ps_irq_n, ps_nmi_n;
    wire [9:0]  ps_audio_l, ps_audio_r;
    PHASOR ps_dut (
        .CLK_14M     ( clk_14m ),
        .CLK_FAB     ( clk_fab ),
        .Q3_RAW      ( q3 ),
        .PHASE_ZERO  ( PHASE_ZERO ),
        .PHASE_ZERO_R( PHASE_ZERO_R ),
        .PHASE_ZERO_F( PHASE_ZERO_F ),
        .I_ADDR      ( addr ),
        .I_DATA      ( data ),
        .O_DATA      ( ps_data ),
        .OE          ( ps_oe ),
        .I_RW_L      ( rw_l ),
        .O_IRQ_L     ( ps_irq_n ),
        .O_NMI_L     ( ps_nmi_n ),
        .I_IOSEL_L   ( iosel_l ),
        .I_DEVSEL_L  ( devsel_l ),
        .I_RESET_L   ( rst_l ),
        .I_ENA_H     ( ena_h ),
        .O_SSI_WAIT  ( ),
        .O_AUDIO_L   ( ps_audio_l ),
        .O_AUDIO_R   ( ps_audio_r )
    );

    // ------------------------------------------------------------------
    // check machinery
    // ------------------------------------------------------------------
    integer failures = 0;
    string  first_fail = "";

    task check(input [8*128-1:0] name, input cond);
        begin
            if (cond) $display("PASS %0s", name);
            else begin
                $display("FAIL %0s", name);
                failures = failures + 1;
                if (first_fail == "") first_fail = name;
            end
        end
    endtask

    // One IO-select read probe (standard 2-clock strobe, rw = read): hold
    // addr+iosel across two machine posedges, sample data+OE at the next
    // falling edge, then deassert.
    task io_probe(input [7:0] a, output [7:0] d_ps, output oe_ps);
        reg [7:0] tps;
        reg       ops;
        begin
            @(negedge clk_14m);
            addr = a; data = 8'h00; rw_l = 1'b1;
            iosel_l = 1'b0; devsel_l = 1'b1;
            @(negedge clk_14m);
            @(negedge clk_14m);
            tps = ps_data; ops = ps_oe;
            d_ps = tps; oe_ps = ops;
            iosel_l = 1'b1;
        end
    endtask

    // One $C0C0-$C0CF device-select mode-switch access (standard 2-clock
    // strobe, rw = read; the switch is observed on reads and writes).
    task mode_switch(input [7:0] a);
        begin
            @(negedge clk_14m);
            addr = a; data = 8'h00; rw_l = 1'b1;
            iosel_l = 1'b1; devsel_l = 1'b0;
            @(negedge clk_14m);
            @(negedge clk_14m);
            devsel_l = 1'b1;
        end
    endtask

    // One short targeted trace: on each falling edge print the reset at the
    // DUT pin, the address, the device select, the card enable, the phase
    // qualifier, and the mode state (sampled on the falling edge).
    task trace_window(input integer n);
        integer t;
        begin
            for (t = 0; t < n; t = t + 1) begin
                @(negedge clk_14m);
                $display("[TRACE %0t] rst_l=%b addr=%02x devsel_l=%b ena_h=%b PHASE_ZERO_R=%b mode_q=%0d",
                         $time, rst_l, addr, devsel_l, ena_h, PHASE_ZERO_R, ps_dut.mode_q);
            end
        end
    endtask

    // ------------------------------------------------------------------
    reg  [7:0] rd_ps;
    reg        oe_ps;

    initial begin
        // default idle: card held in reset, off, bus quiet
        rst_l = 1'b0; ena_h = 1'b0; rw_l = 1'b1;
        addr = 8'h00; data = 8'h00;
        repeat (10) @(negedge clk_14m);

        // release reset, enable the card (mode_q reset to compat = 0)
        rst_l = 1'b1;
        repeat (8) @(negedge clk_14m);
        ena_h = 1'b1;
        repeat (8) @(negedge clk_14m);

        // ================================================================
        // After reset: compatibility mode.
        // ================================================================
        // $C410: A7=0 -> left VIA, addr[3:0]=0 -> PortB. Compat mode must
        // return the legacy Port-B value with OE asserted.
        io_probe(8'h10, rd_ps, oe_ps);
        check("M1a $C410 compat after reset: OE asserted",
              oe_ps === 1'b1);
        check("M1b $C410 compat after reset: data == legacy Port-B readback 0xFF (ddrb=0 -> irb = portb_in)",
              rd_ps === 8'hFF);

        // $C400: A7=0 -> VIA0 responds in compat mode (OE asserted).
        io_probe(8'h00, rd_ps, oe_ps);
        check("M2a $C400 compat after reset: OE asserted (VIA0 responds)",
              oe_ps === 1'b1);
        check("M2b $C400 compat after reset: data == legacy Port-B readback 0xFF (ddrb=0 -> irb = portb_in)",
              rd_ps === 8'hFF);

        // ================================================================
        // $C0C5 device-select switch -> native mode (mode = 5).
        // Short trace: 4 falling edges before, the 2-clock switch, 8 after
        // (the first post-switch falling edge shows the latched mode).
        // ================================================================
        trace_window(4);
        $display("--- mode switch $C0C5 (native) ---");
        mode_switch(8'hC5);
        trace_window(8);

        // $C410 native: A4=1, A7=0 -> still VIA0 (OE asserted).
        io_probe(8'h10, rd_ps, oe_ps);
        check("M3a $C410 native after $C0C5: OE asserted (VIA0 still selected)",
              oe_ps === 1'b1);
        check("M3b $C410 native after $C0C5: data == legacy Port-B readback 0xFF (ddrb=0 -> irb = portb_in)",
              rd_ps === 8'hFF);

        // $C400 native: A4=0, A7=0 -> NEITHER VIA selected -> OE must drop.
        io_probe(8'h00, rd_ps, oe_ps);
        check("M4a $C400 native after $C0C5: OE dropped (neither VIA selected)",
              oe_ps === 1'b0);

        // ================================================================
        // $C0C8 device-select switch -> back to compat (mode = 0).
        // ================================================================
        $display("--- mode switch $C0C8 (compat) ---");
        mode_switch(8'hC8);
        repeat (4) @(negedge clk_14m);

        // $C400 again: back in compat mode, VIA0 responds.
        io_probe(8'h00, rd_ps, oe_ps);
        check("M5a $C400 compat after $C0C8: OE asserted again",
              oe_ps === 1'b1);
        check("M5b $C400 compat after $C0C8: data == legacy Port-B readback 0xFF (ddrb=0 -> irb = portb_in)",
              rd_ps === 8'hFF);

        // ================================================================
        // summary
        // ================================================================
        if (failures == 0)
            $display("PHASOR-MODESWITCH ALL CHECKS PASSED");
        else begin
            $display("PHASOR-MODESWITCH FAILURES: %0d (first: %0s)",
                     failures, first_fail);
            $fatal(1, "PHASOR-MODESWITCH FAILURES: %0d (first: %0s)",
                   failures, first_fail);
        end
        $finish;
    end

    // 5 s global watchdog (TB knob, not a DUT property)
    initial begin
        #5000000;
        $display("PHASOR-MODESWITCH GLOBAL WATCHDOG TIMEOUT");
        $fatal(2, "PHASOR-MODESWITCH GLOBAL WATCHDOG TIMEOUT");
    end

endmodule
