`timescale 1ns / 1ps

// Dual-socket SSI-263 card: two native voices, one shared XCK converter, and
// the clock-domain crossings that keep the Apple bus contract lossless.
//
// Owners (per docs/SSI263_DUALSOCKET_HARNESS_BRIEF.md v2): this module owns the
// engines and the CDC. Apple address decode and the 6522 IFR flags stay with
// their existing owners (phasor.v, via6522_v2), which drive the machine-domain
// ports here and consume ifr_set/ifr_clr for exactly one machine cycle.
//
// Domains:
//   f_clk  the fabric clock (sdram_ctrl_clk, 133.119993 MHz, zero phase). Both
//          engines and the shared ssi263_xck_ce run here.
//   m_clk  the machine clock (14.311905 MHz). Bus decode and the VIAs live here.
//   q3_raw is asynchronous to f_clk by construction; it is deliberately fed
//          straight into ssi263_xck_ce, which owns the 2-flop synchronizer plus
//          the 8-sample glitch filter. Do NOT add another Q3 synchronizer ahead
//          of it (docs/SSI263_CLOCK_DOMAIN_REVIEW.md v3).
//
// Crossings implemented here:
//   1. Write path (machine -> fabric): a held-data request/acknowledge toggle
//      handshake. Socket mask, register and data move together, and the source
//      must hold off until the ROUND TRIP completes - fast-side acceptance alone
//      does not free the source. This is what keeps back-to-back writes ordered
//      and lossless (review section 4.1).
//   2. IFR path (fabric -> machine): one ordered event channel carrying
//      {socket mask, set mask, clear mask}. Both sockets firing on the same
//      fabric edge coalesce into ONE record; the machine side applies each
//      record for exactly one machine cycle and leaves the flags in the VIA, so
//      the VIA's existing set-wins rule resolves a genuinely simultaneous
//      set/clear while set-then-clear stays TWO ordered events (review 4.2).
//      The channel is a 1-deep mailbox plus a 1-deep fabric staging register
//      (the brief's "the source retains both until serialized"), NOT a merge -
//      merging a later event into an unconsumed record would turn a
//      set-then-clear pair into one record and let set-wins silently eat the
//      clear. See section 5 for why two stages cannot overflow.
//   3. D7 and direct IRQ are levels, so a plain 2-flop level sampler each is
//      correct: d7_q is set on a completion and held until a write clears it
//      (ssi263_bus_wrapper.sv:433 sets, :365/:396 clear on writes only), so it
//      is never a single-fabric-cycle pulse that a 14 MHz sampler could miss.
//   4. Slow card configuration (apple_res, card_enabled, card_mode, via_pcr) is
//      2-flop synchronized per bit. Quasi-static by contract: these change at
//      most once per machine cycle (>= 9 fabric cycles apart) and every consumer
//      samples them as a level. A multi-bit field can therefore be observed
//      mid-transition; the wrapper imposes no field-coherent requirement on
//      these inputs, so no Gray/handshake encoding is needed. Documented, not
//      hidden.
//
// NOT in this module yet, deliberately (Milestone 3): ssi263_stereo_mixer, the
// LRCK-derived audio_tick, and the held-stereo-pair handshake into the I2S
// domain. This card publishes the two per-socket 16-bit signed mono streams
// plus their valid pulses; nothing in Milestone 2 gates audio timing, and
// instantiating the mixer here would put unverified audio behaviour into the
// production module.
module ssi263_card #(
    // AppleWin types: 0=empty, 1=SSI263P, 2=SSI263AP. Phasor ships AP parts.
    parameter int unsigned SSI263_TYPE = 2,
    // No Votrax / SC-01 ROM on the Phasor card (fixed decision).
    parameter bit HAS_SC01 = 1'b0,
    // Verification taps: 0 ties them off so synthesis drops the observer logic;
    // the harness sets 1. Production bitstreams use 0.
    parameter bit VERIFY_TAPS = 1'b0
) (
    // ---------------------------------------------------------------- fabric
    input  logic        f_clk,
    input  logic        f_rstn,
    input  logic        q3_raw,
    // --------------------------------------------------------------- machine
    input  logic        m_clk,
    input  logic        m_rstn,
    input  logic        apple_res,
    input  logic        card_enabled,
    input  logic [2:0]  card_mode,
    input  logic [7:0]  via_pcr,
    // write request from the decode owner
    input  logic        wr_stb,
    input  logic [1:0]  wr_sock,        // {B,A}; both bits set = dual-select
    input  logic [2:0]  wr_reg,
    input  logic [7:0]  wr_data,
    output logic        wr_wait,        // source must hold the next write off
    // IFR event channel to the VIA owner
    output logic [6:0]  ifr_set,
    output logic [6:0]  ifr_clr,
    output logic [1:0]  ifr_sock,       // sockets belonging to the record
    output logic        ifr_valid,      // high for exactly one m_clk per record
    // status levels for the decode owner
    output logic        d7_a,
    output logic        d7_b,
    output logic        direct_irq,
    // per-socket audio (fabric domain; Milestone 3 crosses these to I2S)
    output logic signed [15:0] audio_a,
    output logic               audio_a_valid,
    output logic signed [15:0] audio_b,
    output logic               audio_b_valid,
    // ------------------------------------------------------- verification taps
    output logic        dbg_write_stb,  // the fabric-cycle engine write pulse
    output logic [1:0]  dbg_write_sock,
    output logic [2:0]  dbg_write_reg,
    output logic [7:0]  dbg_write_data,
    output logic        dbg_fifo_overflow,
    output logic        dbg_fifo_full,
    output logic [1:0]  dbg_ifr_stages,
    output logic        dbg_xck_ce
);
    localparam int IFR_RW = 16;   // {sock[1:0], set[6:0], clr[6:0]}

    // =====================================================================
    // 1. Shared XCK converter (fabric domain)
    // =====================================================================
    logic xck_ce;
    ssi263_xck_ce xck_i (
        .clk(f_clk), .rstn(f_rstn), .q3_raw(q3_raw),
        .standalone(1'b0), .phi0(1'b0), .xck_ce(xck_ce)
    );

    // =====================================================================
    // 2. Slow configuration into the fabric domain (per-bit 2FF)
    // =====================================================================
    logic [7:0] cfg_pcr_q,  cfg_pcr_s;
    logic [2:0] cfg_mode_q, cfg_mode_s;
    logic       cfg_res_q,  cfg_res_s;
    logic       cfg_en_q,   cfg_en_s;

    always_ff @(posedge f_clk) begin
        if (!f_rstn) begin
            cfg_pcr_q  <= 8'h00; cfg_pcr_s  <= 8'h00;
            cfg_mode_q <= 3'd0;  cfg_mode_s <= 3'd0;
            cfg_res_q  <= 1'b0;  cfg_res_s  <= 1'b0;
            cfg_en_q   <= 1'b0;  cfg_en_s   <= 1'b0;
        end else begin
            cfg_pcr_q  <= via_pcr;      cfg_pcr_s  <= cfg_pcr_q;
            cfg_mode_q <= card_mode;    cfg_mode_s <= cfg_mode_q;
            cfg_res_q  <= apple_res;    cfg_res_s  <= cfg_res_q;
            cfg_en_q   <= card_enabled; cfg_en_s   <= cfg_en_q;
        end
    end

    // =====================================================================
    // 3. Write mailbox: held-data request/ack ROUND TRIP
    // =====================================================================
    // machine side
    logic       req_tog_q;
    logic [1:0] sock_hold_q;
    logic [2:0] reg_hold_q;
    logic [7:0] data_hold_q;
    logic       wr_pending_q;
    logic       ack_sync1_q, ack_sync2_q;
    // fabric side
    logic       req_sync1_q, req_sync2_q;
    logic       ack_tog_q;
    logic       eng_stb_q;
    logic [1:0] sock_cap_q;
    logic [2:0] reg_cap_q;
    logic [7:0] data_cap_q;

    assign wr_wait = wr_pending_q;

    always_ff @(posedge m_clk) begin
        if (!m_rstn) begin
            req_tog_q    <= 1'b0;
            sock_hold_q  <= 2'b00;
            reg_hold_q   <= 3'd0;
            data_hold_q  <= 8'd0;
            wr_pending_q <= 1'b0;
            ack_sync1_q  <= 1'b0;
            ack_sync2_q  <= 1'b0;
        end else begin
            ack_sync1_q <= ack_tog_q;
            ack_sync2_q <= ack_sync1_q;
            if (!wr_pending_q) begin
                // Idle: capture and launch. While wr_wait is high the decode
                // owner must not present a new write; one attempted anyway is
                // dropped by design, and the harness counts attempts so the
                // contract is proven rather than assumed from silence.
                if (wr_stb && (wr_sock != 2'b00)) begin
                    sock_hold_q  <= wr_sock;
                    reg_hold_q   <= wr_reg;
                    data_hold_q  <= wr_data;
                    req_tog_q    <= ~req_tog_q;
                    wr_pending_q <= 1'b1;
                end
            end else if (ack_sync2_q == req_tog_q) begin
                // Round trip complete: the fabric side consumed the payload AND
                // its ack came back. Only now is the source free.
                wr_pending_q <= 1'b0;
            end
        end
    end

    always_ff @(posedge f_clk) begin
        if (!f_rstn) begin
            req_sync1_q <= 1'b0;
            req_sync2_q <= 1'b0;
            ack_tog_q   <= 1'b0;
            eng_stb_q   <= 1'b0;
            sock_cap_q  <= 2'b00;
            reg_cap_q   <= 3'd0;
            data_cap_q  <= 8'd0;
        end else begin
            req_sync1_q <= req_tog_q;
            req_sync2_q <= req_sync1_q;
            eng_stb_q   <= 1'b0;
            if (req_sync2_q != ack_tog_q) begin
                // The machine side holds this payload unchanged until the ack it
                // observes here returns, so sampling it is skew-safe.
                sock_cap_q <= sock_hold_q;
                reg_cap_q  <= reg_hold_q;
                data_cap_q <= data_hold_q;
                ack_tog_q  <= req_sync2_q;   // consume: starts the return trip
                eng_stb_q  <= 1'b1;          // engine pulse, one fabric cycle
            end
        end
    end

    // =====================================================================
    // 4. The two sockets. A dual-select write drives both engines on the same
    //    fabric cycle, preserving one Apple write's semantics.
    // =====================================================================
    logic               d7_f_a,   d7_f_b;
    logic               dirq_f_a, dirq_f_b;
    logic [6:0]         set_f_a,  set_f_b;
    logic [6:0]         clr_f_a,  clr_f_b;

    ssi263_voice #(.SSI263_TYPE(SSI263_TYPE), .HAS_SC01(HAS_SC01)) voice_a (
        .clk(f_clk), .rstn(f_rstn),
        .apple_res(cfg_res_s), .card_enabled(cfg_en_s),
        .card_mode(cfg_mode_s), .audio_tick(1'b0), .xck_ce(xck_ce),
        .ssi_write_strobe(eng_stb_q && sock_cap_q[0]),
        .ssi_reg(reg_cap_q), .ssi_wdata(data_cap_q), .ssi_d7(d7_f_a),
        .votrax_write_strobe(1'b0), .votrax_wdata(8'd0),
        .via_pcr(cfg_pcr_s),
        .via_ifr_set(set_f_a), .via_ifr_clr(clr_f_a),
        .audio(audio_a), .audio_valid(audio_a_valid), .direct_irq(dirq_f_a),
        .dbg_backend_done(), .dbg_enable_ints()
    );

    ssi263_voice #(.SSI263_TYPE(SSI263_TYPE), .HAS_SC01(HAS_SC01)) voice_b (
        .clk(f_clk), .rstn(f_rstn),
        .apple_res(cfg_res_s), .card_enabled(cfg_en_s),
        .card_mode(cfg_mode_s), .audio_tick(1'b0), .xck_ce(xck_ce),
        .ssi_write_strobe(eng_stb_q && sock_cap_q[1]),
        .ssi_reg(reg_cap_q), .ssi_wdata(data_cap_q), .ssi_d7(d7_f_b),
        .votrax_write_strobe(1'b0), .votrax_wdata(8'd0),
        .via_pcr(cfg_pcr_s),
        .via_ifr_set(set_f_b), .via_ifr_clr(clr_f_b),
        .audio(audio_b), .audio_valid(audio_b_valid), .direct_irq(dirq_f_b),
        .dbg_backend_done(), .dbg_enable_ints()
    );

    // =====================================================================
    // 5. IFR ordered event channel (extracted module, independently testable)
    // =====================================================================
    logic ifr_overflow_w, ifr_full_w;
    logic [1:0] ifr_stages_w;
    ssi263_ifr_cdc #(.RW(IFR_RW)) ifr_cdc_i (
        .f_clk(f_clk), .f_rstn(f_rstn),
        .set_a(set_f_a), .clr_a(clr_f_a),
        .set_b(set_f_b), .clr_b(clr_f_b),
        .overflow(ifr_overflow_w), .full(ifr_full_w),
        .m_clk(m_clk), .m_rstn(m_rstn),
        .ifr_set(ifr_set), .ifr_clr(ifr_clr),
        .ifr_sock(ifr_sock), .ifr_valid(ifr_valid),
        .dbg_stages(ifr_stages_w)
    );

    // =====================================================================
    // 6. Status levels into the machine domain
    // =====================================================================
    logic d7_a_q, d7_b_q, dirq_q, dirq_or, d7_a_s, d7_b_s, dirq_s;
    assign dirq_or = dirq_f_a | dirq_f_b;
    always_ff @(posedge m_clk) begin
        if (!m_rstn) begin
            d7_a_q <= 1'b0; d7_a_s <= 1'b0;
            d7_b_q <= 1'b0; d7_b_s <= 1'b0;
            dirq_q <= 1'b0; dirq_s <= 1'b0;
        end else begin
            d7_a_q <= d7_f_a; d7_a_s <= d7_a_q;
            d7_b_q <= d7_f_b; d7_b_s <= d7_b_q;
            dirq_q <= dirq_or; dirq_s <= dirq_q;
        end
    end
    assign d7_a       = d7_a_s;
    assign d7_b       = d7_b_s;
    assign direct_irq = dirq_s;

    // =====================================================================
    // 7. Verification taps
    // =====================================================================
    assign dbg_ifr_stages = ifr_stages_w;

    generate
        if (VERIFY_TAPS) begin : g_verify_on
            assign dbg_write_stb  = eng_stb_q;
            assign dbg_write_sock = sock_cap_q;
            assign dbg_write_reg  = reg_cap_q;
            assign dbg_write_data = data_cap_q;
            assign dbg_xck_ce     = xck_ce;
        end else begin : g_verify_off
            assign dbg_write_stb  = 1'b0;
            assign dbg_write_sock = 2'b00;
            assign dbg_write_reg  = 3'd0;
            assign dbg_write_data = 8'd0;
            assign dbg_xck_ce     = 1'b0;
        end
    endgenerate
    // An event arriving while the staging record is still owed would be lost;
    // the harness treats this as a hard failure. Section 5's rate argument says
    // it is unreachable, and dbg_fifo_overflow is the assertion that says so.
    assign dbg_fifo_overflow = ifr_overflow_w;
    assign dbg_fifo_full     = ifr_full_w;

endmodule
