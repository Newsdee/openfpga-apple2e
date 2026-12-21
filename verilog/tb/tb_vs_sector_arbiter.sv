// tb_vs_sector_arbiter.sv - Phase 1b dual-engine fetch-arbitration TB.
//
// Tests vs_sector_arbiter (dual-play decision #1) with two faithful
// transport-fetch-side client models (replicating sdram_woz_transport.v's
// S_IDLE/S_REQ/S_DATA/S_RELEASE fetch behaviour: level-held fetch_req,
// wait-for-ready-and-lba-match, per-byte walk, sector_done release) and a
// single-client sector-service model (replicating the sdram_storage /
// sdram_sector_fetch fetch-port contract: edge-based acceptance when idle,
// fetch_busy while fetching + holding the published window, sector_ready +
// sector_lba + per-byte sector_byte_data, sector_done release).
//
// 2026-12-21 expert-review rework (P1 "the arbitration TB overstates
// coverage"):
//   * T3/T5/T6/T12 request SIMULTANEOUSLY (both start pulses sampled on
//     the same edge). The old request_a(); request_b(); sequence gave A a
//     free head start: A's req rose a full cycle before B's, so the
//     arbiter granted A before B ever contended.
//   * Contested-grant fairness is now a direct round-robin proof (T5b):
//     a solo primer grant sets the arbiter's `last` deterministically,
//     then the contested round's winner is attributed from the service
//     accept edge and checked against !last. A fixed-priority arbiter
//     fails half the rounds. (In a both-complete-every-round pattern the
//     release-based `last` always ends up pointing at B, so contested
//     rounds alone cannot distinguish round-robin from fixed priority -
//     the primer is what makes the proof meaningful.)
//   * Data pattern folds lba[15:8], lba[7:0], saddr[8] and saddr[7:0].
//     The old l[7:0] ^ a[7:0] ^ 8'hC3 aliased the upper LBA bits and
//     address bit 8 - both 256-byte halves of a sector were identical.
//   * The service model now reproduces the machine-visible behaviours
//     the arbiter's DRAIN state must survive (expert P1): ready/busy
//     cross through 2FFs (2-cycle release latency, sdram_sector_fetch
//     :335-344), an ST_HOLD self-release timeout bounds leaked windows
//     (:284-300), an OOR-style fault is held until the grantee's req
//     drops (:302-310, and busy excludes the faulted state, :344), and a
//     generation bump discards the in-flight fetch + window.
//   * T9-T13 added: cancel-before-publish, cancel-mid-stream, OOR fault
//     isolation + recovery, sustained contention, generation bump
//     mid-fetch.
//
// NOTE on the expert's "prefer real transports instantiated" suggestion:
// the client models below replicate sdram_woz_transport's fetch-side
// protocol and the service model replicates the fetch-port contract
// INCLUDING its CDC latencies, so the scenarios below are module-agnostic.
// Instantiating the real modules is a drop-in swap at the client/service
// boundary if the next review still prefers it.
//
// Stimulus map (DELTA=4 clock skew means the two engines collide on every
// boot sector, so the simultaneous cases are the critical ones):
//   T1  A alone                    T2  B alone
//   T3  simultaneous Delta=0, distinct LBA (+ contested attribution)
//   T4  staggered arrival Delta=1..4 (skew tolerance)
//   T5  8-round both-requesting throughput fairness
//   T5b contested-grant round-robin proof (primer + attribution)
//   T6  simultaneous same-LBA (phantom-window handover; data-invisible by
//       nature - the stale-LBA guard cannot distinguish identical sectors,
//       expert P1 - so checked via completion/accept counts + no-hang)
//   T8  waiter arrives during the grantee's stream (late deassert)
//   T9  cancel before publish (leaked window -> ST_HOLD timeout recovery)
//   T10 cancel mid-stream
//   T11 OOR fault isolation + post-fault recovery
//   T12 sustained contention (16 contested rounds)
//   T13 generation bump mid-fetch + re-arm
//
// Checks (monitor assertions + per-test count checks):
//   * grantee-only return routing: ready_a && ready_b never both high;
//   * no sector_done collision: done_a && done_b never both high;
//   * contested-grant winner == !last (T3/T5b, accept-edge attribution);
//   * every request completes within a bounded window (no lost request /
//     no stuck grant) - the edge-gap + DRAIN guarantee;
//   * leaked windows release via the hold timeout and the service returns
//     to idle (busy/ready/fault all low);
//   * round-robin fairness over T5 (|sectorsA - sectorsB| <= 1) and the
//     T5b attribution proof;
//   * per-byte data integrity through the sadr/sdata muxes.
//
// Pure self-driving SystemVerilog (no C++ main); build it with the
//   --binary --timing flags (per AGENTS.md unit-test-ladder facts).
// Clock period is 10 ns for sim speed; the arbiter logic is clock-rate
// independent (design target 14.318 MHz).

