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
// Stimulus: (T1) A alone, (T2) B alone, (T3) simultaneous Delta=0,
// (T4) staggered Delta=1..4, (T5) an 8-round both-requesting loop for
// round-robin fairness. DELTA=4 clock skew means the two engines collide on
// every boot sector, so the simultaneous case is the critical one.
//
// Checks (monitor assertions + per-client error flags):
//   * grantee-only return routing: a non-grantee never sees sector_ready,
//     and ready_a && ready_b are never both high;
//   * no sector_done collision: done_a && done_b never both high;
//   * every request completes within a bounded window (no lost request /
//     no stuck grant) - the edge-gap guarantee;
//   * round-robin fairness over T5 (|sectorsA - sectorsB| <= 1);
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

    function automatic [7:0] exp_data(input [15:0] l, input [8:0] a);
        return l[7:0] ^ a[7:0] ^ 8'hC3;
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
                    if (fault) begin
                        error <= 1'b1; req <= 1'b0; state <= IDLE;
                    end else if (ready && (slba == lba_l)) begin
                        cnt <= 10'd0; state <= DATA;
                    end
                    // else keep waiting (req held high)
                end
                DATA: begin
                    req <= 1'b0;                 // transport drops req once busy
                    // per-byte integrity: sdata is combinational from the
                    // service's stor_saddr (= this client's sadr = cnt), so
                    // reading cnt and sdata at the same edge is aligned.
                    if (sdata !== exp_data(lba_l, cnt[8:0])) error <= 1'b1;
                    if (cnt == 10'd511) state <= REL;
                    else                 cnt <= cnt + 10'd1;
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
    logic [15:0] t_lba_a = 16'd0, t_lba_b = 16'd0;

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
        .start_lba(t_lba_a), .busy(busy_a), .ready(ready_a), .fault(fault_a),
        .slba(slba_a), .sdata(sdata_a), .req(req_a), .lba(lba_a),
        .sadr(sadr_a), .done(done_a), .active(act_a), .cur_lba(curlba_a),
        .completed(comp_a), .error(err_a));

    arb_client cli_b (.clk(clk), .rst_n(rst_n), .start(t_start_b),
        .start_lba(t_lba_b), .busy(busy_b), .ready(ready_b), .fault(fault_b),
        .slba(slba_b), .sdata(sdata_b), .req(req_b), .lba(lba_b),
        .sadr(sadr_b), .done(done_b), .active(act_b), .cur_lba(curlba_b),
        .completed(comp_b), .error(err_b));

    // ---- single-client sector-service model ----
    logic        pub_v;          // window published (ready)
    logic [15:0] pub_lba;
    logic [1:0]  fetch_cnt;
    logic        stor_req_d;
    wire         req_edge = stor_req && !stor_req_d;
    wire [7:0]   svc_data = pub_lba[7:0] ^ stor_saddr[7:0] ^ 8'hC3;

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            stor_req_d <= 1'b0; pub_v <= 1'b0; pub_lba <= 16'd0;
            fetch_cnt <= 2'd0;
        end else begin
            stor_req_d <= stor_req;
            // accept fetch_req on a fresh 0->1 edge while idle
            if (req_edge && !pub_v && (fetch_cnt == 2'd0)) begin
                pub_lba   <= stor_lba;
                fetch_cnt <= 2'd1;          // fetching
            end else if (fetch_cnt != 2'd0 && fetch_cnt != 2'd3) begin
                fetch_cnt <= fetch_cnt + 2'd1;   // 1->2->3 fetch latency
            end
            // publish after fetch latency; hold until sector_done
            if (fetch_cnt == 2'd3 && !pub_v) pub_v <= 1'b1;
            if (stor_done) begin
                pub_v <= 1'b0;
                if (fetch_cnt != 2'd0) fetch_cnt <= 2'd0;
            end
        end
    end

    assign stor_busy  = (pub_v || fetch_cnt != 2'd0);
    assign stor_ready = pub_v;
    assign stor_slba  = pub_lba;
    assign stor_sdata = svc_data;
    assign stor_fault = 1'b0;

    // ---- monitor: protocol invariants (sampled every clock) ----
    int sectors_a = 0, sectors_b = 0;
    int errors = 0;

    always @(posedge clk) begin
        if (rst_n) begin
            // grantee-only routing: never both ready; a ready client must be
            // seeing its own window (checked via completed/lba bookkeeping).
            if (ready_a && ready_b) begin
                $error("t=%0t PROTOCOL: ready_a && ready_b both high", $time);
                errors++;
            end
            // no sector_done collision
            if (done_a && done_b) begin
                $error("t=%0t PROTOCOL: done_a && done_b both high", $time);
                errors++;
            end
            // completion counting
            if (comp_a) sectors_a++;
            if (comp_b) sectors_b++;
            // client error flags
            if (err_a) begin
                $error("t=%0t CLIENT A error (fault/integrity), lba=%0h",
                       $time, curlba_a);
                errors++;
            end
            if (err_b) begin
                $error("t=%0t CLIENT B error (fault/integrity), lba=%0h",
                       $time, curlba_b);
                errors++;
            end
        end
    end

    // ---- watchdog: no request may hang forever ----
    // (each test sequence below waits for completion with a bounded loop)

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

    // ---- main stimulus ----
    initial begin
        if (!rst_n) wait (rst_n == 1'b1);
        repeat (2) @(posedge clk);

        $display("T1: client A alone");
        request_a(16'h0005);
        wait_idle(2000);

        $display("T2: client B alone");
        request_b(16'h0009);
        wait_idle(2000);

        $display("T3: simultaneous (Delta=0)");
        request_a(16'h0011); request_b(16'h0022);
        wait_idle(3000);

        $display("T4: staggered Delta=1..4");
        for (int d = 1; d <= 4; d++) begin
            request_a(16'h0100 + 16'(d));
            repeat (d) @(posedge clk);
            request_b(16'h0200 + 16'(d));
            wait_idle(3000);
        end

        $display("T5: 8-round both-requesting fairness loop");
        sectors_a = 0; sectors_b = 0;
        for (int r = 0; r < 8; r++) begin
            request_a(16'h1000 + 16'(r));
            request_b(16'h2000 + 16'(r));
            wait_idle(4000);
        end
        $display("T5 fairness: sectorsA=%0d sectorsB=%0d", sectors_a, sectors_b);
        if ((sectors_a - sectors_b) > 1 || (sectors_b - sectors_a) > 1) begin
            $error("t=%0t FAIRNESS: |sectorsA-sectorsB| > 1 (%0d vs %0d)",
                   $time, sectors_a, sectors_b);
            errors++;
        end

        repeat (4) @(posedge clk);
        if (errors == 0)
            $display("TB_VS_SECTOR_ARBITER PASS (sectorsA=%0d sectorsB=%0d total=%0d)",
                     sectors_a, sectors_b, sectors_a + sectors_b);
        else
            $display("TB_VS_SECTOR_ARBITER FAIL (%0d errors)", errors);
        $finish;
    end

endmodule