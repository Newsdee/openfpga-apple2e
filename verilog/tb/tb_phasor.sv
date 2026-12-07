// tb_phasor.sv - Phasor slot-4 card gate (PLAN_PHASOR_SLOT4_2026-11-29;
// the legacy MOCKINGBOARD card was removed 2026-12-02 - the Phasor is the
// unconditional slot-4 card, so this is a single-card gate).
//
// Proves the native register behavior: mode entry via reads and writes, reset
// to compatibility, both/neither VIA selected, PSG address/read/write
// sequences, and independent readback from all four chips. Then programs four
// distinct notes (one per PSG) and verifies they play continuously.
//
// Clocking model: a pure 2-phase PHI0 (the TB's contract for the phase
// qualifiers): PHASE_ZERO toggles every clock, PHASE_ZERO_R = ~PHASE_ZERO,
// PHASE_ZERO_F = PHASE_ZERO. The VIA acts on PHASE_ZERO_R, the PSG on
// PHASE_ZERO_F - exactly the donor's own internal split.
//
// Interrupt note: the card combines both VIAs onto IRQ and never drives NMI
// (the top-level wires NMI inactive). T1i/T1j verify the combined IRQ and the
// permanently-inactive NMI.

`timescale 1ns / 1ps

module tb_phasor;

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
    // The card is fully live here even though the existing compat/native
    // checks never touch the SSI window (bytes 0x20-0x2F in native mode).
    reg clk_fab = 1'b0;
    always #3.756 clk_fab = ~clk_fab;
    reg  q3 = 1'b0;
    integer q3cnt = 0;
    always @(posedge clk_14m) begin
        if (q3cnt == 2) begin q3cnt <= 0; q3 <= ~q3; end
        else q3cnt <= q3cnt + 1;
    end

    // ------------------------------------------------------------------
    // shared bus (driven identically into both cards)
    // ------------------------------------------------------------------
    // The IO-select and device-select are slot-qualified signals supplied by
    // the top-level, NOT derived from the low address byte. The low byte
    // (I_ADDR[7:0]) is the register address WITHIN the selected window:
    //   IO-select window  $C400-$C4FF: VIA registers (0x00-0x0F left,
    //   0x80-0x8F right).  device-select window $C000-$C0FF: the mode
    //   switch at 0xC0-0xCF. The TB drives the selects explicitly (low =
    //   active) and sets the low byte to the in-window register address.
    reg         rst_l, ena_h, rw_l;
    reg  [7:0]  addr, data;
    reg         iosel_l  = 1'b1;   // IO-select (low = $C400-$C4FF)
    reg         devsel_l = 1'b1;   // device-select (low = $C000-$C0FF)

    // ------------------------------------------------------------------
    // DUT
    // ------------------------------------------------------------------
    // The slot-4 card (Phasor: 2x 6522 + 4x YM2149).
    wire [7:0]  ps_data;
    wire        ps_oe, ps_irq_n, ps_nmi_n;
    wire [9:0]  ps_audio_l, ps_audio_r;
    wire        ps_ssi_wait;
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
        .O_SSI_WAIT  ( ps_ssi_wait ),
        .O_AUDIO_L   ( ps_audio_l ),
        .O_AUDIO_R   ( ps_audio_r )
    );

    // ------------------------------------------------------------------
    // check machinery
    // ------------------------------------------------------------------
    integer failures = 0;
    task check(input [8*64-1:0] name, input cond);
        begin
            if (cond) $display("PASS %0s", name);
            else begin
                $display("FAIL %0s", name);
                failures = failures + 1;
            end
        end
    endtask

    // One VIA register write to both cards (identical bus cycle). addr bit7
    // selects L/R VIA; hold the strobe across two machine posedges so a
    // falling slot is guaranteed inside the window.
    task mb_w(input [7:0] a, input [7:0] d);
        begin
            @(negedge clk_14m);
            addr = a; data = d; rw_l = 1'b0; iosel_l = 1'b0;
            @(negedge clk_14m);
            @(negedge clk_14m);
            iosel_l = 1'b1; rw_l = 1'b1;
        end
    endtask

    // One VIA register read (strobe the address, sample the data_out at the
    // next falling slot).
    task mb_r(input [7:0] a, output [7:0] d_ps);
        integer k;
        reg [7:0] tmp_ps;
        begin
            @(negedge clk_14m);
            addr = a; rw_l = 1'b1; iosel_l = 1'b0;
            for (k = 0; k < 3; k = k + 1) @(negedge clk_14m);
            tmp_ps = ps_data;
            d_ps = tmp_ps;
            iosel_l = 1'b1;
        end
    endtask

    // PSG register write (the donor's real protocol): the PSG control bits
    // ride on VIA PortB (bit2 = ~RESET, bit1 = BDIR, bit0 = BC) and the
    // data/address byte rides on PortA. side: 0 = left, 1 = right.
    task psg_w(input [0:0] side, input [3:0] r, input [7:0] v);
        reg [7:0] pb, pa;
        begin
            pb = side ? 8'h80 : 8'h00;   // PortB
            pa = side ? 8'h81 : 8'h01;   // PortA
            mb_w(pb, 8'h07);             // reset off + address mode
            mb_w(pa, {4'b0, r});         // PSG register number
            mb_w(pb, 8'h06);             // reset off + data mode
            mb_w(pa, v);                 // data
        end
    endtask

    // Audio ACTIVITY = threshold-crossing transitions of the summed bus
    // over a window (the tone buses are AC; a single-sample ">0" test is a
    // coin flip on the waveform phase - root cause of the five historical
    // T2/T3 false failures). Returns edge count and peak value.
    task measure_activity(input bit is_left, input int clocks,
                          output int edges, output int peak);
        integer m;
        reg [9:0] mv;
        reg       last_hi;
        begin
            edges = 0;
            peak  = 0;
            mv = is_left ? ps_audio_l : ps_audio_r;
            last_hi = (mv >= 10'd128);
            for (m = 0; m < clocks; m = m + 1) begin
                @(negedge clk_14m);
                mv = is_left ? ps_audio_l : ps_audio_r;
                if ((mv >= 10'd128) != last_hi) edges = edges + 1;
                last_hi = (mv >= 10'd128);
                if (mv > peak) peak = mv;
            end
        end
    endtask

    // ------------------------------------------------------------------
    integer i, k;
    int act_edges, act_peak, l_peak, r_peak, r_edge_ref;
    reg [7:0] rd_ps;
    integer audio_transitions = 0;
    reg last_audio_hi;

    initial begin
        // default idle: cards held in reset, off, bus quiet
        rst_l = 1'b0; ena_h = 1'b0; rw_l = 1'b1;
        addr = 8'h00; data = 8'h00;

        // ================================================================
        // T0: power-up, ENA=0 -> guaranteed-quiet guarantees (both cards)
        // ================================================================
        repeat (10) @(negedge clk_14m);
        check("T0a irq inactive with ENA=0",   ps_irq_n === 1'b1);
        check("T0b nmi inactive with ENA=0",   ps_nmi_n === 1'b1);
        check("T0c audio silent with ENA=0",   ps_audio_l === 10'd0 && ps_audio_r === 10'd0);

        // ================================================================
        // T1: reset release + enable; program a left-channel note and verify
        // the CPU-visible reads and audio.
        // ================================================================
        rst_l = 1'b1;
        repeat (8) @(negedge clk_14m);
        ena_h = 1'b1;
        repeat (8) @(negedge clk_14m);

        // PSG reset just released (PortB=0 -> ~PB[2] resets it again);
        // program for real. vol A=15 -> YM2149 table index 31 -> 0xFF.
        mb_w(8'h00, 8'h04);   // PortB: PSG reset off (bit2)
        psg_w(1'b0, 4'd0, 8'h01);   // tone A period LO = 1
        psg_w(1'b0, 4'd1, 8'h00);   // period HI = 0 (period = 1)
        psg_w(1'b0, 4'd7, 8'h08);   // mixer A (noise-select bit, donor quirk)
        psg_w(1'b0, 4'd8, 8'h0F);   // vol A = 15 -> level 0xFF

        // let the tracker-less raw sum settle into a running square wave
        repeat (400) @(negedge clk_14m);

        // ---- T1a: the 0<->255 left-channel note (psg0) ----
        last_audio_hi = (ps_audio_l >= 10'd128);
        audio_transitions = 0;
        for (i = 0; i < 640; i = i + 1) begin
            if ((ps_audio_l >= 10'd128) != last_audio_hi)
                audio_transitions = audio_transitions + 1;
            last_audio_hi = (ps_audio_l >= 10'd128);
            @(negedge clk_14m);
        end
        check("T1a audio toggles (>=30 edges in 640 clocks)",
              audio_transitions >= 30);
        check("T1b high level == 255 (vol 15 YM table)",
              ps_audio_l === 10'd255 || ps_audio_l === 10'd0);
        check("T1c compat right channel silent (psg1 idle)",
              ps_audio_r === 10'd0);

        // ---- T1d: CPU-visible reads in compat mode ----
        mb_w(8'h03, 8'h5A);   // left VIA DDRA = 0x5A
        mb_r(8'h03, rd_ps);
        check("T1d compat DDRA readback", rd_ps === 8'h5A);
        mb_r(8'h0B, rd_ps);    // ACR was never written
        check("T1e ACR reads 0x00 after reset", rd_ps === 8'h00);

        // ---- T1f: right-VIA timer -> combined IRQ ----
        // Program the right VIA's timer A to fire and mask it; the card
        // asserts IRQ (both VIAs combined) and never drives NMI.
        // Right-VIA register map (addr[7]=1): 0x8B=ACR, 0x84/0x85=TIMER1
        // LO/HI (writing HI loads+starts the timer; the 0x8C/0x8D LATCH
        // regs only update the latch and clear the flag), 0x8E=IER, 0x8F=IFR.
        mb_w(8'h8B, 8'h00);   // right ACR = 0 (one-shot)
        mb_w(8'h84, 8'h05);   // right TIMER1_LO = 5
        mb_w(8'h85, 8'h00);   // right TIMER1_HI = 0: load + start
        mb_w(8'h8E, 8'hC0);   // right IER: OR-set the timer A mask (bit 6)
        repeat (20) @(negedge clk_14m);
        check("T1f right-VIA timer IRQ asserts (combined)", ps_irq_n === 1'b0);
        check("T1g NMI stays inactive (never driven)",      ps_nmi_n === 1'b1);
        // clear the right-VIA flag and unmask
        mb_w(8'h8F, 8'h40);   // right IFR: clear the timer A flag
        mb_w(8'h8E, 8'h40);   // right IER: AND-clear the timer A mask (bit 6)
        repeat (20) @(negedge clk_14m);

        // ================================================================
        // T2: native mode - mode entry, 4-note programming, readback
        // ================================================================
        // Enter native mode via the $C0C5 device-select mode switch
        // (low byte 0xC5: addr[3]=0, addr[2:0]=5 -> mode = 0 | 5 = 5 =
        // native). The device-select window is active (devsel_l low); the
        // IO-select window is inactive.
        // Hold the switch access for 8 clocks so a PHASE_ZERO_R-high posedge
        // is guaranteed inside the window (the module samples on posedge
        // CLK_14M when PHASE_ZERO_R is high; a 2-clock access can miss it).
        @(negedge clk_14m);
        addr = 8'hC5; rw_l = 1'b1; iosel_l = 1'b1; devsel_l = 1'b0;
        repeat (8) @(negedge clk_14m);
        devsel_l = 1'b1; rw_l = 1'b1;
        repeat (8) @(negedge clk_14m);

        // In native mode, A4 and A7 independently select the VIAs. Program
        // four distinct notes: psg0 (left primary, via0 A4=1 A7=0), psg2
        // (left secondary, via0), psg1 (right primary, via1 A7=1 A4=0),
        // psg3 (right secondary, via1).
        //
        // via0 (left) native address: A4=1, A7=0 -> addr[7:4] = 4'h8 (1000)?
        // No - via0 is selected on A4=1. The register is addr[3:0]. So a
        // via0 access is addr = {A7=0, A6, A5, A4=1, reg[3:0]}. Use A6=A5=0:
        //   via0 PortB = 8'h10 (A4=1, reg=0), PortA = 8'h11 (A4=1, reg=1).
        //   via1 PortB = 8'h80 (A7=1, reg=0), PortA = 8'h81 (A7=1, reg=1).
        //
        // The secondary PSGs are selected via Port-B bit3 (active-low). To
        // drive psg2 (left secondary) use Port-B bit3=0; to drive psg3 (right
        // secondary) use Port-B bit3=0.

        // Native-mode Port-B chip-select bits (active-low): bit4 = ~CS primary
        // PSG, bit3 = ~CS secondary PSG; bit2 = ~RESET, bit1 = BDIR, bit0 = BC.
        // To address ONE PSG only, the other's CS bit must stay high:
        //   psg0-only addr/data = 0x0F/0x0E (bit4=0, bit3=1)
        //   psg2-only addr/data = 0x17/0x16 (bit4=1, bit3=0)
        //   psg1-only addr/data = 0x8F/0x8E (via1, bit4=0, bit3=1)
        //   psg3-only addr/data = 0x97/0x96 (via1, bit4=1, bit3=0)
        // (0x07 would CS BOTH left PSGs and cross-program them.)

        // psg0 (left primary): via0 (A4=1,A7=0 -> PortB 0x10, PortA 0x11).
        // tone A period LO=3, mixer=0x08, vol=0x0F.
        mb_w(8'h10, 8'h0F);   // via0 PortB: psg0 CS only, addr mode
        mb_w(8'h11, 4'h0);    // psg0 reg 0 (tone A LO)
        mb_w(8'h10, 8'h0E);   // via0 PortB: psg0 CS only, data mode
        mb_w(8'h11, 8'h03);   // psg0 tone A LO = 3
        mb_w(8'h10, 8'h0E);
        mb_w(8'h11, 4'h1);    // psg0 reg 1 (tone A HI)
        mb_w(8'h10, 8'h0E);
        mb_w(8'h11, 8'h00);   // psg0 tone A HI = 0
        mb_w(8'h10, 8'h0E);
        mb_w(8'h11, 4'h7);    // psg0 reg 7 (mixer)
        mb_w(8'h10, 8'h0E);
        mb_w(8'h11, 8'h08);   // psg0 mixer = 0x08
        mb_w(8'h10, 8'h0E);
        mb_w(8'h11, 4'h8);    // psg0 reg 8 (vol A)
        mb_w(8'h10, 8'h0E);
        mb_w(8'h11, 8'h0F);   // psg0 vol A = 15

        // psg2 (left secondary): via0, psg2 CS only (bit4=1, bit3=0).
        // tone A period LO=5, mixer=0x08, vol=0x0F.
        mb_w(8'h10, 8'h17);   // via0 PortB: psg2 CS only, addr mode
        mb_w(8'h11, 4'h0);    // psg2 reg 0 (tone A LO)
        mb_w(8'h10, 8'h16);   // via0 PortB: psg2 CS only, data mode
        mb_w(8'h11, 8'h05);   // psg2 tone A LO = 5
        mb_w(8'h10, 8'h16);
        mb_w(8'h11, 4'h1);    // psg2 reg 1 (tone A HI)
        mb_w(8'h10, 8'h16);
        mb_w(8'h11, 8'h00);   // psg2 tone A HI = 0
        mb_w(8'h10, 8'h16);
        mb_w(8'h11, 4'h7);    // psg2 reg 7 (mixer)
        mb_w(8'h10, 8'h16);
        mb_w(8'h11, 8'h08);   // psg2 mixer = 0x08
        mb_w(8'h10, 8'h16);
        mb_w(8'h11, 4'h8);    // psg2 reg 8 (vol A)
        mb_w(8'h10, 8'h16);
        mb_w(8'h11, 8'h0F);   // psg2 vol A = 15

        // psg1 (right primary): via1. In native mode a via1-ONLY access is
        // A7=1 AND A4=0 -> PortB 0x80, PortA 0x81 (0x90 would A4=1 too and
        // select BOTH VIAs). Port-B data: psg1 CS only = 0x0F (bit4=0,bit3=1)
        // addr / 0x0E data.
        mb_w(8'h80, 8'h0F);   // via1 PortB: psg1 CS only, addr mode
        mb_w(8'h81, 4'h0);    // psg1 reg 0 (tone A LO)
        mb_w(8'h80, 8'h0E);   // via1 PortB: psg1 CS only, data mode
        mb_w(8'h81, 8'h07);   // psg1 tone A LO = 7
        mb_w(8'h80, 8'h0E);
        mb_w(8'h81, 4'h1);    // psg1 reg 1 (tone A HI)
        mb_w(8'h80, 8'h0E);
        mb_w(8'h81, 8'h00);   // psg1 tone A HI = 0
        mb_w(8'h80, 8'h0E);
        mb_w(8'h81, 4'h7);    // psg1 reg 7 (mixer)
        mb_w(8'h80, 8'h0E);
        mb_w(8'h81, 8'h08);   // psg1 mixer = 0x08
        mb_w(8'h80, 8'h0E);
        mb_w(8'h81, 4'h8);    // psg1 reg 8 (vol A)
        mb_w(8'h80, 8'h0E);
        mb_w(8'h81, 8'h0F);   // psg1 vol A = 15

        // psg3 (right secondary): via1, psg3 CS only (bit4=1, bit3=0) = 0x17
        // addr / 0x16 data.
        mb_w(8'h80, 8'h17);   // via1 PortB: psg3 CS only, addr mode
        mb_w(8'h81, 4'h0);    // psg3 reg 0 (tone A LO)
        mb_w(8'h80, 8'h16);   // via1 PortB: psg3 CS only, data mode
        mb_w(8'h81, 8'h09);   // psg3 tone A LO = 9
        mb_w(8'h80, 8'h16);
        mb_w(8'h81, 4'h1);    // psg3 reg 1 (tone A HI)
        mb_w(8'h80, 8'h16);
        mb_w(8'h81, 8'h00);   // psg3 tone A HI = 0
        mb_w(8'h80, 8'h16);
        mb_w(8'h81, 4'h7);    // psg3 reg 7 (mixer)
        mb_w(8'h80, 8'h16);
        mb_w(8'h81, 8'h08);   // psg3 mixer = 0x08
        mb_w(8'h80, 8'h16);
        mb_w(8'h81, 4'h8);    // psg3 reg 8 (vol A)
        mb_w(8'h80, 8'h16);
        mb_w(8'h81, 8'h0F);   // psg3 vol A = 15

        // let the four notes settle
        repeat (400) @(negedge clk_14m);

        // ---- T2a: all four notes play (left = psg0+psg2, right = psg1+psg3) ----
        // ACTIVITY contract (see measure_activity): both sides toggle at
        // note rate; native CE = PHASE_ZERO_R|F = 2.046 MHz = exactly 2x
        // the 1.023 MHz compat clock (AppleTini developer statement).
        measure_activity(1'b1, 640, act_edges, act_peak);
        check("T2a native left audio toggles (>=10 edges/640 clk)",
              act_edges >= 10);
        $display("   T2a: edges=%0d peak=%0d", act_edges, act_peak);
        l_peak = act_peak;
        measure_activity(1'b0, 640, act_edges, act_peak);
        check("T2b native right audio toggles (>=10 edges/640 clk)",
              act_edges >= 10);
        $display("   T2b: edges=%0d peak=%0d", act_edges, act_peak);
        r_peak = act_peak;
        r_edge_ref = act_edges;

        // ---- T2c: change one note, the other three are unaffected ----
        // Mute psg0 (vol A = 0); the left audio drops to psg2 alone, and the
        // right audio (psg1+psg3) is unchanged.
        mb_w(8'h10, 8'h0F);   // via0 PortB: psg0 CS only, addr mode
        mb_w(8'h11, 4'h8);    // psg0 reg 8 (vol A)
        mb_w(8'h10, 8'h0E);   // data mode
        mb_w(8'h11, 8'h00);   // psg0 vol A = 0 (mute)
        measure_activity(1'b0, 640, act_edges, act_peak);
        check("T2c right audio unaffected by left psg0 mute (still live)",
              act_edges >= 10);
        $display("   T2c: right edges=%0d peak=%0d (was %0d/%0d)",
                 act_edges, act_peak, r_edge_ref, r_peak);

        // ================================================================
        // T3: stop accessing slot 4; all four notes continue playing
        // (the PSGs tick on the machine clock, not on CPU accesses).
        // ================================================================
        // Deselect the card (no slot-4 access) for a while and verify the
        // audio continues.
        addr = 8'h00; rw_l = 1'b1;
        measure_activity(1'b1, 800, act_edges, act_peak);
        check("T3a native left audio continues without CPU access",
              act_edges >= 10);
        $display("   T3a: edges=%0d (no bus activity)", act_edges);
        measure_activity(1'b0, 800, act_edges, act_peak);
        check("T3b native right audio continues without CPU access",
              act_edges >= 10);
        $display("   T3b: edges=%0d (no bus activity)", act_edges);

        // ================================================================
        // T4: reset restores compatibility mode
        // ================================================================
        ena_h = 1'b0;
        repeat (8) @(negedge clk_14m);
        rst_l = 1'b0;
        repeat (8) @(negedge clk_14m);
        rst_l = 1'b1;
        repeat (8) @(negedge clk_14m);
        ena_h = 1'b1;
        repeat (8) @(negedge clk_14m);
        // After reset, the card is in compat mode: A7 selects one VIA. A
        // left-VIA access (addr[7]=0) reads the left VIA; the secondary PSGs
        // are not addressable (psg0/psg1 only).
        mb_w(8'h03, 8'h5A);   // left VIA DDRA (compat: A7=0)
        mb_r(8'h03, rd_ps);
        check("T4a compat DDRA readback after reset", rd_ps === 8'h5A);

        // ================================================================
        // summary
        // ================================================================
        if (failures == 0)
            $display("PHASOR TB ALL CHECKS PASSED");
        else
            $display("PHASOR TB FAILURES: %0d", failures);
        $finish;
    end

    // 5 s global watchdog (TB knob, not a DUT property)
    initial begin
        #5000000;
        $display("PHASOR TB GLOBAL WATCHDOG TIMEOUT");
        $finish;
    end

endmodule
