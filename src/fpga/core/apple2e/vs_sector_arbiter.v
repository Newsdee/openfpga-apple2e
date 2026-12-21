// vs_sector_arbiter.v - Versus dual-play (VERSUS_DUALPLAY glue): 2-client
// round-robin sector arbiter between machine A's and machine B's
// sdram_woz_transport fetch sides and the single-client sdram_storage /
// sdram_sector_fetch sector service. Implements dual-play decision #1
// (Option A): one fetcher, two byte-identical transports. A 512-byte sector
// takes ~39 us (~3 us ctrl fetch + ~36 us byte stream), so serializing the
// two engines adds <0.5 ms per track - invisible to Apple II software.
//
// Built around three protocol facts of the Unit-3 transport
// (sdram_woz_transport.v, read 2026-12-20):
//
//  1. EDGE-BASED ACCEPTANCE. The sector service accepts fetch_req on a
//     fresh 0->1 edge; a request that arrives while the service is busy is
//     lost (transport :173-180). Switching grant while BOTH fetch_reqs are
//     high would glitch the muxed stor_req 1->1 (no edge) and lose the next
//     request. The arbiter therefore forces stor_req LOW in IDLE for >=1
//     cycle between grantees (registered FSM: OWN_x -> DRAIN -> IDLE ->
//     OWN_y), so every grant presents a clean 0->1 edge to the service.
//
//  2. RETURN PATH ROUTED TO THE GRANTEE ONLY. A transport's stale-window
//     guard pulses sector_done to release any published window whose
//     sector_lba != its own lba (transport :158-187). If BOTH transports
//     saw sector_ready, each would pulse sector_done into the single
//     fetcher -> collision. So sector_ready / sector_lba / sector_byte_data
//     / fetch_fault route to the granted transport only, and sector_done
//     returns from the grantee only. (A non-grantee never sees sector_ready,
//     so its guard never fires; its abort paths only pulse sector_done
//     conditionally on sector_ready.)
//
//  3. WAITERS SEE fetch_busy=0 SO THEY HOLD fetch_req HIGH (LEVEL). The
//     transport holds fetch_req while !fetch_busy and drops it while busy
//     (transport :183-184). Presenting a non-grantee the true (high)
//     stor_busy would make it drop fetch_req, forcing the arbiter to wait
//     for a re-raise and risking a missed short pulse. Presenting busy=0
//     keeps the waiter's fetch_req asserted as a stable level to grant on.
//     The grantee sees the true stor_busy.
//
// Grant release: primary on the grantee's sector_done; secondary safety on
// (service idle && no window && grantee not requesting) to un-wedge the
// arbiter if a grantee abandons before the service publishes. Release goes
// through a DRAIN state (expert review 2026-12-21 P1): the fetcher clears
// its window in the ctrl domain, but sector_ready/busy reach the machine
// domain through 2FFs (sdram_sector_fetch :335-344), so for ~2 machine
// cycles after sector_done the OLD window is still visible on the service
// ports - a same-LBA re-request in that gap would let the new client
// consume the previous client's stale window (its stale-LBA guard cannot
// distinguish identical sectors). DRAIN waits for !stor_busy &&
// !stor_ready && !stor_fault before the next grant (~3 machine cycles per
// handover, ~0.5% of a 39 us sector; stor_req stays low through DRAIN so
// the next grant still presents a fresh edge). ST_FAULT self-clears in
// DRAIN because the fetcher drops the fault when the muxed stor_req is low
// (sdram_sector_fetch :302-310). An abandon MID-fetch with the service
// still busy drains through the fetch's completion + the ST_HOLD
// self-release timeout (bounded ~100 us; the leaked window is cleared by
// a new generation bumping img_gen, sdram_sector_fetch :214, and is not
// the arbiter's to solve).
//
// Round-robin: on a simultaneous request the side that did NOT go last
// wins, so neither starves. Per-machine fault isolation falls out: each
// transport's transport_fault feeds its own woz_mount_ctl (decision #2); a
// fault unmounts only that machine while the shared image stays for the
// other. drive_active gating: an unmounted machine's transport never
// requests, so it is never granted.
//
// New module: NOT instantiated in single-machine builds (default build stays
// byte-identical). Register in files.qip/qsf only with the VERSUS_DUALPLAY
// wiring increment.

