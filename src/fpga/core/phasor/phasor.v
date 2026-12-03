//
// Phasor-compatible slot-4 sound card (Pocket-local, PLAN_PHASOR_SLOT4
// 2026-11-29). Two 6522 VIAs + four AY-3-8910 PSGs (12 music channels).
//
// Two guest-visible modes (Appletini encoding, see its mockingboard.sv at
// commit a336cfc):
//   - Mockingboard-compatible (default): A7 selects one VIA, the left VIA
//     drives psg0 and the right VIA drives psg1 (the legacy wiring). The
//     $C0C0-$C0CF mode switch is inert in this model.
//   - Phasor native: A4 and A7 independently select the VIAs (neither,
//     either, or both; both-selected reads OR the results). Port-B bits 4
//     and 3 select the primary/secondary PSG active-low. The $C0C0-$C0CF
//     device-select switch moves between the modes.
//
// Interrupts: the Phasor model combines BOTH VIAs onto active-low IRQ and
// never drives NMI (the top-level forces NMI inactive in this model). A
// disabled card (I_ENA_H=0) drives neither the bus nor either interrupt.
//
// Audio: compat mode is the legacy 10-bit 3-channel sums (psg0 left, psg1
// right). Native mode sums six channels per side (psg0+psg2 left,
// psg1+psg3 right; six full-volume channels reach 1530, which wraps a
// 10-bit sum) and right-shifts the 11-bit sum by one so the maximum stays
// at the legacy 765 ceiling. The top-level keeps the existing stereo
// sample crossing and HD-loading mute.
//
// Timebase: the VIAs step on PHASE_ZERO_R and the PSGs on PHASE_ZERO_F
// (the Pocket machine clock and phase enables), exactly like the legacy
// card, so timers and music advance during unrelated CPU accesses. Native
// mode doubles the PSG tick only (CE held high on every machine clock, vs
// the compat PHASE_ZERO_F half-rate) so native pitch is one octave up
// without changing the VIA timer rate. No fabric clock is generated and
// slot select is not used as a timebase.
//
// The PSG chip-select / address-latch / data-phase readback logic follows
// the Appletini reference (via0 Port-B bit4 = ~CS psg0, bit3 = ~CS psg2;
// via1 bit4 = ~CS psg1, bit3 = ~CS psg3; chip selection is remembered
// between the address-latch and data operations). Echo+ is NOT claimed:
// its separate decode and readback are untested.