`timescale 1ns/1ps

// ---------------------------------------------------------------------
// Client model: one machine's transport fetch side.
// ---------------------------------------------------------------------
module arb_client (
    input  logic        clk,
    input  logic        rst_n,
    input  logic        start,        // 1-cycle pulse: request a sector
    input  logic [15:0] start_lba,
    input  logic        cancel,       // 1-cycle pulse: abort (drive_active drop)
    // arbiter client-side ports
    input  logic        busy,
    input  logic        ready,
    input  logic        fault,
    input  logic [15:0] slba,
    input  logic [7:0]  sdata,
    output logic        req,
    output logic [15:0] lba,
    output logic [8:0]  sadr,
    output logic        done,
    // observability
    output logic        active,       // high while a transaction is in flight
    output logic [15:0] cur_lba,      // lba currently being served
    output logic        completed,    // 1-cycle pulse on sector_done
    output logic        error         // 1-cycle pulse on fault/integrity fail
);

    typedef enum logic [1:0] { IDLE, WAIT, DATA, REL } state_e;
    state_e     state;
    logic [15:0] lba_l;
    logic [9:0]  cnt;

    assign active  = (state != IDLE);
    assign cur_lba = lba_l;
    assign sadr    = (state == DATA) ? cnt[8:0] : 9'd0;

    // Non-aliasing integrity pattern (expert 2026-12-21): folds BOTH lba
    // halves and BOTH saddr halves, so an upper-LBA mix-up or an
    // off-by-256 byte walk cannot pass. Must match the service model's
    // svc_byte() exactly.
    function automatic [7:0] exp_data(input [15:0] l, input [8:0] a);
        return l[7:0] ^ l[15:8] ^ {7'd0, a[8]} ^ a[7:0] ^ 8'hC3;
    endfunction

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state <= IDLE; req <= 1'b0; lba <= 16'd0; done <= 1'b0;
            completed <= 1'b0; error <= 1'b0; cnt <= 10'd0; lba_l <= 16'd0;
        end else begin
            done <= 1'b0; completed <= 1'b0; error <= 1'b0;   // defaults
            case (state)
                IDLE: begin
                    req <= 1'b0;
                    if (start) begin
                        lba_l <= start_lba; lba <= start_lba;
                        req   <= 1'b1;     state <= WAIT;
                    end
                end
                WAIT: begin
                    // Hold fetch_req as a LEVEL (the arbiter presents
                    // busy=0 to a waiter, so the transport keeps req high).
                    req <= 1'b1;
                    // Cancel first: a drive_active drop cancels regardless
                    // of what the service is doing (real transport: quiet
                    // outputs, no ACK, request retired).
                    if (cancel) begin
                        req <= 1'b0; state <= IDLE;
                    end else if (fault) begin
                        error <= 1'b1; req <= 1'b0; state <= IDLE;
                    end else if (ready && (slba == lba_l)) begin
                        cnt <= 10'd0; state <= DATA;
                    end
                    // else keep waiting (req held high)
                end
                DATA: begin
                    req <= 1'b0;                 // transport drops req once busy
                    if (cancel) begin
                        // aborted mid-stream: no sector_done ever pulses,
                        // the published window leaks until the service's
                        // hold timeout releases it (T10).
                        cnt <= 10'd0; state <= IDLE;
                    end else begin
                        // per-byte integrity: sdata is combinational from
                        // the service's stor_saddr (= this client's sadr =
                        // cnt), so reading cnt and sdata at the same edge
                        // is aligned.
                        if (sdata !== exp_data(lba_l, cnt[8:0])) error <= 1'b1;
                        if (cnt == 10'd511) state <= REL;
                        else                cnt <= cnt + 10'd1;
                    end
                end
                REL: begin
                    req <= 1'b0; done <= 1'b1; completed <= 1'b1;
                    state <= IDLE;
                end
                default: state <= IDLE;
            endcase
        end
    end
endmodule

// ---------------------------------------------------------------------
// TB top
// ---------------------------------------------------------------------
module tb_vs_sector_arbiter;

    localparam int CP = 10;          // ns per clock (sim speed)
    localparam int HLD_TO = 900;     // hold-timeout (cycles); real ~881
                                     // machine cycles vs a 512-cycle stream

    logic clk = 1'b0, rst_n = 1'b0;
    initial forever #(CP/2) clk = ~clk;
    initial begin
        rst_n = 1'b0;
        repeat (4) @(posedge clk);
        rst_n = 1'b1;
    end

    // ---- arbiter client-side signals ----
    logic        req_a, req_b, done_a, done_b;
    logic [15:0] lba_a, lba_b, slba_a, slba_b;
    logic [8:0]  sadr_a, sadr_b;
    logic        busy_a, busy_b, ready_a, ready_b, fault_a, fault_b;
    logic [7:0]  sdata_a, sdata_b;

    // ---- arbiter service-side signals ----
    logic        stor_req, stor_done, stor_busy, stor_ready, stor_fault;
    logic [15:0] stor_lba, stor_slba;
    logic [8:0]  stor_saddr;
    logic [7:0]  stor_sdata;

    // ---- client observability ----
    logic        act_a, act_b, comp_a, comp_b, err_a, err_b;
    logic [15:0] curlba_a, curlba_b;

    // ---- stimulus control ----
    logic t_start_a = 1'b0, t_start_b = 1'b0;
    logic t_cancel_a = 1'b0, t_cancel_b = 1'b0;
    logic [15:0] t_lba_a = 16'd0, t_lba_b = 16'd0;
    logic gen_bump = 1'b0;           // generation bump: discard fetch+window
    logic fault_arm = 1'b0;          // inject an OOR-style fault on fault_lba
    logic [15:0] fault_lba = 16'd0;

    vs_sector_arbiter dut (
        .clk(clk), .rst_n(rst_n),
        .req_a(req_a), .lba_a(lba_a), .sadr_a(sadr_a), .done_a(done_a),
        .busy_a(busy_a), .ready_a(ready_a), .slba_a(slba_a),
        .sdata_a(sdata_a), .fault_a(fault_a),
        .req_b(req_b), .lba_b(lba_b), .sadr_b(sadr_b), .done_b(done_b),
        .busy_b(busy_b), .ready_b(ready_b), .slba_b(slba_b),
        .sdata_b(sdata_b), .fault_b(fault_b),
        .stor_req(stor_req), .stor_lba(stor_lba), .stor_saddr(stor_saddr),
        .stor_done(stor_done), .stor_busy(stor_busy), .stor_ready(stor_ready),
        .stor_slba(stor_slba), .stor_sdata(stor_sdata), .stor_fault(stor_fault)
    );

    arb_client cli_a (.clk(clk), .rst_n(rst_n), .start(t_start_a),
        .start_lba(t_lba_a), .cancel(t_cancel_a),
        .busy(busy_a), .ready(ready_a), .fault(fault_a),
        .slba(slba_a), .sdata(sdata_a), .req(req_a), .lba(lba_a),
        .sadr(sadr_a), .done(done_a), .active(act_a), .cur_lba(curlba_a),
        .completed(comp_a), .error(err_a));

    arb_client cli_b (.clk(clk), .rst_n(rst_n), .start(t_start_b),
        .start_lba(t_lba_b), .cancel(t_cancel_b),
        .busy(busy_b), .ready(ready_b), .fault(fault_b),
        .slba(slba_b), .sdata(sdata_b), .req(req_b), .lba(lba_b),
        .sadr(sadr_b), .done(done_b), .active(act_b), .cur_lba(curlba_b),
        .completed(comp_b), .error(err_b));

    // ---- single-client sector-service model (upgraded 2026-12-21) ----
    // Intent domain (mirrors the fetcher's ctrl domain) + machine-domain
    // 2FF outputs (mirrors sdram_sector_fetch.v:335-344) so the arbiter's
    // DRAIN exit condition (!busy && !ready && !fault) sees the same
    // release latency as the real system.
    logic        pub_v;            // window published (intent)
    logic [15:0] pub_lba;
    logic [1:0]  fetch_cnt;        // 0=idle, 1..3=fetch latency
    logic        stor_req_d;
    logic [9:0]  hld_cnt;          // hold-timeout counter
    logic        fault_int;        // fault injected on the accepted lba
    logic        acc_pulse;        // 1-cycle pulse: a request was accepted
    logic [15:0] acc_lba_r;        // lba of the accepted request
    int          accepts = 0;

    wire req_edge = stor_req && !stor_req_d;

    // Non-aliasing pattern - must match arb_client.exp_data exactly.
    function automatic [7:0] svc_byte(input [15:0] l, input [8:0] a);
        return l[7:0] ^ l[15:8] ^ {7'd0, a[8]} ^ a[7:0] ^ 8'hC3;
    endfunction
    wire [7:0] svc_data = svc_byte(pub_lba, stor_saddr);

    wire busy_int = (fetch_cnt != 2'd0) || pub_v;

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            stor_req_d <= 1'b0; pub_v <= 1'b0; pub_lba <= 16'd0;
            fetch_cnt <= 2'd0; hld_cnt <= 10'd0; fault_int <= 1'b0;
            acc_pulse <= 1'b0; acc_lba_r <= 16'd0;
        end else begin
            stor_req_d <= stor_req;
            acc_pulse <= 1'b0;
            // fault release: the real fetcher's ST_FAULT exits when the
            // muxed request drops (sdram_sector_fetch :302-310).
            if (fault_int && !stor_req) fault_int <= 1'b0;
            // accept on a fresh edge while fully idle
            if (req_edge && !pub_v && (fetch_cnt == 2'd0) && !fault_int) begin
                acc_pulse <= 1'b1;
                acc_lba_r <= stor_lba;
                accepts++;
                if (fault_arm && (stor_lba == fault_lba)) begin
                    fault_int <= 1'b1;          // OOR-style: no publish
                end else begin
                    pub_lba   <= stor_lba;
                    fetch_cnt <= 2'd1;
                end
            end else if (gen_bump) begin
                // generation bump: discard the in-flight fetch + window
                fetch_cnt <= 2'd0;
                pub_v     <= 1'b0;
                hld_cnt   <= 10'd0;
            end else if (fetch_cnt != 2'd0 && fetch_cnt != 2'd3) begin
                fetch_cnt <= fetch_cnt + 2'd1;   // 1->2->3 fetch latency
            end
            // publish after the fetch latency
            if (fetch_cnt == 2'd3 && !pub_v) pub_v <= 1'b1;
            // hold-timeout count while published
            if (pub_v && hld_cnt < HLD_TO[9:0]) hld_cnt <= hld_cnt + 10'd1;
            // release: grantee done, or hold timeout (leaked window).
            // The intent drops immediately; the machine-visible lag comes
            // from the 2FF outputs below.
            if ((stor_done && pub_v) || (pub_v && hld_cnt >= HLD_TO[9:0])) begin
                pub_v     <= 1'b0;
                fetch_cnt <= 2'd0;
                hld_cnt   <= 10'd0;
            end
        end
    end

    // machine-domain 2FF outputs (ready/busy), mirroring the fetcher
    logic ready_m1, ready_m2, busy_m1, busy_m2;
    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            ready_m1 <= 1'b0; ready_m2 <= 1'b0;
            busy_m1  <= 1'b0; busy_m2  <= 1'b0;
        end else begin
            ready_m1 <= pub_v;    ready_m2 <= ready_m1;
            busy_m1  <= busy_int; busy_m2  <= busy_m1;
        end
    end

    assign stor_busy  = busy_m2;
    assign stor_ready = ready_m2;
    assign stor_slba  = pub_lba;
    assign stor_sdata = svc_data;
    assign stor_fault = fault_int;

    // ---- monitor: protocol invariants + fairness attribution ----
    int sectors_a = 0, sectors_b = 0;
    int errors = 0;

    // contested-round bookkeeping (stimulus sets, monitor checks)
    logic        round_contested = 1'b0;
    logic        round_first_acc = 1'b1;
    logic [15:0] round_la = 16'd0, round_lb = 16'd0;
    logic        expect_win_a = 1'b0;
    logic        last_win_a = 1'b0;   // mirror of arbiter 'last' (release-based)
    logic        exp_fault_a = 1'b0, exp_fault_b = 1'b0;

    always @(posedge clk) begin
        if (rst_n) begin
            // grantee-only routing: never both ready
            if (ready_a && ready_b) begin
                $error("t=%0t PROTOCOL: ready_a && ready_b both high", $time);
                errors++;
            end
            // no sector_done collision
            if (done_a && done_b) begin
                $error("t=%0t PROTOCOL: done_a && done_b both high", $time);
                errors++;
            end
            // completion counting + release-based 'last' mirror
            if (comp_a) begin sectors_a++; last_win_a <= 1'b1; end
            if (comp_b) begin sectors_b++; last_win_a <= 1'b0; end
            // client error flags (expected-fault rounds gate the pulse)
            if (err_a && !exp_fault_a) begin
                $error("t=%0t CLIENT A error (fault/integrity), lba=%0h",
                       $time, curlba_a);
                errors++;
            end
            if (err_b && !exp_fault_b) begin
                $error("t=%0t CLIENT B error (fault/integrity), lba=%0h",
                       $time, curlba_b);
                errors++;
            end
            // contested-grant attribution: the FIRST service accept of a
            // contested round must go to the side that did not go last.
            if (acc_pulse && round_contested && round_first_acc) begin
                round_first_acc <= 1'b0;
                if ((acc_lba_r == round_la) != expect_win_a) begin
                    $error("t=%0t FAIRNESS: contested winner %s != expected %s (last_win_a=%b)",
                           $time, (acc_lba_r == round_la) ? "A" : "B",
                           expect_win_a ? "A" : "B", last_win_a);
                    errors++;
                end
            end
        end
    end

    // ---- watchdog helpers ----
    task automatic wait_idle(input int timeout_cycles);
        int n;
        begin
            n = 0;
            while ((act_a || act_b) && n < timeout_cycles) begin
                @(posedge clk); n++;
            end
            if (n >= timeout_cycles) begin
                $error("t=%0t WATCHDOG: client still active after %0d cycles",
                       $time, timeout_cycles);
                errors++;
            end
            // settling margin: the monitor counts comp_a/comp_b one cycle
            // after the REL edge; reading the counters on the same edge
            // they are incremented is an active-region race.
            repeat (2) @(posedge clk);
        end
    endtask

    task automatic wait_svc_idle(input int timeout_cycles);
        int n;
        begin
            n = 0;
            while ((stor_busy || stor_ready || stor_fault) && n < timeout_cycles) begin
                @(posedge clk); n++;
            end
            if (n >= timeout_cycles) begin
                $error("t=%0t WATCHDOG: service not idle after %0d cycles (busy=%b ready=%b fault=%b)",
                       $time, timeout_cycles, stor_busy, stor_ready, stor_fault);
                errors++;
            end
            repeat (2) @(posedge clk);   // settling margin (see wait_idle)
        end
    endtask

    task automatic request_a(input logic [15:0] l);
        begin
            t_lba_a = l; t_start_a = 1'b1; @(posedge clk); t_start_a = 1'b0;
        end
    endtask
    task automatic request_b(input logic [15:0] l);
        begin
            t_lba_b = l; t_start_b = 1'b1; @(posedge clk); t_start_b = 1'b0;
        end
    endtask
    // TRUE simultaneity: both start pulses are sampled on the SAME edge,
    // so both fetch_reqs rise together and the arbiter's IDLE sees a real
    // contested grant.
    task automatic request_ab(input logic [15:0] la, input logic [15:0] lb);
        begin
            t_lba_a = la; t_lba_b = lb;
            t_start_a = 1'b1; t_start_b = 1'b1;
            @(posedge clk);
            t_start_a = 1'b0; t_start_b = 1'b0;
        end
    endtask
    task automatic cancel_a;
        begin t_cancel_a = 1'b1; @(posedge clk); t_cancel_a = 1'b0; end
    endtask
    task automatic cancel_b;
        begin t_cancel_b = 1'b1; @(posedge clk); t_cancel_b = 1'b0; end
    endtask
    task automatic check_counts(input int ea, input int eb, input string tag);
        begin
            if (sectors_a != ea || sectors_b != eb) begin
                $error("t=%0t %s: sectorsA=%0d sectorsB=%0d (expected %0d/%0d)",
                       $time, tag, sectors_a, sectors_b, ea, eb);
                errors++;
            end
        end
    endtask

    // ---- main stimulus ----
    initial begin
        if (!rst_n) wait (rst_n == 1'b1);
        repeat (2) @(posedge clk);

        $display("T1: client A alone");
        request_a(16'h0005);
        wait_idle(2000);
        check_counts(1, 0, "T1");

        $display("T2: client B alone");
        request_b(16'h0009);
        wait_idle(2000);
        check_counts(1, 1, "T2");

        $display("T3: simultaneous (Delta=0), distinct LBA + contested attribution");
        sectors_a = 0; sectors_b = 0;
        round_contested = 1'b1; round_first_acc = 1'b1;
        round_la = 16'h0011; round_lb = 16'h0022;
        expect_win_a = ~last_win_a;
        request_ab(16'h0011, 16'h0022);
        wait_idle(4000);
        round_contested = 1'b0;
        check_counts(1, 1, "T3");

        $display("T4: staggered arrival Delta=1..4 (skew tolerance)");
        sectors_a = 0; sectors_b = 0;
        for (int d = 1; d <= 4; d++) begin
            request_a(16'h0100 + 16'(d));
            repeat (d) @(posedge clk);
            request_b(16'h0200 + 16'(d));
            wait_idle(3000);
        end
        check_counts(4, 4, "T4");

        $display("T5: 8-round both-requesting throughput fairness");
        sectors_a = 0; sectors_b = 0;
        for (int r = 0; r < 8; r++) begin
            request_ab(16'h1000 + 16'(r), 16'h2000 + 16'(r));
            wait_idle(4000);
        end
        $display("T5 fairness: sectorsA=%0d sectorsB=%0d", sectors_a, sectors_b);
        if ((sectors_a - sectors_b) > 1 || (sectors_b - sectors_a) > 1) begin
            $error("t=%0t FAIRNESS: |sectorsA-sectorsB| > 1 (%0d vs %0d)",
                   $time, sectors_a, sectors_b);
            errors++;
        end

        $display("T5b: contested-grant round-robin proof (primer + attribution)");
        for (int r = 0; r < 4; r++) begin
            // primer: a solo grant sets the arbiter's 'last' deterministically
            if (r % 2 == 0) begin
                request_a(16'h3000 + 16'(r));
            end else begin
                request_b(16'h3000 + 16'(r));
            end
            wait_idle(2000);
            // contested round: winner must be the side that did NOT go last
            sectors_a = 0; sectors_b = 0;
            round_contested = 1'b1; round_first_acc = 1'b1;
            round_la = 16'h4000 + 16'(r); round_lb = 16'h5000 + 16'(r);
            expect_win_a = ~last_win_a;
            request_ab(16'h4000 + 16'(r), 16'h5000 + 16'(r));
            wait_idle(4000);
            round_contested = 1'b0;
            check_counts(1, 1, "T5b round");
        end

        $display("T6: simultaneous same-LBA (phantom-window handover)");
        sectors_a = 0; sectors_b = 0; accepts = 0;
        request_ab(16'h6000, 16'h6000);
        wait_idle(4000);
        wait_svc_idle(2000);
        check_counts(1, 1, "T6");
        if (accepts != 2) begin
            $error("t=%0t T6: accepts=%0d (expected 2 - both clients must fetch)",
                   $time, accepts);
            errors++;
        end

        $display("T8: waiter arrives during the grantee's stream");
        sectors_a = 0; sectors_b = 0;
        request_a(16'h7001);
        repeat (20) @(posedge clk);
        request_b(16'h7002);
        wait_idle(4000);
        check_counts(1, 1, "T8");

        $display("T9: cancel before publish (leaked window -> hold timeout)");
        sectors_a = 0; sectors_b = 0; accepts = 0;
        request_a(16'h8001);
        repeat (4) @(posedge clk);
        cancel_a();
        request_b(16'h8002);
        wait_idle(4000);
        wait_svc_idle(3000);
        // A cancelled (no completion); B completed; A's accepted window
        // leaked and released via the hold timeout; B was then granted.
        check_counts(0, 1, "T9");
        if (accepts != 2) begin
            $error("t=%0t T9: accepts=%0d (expected 2)", $time, accepts);
            errors++;
        end

        $display("T10: cancel mid-stream");
        sectors_a = 0; sectors_b = 0; accepts = 0;
        request_a(16'h9001);
        repeat (20) @(posedge clk);
        cancel_a();
        request_b(16'h9002);
        wait_idle(4000);
        wait_svc_idle(3000);
        check_counts(0, 1, "T10");
        if (accepts != 2) begin
            $error("t=%0t T10: accepts=%0d (expected 2)", $time, accepts);
            errors++;
        end

        $display("T11: OOR fault isolation + recovery");
        sectors_a = 0; sectors_b = 0; accepts = 0;
        fault_arm = 1'b1; fault_lba = 16'hBAD1;
        exp_fault_a = 1'b1;
        request_a(16'hBAD1);
        wait_idle(2000);
        wait_svc_idle(2000);
        exp_fault_a = 1'b0;
        fault_arm = 1'b0;
        // A's fault was expected (not counted); no completion; service idle
        check_counts(0, 0, "T11 fault");
        if (accepts != 1) begin
            $error("t=%0t T11: accepts=%0d (expected 1)", $time, accepts);
            errors++;
        end
        // recovery: a good request after the fault must complete
        sectors_a = 0; sectors_b = 0;
        request_b(16'hB001);
        wait_idle(2000);
        check_counts(0, 1, "T11 recovery");

        $display("T12: sustained contention (16 contested rounds)");
        sectors_a = 0; sectors_b = 0;
        for (int r = 0; r < 16; r++) begin
            request_ab(16'hC000 + 16'(r), 16'hD000 + 16'(r));
            wait_idle(4000);
        end
        if (sectors_a + sectors_b != 32) begin
            $error("t=%0t T12: total sectors=%0d (expected 32)",
                   $time, sectors_a + sectors_b);
            errors++;
        end

        $display("T13: generation bump mid-fetch + re-arm");
        sectors_a = 0; sectors_b = 0; accepts = 0;
        request_ab(16'hE001, 16'hE002);
        repeat (10) @(posedge clk);
        // eject-equivalent: drive_active drop cancels both transports and
        // the generation bump discards the in-flight fetch + window
        gen_bump = 1'b1; t_cancel_a = 1'b1; t_cancel_b = 1'b1;
        @(posedge clk);
        gen_bump = 1'b0; t_cancel_a = 1'b0; t_cancel_b = 1'b0;
        wait_svc_idle(100);
        wait_idle(100);
        check_counts(0, 0, "T13 aborted");
        if (accepts != 1) begin
            $error("t=%0t T13: accepts=%0d after abort (expected 1)",
                   $time, accepts);
            errors++;
        end
        // re-arm: both machines request again and must complete
        request_ab(16'hE003, 16'hE004);
        wait_idle(4000);
        wait_svc_idle(2000);
        check_counts(1, 1, "T13 re-arm");
        if (accepts != 3) begin
            $error("t=%0t T13: accepts=%0d (expected 3: 1 aborted + 2 re-armed)",
                   $time, accepts);
            errors++;
        end

        repeat (4) @(posedge clk);
        if (errors == 0)
            $display("TB_VS_SECTOR_ARBITER PASS (sectorsA=%0d sectorsB=%0d total=%0d accepts=%0d)",
                     sectors_a, sectors_b, sectors_a + sectors_b, accepts);
        else
            $display("TB_VS_SECTOR_ARBITER FAIL (%0d errors)", errors);
        $finish;
    end

endmodule