`timescale 1ns/1ps
module vs_sector_arbiter (
    input  wire        clk,        // 14.318 MHz machine clock
    input  wire        rst_n,

    // ---- client A (machine A transport fetch side) ----
    input  wire        req_a,      // transport fetch_req (level, edge-accepted)
    input  wire [15:0] lba_a,      // transport fetch_lba
    input  wire [8:0]  sadr_a,     // transport sector_byte_addr (walks 0..511)
    input  wire        done_a,     // transport sector_done (1-cycle pulse)
    output wire        busy_a,     // -> transport fetch_busy
    output wire        ready_a,    // -> transport sector_ready
    output wire [15:0] slba_a,     // -> transport sector_lba
    output wire [7:0]  sdata_a,    // -> transport sector_byte_data
    output wire        fault_a,    // -> transport fetch_fault

    // ---- client B (machine B transport fetch side) ----
    input  wire        req_b,
    input  wire [15:0] lba_b,
    input  wire [8:0]  sadr_b,
    input  wire        done_b,
    output wire        busy_b,
    output wire        ready_b,
    output wire [15:0] slba_b,
    output wire [7:0]  sdata_b,
    output wire        fault_b,

    // ---- single-client sector service (sdram_storage fetch ports) ----
    output wire        stor_req,   // muxed fetch_req (LOW in IDLE = edge gap)
    output wire [15:0] stor_lba,   // muxed fetch_lba
    output wire [8:0]  stor_saddr, // muxed sector_byte_addr
    output wire        stor_done,  // grantee sector_done routed back
    input  wire        stor_busy,  // fetch_busy
    input  wire        stor_ready, // sector_ready
    input  wire [15:0] stor_slba,  // sector_lba
    input  wire [7:0]  stor_sdata, // sector_byte_data
    input  wire        stor_fault  // fetch_fault
);

    localparam [1:0] IDLE  = 2'd0,
                     OWN_A = 2'd1,
                     OWN_B = 2'd2,
                     DRAIN = 2'd3;

    reg  [1:0] grant;
    reg        last;          // 1 = A granted last, 0 = B granted last

    // Grantee-relative signals (is_a/is_b select the owning client).
    wire        is_a   = (grant == OWN_A);
    wire        is_b   = (grant == OWN_B);
    wire        req_g  = is_a ? req_a : req_b;
    wire        done_g = is_a ? done_a : done_b;

    // Release: primary on the grantee's sector_done; secondary safety when
    // the service is idle, no window is published, and the grantee is no
    // longer requesting (abandon-before-publish). The secondary never fires
    // mid-service: stor_busy is high while the service fetches and stor_ready
    // is high while a window is published, so at least one term is false.
    wire        rel_g    = done_g || (!stor_busy && !stor_ready && !req_g);

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            grant <= IDLE;
            last  <= 1'b0;
        end else begin
            case (grant)
                IDLE: begin
                    // Round-robin: on a simultaneous request grant the side
                    // that did NOT go last; otherwise grant the requester.
                    if (req_a && req_b)      grant <= last ? OWN_B : OWN_A;
                    else if (req_a)          grant <= OWN_A;
                    else if (req_b)          grant <= OWN_B;
                    // else: stay IDLE (stor_req held low = edge gap)
                end
                OWN_A: if (rel_g) begin grant <= DRAIN; last <= 1'b1; end
                OWN_B: if (rel_g) begin grant <= DRAIN; last <= 1'b0; end
                // Retire the previous window before the next grant edge:
                // wait for the fetcher's machine-domain view to clear
                // (busy/ready 2FF fall + fault, if any).
                DRAIN: if (!stor_busy && !stor_ready && !stor_fault)
                           grant <= IDLE;
                default: grant <= IDLE;
            endcase
        end
    end

    // ---- request-path mux (grantee -> service) ----
    // stor_req is LOW unless a grantee owns the service: DRAIN + IDLE force
    // the >=2-cycle 0 gap that guarantees a fresh edge for the next grantee.
    assign stor_req   = is_a ? req_a : (is_b ? req_b : 1'b0);
    assign stor_lba   = is_a ? lba_a : lba_b;
    assign stor_saddr = is_a ? sadr_a : sadr_b;
    assign stor_done  = is_a ? done_a : (is_b ? done_b : 1'b0);

    // ---- return-path demux (service -> grantee only) ----
    assign busy_a  = is_a ? stor_busy  : 1'b0;
    assign busy_b  = is_b ? stor_busy  : 1'b0;
    assign ready_a = is_a ? stor_ready : 1'b0;
    assign ready_b = is_b ? stor_ready : 1'b0;
    assign slba_a  = is_a ? stor_slba  : 16'd0;
    assign slba_b  = is_b ? stor_slba  : 16'd0;
    assign sdata_a = is_a ? stor_sdata : 8'd0;
    assign sdata_b = is_b ? stor_sdata : 8'd0;
    assign fault_a = is_a ? stor_fault : 1'b0;
    assign fault_b = is_b ? stor_fault : 1'b0;

endmodule
