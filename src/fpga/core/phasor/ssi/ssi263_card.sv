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
//   4. Card configuration (apple_res, card_enabled, card_mode, and ONE PCR per
//      voice) crosses as a COHERENT SNAPSHOT (review item 3, 2026-12-05): a
//      latest-wins value synchroniser (Munger-style). The old per-bit 2FF of
//      whole bytes let a multi-bit change present transient intermediate
//      values for a cycle or two, and the bus wrapper ACTS on card_mode
//      together with via_pcr[0] to re-route a pending D7 - a transient could
//      mis-reroute an interrupt (review finding 3). Structure: the machine
//      side launches the 21-bit bundle into cfg_hold_q when the current input
//      differs from what was last launched and flips cfg_req_tog_q; the
//      fabric side 2FFs the toggle, captures the WHOLE bundle word in ONE
//      fabric cycle when req_sync2 differs from its ack, publishes it as a
//      snapshot, pulses cfg_change_q for exactly one fabric clock, and flips
//      cfg_ack_tog. cfg_hold_q cannot be rewritten until the ack returns and
//      re-syncs (>= 2 machine cycles later, >= 18 fabric clocks), so the
//      payload is stable >= 15 fabric clocks around the capture - no tearing
//      window exists. Intermediate snapshots that live less than one machine
//      cycle are SKIPPED: correct-by-construction for level semantics,
//      because the 6502 cannot write the VIA PCR on consecutive cycles
//      (>= 2-cycle instruction cadence, machine/fabric ratio 9.3) and a level
//      consumer only ever observes the settled value. If the 1-cycle-cadence
//      model is ever revisited on hardware, this is the assumption to re-check.
//
// Ordering vs writes, completions and reset (stated per review item 3):
//   * Config launches are machine-clock ordered, one per m_clk max;
//     latest-wins skips only sub-machine-cycle transients (justified above).
//   * A write and a config change issued in the same machine cycle cross on
//     independent channels; the fabric may deliver either first (spread
//     < ~4 fabric clocks). The wrapper samples mode/PCR as levels (only its
//     mode-CHANGE block acts on edges, and it is gated on the coherent
//     change pulse), so the fabric order of a same-cycle pair cannot change
//     the settled state - accepted, and documented here rather than hidden.
//   * Completions: an engine completion observed at fabric edge T appears at
//     the VIA within ~5-7 machine clocks; a config snapshot reaches the
//     wrapper within the same window. No new ordering constraint is imposed
//     between the two beyond the single-fabric-cycle atomicity above.
//   * Reset: channel reset is COORDINATED (review item 4). A machine-domain
//     reset (m_rstn) flushes the fabric side through its 2FF'd copy and
//     re-arms one fabric clock AFTER the synchronized release (skew rule
//     below); a fabric-domain reset flushes the fabric side directly and
//     the machine side re-launches the live bundle within ~3 m_clk because
//     the reset zero-snapshot differs from it (relaunch, not loss - the
//     bundle is a re-sampled level, so a machine-side-only reset can never
//     replay a stale configuration). Without the flush, a machine-only reset
//     with req_tog high deadlocked the channel: the machine's post-reset
//     first toggle would equal the fabric's stale ack value and never be
//     observed.
//   * Skew rule (assert/release): the producer-side reset is absolute; the
//     far side re-arms one fabric clock AFTER the synchronized release, so
//     the re-armed toggle is never ambiguous with a pre-reset value (at the
//     release edge both sides' sync chains read 0 = equal, and a same-edge
//     launch would ride a stable level past the synchronizers - the exact
//     miss shape review item 4 describes).
//   * (Review item 4's write/IFR channels carry the same coordinated flush
//     now: ssi263_card write + config fabric sides, and ssi263_ifr_cdc on
//     m_rstn. Engine warm-reset semantics stay separate - nothing here
//     resets the engines to simplify a mailbox.)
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
    // Parameter-ROM init path, passed to both voices (see bus_wrapper).
    parameter ROM_FILE = "ssi263_sc02_rom.mem",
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
    // ONE PCR per voice: the integrated card carries two 6522s and each voice
    // is gated by its own VIA's PCR (review item 3). The old single via_pcr
    // input fed both voices.
    input  logic [7:0]  via_pcr_a,
    input  logic [7:0]  via_pcr_b,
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
    output logic        dbg_xck_ce,
    output logic [20:0] dbg_cfg_snap,      // fabric-side bundle snapshot (CFGW)
    output logic        dbg_cfg_coherent,  // current snapshot is field-coherent
    output logic        dbg_cfg_change     // one-fabric-clock snapshot-change
);
    localparam int IFR_RW = 16;   // {sock[1:0], set[6:0], clr[6:0]}
    localparam int CFGW   = 21;   // {res, en, mode[2:0], pcr_a[7:0], pcr_b[7:0]}

    // =====================================================================
    // 1. Shared XCK converter (fabric domain)
    // =====================================================================
    logic xck_ce;
    ssi263_xck_ce xck_i (
        .clk(f_clk), .rstn(f_rstn), .q3_raw(q3_raw),
        .standalone(1'b0), .phi0(1'b0), .xck_ce(xck_ce)
    );

    // =====================================================================
    // 2. Coherent configuration snapshot channel (machine -> fabric)
    // =====================================================================
    // Bundle order: {apple_res, card_enabled, card_mode, via_pcr_a, via_pcr_b}
    logic [CFGW-1:0] cfg_bundle_d;
    assign cfg_bundle_d = {apple_res, card_enabled, card_mode, via_pcr_a, via_pcr_b};

    // machine side
    logic [CFGW-1:0] cfg_hold_q;
    logic            cfg_req_tog_q;
    logic            cfg_ack_m1_q, cfg_ack_m2_q;
    // coordinated reset, machine direction (review item 4): a FABRIC-domain
    // reset also resets this producer side (through a 2FF'd f_rstn) to the
    // quiescent toggle. Without it the un-flushed cfg_hold_q could EQUAL the
    // post-reset bundle, the launch compare would never fire, and the fabric
    // snapshot would stay frozen at its flush value (card disabled) - the
    // mirror of the machine-only-reset deadlock the fabric flush prevents.
    logic            cfg_frstn_m1_q, cfg_frstn_m2_q;
    always_ff @(posedge m_clk) begin
        cfg_frstn_m1_q <= f_rstn;
        cfg_frstn_m2_q <= cfg_frstn_m1_q;
    end
    // fabric side
    logic            cfg_req_f1_q, cfg_req_f2_q;
    logic            cfg_ack_tog_q;
    logic [CFGW-1:0] cfg_snap_q;
    logic            cfg_v_q;            // a coherent snapshot exists (sticky)
    logic            cfg_change_q;       // one fabric clock per snapshot landed
    // coordinated reset (review item 4): the machine reset is the config
    // channel's producer reset; it flushes the fabric side absolutely. The
    // 2FF chain lives OUTSIDE the branch (no self-sustaining flush); flush
    // ends naturally two fabric clocks after the synchronized release, and
    // the level-compare protocol cannot miss a launch held stable across
    // the tail - it can only miss a toggle that completes inside the window,
    // which is impossible: the producer never un-toggles without observing
    // its ack, and the ack only moves after the flush ends.
    logic            cfg_mrstn_f1_q, cfg_mrstn_f2_q;
    wire             cfg_flush = !f_rstn || !cfg_mrstn_f2_q;

    always_ff @(posedge f_clk) begin
        cfg_mrstn_f1_q <= m_rstn;
        cfg_mrstn_f2_q <= cfg_mrstn_f1_q;
    end

    // Previous round trip complete (the returned ack matches the launched
    // toggle): the channel is free to rewrite cfg_hold_q again.
    wire cfg_ack_synced = (cfg_ack_m2_q == cfg_req_tog_q);

    always_ff @(posedge m_clk) begin
        if (!m_rstn || !cfg_frstn_m2_q) begin
            cfg_hold_q    <= '0;
            cfg_req_tog_q <= 1'b0;
            cfg_ack_m1_q  <= 1'b0;
            cfg_ack_m2_q  <= 1'b0;
        end else begin
            cfg_ack_m1_q <= cfg_ack_tog_q;
            cfg_ack_m2_q <= cfg_ack_m1_q;
            // Launch whenever the bundle differs from the last launched
            // payload AND the previous round trip has completed. While a
            // payload is in flight cfg_hold_q is FROZEN (newest bundle wins
            // at the next free launch), which is what keeps the payload
            // stable for the fabric-side capture (review item 3).
            if ((cfg_bundle_d != cfg_hold_q) && cfg_ack_synced) begin
                cfg_hold_q    <= cfg_bundle_d;
                cfg_req_tog_q <= ~cfg_req_tog_q;
            end
        end
    end

    always_ff @(posedge f_clk) begin
        if (cfg_flush) begin
            // fabric reset, OR machine-domain reset (in progress or within
            // 2 fabric clocks of its release): channel flushes to its
            // quiescent state (review item 4). cfg_v_q clears so the wrapper
            // refuses mode-change actions until a fresh coherent snapshot
            // exists post-reset; card_enabled=0 in the zero snapshot also
            // holds the wrapper in its own reset_power_state through the
            // window - a machine reset aborts the card, as on real bus
            // hardware.
            cfg_req_f1_q   <= 1'b0;
            cfg_req_f2_q   <= 1'b0;
            cfg_ack_tog_q  <= 1'b0;
            cfg_snap_q     <= '0;
            cfg_v_q        <= 1'b0;
            cfg_change_q   <= 1'b0;
        end else begin
            cfg_req_f1_q <= cfg_req_tog_q;
            cfg_req_f2_q <= cfg_req_f1_q;
            cfg_ack_tog_q <= cfg_req_f2_q;   // consume: starts the return trip
            // cfg_change_q fires on the first cycle the NEW cfg_snap_q is
            // visible at the module outputs - exactly the cycle the wrapper's
            // registered change detector (card_mode != card_mode_prev_q)
            // agrees, so it is a same-cycle alignment assertion, not new
            // behavior.
            cfg_change_q <= 1'b0;
            if (cfg_req_f2_q != cfg_ack_tog_q) begin
                // The machine side holds cfg_hold_q stable until the ack this
                // launch starts returns (>= 18 fabric clocks), so the whole
                // bundle is sampled coherently in ONE fabric cycle.
                cfg_snap_q   <= cfg_hold_q;
                cfg_v_q      <= 1'b1;
                cfg_change_q <= 1'b1;
            end
        end
    end

    // Unpack the snapshot for the engines (fabric domain).
    logic        cfg_res_s,   cfg_en_s;
    logic [2:0]  cfg_mode_s;
    logic [7:0]  cfg_pcr_a_s, cfg_pcr_b_s;
    assign {cfg_res_s, cfg_en_s, cfg_mode_s, cfg_pcr_a_s, cfg_pcr_b_s} = cfg_snap_q;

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
    // coordinated reset, machine direction (review item 4): a fabric-domain
    // reset ABORTS the in-flight write and re-agrees the quiescent toggle.
    // Without it wr_pending_q stuck high forever after a fabric-only reset
    // (the ack can never return), and the next legal write blocked the CPU
    // path. The abort is contract-correct: a fabric reset resets the speech
    // engines, so the in-flight write belongs to a dead engine state; no
    // post-reset software may depend on it. Step 2 must therefore route
    // f_rstn no earlier than the emu/CPU reset (or hold apple_res through
    // any fabric-only reset), so the 6502 never observes completion of the
    // cycle whose write was aborted.
    logic       wr_frstn_m1_q, wr_frstn_m2_q;
    always_ff @(posedge m_clk) begin
        wr_frstn_m1_q <= f_rstn;
        wr_frstn_m2_q <= wr_frstn_m1_q;
    end
    // fabric side
    logic       req_sync1_q, req_sync2_q;
    logic       ack_tog_q;
    logic       eng_stb_q;
    logic [1:0] sock_cap_q;
    logic [2:0] reg_cap_q;
    logic [7:0] data_cap_q;
    // coordinated reset (review item 4): m_rstn is the write channel's
    // producer reset; it flushes this side absolutely. Without the flush a
    // machine-only reset deadlocked the channel: the machine's post-reset
    // req toggle EQUALS the stale ack value here, the level compare never
    // fires, and wr_wait sticks forever. Same argument as the config channel
    // (chain outside the branch; the level protocol cannot miss a held
    // toggle).
    logic       wr_mrstn_f1_q, wr_mrstn_f2_q;
    wire        wr_flush = !f_rstn || !wr_mrstn_f2_q;

    always_ff @(posedge f_clk) begin
        wr_mrstn_f1_q <= m_rstn;
        wr_mrstn_f2_q <= wr_mrstn_f1_q;
    end

    assign wr_wait = wr_pending_q;

    always_ff @(posedge m_clk) begin
        if (!m_rstn || !wr_frstn_m2_q) begin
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
        if (wr_flush) begin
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
    //    fabric cycle, preserving one Apple write's semantics. Each voice is
    //    gated by its OWN VIA's PCR snapshot (review item 3).
    // =====================================================================
    logic               d7_f_a,   d7_f_b;
    logic               dirq_f_a, dirq_f_b;
    logic [6:0]         set_f_a,  set_f_b;
    logic [6:0]         clr_f_a,  clr_f_b;

    ssi263_voice #(.SSI263_TYPE(SSI263_TYPE), .HAS_SC01(HAS_SC01), .ROM_FILE(ROM_FILE)) voice_a (
        .clk(f_clk), .rstn(f_rstn),
        .apple_res(cfg_res_s), .card_enabled(cfg_en_s),
        .card_mode(cfg_mode_s), .audio_tick(1'b0), .xck_ce(xck_ce),
        .ssi_write_strobe(eng_stb_q && sock_cap_q[0]),
        .ssi_reg(reg_cap_q), .ssi_wdata(data_cap_q), .ssi_d7(d7_f_a),
        .votrax_write_strobe(1'b0), .votrax_wdata(8'd0),
        .via_pcr(cfg_pcr_a_s),
        .mode_coherent(cfg_v_q),
        .mode_change(cfg_change_q),
        .via_ifr_set(set_f_a), .via_ifr_clr(clr_f_a),
        .audio(audio_a), .audio_valid(audio_a_valid), .direct_irq(dirq_f_a),
        .dbg_backend_done(), .dbg_enable_ints()
    );

    ssi263_voice #(.SSI263_TYPE(SSI263_TYPE), .HAS_SC01(HAS_SC01), .ROM_FILE(ROM_FILE)) voice_b (
        .clk(f_clk), .rstn(f_rstn),
        .apple_res(cfg_res_s), .card_enabled(cfg_en_s),
        .card_mode(cfg_mode_s), .audio_tick(1'b0), .xck_ce(xck_ce),
        .ssi_write_strobe(eng_stb_q && sock_cap_q[1]),
        .ssi_reg(reg_cap_q), .ssi_wdata(data_cap_q), .ssi_d7(d7_f_b),
        .votrax_write_strobe(1'b0), .votrax_wdata(8'd0),
        .via_pcr(cfg_pcr_b_s),
        .mode_coherent(cfg_v_q),
        .mode_change(cfg_change_q),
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
            // Coherence proof needs the published snapshot itself: the harness
            // records every value the bundle holds across changes and checks
            // each one was a real machine-domain bundle value (no torn
            // intermediate). cfg_v_q sticky; the change-vs-coherent invariant
            // is checked harness-side at sample time.
            assign dbg_cfg_snap     = cfg_snap_q;
            assign dbg_cfg_coherent = cfg_v_q;
            assign dbg_cfg_change   = cfg_change_q;
        end else begin : g_verify_off
            assign dbg_write_stb  = 1'b0;
            assign dbg_write_sock = 2'b00;
            assign dbg_write_reg  = 3'd0;
            assign dbg_write_data = 8'd0;
            assign dbg_xck_ce     = 1'b0;
            assign dbg_cfg_snap     = '0;
            assign dbg_cfg_coherent = 1'b0;
            assign dbg_cfg_change   = 1'b0;
        end
    endgenerate
    // An event arriving while the staging record is still owed would be lost;
    // the harness treats this as a hard failure. Section 5's rate argument says
    // it is unreachable, and dbg_fifo_overflow is the assertion that says so.
    assign dbg_fifo_overflow = ifr_overflow_w;
    assign dbg_fifo_full     = ifr_full_w;

endmodule
