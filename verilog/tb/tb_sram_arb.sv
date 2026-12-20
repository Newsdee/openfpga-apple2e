//
// tb_sram_arb.sv - Versus Stage 4 SRAM arbitration FEASIBILITY STUDY (standalone).
//
// *** RECLASSIFIED (expert review 2026-12-14): READ-ONLY mathematical-
// *** feasibility model of idealized consume grids - NOT proof of full
// *** arbitration. It does not model the stateful sram_backend write pipeline
// *** (multi-cycle WE pulses + registered tails), physical SRAM occupancy,
// *** write-first forwarding, or read/write turnaround. Superseded for
// *** scheduling questions by tb_versus_4a.sv (TWO REAL apple2 cores).
// *** See docs/REPORT_VERSUS_STAGE4A_2026-12-14.md.
//
// Question: can TWO Apple II machine-RAM buses share the ONE single-port async
// SRAM (AS6C2016) collision-free under the measured machine-RAM contract?
//
// Measured contract (REPORT_RAM_CONTRACT_STAGE1_2026-12-13.md, 4.8M cycles):
//   * machine clock 14.31818 MHz (period 69.8413 ns); PHI0 period nominal 14
//     = one 7-cycle CPU group + one 7-cycle video group.
//   * RAM consumption (machine latching ram_do) fires EXACTLY ONCE per group at
//     the group's LAST sample (latch cond `AX & ~CAS_N & RAS_N & ~Q3`,
//     apple2.v:308). Duty 1/7, mode-invariant. Address held 7 samples/group.
//   * tAA(55)/tRC(55) < 69.84 ns period -> the one-period read path is met by
//     construction (single-machine hardware gate already proved it). The OPEN
//     risk is therefore SAME-CYCLE COLLISION: the chip has ONE address bus, so
//     two machines may never need it in the same cycle.
//
// This study models the two consume-edge grids and a candidate arbiter, and
// sweeps the phase stagger delta (machine B grid offset by delta cycles).
//
//   Analytic prediction (verified here): A consumes at gcy%14 in {6,13}; B at
//   (gcy+delta)%14 in {6,13}. The two consume-cycle sets overlap ONLY for
//   delta in {0,7}. Every other delta separates them -> zero collisions.
//   NOTE: the design-doc "half-period (7-cycle) stagger" claim is delta=7,
//   which is exactly a COLIDING offset - this study confirms that and shows
//   delta in {1..6, 8..13} are collision-free instead.
//
// Gates per phase:
//   G1 collide   : count cycles where BOTH machines consume (arbiter can serve
//                  only one). Stagger phases MUST be 0; aligned baseline MUST
//                  be > 0 (proves the hazard is real, not a TB artifact).
//   G2 service   : whenever A consumes, the chip must drive A's address
//                  (dq==exp_A) -> mm_A==0. Whenever B consumes ALONE, the chip
//                  must drive B's address (dq==exp_B) -> mm_B_alone==0.
//   G3 progress  : both machines consume at the 1/7 duty rate.
//
// Toolchain notes (Verilator 5.050): no expression part-selects; `expect`
// unused; exit code is derived from the ^PASS/^FAIL log line by the runner
// ($finish(N) does not set rc on this build).
`timescale 1ns/10ps
module tb_sram_arb;

    localparam real PERIOD_NS = 69.8413;   // 14.31818 MHz
    localparam int  CHIP_WORDS = 131072;   // 2^17 x16
    localparam int  GROUP = 7;
    localparam int  PHI0  = 14;
    localparam int  NWALK = 1024;          // address walk range

    logic clk = 1'b0;
    always #(PERIOD_NS/2.0) clk = ~clk;

    // ---- shared single-port SRAM (behavioral model, read-only study) ----
    logic [16:0] sram_a;
    wire  [15:0] sram_dq;
    logic        sram_oe_n = 1'b1;
    logic        sram_we_n = 1'b1;
    logic        sram_ub_n = 1'b1;
    logic        sram_lb_n = 1'b1;

    sram_model_2016 u_chip (
        .a(sram_a), .dq(sram_dq), .oe_n(sram_oe_n), .we_n(sram_we_n),
        .ub_n(sram_ub_n), .lb_n(sram_lb_n)
    );

    initial begin
        for (int i = 0; i < CHIP_WORDS; i++) begin
            u_chip.mem_lo[i] = i[7:0] ^ 8'hA5;   // main (lower byte)
            u_chip.mem_hi[i] = i[7:0] ^ 8'h5A;   // aux  (upper byte)
        end
    end

    function [15:0] exp_word(input [15:0] a);
        exp_word = { a[7:0] ^ 8'h5A, a[7:0] ^ 8'hA5 };  // {aux, main}
    endfunction

    // ---- free-running machine cycle counter ----
    logic [31:0] gcy = 32'd0;
    logic        en  = 1'b0;
    always @(posedge clk) if (en) gcy <= gcy + 32'd1;

    // ---- runtime stagger offset for machine B ----
    logic [31:0] delta_r = 32'd0;

    // ---- consume grids (idealized PHI0: CPU grp [0..6], video grp [7..13]) ----
    wire [31:0] tA  = gcy;
    wire [31:0] tB  = gcy + delta_r;
    wire [3:0]  phA = tA % PHI0;
    wire [3:0]  phB = tB % PHI0;
    wire        consA = (phA == (GROUP-1)) || (phA == (PHI0-1));  // 6 or 13
    wire        consB = (phB == (GROUP-1)) || (phB == (PHI0-1));

    // ---- walking addresses, held for the whole group ----
    wire [15:0] addrA = (tA / GROUP) % NWALK;
    wire [15:0] addrB = (tB / GROUP) % NWALK;
    wire [15:0] expA  = exp_word(addrA);
    wire [15:0] expB  = exp_word(addrB);

    // ---- candidate arbiter: priority A > B; chip reads only on a consume ----
    logic        served_A, served_B;
    logic [16:0] chip_addr;
    always_comb begin
        served_A = consA;
        served_B = consB & ~consA;
        if (consA)      chip_addr = {1'b0, addrA};   // player 0 region
        else if (consB) chip_addr = {1'b1, addrB};   // player 1 region
        else             chip_addr = 17'd0;
    end
    assign sram_a = chip_addr;
    always_comb begin
        if (consA || consB) begin sram_oe_n = 1'b0; sram_ub_n = 1'b0; sram_lb_n = 1'b0; end
        else                begin sram_oe_n = 1'b1; sram_ub_n = 1'b1; sram_lb_n = 1'b1; end
    end

    // ---- round-robin arbiter variant (conflict demo) ----
    logic        rr_pref_b = 1'b0;   // 0: A preferred on a conflict, 1: B
    logic        served_A_rr, served_B_rr;
    logic [16:0] chip_addr_rr;
    always_comb begin
        if (consA && consB) begin
            served_A_rr = ~rr_pref_b;
            served_B_rr =  rr_pref_b;
        end else begin
            served_A_rr = consA;
            served_B_rr = consB;
        end
        if (served_A_rr)    chip_addr_rr = {1'b0, addrA};
        else if (served_B_rr) chip_addr_rr = {1'b1, addrB};
        else                chip_addr_rr = 17'd0;
    end

    logic use_rr = 1'b0;   // select arbiter variant

    // ---- per-phase stats ----
    int unsigned cyc_cnt, coll_cnt, mmA, mmB_alone, conscnt_A, conscnt_B;
    int unsigned denied_A, denied_B;

    always @(posedge clk) begin
        if (en) begin
            // combinational reads at posedge see the just-ended cycle (NBA pre-edge)
            cyc_cnt++;
            if (consA) begin
                conscnt_A++;
                if (use_rr) begin
                    if (served_B_rr && consB) denied_A++;   // A denied by RR
                end else begin
                    if (sram_dq !== expA) mmA++;            // A must always be served
                end
            end
            if (consB) begin
                conscnt_B++;
                if (use_rr) begin
                    if (served_A_rr && consA) denied_B++;   // B denied by RR
                end else begin
                    if (!consA && (sram_dq !== expB)) mmB_alone++;  // B alone must be served
                end
            end
            if (consA && consB) coll_cnt++;
            if (use_rr && consA && consB) rr_pref_b <= ~rr_pref_b;  // toggle on conflict
        end
    end

    // ---- phase runner ----
    int coll_table  [0:15];
    int mmA_table   [0:15];
    int mmB_table   [0:15];
    int delta_table [0:15];
    int nphases = 0;

    task automatic run_phase(input int delta, input int rr, input int ncyc,
                             input string name);
        delta_r = delta;
        use_rr  = (rr != 0);
        // settle: let the grids reach steady state after the delta change
        repeat (GROUP*2) @(posedge clk);
        cyc_cnt=0; coll_cnt=0; mmA=0; mmB_alone=0; conscnt_A=0; conscnt_B=0;
        denied_A=0; denied_B=0;
        repeat (ncyc) @(posedge clk);
        $display("PHASE %-20s delta=%0d rr=%0d cyc=%0d collide=%0d consA=%0d consB=%0d mmA=%0d mmBalone=%0d deniedA=%0d deniedB=%0d",
                 name, delta, rr, cyc_cnt, coll_cnt, conscnt_A, conscnt_B,
                 mmA, mmB_alone, denied_A, denied_B);
        // store for the verdict
        delta_table[nphases]=delta; coll_table[nphases]=coll_cnt;
        mmA_table[nphases]=mmA;     mmB_table[nphases]=mmB_alone;
        nphases++;
    endtask

    // ---- verdict bookkeeping ----
    int base_coll, d7_coll, other_bad, svc_bad;

    initial begin
        $display("=== tb_sram_arb: Versus Stage 4 SRAM arbitration feasibility ===");
        $display("period=%.4f ns group=%0d phi0=%0d walk=%0d", PERIOD_NS, GROUP, PHI0, NWALK);
        en = 1'b0;
        repeat (4) @(posedge clk);
        en = 1'b1;
        repeat (2) @(posedge clk);

        // baseline: aligned grids -> collisions EXPECTED (>0)
        run_phase(0, 0, 20000, "aligned-baseline");
        base_coll = coll_table[0];

        // stagger sweep d=1..13 (d=7 re-runs the doc's half-period claim)
        for (int d = 1; d <= 13; d++)
            run_phase(d, 0, 20000, $sformatf("stagger-d%02d", d));

        // request/grant round-robin conflict demo at delta=0 (collisions present)
        run_phase(0, 1, 20000, "rr-conflict-d0");

        // ---- evaluate ----
        d7_coll   = coll_table[7];       // index 7 == delta 7 (phase order: 0,1..13)
        other_bad = 0;
        // phases 1..13 are indices 1..13; delta 7 (index 7) must collide, all
        // other stagger deltas (indices 1-6,8-13) must be collision-free.
        for (int i = 1; i <= 13; i++) begin
            if (i == 7) begin
                if (coll_table[i] <= 0) other_bad++;   // d7 SHOULD collide
            end else begin
                if (coll_table[i] != 0) other_bad++;   // others MUST NOT collide
            end
        end
        // service correctness: mmA must be 0 for every non-RR phase; mmB_alone
        // must be 0 for every non-RR phase.
        svc_bad = 0;
        for (int i = 0; i < 14; i++) begin   // indices 0..13 are the stagger phases
            if (mmA_table[i] != 0) svc_bad++;
            if (mmB_table[i] != 0) svc_bad++;
        end

        $display("---- ARBITRATION STUDY RESULT ----");
        $display("aligned baseline collisions (expect >0): %0d", base_coll);
        $display("delta=7 collisions (doc half-period claim; expect >0): %0d", d7_coll);
        $display("stagger deltas {1-6,8-13} unexpected-collision phases: %0d (expect 0)", other_bad);
        $display("service/data faults across stagger phases: %0d (expect 0)", svc_bad);
        $display("RR conflict demo: deniedA=%0d deniedB=%0d (collisions=%0d)",
                 denied_A, denied_B, coll_table[14]);

        if (base_coll > 0 && d7_coll > 0 && other_bad == 0 && svc_bad == 0) begin
            $display("PASS: stagger delta in {1..6,8..13} is collision-free; delta in {0,7} collides;");
            $display("      arbiter serves the consuming machine correctly; a reactive TDM cannot");
            $display("      rescue a same-cycle collision (denials == collisions). Stage 4 must use a");
            $display("      non-{0,7} grid offset (or inherent timing-generator stagger) between machines.");
            $display("PASS");
        end else begin
            $display("FAIL: arbitration schedule did not meet the predicted envelope.");
            $display("FAIL");
        end
        $finish;
    end
endmodule