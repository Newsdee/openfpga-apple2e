//
// tb_versus_startup.sv - functional verification of versus_startup + the
// sram_owner_wrapper physical ownership mux (Stage 4C Track 2b; an expert
// pre-Quartus gate).
//
// LIGHTWEIGHT: no apple2 machines - versus_startup / sram_owner_wrapper are pure
// SRAM pin control, so the chip (sram_model_2016) is the only load. The scheduler
// side of the wrapper is tied to its idle levels (OE#/WE#/lanes high, dq_oe low)
// because this TB exercises the STARTUP owner only.
//
// Clock: machine domain 14.31818 MHz (PM_HALF 34.9207 ns -> 69.8414 ns period),
// matching the SRAM timing budget (tWP 45 / tAA 55 ns) and the 4b1 TB.
//
// Observation-based: the TB captures the su_* write transactions (su_we_n low
// cycles) and control signals rather than reading SRAM back hierarchically.
// Phase-based classify (finding 1): pat_w CAN be zero (addr==mask), so data
// alone cannot tell a pattern write from a clear. The DUT asserts OE#-low
// reads ONLY in the verify phase, so writes BEFORE the first observed read are
// PATTERN (diag=1) and writes AFTER are CLEAR. Per-(phase,region) expected-
// address counters prove sequential 0..FFFF coverage.
//
// Fault injection (finding 1): inj_* regs corrupt the CHIP pins (address bits
// a8/a15/a16 stuck-at-0, lane enables ub/lb stuck-at-1) and the DUT's read
// data (dq flips bit15); each scenario requires the pattern verify to FAIL
// closed (fail=1, CPUs held, no handoff).
//
// Scenarios:
//   S1 clear+stagger+handoff (diag=0, locked=1): 131,072 zero writes (both
//      regions, both lanes, sequential), S_RUN reached (cpu_hold->0, clear_done=1,
//      fail=0), ce stagger exactly DELTA and one-time, su_own falls before ce_a.
//   S2 watchdog fail-closed (locked=0): never locks -> watchdog fires -> fail=1,
//      cpu_hold stays 1, clear_done=0, su_own stays 1 (no handoff), no S_RUN.
//   S3 pattern test (diag=1, locked=1): pattern writes carry pat_w, verify passes
//      (fail stays 0), clear still completes, S_RUN reached.
//   S4 re-entry: cold_reset re-asserted after S_RUN -> full re-run (re-clear +
//      re-stagger), proving step 11 (clear on every cold config / re-entry).
//
`timescale 1ns/1ps
module tb_versus_startup;

    localparam real    PM_HALF   = 34.9207;    // 14.31818 MHz half-period (ns)
    localparam integer DELTA     = 4;          // production CE stagger
    localparam integer WD_LIMIT  = 2000000;    // production watchdog (~140 ms @ 14.318 MHz)
    localparam integer NORM_TO   = 1500000;    // normal-scenario timeout (cycles)
    localparam integer WD_TO     = 2600000;    // watchdog-scenario timeout

    // ------------------------------------------------------------------
    // clock
    // ------------------------------------------------------------------
    reg clk = 1'b0;
    initial begin forever #(PM_HALF) clk = ~clk; end

    integer cyc = 0;
    always @(posedge clk) cyc <= cyc + 1;

    // ------------------------------------------------------------------
    // DUT stimulus
    // ------------------------------------------------------------------
    reg        cold_reset = 1'b1;
    reg        locked     = 1'b0;
    reg        diag       = 1'b0;

    // fault injection (finding 1): corrupt the CHIP pins + the DUT read data
    reg        inj_en  = 1'b0;   // master enable
    reg        inj_a8  = 1'b0;   // chip a[8]  stuck-at-0
    reg        inj_a15 = 1'b0;   // chip a[15] stuck-at-0
    reg        inj_a16 = 1'b0;   // chip a[16] (region) stuck-at-0 -> aliasing
    reg        inj_ub  = 1'b0;   // chip ub_n stuck-at-1 (upper lane dead)
    reg        inj_lb  = 1'b0;   // chip lb_n stuck-at-1 (lower lane dead)
    reg        inj_dq  = 1'b0;   // flip DUT read-data bit15 (data fault)

    // ------------------------------------------------------------------
    // DUT <-> wrapper <-> chip wires
    // ------------------------------------------------------------------
    wire [16:0] su_a;
    wire        su_oe_n, su_we_n, su_ub_n, su_lb_n, su_dq_oe, su_own;
    wire [15:0] su_dq_out;
    wire [15:0] su_dq_bus;      // wrapper output (= physical sram_dq)
    wire [15:0] su_dq_in_dut;   // (optionally corrupted) read data to the DUT
    wire        clear_done, fail, cpu_hold, ce_a, ce_b;

    wire [16:0] sram_a;
    wire [15:0] sram_dq;
    wire        sram_oe_n, sram_we_n, sram_ub_n, sram_lb_n;

    // fault-injected chip pins + DUT read data (finding 1)
    wire [16:0] chip_a    = { sram_a[16] & ~(inj_en & inj_a16),
                              sram_a[15] & ~(inj_en & inj_a15),
                              sram_a[14:9],
                              sram_a[8]  & ~(inj_en & inj_a8),
                              sram_a[7:0] };
    wire        chip_ub_n = sram_ub_n | (inj_en & inj_ub);   // stuck-at-1
    wire        chip_lb_n = sram_lb_n | (inj_en & inj_lb);   // stuck-at-1
    assign su_dq_in_dut = (inj_en & inj_dq) ? (su_dq_bus ^ 16'h8000) : su_dq_bus;

    // scheduler side tied to idle (startup-only test)
    wire [16:0] sch_a    = 17'd0;
    wire        sch_oe_n = 1'b1;
    wire        sch_we_n = 1'b1;
    wire        sch_ub_n = 1'b1;
    wire        sch_lb_n = 1'b1;
    wire [15:0] sch_dq_out = 16'd0;
    wire        sch_dq_oe  = 1'b0;
    wire [15:0] sch_dq_in;

    versus_startup #(
        .DELTA(DELTA), .SETTLE_CYCLES(1024), .WD_LIMIT(WD_LIMIT)
    ) u_su (
        .clk(clk), .cold_reset(cold_reset), .locked(locked), .diag_pattern(diag),
        .su_a(su_a), .su_oe_n(su_oe_n), .su_we_n(su_we_n),
        .su_ub_n(su_ub_n), .su_lb_n(su_lb_n),
        .su_dq_out(su_dq_out), .su_dq_oe(su_dq_oe), .su_dq_in(su_dq_in_dut),
        .su_own(su_own), .clear_done(clear_done), .fail(fail),
        .cpu_hold(cpu_hold), .ce_a(ce_a), .ce_b(ce_b)
    );

    sram_owner_wrapper u_wrap (
        .sram_a(sram_a), .sram_dq(sram_dq),
        .sram_oe_n(sram_oe_n), .sram_we_n(sram_we_n),
        .sram_ub_n(sram_ub_n), .sram_lb_n(sram_lb_n),
        .su_own(su_own),
        .su_a(su_a), .su_oe_n(su_oe_n), .su_we_n(su_we_n),
        .su_ub_n(su_ub_n), .su_lb_n(su_lb_n),
        .su_dq_out(su_dq_out), .su_dq_oe(su_dq_oe), .su_dq_in(su_dq_bus),
        .sch_a(sch_a), .sch_oe_n(sch_oe_n), .sch_we_n(sch_we_n),
        .sch_ub_n(sch_ub_n), .sch_lb_n(sch_lb_n),
        .sch_dq_out(sch_dq_out), .sch_dq_oe(sch_dq_oe), .sch_dq_in(sch_dq_in)
    );

    sram_model_2016 u_chip (
        .a(chip_a), .dq(sram_dq), .oe_n(sram_oe_n), .we_n(sram_we_n),
        .ub_n(chip_ub_n), .lb_n(chip_lb_n)
    );

    // ------------------------------------------------------------------
    // pattern expectation (mirrors versus_startup's pat_w)
    // ------------------------------------------------------------------
    function [15:0] pat_w;
        input [15:0] a;
        input        r;
        begin
            pat_w = r ? (a ^ 16'h5AA5) : (a ^ 16'hA55A);   // mirrors RTL (finding 1)
        end
    endfunction

    // ------------------------------------------------------------------
    // observation (negedge = stable mid-cycle values of registered DUT outputs)
    // ------------------------------------------------------------------
    integer clr_wr0, clr_wr1;        // clear writes per region
    integer pat_wr0, pat_wr1;        // pattern writes per region
    reg [15:0] clr_exp0, clr_exp1;   // expected next clear address per region
    reg [15:0] pat_exp0, pat_exp1;   // expected next pattern address per region
    integer err_seq, err_data, err_lane, err_pat;
    reg   seen_read;                 // 1 once a verify read is observed (phase marker, finding 1)
    integer ce_a_rise, ce_b_rise;    // cyc of ce rising edges (-1 = not yet)
    reg   ce_a_prev, ce_b_prev;
    integer su_own_fall;             // cyc su_own fell (-1 = not yet)
    reg   su_own_prev;
    integer ce_a_at_handoff;         // cyc of first ce_a rise (stagger start)

    task clear_monitors;
        begin
            clr_wr0 = 0; clr_wr1 = 0; pat_wr0 = 0; pat_wr1 = 0;
            clr_exp0 = 0; clr_exp1 = 0; pat_exp0 = 0; pat_exp1 = 0;
            err_seq = 0; err_data = 0; err_lane = 0; err_pat = 0;
            seen_read = 1'b0;
            inj_en = 1'b0; inj_a8 = 1'b0; inj_a15 = 1'b0; inj_a16 = 1'b0;
            inj_ub = 1'b0; inj_lb = 1'b0; inj_dq = 1'b0;
            ce_a_rise = -1; ce_b_rise = -1; su_own_fall = -1;
            // seed edge-detector history with the LIVE DUT levels: clearing
            // prev to 0 while ce_a/ce_b are still 1 (the previous scenario ended
            // at S_RUN) would fake a 0->1 rise on the next sample and the
            // ce_a_rise<0 guard would then block the REAL stagger. Tracking the
            // actual levels makes the detectors race-free across scenarios.
            ce_a_prev = ce_a; ce_b_prev = ce_b; su_own_prev = su_own;
        end
    endtask

    always @(negedge clk) begin
        // ---- verify-phase marker: the DUT asserts OE#-low reads ONLY in the
        // verify phase, so the first observed read separates pattern from clear
        // writes (finding 1: data alone cannot, since pat_w can be zero when
        // addr==mask). ----
        if (su_oe_n === 1'b0 && su_we_n === 1'b1) seen_read = 1'b1;
        // ---- write capture (su_we_n low = write-phase cycle) ----
        if (su_we_n === 1'b0) begin
            if (diag === 1'b1 && seen_read === 1'b0) begin
                // PATTERN write: data must equal pat_w(addr, region)
                if (su_a[16] === 1'b0) begin
                    if (su_dq_out !== pat_w(su_a[15:0], 1'b0)) err_pat = err_pat + 1;
                    if (su_a[15:0] !== pat_exp0) err_seq = err_seq + 1;
                    pat_exp0 = pat_exp0 + 16'd1;
                    pat_wr0  = pat_wr0 + 1;
                end else begin
                    if (su_dq_out !== pat_w(su_a[15:0], 1'b1)) err_pat = err_pat + 1;
                    if (su_a[15:0] !== pat_exp1) err_seq = err_seq + 1;
                    pat_exp1 = pat_exp1 + 16'd1;
                    pat_wr1  = pat_wr1 + 1;
                end
                if (su_ub_n !== 1'b0 || su_lb_n !== 1'b0) err_lane = err_lane + 1;
            end else begin
                // CLEAR write: data 0, both lanes low, sequential address
                if (su_dq_out !== 16'd0) err_data = err_data + 1;
                if (su_a[16] === 1'b0) begin
                    if (su_a[15:0] !== clr_exp0) err_seq = err_seq + 1;
                    clr_exp0 = clr_exp0 + 16'd1;
                    clr_wr0  = clr_wr0 + 1;
                end else begin
                    if (su_a[15:0] !== clr_exp1) err_seq = err_seq + 1;
                    clr_exp1 = clr_exp1 + 16'd1;
                    clr_wr1  = clr_wr1 + 1;
                end
                if (su_ub_n !== 1'b0 || su_lb_n !== 1'b0) err_lane = err_lane + 1;
            end
        end
        // ---- ce stagger edges ----
        if (ce_a === 1'b1 && ce_a_prev === 1'b0 && ce_a_rise < 0) ce_a_rise = cyc;
        if (ce_b === 1'b1 && ce_b_prev === 1'b0 && ce_b_rise < 0) ce_b_rise = cyc;
        ce_a_prev = ce_a; ce_b_prev = ce_b;
        // ---- ownership handoff ----
        if (su_own === 1'b0 && su_own_prev === 1'b1 && su_own_fall < 0) su_own_fall = cyc;
        su_own_prev = su_own;
    end

    // ------------------------------------------------------------------
    // helpers
    // ------------------------------------------------------------------
    integer k;
    task cold_pulse;
        begin
            cold_reset = 1'b1;
            repeat (4) @(negedge clk);
            cold_reset = 1'b0;
            @(negedge clk);
        end
    endtask

    // wait for S_RUN (cpu_hold low) or fail, bounded
    task wait_done;
        input integer timeout;
        begin
            k = 0;
            while (cpu_hold !== 1'b0 && fail !== 1'b1 && k < timeout) begin
                @(negedge clk); k = k + 1;
            end
        end
    endtask

    integer npass = 0, nfail = 0;
    task chk;
        input cond;
        input [8*96-1:0] msg;
        begin
            if (cond) begin npass = npass + 1; $display("PASS %0s", msg); end
            else      begin nfail = nfail + 1; $display("FAIL %0s", msg); end
        end
    endtask

    // ------------------------------------------------------------------
    // main
    // ------------------------------------------------------------------
    integer stag_delta;
    initial begin
        $display("=== tb_versus_startup: DELTA=%0d WD_LIMIT=%0d ===", DELTA, WD_LIMIT);

        // ================= S1: clear + stagger + handoff (diag=0) =================
        locked = 1'b1; diag = 1'b0;
        clear_monitors;
        cold_pulse;
        wait_done(NORM_TO);
        $display("## S1 clear/stagger/handoff: cpu_hold=%0b clear_done=%0b fail=%0b su_own=%0b",
                 cpu_hold, clear_done, fail, su_own);
        $display("## S1 writes: clr0=%0d clr1=%0d pat0=%0d pat1=%0d err_seq=%0d err_data=%0d err_lane=%0d",
                 clr_wr0, clr_wr1, pat_wr0, pat_wr1, err_seq, err_data, err_lane);
        $display("## S1 stagger: ce_a_rise=%0d ce_b_rise=%0d su_own_fall=%0d",
                 ce_a_rise, ce_b_rise, su_own_fall);
        chk(cpu_hold === 1'b0, "S1 reached S_RUN (cpu_hold released)");
        chk(clear_done === 1'b1, "S1 clear_done asserted");
        chk(fail === 1'b0, "S1 no fail");
        chk(clr_wr0 == 65536 && clr_wr1 == 65536, "S1 clear = 65536 writes/region (131072 total)");
        chk(pat_wr0 == 0 && pat_wr1 == 0, "S1 diag=0 -> no pattern writes");
        chk(err_seq == 0, "S1 clear addresses sequential 0..FFFF per region");
        chk(err_lane == 0, "S1 clear writes both byte lanes");
        chk(err_data == 0, "S1 clear data == 0 (phase-classified)");
        chk(su_own === 1'b0, "S1 ownership handed to scheduler");
        stag_delta = ce_b_rise - ce_a_rise;
        chk(ce_a_rise >= 0 && ce_b_rise >= 0 && stag_delta == DELTA,
            "S1 ce stagger exactly DELTA cycles");
        chk(su_own_fall >= 0 && ce_a_rise >= 0 && su_own_fall < ce_a_rise,
            "S1 su_own falls before ce_a rise (contention-free handoff)");

        // ================= S2: watchdog fail-closed (locked=0) =================
        locked = 1'b0; diag = 1'b0;
        clear_monitors;
        cold_pulse;
        wait_done(WD_TO);
        $display("## S2 watchdog: fail=%0b cpu_hold=%0b clear_done=%0b su_own=%0b cyc=%0d",
                 fail, cpu_hold, clear_done, su_own, cyc);
        chk(fail === 1'b1, "S2 watchdog fired -> fail=1");
        chk(cpu_hold === 1'b1, "S2 fail-closed: CPUs stay held");
        chk(clear_done === 1'b0, "S2 no handoff (clear_done=0)");
        chk(su_own === 1'b1, "S2 startup keeps ownership (scheduler never takes unverified RAM)");
        chk(clr_wr0 == 0 && clr_wr1 == 0, "S2 never locked -> no clear writes");

        // ================= S3: pattern test (diag=1) =================
        locked = 1'b1; diag = 1'b1;
        clear_monitors;
        cold_pulse;
        wait_done(NORM_TO);
        $display("## S3 pattern: fail=%0b cpu_hold=%0b pat0=%0d pat1=%0d clr0=%0d clr1=%0d err_pat=%0d err_seq=%0d",
                 fail, cpu_hold, pat_wr0, pat_wr1, clr_wr0, clr_wr1, err_pat, err_seq);
        chk(fail === 1'b0, "S3 pattern verify passed on good chip (fail=0)");
        chk(pat_wr0 == 65536 && pat_wr1 == 65536, "S3 pattern = 65536 writes/region");
        chk(err_pat == 0, "S3 pattern data == pat_w(addr,region)");
        chk(clr_wr0 == 65536 && clr_wr1 == 65536, "S3 zero-clear still ran (both regions)");
        chk(cpu_hold === 1'b0, "S3 reached S_RUN");
        chk(err_seq == 0 && err_lane == 0, "S3 sequential + lane checks clean");

        // ================= S4: re-entry (cold_reset re-assert after S_RUN) ====
        // (continue from S3's S_RUN state; re-assert cold_reset)
        clear_monitors;
        cold_reset = 1'b1;
        repeat (4) @(negedge clk);
        cold_reset = 1'b0;
        // mid re-clear: check writes resume, then wait for completion
        repeat (2000) @(negedge clk);
        $display("## S4 re-entry: mid-rerun clr0=%0d clr1=%0d (should be progressing)", clr_wr0, clr_wr1);
        chk(clr_wr0 + clr_wr1 > 0 || pat_wr0 + pat_wr1 > 0, "S4 re-entry re-runs the clear/pattern");
        wait_done(NORM_TO);
        $display("## S4 re-entry done: fail=%0b cpu_hold=%0b ce_a_rise=%0d ce_b_rise=%0d",
                 fail, cpu_hold, ce_a_rise, ce_b_rise);
        chk(fail === 1'b0, "S4 re-entry completes clean");
        chk(cpu_hold === 1'b0, "S4 re-entry reaches S_RUN");
        chk(ce_a_rise >= 0 && ce_b_rise >= 0 && (ce_b_rise - ce_a_rise) == DELTA,
            "S4 re-entry re-establishes the one-time stagger");

        // ================= S5-S10: fault injection (finding 1) =============
        // Each fault corrupts a chip pin or the DUT read data; the pattern
        // verify (diag=1) MUST fail closed: fail=1, CPUs held, no handoff.
        // S5: a[8] stuck-at-0 (aliasing across 0x100 pages)
        locked = 1'b1; diag = 1'b1; clear_monitors;
        inj_en = 1'b1; inj_a8 = 1'b1;
        cold_pulse; wait_done(NORM_TO);
        $display("## S5 inj_a8: fail=%0b cpu_hold=%0b clear_done=%0b pat0=%0d", fail, cpu_hold, clear_done, pat_wr0);
        chk(fail === 1'b1, "S5 a[8] stuck fault detected -> fail=1");
        chk(cpu_hold === 1'b1 && clear_done === 1'b0, "S5 fail-closed: CPUs held, no handoff");

        // S6: a[15] stuck-at-0 (aliasing across the 0x8000 half)
        locked = 1'b1; diag = 1'b1; clear_monitors;
        inj_en = 1'b1; inj_a15 = 1'b1;
        cold_pulse; wait_done(NORM_TO);
        $display("## S6 inj_a15: fail=%0b cpu_hold=%0b clear_done=%0b", fail, cpu_hold, clear_done);
        chk(fail === 1'b1, "S6 a[15] stuck fault detected -> fail=1");
        chk(cpu_hold === 1'b1 && clear_done === 1'b0, "S6 fail-closed");

        // S7: a[16] (region) stuck-at-0 -> A16 aliasing (region 1 lands in region 0)
        locked = 1'b1; diag = 1'b1; clear_monitors;
        inj_en = 1'b1; inj_a16 = 1'b1;
        cold_pulse; wait_done(NORM_TO);
        $display("## S7 inj_a16: fail=%0b cpu_hold=%0b clear_done=%0b", fail, cpu_hold, clear_done);
        chk(fail === 1'b1, "S7 a[16] aliasing fault detected -> fail=1");
        chk(cpu_hold === 1'b1 && clear_done === 1'b0, "S7 fail-closed");

        // S8: ub_n stuck-at-1 (upper byte lane dead)
        locked = 1'b1; diag = 1'b1; clear_monitors;
        inj_en = 1'b1; inj_ub = 1'b1;
        cold_pulse; wait_done(NORM_TO);
        $display("## S8 inj_ub: fail=%0b cpu_hold=%0b clear_done=%0b", fail, cpu_hold, clear_done);
        chk(fail === 1'b1, "S8 upper-lane-stuck fault detected -> fail=1");
        chk(cpu_hold === 1'b1 && clear_done === 1'b0, "S8 fail-closed");

        // S9: lb_n stuck-at-1 (lower byte lane dead)
        locked = 1'b1; diag = 1'b1; clear_monitors;
        inj_en = 1'b1; inj_lb = 1'b1;
        cold_pulse; wait_done(NORM_TO);
        $display("## S9 inj_lb: fail=%0b cpu_hold=%0b clear_done=%0b", fail, cpu_hold, clear_done);
        chk(fail === 1'b1, "S9 lower-lane-stuck fault detected -> fail=1");
        chk(cpu_hold === 1'b1 && clear_done === 1'b0, "S9 fail-closed");

        // S10: read-data fault (flip bit15 of the data the DUT verifies)
        locked = 1'b1; diag = 1'b1; clear_monitors;
        inj_en = 1'b1; inj_dq = 1'b1;
        cold_pulse; wait_done(NORM_TO);
        $display("## S10 inj_dq: fail=%0b cpu_hold=%0b clear_done=%0b", fail, cpu_hold, clear_done);
        chk(fail === 1'b1, "S10 data fault detected -> fail=1");
        chk(cpu_hold === 1'b1 && clear_done === 1'b0, "S10 fail-closed");

        // ================= summary =================
        $display("=== tb_versus_startup SUMMARY: PASS=%0d FAIL=%0d ===", npass, nfail);
        if (nfail == 0) $display("TB_VERSUS_STARTUP PASS");
        else            $display("TB_VERSUS_STARTUP FAIL");
        $finish;
    end

endmodule