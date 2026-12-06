`timescale 1ns / 1ps

// Ordered IFR event channel: fabric-domain one-cycle set/clr pulses from two
// SSI-263 sockets -> machine-domain records applied for exactly one machine
// clock each.
//
// Why a channel and not two level synchronizers (docs/SSI263_CLOCK_DOMAIN_
// REVIEW.md v3, section 4.2): ssi263_bus_wrapper re-assigns via_ifr_set/clr to
// 7'd0 every fabric cycle and sets bits conditionally, so each pulse lasts one
// 133.12 MHz cycle (~7.5 ns) - under 1/9 of a machine cycle. A plain 2-flop
// level sampler can miss it entirely.
//
// Protocol: this is the ssi263_card WRITE MAILBOX with the roles swapped. The
// fabric side is the producer, the machine side the consumer, and the crossing
// is a held-payload request/acknowledge round trip using level comparisons -
// never a one-cycle edge-detect window, which would silently drop a record that
// arrives while the consumer is busy. That shape is already proven in this
// repository by the Milestone 2 write gate (120 back-to-back writes, exact
// order), so reusing it here is lower risk than a bespoke scheme.
//
// Contract
//   * Both sockets asserting on the SAME fabric cycle coalesce into ONE record
//     (sock mask {B,A} = 2'b11) - required semantics, not loss: one Apple write
//     can drive both sockets on one engine tick.
//   * Two events on DIFFERENT fabric cycles stay TWO ordered records and are
//     never ORed together. Merging a later event into an unconsumed record would
//     turn a set-then-clear pair into one record and let the VIA's set-wins rule
//     silently eat the clear.
//   * Each record is published for exactly one m_clk (ifr_valid).
//   * Loss is never silent: an event arriving while both the held payload and
//     the skid slot are occupied asserts `overflow` (sticky) rather than being
//     merged or dropped quietly.
//
// Coordinated reset (review item 4, 2026-12-05): the machine-domain reset is
// the CONSUMER reset and it flushes the fabric-domain producer side through a
// 2FF'd copy (chain outside the branch; flush ends 2 fabric clocks after the
// synchronized release). The epoch rule: a record launched but not yet
// consumed when the machine resets is DISCARDED, not replayed. Replaying it
// was the proven hazard (I4 only tested SIMULTANEOUS reset): req_tog_q stayed
// high under f_rstn while req_m1/m2 and ack_tog_q reset under m_rstn, so after
// release the still-high difference re-detected and the stale payload
// re-captured -> phantom IRQ in the new epoch. Discarding is the correct
// semantic, not just the safe one: the record belongs to pre-reset engine/VIA
// state and the fresh VIA has its own reset-cleared flags. Overflow stays
// sticky only to its own domain reset (f_rstn); the flush is not a loss. The
// engines themselves are NOT reset by this (explicit review instruction: SSI
// warm-reset semantics stay separate from the mailbox).
// Assert/release skew (part of the item-4 spec): a machine-domain reset must
// stay asserted at least 4 machine clocks (~37 fabric clocks). Proof that the
// flush can never be outrun by release, no matter how short the reset is
// beyond that: this side cannot toggle req_tog_q while flush is active, so
// any post-release difference requires a post-release event cycle (a NEW
// record legitimately crossing); a PRE-reset record can only replay if
// req_tog_q survived reset-assert through release - impossible, because
// 2FF + the >=4mc width guarantees the flush landed (<=2 fabric clocks of
// sync + 1 state clear) long before the release becomes observable here.
// apple_res in the real machine is held thousands of cycles, so the bound is
// trivially satisfied; Step 2 keeps it documented.
//
// Buffering: one held-payload slot + one skid slot = 2 records buffered, plus
// one inside the consumer. CAPACITY IS MEASURED AND ENUMERATED (review item 5,
// 2026-12-05 session 2), not probability:
//   * Drain SERVICE = the handshake round trip, measured in the harness at 28
//     fabric clocks (~3.02 machine clocks) per record under saturation - the
//     reviewer's derivation. The old "~9.3 fabric cycles" was a clock RATIO,
//     not the round trip, and WRONG for this question.
//   * Event SOURCES are one via_ifr_set pulse per fabric cycle per socket
//     (a single register output): completions (both sockets), mode/PCR
//     reroutes (both voices), and Votrax (dead: HAS_SC01=0). Completions
//     recur no faster than the response_timing duration table allows
//     (>=8192 effective ticks between events on one socket), reroutes no
//     faster than one machine cycle (the snapshot cadence bound), cross-
//     socket events are independent.
//   * Worst burst inside one service epoch that legal card traffic can
//     produce = 2 interleaved records (S5c) or a same-cycle multi-socket
//     arrival, which COALESCES to 1 record by protocol (S5d2 through the
//     real engines). held+skid absorbs exactly this; deeper interleaving
//     requires three sources inside 28 fabric clocks, which the spacing
//     bounds above exclude. Three interleaved arrivals in one epoch (S5e)
//     is beyond the legal envelope and is REPORTED via overflow - loss is
//     never silent, and the harness treats any overflow under legal traffic
//     as a hard failure.
module ssi263_ifr_cdc #(
    parameter int RW  = 16             // {sock[1:0], set[6:0], clr[6:0]}
) (
    // ----------------------------------------------------------- fabric side
    input  logic        f_clk,
    input  logic        f_rstn,
    input  logic [6:0]  set_a,          // one-fabric-cycle pulses, socket A
    input  logic [6:0]  clr_a,
    input  logic [6:0]  set_b,          // one-fabric-cycle pulses, socket B
    input  logic [6:0]  clr_b,
    output logic        overflow,       // sticky: an event could not be buffered
    output logic        full,           // cannot accept this cycle
    // ----------------------------------------------------------- machine side
    input  logic        m_clk,
    input  logic        m_rstn,
    output logic [6:0]  ifr_set,
    output logic [6:0]  ifr_clr,
    output logic [1:0]  ifr_sock,
    output logic        ifr_valid,      // exactly one m_clk per record
    output logic [1:0]  dbg_stages      // {held, skid} occupancy
);
    // ---------------------------------------------------------------- fabric
    logic          ev_a, ev_b, have_new;
    logic [RW-1:0] rec_new;
    assign ev_a     = (set_a != 7'd0) || (clr_a != 7'd0);
    assign ev_b     = (set_b != 7'd0) || (clr_b != 7'd0);
    // Socket field is {B,A} to match the write interface (card wr_sock): bit 0
    // = socket A. The original construction was {ev_a,ev_b}, which is the OPPOSITE
    // convention - the expert review caught it, and my R1 log proved it (a
    // socket-A completion reported sock=10). Nothing consumed ifr_sock yet, so the
    // bug was latent rather than live.
    assign rec_new  = { {ev_b, ev_a}, (set_a | set_b), (clr_a | clr_b) };
    assign have_new = ev_a || ev_b;

    logic [RW-1:0] held_q, skid_q;
    logic          held_v, skid_v;
    logic          req_tog_q;           // flips when a payload is handed over
    logic          ack_f1_q, ack_f2_q;  // consumer's marker, synced here
    // coordinated reset (review item 4): m_rstn is the consumer reset; it
    // flushes this producer side absolutely so no pre-reset record can be
    // re-detected after the machine's sync chains reset.
    logic          mrstn_f1_q, mrstn_f2_q;
    wire           flush = !f_rstn || !mrstn_f2_q;

    always_ff @(posedge f_clk) begin
        mrstn_f1_q <= m_rstn;
        mrstn_f2_q <= mrstn_f1_q;
    end

    // Level test, exactly like the write mailbox's !wr_pending_q + ack compare.
    logic held_free;
    assign held_free = !held_v || (ack_f2_q == req_tog_q);
    logic skid_free;
    // skid_free deliberately uses the PRE-MOVE held_free. The third arrival
    // inside one service epoch is then REPORTED as overflow (full=1), never
    // silently absorbed by a speculative skid->held move: the move edge is
    // already busy launching the older record, and re-filling skid there in
    // parallel is a third slot nobody asked for. Review item 5's verdict
    // (below) shows 2 slots is sufficient for every LEGAL burst, so the
    // reported third is an envelope violation, not lost card traffic.
    assign skid_free = !skid_v || held_free;

    assign full       = have_new && !skid_free;
    assign dbg_stages = {held_v, skid_v};

    always_ff @(posedge f_clk) begin
        if (flush) begin
            // new epoch: quiescent toggles, no buffered records (review item
            // 4). held_q/skid_q payloads need not be zeroed: their valid bits
            // gate every use.
            held_v     <= 1'b0;
            skid_v     <= 1'b0;
            req_tog_q  <= 1'b0;
            ack_f1_q   <= 1'b0;
            ack_f2_q   <= 1'b0;
            overflow   <= 1'b0;
        end else begin
            ack_f1_q <= ack_tog_q;
            ack_f2_q <= ack_f1_q;

            // A completed round trip frees the held slot.
            if (held_v && (ack_f2_q == req_tog_q)) held_v <= 1'b0;

            // One crossing launch per cycle, oldest record first. The skid slot
            // always wins the held slot when it is occupied: letting a fresh
            // event overtake an older buffered one would reorder set-then-clear
            // into clear-then-set, and the VIA's set-wins rule would then eat
            // the clear - the exact silent corruption this gate exists to catch.
            if (held_free) begin
                if (skid_v) begin
                    held_q    <= skid_q;
                    held_v    <= 1'b1;
                    skid_v    <= 1'b0;
                    req_tog_q <= ~req_tog_q;
                end else if (have_new) begin
                    held_q    <= rec_new;
                    held_v    <= 1'b1;
                    req_tog_q <= ~req_tog_q;
                end
            end

            // Fresh event with the held slot already launching something else:
            // park it in the skid, or report that it cannot be buffered.
            if (have_new && !(held_free && !skid_v)) begin
                if (skid_free) begin
                    skid_q <= rec_new;
                    skid_v <= 1'b1;
                end else begin
                    overflow <= 1'b1;
                end
            end
        end
    end

    // ---------------------------------------------------------------- machine
    logic [RW-1:0] payload_q;
    logic          req_m1_q, req_m2_q;
    logic          ack_tog_q;           // consumer's "handled" marker
    logic          cap_q;               // captured this cycle -> publish next
    // coordinated reset, consumer direction (review item 4): the fabric
    // reset is this channel's PRODUCER reset; it also resets the consumer
    // state through a 2FF'd copy. Without it, a fabric-only release left the
    // stale ack_tog high while the producer's synced req reads 0: the compare
    // captured the (about-to-be-relaunched) held payload ONE extra time and a
    // phantom record reached the VIA in the new epoch.
    logic          frstn_m1_q, frstn_m2_q;
    always_ff @(posedge m_clk) begin
        frstn_m1_q <= f_rstn;
        frstn_m2_q <= frstn_m1_q;
    end

    always_ff @(posedge m_clk) begin
        if (!m_rstn || !frstn_m2_q) begin
            req_m1_q <= 1'b0;
            req_m2_q <= 1'b0;
            ack_tog_q     <= 1'b0;
            payload_q     <= '0;
            cap_q         <= 1'b0;
            ifr_set       <= 7'd0;
            ifr_clr       <= 7'd0;
            ifr_sock      <= 2'b00;
            ifr_valid     <= 1'b0;
        end else begin
            req_m1_q <= req_tog_q;
            req_m2_q <= req_m1_q;

            // Consume: capture the held payload (stable until our ack returns)
            // and start the return trip.
            if (req_m2_q != ack_tog_q) begin
                payload_q <= held_q;
                ack_tog_q <= req_m2_q;
                cap_q     <= 1'b1;
            end else begin
                cap_q     <= 1'b0;
            end

            // Publish for exactly one machine clock, one cycle after capture.
            // The masks DEFAULT TO ZERO and are driven only on the publish
            // cycle. Leaving them latched was a real bug the harness caught:
            // a stuck-high ifr_set[1] makes the VIA's set-wins rule suppress the
            // CA1 clear forever, so the flag could never be dismissed even
            // though ifr_valid itself was correctly a single pulse.
            ifr_valid <= cap_q;
            ifr_set   <= cap_q ? payload_q[13:7] : 7'd0;
            ifr_clr   <= cap_q ? payload_q[6:0]  : 7'd0;
            ifr_sock  <= cap_q ? payload_q[15:14] : 2'b00;
        end
    end

endmodule