module PHASOR(
    CLK_14M,
    PHASE_ZERO,
    PHASE_ZERO_R,
    PHASE_ZERO_F,
    I_ADDR,
    I_DATA,
    O_DATA,
    OE,
    I_RW_L,
    O_IRQ_L,
    O_NMI_L,
    I_IOSEL_L,
    I_DEVSEL_L,
    I_RESET_L,
    I_ENA_H,
    O_AUDIO_L,
    O_AUDIO_R
);
    input        CLK_14M;
    input        PHASE_ZERO;
    input        PHASE_ZERO_R;
    input        PHASE_ZERO_F;
    input  [7:0] I_ADDR;
    input  [7:0] I_DATA;
    output [7:0] O_DATA;
    output       OE;
    input        I_RW_L;
    output       O_IRQ_L;
    output       O_NMI_L;
    input        I_IOSEL_L;
    input        I_DEVSEL_L;
    input        I_RESET_L;
    input        I_ENA_H;
    output [9:0] O_AUDIO_L;
    output [9:0] O_AUDIO_R;

    // ------------------------------------------------------------------
    // Mode register (Appletini encoding: 0=Mockingboard-compat, 5=Phasor
    // native). Reset restores compatibility mode. The $C0C0-$C0CF
    // device-select switch moves between modes: address bit 3 clears the
    // old mode before OR-ing in bits 2:0.
    // ------------------------------------------------------------------
    reg  [2:0] mode_q = 3'd0;
    wire       native_mode = (mode_q == 3'd5);

    // The mode switch is observed on slot-4 device-select at $C0C0-$C0CF
    // (I_ADDR[7:4]=0xC) on qualified CPU reads and writes. A switch access
    // changes state but does not itself drive read data.
    wire mode_switch_hit = (~I_DEVSEL_L) & (I_ADDR[7:4] == 4'hC) & I_ENA_H;

    // I_RESET_L is active-low (reset when 0); the via6522 instances use
    // .reset(~I_RESET_L). Reset mode_q on ~I_RESET_L (assertion).
    always @(posedge CLK_14M or negedge I_RESET_L) begin
        if (~I_RESET_L)
            mode_q <= 3'd0;
        else if (PHASE_ZERO_R & mode_switch_hit)
            mode_q <= (I_ADDR[3] ? 3'd0 : mode_q) | I_ADDR[2:0];
    end

    // ------------------------------------------------------------------
    // VIA selection. Compat: A7 chooses one VIA. Native: A4 and A7
    // independently (via0 on A4, via1 on A7; both-selected reads OR).
    // ------------------------------------------------------------------
    wire via0_sel = native_mode ? I_ADDR[4] : ~I_ADDR[7];
    wire via1_sel = I_ADDR[7];

    wire via0_strobe = via0_sel & (~I_IOSEL_L) & I_ENA_H;
    wire via0_we     = via0_sel & (~I_RW_L) & (~I_IOSEL_L) & I_ENA_H;
    wire via1_strobe = via1_sel & (~I_IOSEL_L) & I_ENA_H;
    wire via1_we     = via1_sel & (~I_RW_L) & (~I_IOSEL_L) & I_ENA_H;

    // ------------------------------------------------------------------
    // PSG chip-select / control bits (native mode). Port-B bit4 = ~CS
    // primary PSG, bit3 = ~CS secondary PSG (active-low); bit2 = ~RESET,
    // bit1 = BDIR, bit0 = BC (the donor's effective port pins).
    // ------------------------------------------------------------------
    wire [7:0] o_pb_l, o_pb_r;
    wire       psg0_cs = ~o_pb_l[4];
    wire       psg2_cs = ~o_pb_l[3];
    wire       psg1_cs = ~o_pb_r[4];
    wire       psg3_cs = ~o_pb_r[3];

    wire psg0_reset_func = ~o_pb_l[2];
    wire psg2_reset_func = ~o_pb_l[2];
    wire psg1_reset_func = ~o_pb_r[2];
    wire psg3_reset_func = ~o_pb_r[2];
    wire psg_latch_l     = o_pb_l[2] & (o_pb_l[1:0] == 2'b11);
    wire psg_latch_r     = o_pb_r[2] & (o_pb_r[1:0] == 2'b11);
    wire psg_rw_l        = o_pb_l[2] & (o_pb_l[1] ^ o_pb_l[0]);
    wire psg_rw_r        = o_pb_r[2] & (o_pb_r[1] ^ o_pb_r[0]);

    // PSG tick: compat = PHASE_ZERO_F (half machine rate); native = every
    // machine clock (doubled). The secondary PSGs tick only in native mode.
    wire psg_ce_primary = (native_mode ? 1'b1 : PHASE_ZERO_F) & I_ENA_H;
    wire psg_ce_extra   = native_mode & I_ENA_H;

    // ------------------------------------------------------------------
    // Chip selection remembered between the address-latch and data
    // operations (Appletini reference). Latched on the PSG tick in native
    // mode; cleared by the PSG reset or a card reset.
    // ------------------------------------------------------------------
    reg l_psg0_sel_q, l_psg2_sel_q;
    reg r_psg1_sel_q, r_psg3_sel_q;

    always @(posedge CLK_14M or negedge I_RESET_L) begin
        if (~I_RESET_L) begin
            l_psg0_sel_q <= 1'b0; l_psg2_sel_q <= 1'b0;
            r_psg1_sel_q <= 1'b0; r_psg3_sel_q <= 1'b0;
        end else if (psg_ce_primary) begin
            if (psg0_reset_func) begin
                l_psg0_sel_q <= 1'b0; l_psg2_sel_q <= 1'b0;
            end else if (psg_latch_l) begin
                if (psg2_cs) begin
                    l_psg0_sel_q <= 1'b1; l_psg2_sel_q <= 1'b1;
                end else if (psg0_cs) begin
                    l_psg0_sel_q <= 1'b1; l_psg2_sel_q <= 1'b0;
                end
            end
            if (psg1_reset_func) begin
                r_psg1_sel_q <= 1'b0; r_psg3_sel_q <= 1'b0;
            end else if (psg_latch_r) begin
                if (psg3_cs) begin
                    r_psg1_sel_q <= 1'b1; r_psg3_sel_q <= 1'b1;
                end else if (psg1_cs) begin
                    r_psg1_sel_q <= 1'b1; r_psg3_sel_q <= 1'b0;
                end
            end
        end
    end

    // Drive enables: which PSG's data is presented to each VIA's Port A.
    // Compat: the primary PSG is always driven (legacy wiring); the
    // secondary PSGs are not. Native: the address-latch phase drives the
    // selected chip(s) directly; the data phase drives the chip(s)
    // remembered from the address phase.
    wire l_psg0_drive = native_mode ?
        (psg_latch_l ? (psg0_cs | psg2_cs) :
         (psg_rw_l & psg0_cs & l_psg0_sel_q)) : 1'b1;
    wire l_psg2_drive = native_mode ?
        (psg_latch_l ? psg2_cs :
         (psg_rw_l & (psg0_cs | psg2_cs) & l_psg2_sel_q)) : 1'b0;
    wire r_psg1_drive = native_mode ?
        (psg_latch_r ? (psg1_cs | psg3_cs) :
         (psg_rw_r & psg1_cs & r_psg1_sel_q)) : 1'b1;
    wire r_psg3_drive = native_mode ?
        (psg_latch_r ? psg3_cs :
         (psg_rw_r & (psg1_cs | psg3_cs) & r_psg3_sel_q)) : 1'b0;

    // ------------------------------------------------------------------
    // VIAs
    // ------------------------------------------------------------------
    wire [7:0] o_data_l, o_data_r;
    wire [7:0] i_psg_l, i_psg_r;
    wire       lirq, rirq;

    // AppleTini-era 6522 (via6522_v2, ported 2026-12-01 from
    // appletini-one/hdl/apple/via6522.v): timers step on slow_clock (= the
    // old `ce` falling slot), and the strobe is gated to that same slot so
    // write/IRQ actions land on the same posedges as the old via6522's
    // `wr_strobe && falling`. timer_read_extra_clock tied off (no slot DMA
    // on this machine); ifr_set/clr_ext reserved for the SSI263
    // speech-completion IRQ. Timer reset is 0xFFFF (physical 6522), timer
    // reads return the last slow-clock-captured value (N+1), and Port A/B
    // readback respects the DDRs.
    via6522_v2 m6522_left(
        .clk(CLK_14M),
        .reset(~I_RESET_L),
        .power_reset(~I_RESET_L),
        .addr(I_ADDR[3:0]),
        .strobe(via0_strobe & PHASE_ZERO_R),
        .we(via0_we),
        .data_in(I_DATA),
        .data_out(o_data_l),
        .slow_clock(PHASE_ZERO_R),
        .timer_read_extra_clock(1'b0),
        .ifr_set_ext(7'h00),
        .ifr_clr_ext(7'h00),
        .porta_out(i_psg_l),
        .porta_in(l_porta_in),
        .portb_out(o_pb_l),
        .portb_in(8'hFF),
        .portb_bus(),
        .pcr_out(),
        .ddrb_out(),
        .ca1_in(1'b1), .ca2_out(), .ca2_in(1'b1),
        .cb1_out(), .cb1_in(1'b1), .cb2_out(), .cb2_in(1'b1),
        .irq(lirq)
    );

    via6522_v2 m6522_right(
        .clk(CLK_14M),
        .reset(~I_RESET_L),
        .power_reset(~I_RESET_L),
        .addr(I_ADDR[3:0]),
        .strobe(via1_strobe & PHASE_ZERO_R),
        .we(via1_we),
        .data_in(I_DATA),
        .data_out(o_data_r),
        .slow_clock(PHASE_ZERO_R),
        .timer_read_extra_clock(1'b0),
        .ifr_set_ext(7'h00),
        .ifr_clr_ext(7'h00),
        .porta_out(i_psg_r),
        .porta_in(r_porta_in),
        .portb_out(o_pb_r),
        .portb_in(8'hFF),
        .portb_bus(),
        .pcr_out(),
        .ddrb_out(),
        .ca1_in(1'b1), .ca2_out(), .ca2_in(1'b1),
        .cb1_out(), .cb1_in(1'b1), .cb2_out(), .cb2_in(1'b1),
        .irq(rirq)
    );

    // ------------------------------------------------------------------
    // PSGs (four AY-3-8910). psg0/psg2 hang off the left VIA, psg1/psg3
    // off the right VIA. The PSG RESET is the donor's Port-B bit 2
    // (active-low); BDIR/BC ride on Port-B bits 1/0 and are gated by the
    // drive enables so an unselected chip ignores the bus.
    // ------------------------------------------------------------------
    wire [7:0] o_psg_al, o_psg_bl, o_psg_cl;
    wire [7:0] o_psg_ar, o_psg_br, o_psg_cr;
    wire [7:0] o_psg_sl, o_psg_tl, o_psg_ul;
    wire [7:0] o_psg_sr, o_psg_tr, o_psg_ur;
    wire [7:0] psg0_do, psg1_do, psg2_do, psg3_do;

    YM2149 psg0(
        .CLK(CLK_14M), .CE(psg_ce_primary),
        .RESET(psg0_reset_func),
        .BDIR(l_psg0_drive & i_psg_l_bdir),
        .BC(l_psg0_drive & i_psg_l_bc),
        .DI(i_psg_l), .DO(psg0_do),
        .CHANNEL_A(o_psg_al), .CHANNEL_B(o_psg_bl), .CHANNEL_C(o_psg_cl),
        .SEL(1'b0), .MODE(1'b0), .ACTIVE(),
        .IOA_in(8'h00), .IOA_out(), .IOB_in(8'h00), .IOB_out()
    );
    YM2149 psg2(
        .CLK(CLK_14M), .CE(psg_ce_extra),
        .RESET(psg2_reset_func),
        .BDIR(l_psg2_drive & i_psg_l_bdir),
        .BC(l_psg2_drive & i_psg_l_bc),
        .DI(i_psg_l), .DO(psg2_do),
        .CHANNEL_A(o_psg_sl), .CHANNEL_B(o_psg_tl), .CHANNEL_C(o_psg_ul),
        .SEL(1'b0), .MODE(1'b0), .ACTIVE(),
        .IOA_in(8'h00), .IOA_out(), .IOB_in(8'h00), .IOB_out()
    );
    YM2149 psg1(
        .CLK(CLK_14M), .CE(psg_ce_primary),
        .RESET(psg1_reset_func),
        .BDIR(r_psg1_drive & i_psg_r_bdir),
        .BC(r_psg1_drive & i_psg_r_bc),
        .DI(i_psg_r), .DO(psg1_do),
        .CHANNEL_A(o_psg_ar), .CHANNEL_B(o_psg_br), .CHANNEL_C(o_psg_cr),
        .SEL(1'b0), .MODE(1'b0), .ACTIVE(),
        .IOA_in(8'h00), .IOA_out(), .IOB_in(8'h00), .IOB_out()
    );
    YM2149 psg3(
        .CLK(CLK_14M), .CE(psg_ce_extra),
        .RESET(psg3_reset_func),
        .BDIR(r_psg3_drive & i_psg_r_bdir),
        .BC(r_psg3_drive & i_psg_r_bc),
        .DI(i_psg_r), .DO(psg3_do),
        .CHANNEL_A(o_psg_sr), .CHANNEL_B(o_psg_tr), .CHANNEL_C(o_psg_ur),
        .SEL(1'b0), .MODE(1'b0), .ACTIVE(),
        .IOA_in(8'h00), .IOA_out(), .IOB_in(8'h00), .IOB_out()
    );

    // The donor's PSG control bits ride on the VIA Port B (bit1 = BDIR,
    // bit0 = BC); the data/address byte rides on Port A.
    wire i_psg_l_bdir = o_pb_l[1];
    wire i_psg_l_bc   = o_pb_l[0];
    wire i_psg_r_bdir = o_pb_r[1];
    wire i_psg_r_bc   = o_pb_r[0];

    // ------------------------------------------------------------------
    // Port-A readback (the selected PSG's data). Both-selected reads OR
    // the results; neither-selected reads 0xFF (the Appletini reference).
    // ------------------------------------------------------------------
    wire [7:0] l_porta_in = (l_psg0_drive & l_psg2_drive) ? (psg0_do | psg2_do) :
                            l_psg0_drive ? psg0_do :
                            l_psg2_drive ? psg2_do : 8'hFF;
    wire [7:0] r_porta_in = (r_psg1_drive & r_psg3_drive) ? (psg1_do | psg3_do) :
                            r_psg1_drive ? psg1_do :
                            r_psg3_drive ? psg3_do : 8'hFF;

    // ------------------------------------------------------------------
    // Data-out mux and OE. Compat: A7 selects one VIA. Native: both-
    // selected reads OR; neither-selected is not driven (OE low).
    // ------------------------------------------------------------------
    wire [7:0] o_data_compat = via1_sel ? o_data_r : o_data_l;
    wire [7:0] o_data_native = (via0_sel & via1_sel) ? (o_data_l | o_data_r) :
                               via0_sel ? o_data_l :
                               via1_sel ? o_data_r : 8'hFF;
    assign O_DATA = native_mode ? o_data_native : o_data_compat;
    assign OE = (~I_IOSEL_L) & I_ENA_H &
                (native_mode ? (via0_sel | via1_sel) : 1'b1);

    // ------------------------------------------------------------------
    // Interrupts: the Phasor model combines both VIAs onto active-low IRQ
    // and never drives NMI. A disabled card drives neither.
    // ------------------------------------------------------------------
    assign O_IRQ_L = (~(lirq | rirq)) | (~I_ENA_H);
    assign O_NMI_L = 1'b1;

    // ------------------------------------------------------------------
    // Audio. Compat: the legacy 10-bit 3-channel sums (psg0 left, psg1
    // right). Native: six channels per side (psg0+psg2 left, psg1+psg3
    // right); the 11-bit sum (max 1530) is right-shifted by one so the
    // maximum stays at the legacy 765 ceiling on the 10-bit interface.
    // ------------------------------------------------------------------
    wire [9:0] compat_l = ({2'b00, o_psg_al} + {2'b00, o_psg_bl} + {2'b00, o_psg_cl});
    wire [9:0] compat_r = ({2'b00, o_psg_ar} + {2'b00, o_psg_br} + {2'b00, o_psg_cr});
    wire [10:0] native_l = ({3'b000, o_psg_al} + {3'b000, o_psg_bl} + {3'b000, o_psg_cl} +
                            {3'b000, o_psg_sl} + {3'b000, o_psg_tl} + {3'b000, o_psg_ul});
    wire [10:0] native_r = ({3'b000, o_psg_ar} + {3'b000, o_psg_br} + {3'b000, o_psg_cr} +
                            {3'b000, o_psg_sr} + {3'b000, o_psg_tr} + {3'b000, o_psg_ur});
    assign O_AUDIO_L = native_mode ? native_l[10:1] : compat_l;
    assign O_AUDIO_R = native_mode ? native_r[10:1] : compat_r;

    // TEMP DEBUG (remove before shipping): print when device-select is active
    // AND 4 clocks after it deasserts (to see the latched mode_q).
    reg [2:0] dbg_off;
    always @(posedge CLK_14M) begin
        if (~I_DEVSEL_L) begin
            $display("[DBG %0t] ACCESS mode=%0d msw=%b ena=%b addr=%02x pzr=%b",
                     $time, mode_q, mode_switch_hit, I_ENA_H, I_ADDR, PHASE_ZERO_R);
            dbg_off <= 3'd4;
        end else if (dbg_off != 0) begin
            dbg_off <= dbg_off - 1'b1;
            if (dbg_off == 3'd1)
                $display("[DBG %0t] POST-ACCESS mode_q=%0d (latched?)",
                         $time, mode_q);
        end
    end

endmodule
