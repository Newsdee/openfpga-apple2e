//
// tb_versus_4b1_ctl.sv - VERSUS Stage 4B.1 P2 controlled-stimulus harness
// (expert Q1/Q2 verdict 2026-12-15). TWO real timing_generator instances
// provide realistic ss word5 consume timing; synthetic machine-facing
// we/addr/di/aux drive the shared sram_scheduler DIRECTLY (no apple2 instance,
// no pinned-machine edit). The existing dual-machine differential
// (tb_versus_4b1.sv) is preserved separately and is NOT replaced.
//
// Topology (expert Q2):
//   * ss_addr held at 5, ss_wren=0; each timing_generator's ss_rdata feeds the
//     scheduler's a_ss5 / b_ss5 directly. machine_ce = the one-time CE stagger
//     (ceA immediate, ceB at +DELTA). No ss_addr diversion happens here, so
//     ce_A/ce_B are NOT gated (the 4B.1 P1-2 diversion gate is unnecessary).
//   * timing_generator mode inputs tied low: the HAL equations are
//     mode-independent (the scheduler's pred_state replicates them without any
//     mode term), so the consume pattern free-runs; only the unused video
//     outputs would differ by mode.
//   * WE is RISING-EDGE detected (a_push = a_we & ~a_we_d): stimulus uses
//     SEPARATED pulses (wpulse), never a permanently asserted level.
//   * Writes are captured on the we rise and committed in safe3 windows -
//     independent of consume timing. Reads are timing-driven
//     (rd_grant = consa). Directed forwarding tests use stress_delay>0 to HOLD
//     writes pending + hold a_addr to the target + sample a_do on rd_grant
//     cycles; capacity tests use continuous streams. stress_delay is driven by
//     the TB reg stress_drv (NOT a hierarchical force - the toolchain notes
//     warn hierarchical refs can freeze under --binary --timing).
//
// Tests (this first pass validates the risky wiring + coordination):
//   FWD  same-address newest-match forwarding (+ dbg_fw proof)
//   FULL intentional full-boundary: push at full -> reject + overflow (P3 RED)
//   CAP  continuous dual-machine capacity: eligible windows, sustained
//        throughput, max pending starvation (cwait_max), fairness (A/B phys),
//        occupancy high-water (dbg_pend), across horizontal extensions
//   (LANE / WRAP / PRIO extend this harness after the first validation.)
//
// Reporting follows the 4B.1 Fix-1 conventions: explicit PASS/FAIL banners,
// exit 0 + no FAIL required, persistent depth/delta/cycle-named logs.
//
// Toolchain (5.050): no expression part-selects; sized literals; longint for
// large counters.
`timescale 1ns/1ps
module tb_versus_4b1_ctl #(
    parameter integer FIFO_DEPTH = 8   // P4 depth sweep is a COMPILE-time
);                                     // override: verilator -GFIFO_DEPTH=<2|4|8>

    localparam real PM_HALF = 34.9207;   // 14.31818 MHz half-period (ns)

    // ---- machine clock ----
    reg clk_mach = 1'b0;
    initial begin
        #4000;
        forever #(PM_HALF) clk_mach = ~clk_mach;
    end

    // ---- reset (simple; no machine / no reboot_ctl needed here) ----
    reg machine_reset_base = 1'b1;
    initial begin
        machine_reset_base = 1'b1;
        repeat (8) @(posedge clk_mach);
        machine_reset_base = 1'b0;
    end

    // ---- plusargs / config ----
    integer cfg_delta  = 4;        // one-time CE stagger (+DELTA=3 alternative)
    integer cfg_cyc    = 200000;   // capacity window length (+CYCLES)
    integer cfg_stress = 0;        // +STRESS=<n> initial stress_delay
    reg     cfg_fwd = 1'b1, cfg_lane = 1'b1, cfg_full = 1'b1;
    reg     cfg_wrap = 1'b1, cfg_prio = 1'b1, cfg_cap = 1'b1;
    reg     cfg_fullpop = 1'b1;   // P3 GREEN: push+pop-at-full acceptance

    initial begin
        if ($value$plusargs("DELTA=%d",  cfg_delta))  ;
        if ($value$plusargs("CYCLES=%d", cfg_cyc))    ;
        if ($value$plusargs("STRESS=%d", cfg_stress)) ;
        if ($test$plusargs("NOFWD"))  cfg_fwd  = 1'b0;
        if ($test$plusargs("NOLANE")) cfg_lane = 1'b0;
        if ($test$plusargs("NOFULL")) cfg_full = 1'b0;
        if ($test$plusargs("NOFULLPOP")) cfg_fullpop = 1'b0;
        if ($test$plusargs("NOWRAP")) cfg_wrap = 1'b0;
        if ($test$plusargs("NOPRIO")) cfg_prio = 1'b0;
        if ($test$plusargs("NOCAP"))  cfg_cap  = 1'b0;
        if ($test$plusargs("CAPONLY")) begin
            cfg_fwd = 1'b0; cfg_lane = 1'b0; cfg_full = 1'b0;
            cfg_wrap = 1'b0; cfg_prio = 1'b0; cfg_fullpop = 1'b0;
        end
    end

    // ---- machine_ce one-time startup stagger (replicated from 4B.1) ----
    reg [31:0] ce_cnt = 32'd0;
    reg        ceA_r = 1'b0, ceB_r = 1'b0, ce_done = 1'b0;
    always @(posedge clk_mach or posedge machine_reset_base) begin
        if (machine_reset_base) begin
            ce_cnt <= 32'd0; ceA_r <= 1'b0; ceB_r <= 1'b0; ce_done <= 1'b0;
        end else if (!ce_done) begin
            ceA_r <= 1'b1;                                   // A: immediately
            ceB_r <= (ce_cnt >= cfg_delta[31:0]);            // B: +delta
            if (ce_cnt >= cfg_delta[31:0]) ce_done <= 1'b1;
            ce_cnt <= ce_cnt + 32'd1;
        end
    end
    wire ce_A = ceA_r;
    wire ce_B = ceB_r;

    // ---- ss observation held at word5 (expert Q1) ----
    wire [9:0]  ss_addr  = 10'd5;
    wire [63:0] ss_wdata = 64'd0;
    wire        ss_wren  = 1'b0;

    // ---- TWO real timing generators (reuse; never author a replacement) ----
    wire [63:0] ss_rdata_a, ss_rdata_b;
    timing_generator tg_a (
        .CLK_14M(clk_mach), .PALMODE(1'b0), .TEXT_MODE(1'b0), .PAGE2(1'b0),
        .HIRES_MODE(1'b0), .MIXED_MODE(1'b0), .COL80(1'b0), .STORE80(1'b0),
        .DHIRES_MODE(1'b0), .VID7(1'b0),
        .ss_addr(ss_addr), .ss_wdata(ss_wdata), .ss_wren(ss_wren),
        .machine_ce(ce_A), .ss_rdata(ss_rdata_a),
        .VID7M(), .Q3(), .RAS_N(), .CAS_N(), .AX(), .PHI0(),
        .PHI0_EN_R(), .PHI0_EN_F(), .COLOR_REF(), .VIDEO_ADDRESS(),
        .SEGA(), .SEGB(), .SEGC(), .GR1(), .GR2(), .HBLANK(), .VBLANK(),
        .WNDW_N(), .LDPS_N()
    );
    timing_generator tg_b (
        .CLK_14M(clk_mach), .PALMODE(1'b0), .TEXT_MODE(1'b0), .PAGE2(1'b0),
        .HIRES_MODE(1'b0), .MIXED_MODE(1'b0), .COL80(1'b0), .STORE80(1'b0),
        .DHIRES_MODE(1'b0), .VID7(1'b0),
        .ss_addr(ss_addr), .ss_wdata(ss_wdata), .ss_wren(ss_wren),
        .machine_ce(ce_B), .ss_rdata(ss_rdata_b),
        .VID7M(), .Q3(), .RAS_N(), .CAS_N(), .AX(), .PHI0(),
        .PHI0_EN_R(), .PHI0_EN_F(), .COLOR_REF(), .VIDEO_ADDRESS(),
        .SEGA(), .SEGB(), .SEGC(), .GR1(), .GR2(), .HBLANK(), .VBLANK(),
        .WNDW_N(), .LDPS_N()
    );

    // ---- synthetic machine-facing signals (driven directly) ----
    reg         a_we = 1'b0, b_we = 1'b0;
    reg [17:0]  a_addr = 18'd0, b_addr = 18'd0;
    reg [7:0]   a_di = 8'd0, b_di = 8'd0;
    reg         a_aux = 1'b0, b_aux = 1'b0;
    // TB-driven stress_delay (tests override; production = 0). NOT a
    // hierarchical force - see header.
    reg [7:0]   stress_drv = 8'd0;

    // ---- scheduler under test ----
    wire [15:0] sched_do_a, sched_do_b;
    wire [16:0] sram_a;
    wire [15:0] sram_dq;
    wire [15:0] dq_in, dq_out;   // scheduler split DQ (Stage 4C Track 1a)
    wire        dq_oe;
    wire        sram_oe_n, sram_we_n, sram_ub_n, sram_lb_n;
    wire        pred_cons_a, pred_cons_b, rd_grant_a, rd_grant_b;
    wire        dq_drive_o, win_valid_o, win_owner_o;
    wire [31:0] dbg_logical_a, dbg_logical_b, dbg_phys_a, dbg_phys_b;
    wire [31:0] dbg_overflow, dbg_conflict, dbg_cwait_max, dbg_fw;
    wire [31:0] dbg_pend_a, dbg_pend_b;
    wire [15:0] dbg_commit_addr;
    sram_scheduler #(.FIFO_DEPTH(FIFO_DEPTH)) u_sched (
        .clk(clk_mach), .ce_a(ce_A), .ce_b(ce_B),
        .a_we(a_we), .a_addr(a_addr), .a_di(a_di), .a_aux(a_aux),
        .a_ss5(ss_rdata_a), .a_do(sched_do_a),
        .b_we(b_we), .b_addr(b_addr), .b_di(b_di), .b_aux(b_aux),
        .b_ss5(ss_rdata_b), .b_do(sched_do_b),
        .stress_delay(stress_drv),
        .sram_a(sram_a), .dq_in(dq_in), .dq_out(dq_out), .dq_oe(dq_oe), .sram_oe_n(sram_oe_n),
        .sram_we_n(sram_we_n), .sram_ub_n(sram_ub_n), .sram_lb_n(sram_lb_n),
        .pred_cons_a(pred_cons_a), .pred_cons_b(pred_cons_b),
        .rd_grant_a(rd_grant_a), .rd_grant_b(rd_grant_b),
        .dq_drive_o(dq_drive_o), .win_valid_o(win_valid_o),
        .win_owner_o(win_owner_o),
        .dbg_logical_a(dbg_logical_a), .dbg_logical_b(dbg_logical_b),
        .dbg_phys_a(dbg_phys_a), .dbg_phys_b(dbg_phys_b),
        .dbg_overflow(dbg_overflow), .dbg_conflict(dbg_conflict),
        .dbg_cwait_max(dbg_cwait_max), .dbg_fw(dbg_fw),
        .dbg_pend_a(dbg_pend_a), .dbg_pend_b(dbg_pend_b),
        .dbg_commit_addr(dbg_commit_addr)
    );

    // ---- chip model (lane-gated AS6C2016); sram_dq is shared inout ----
    sram_model_2016 u_chip (
        .a(sram_a), .dq(sram_dq), .oe_n(sram_oe_n), .we_n(sram_we_n),
        .ub_n(sram_ub_n), .lb_n(sram_lb_n)
    );

    // Physical DQ tri-state bridge (prototype of the Stage 4C ownership wrapper):
    // ONE physical assign to the inout net -- scheduler dq_out when dq_oe, chip
    // read data returns on dq_in. Mirrors the production top-level tri-state.
    assign sram_dq = dq_oe ? dq_out : 16'hZZZZ;
    assign dq_in   = sram_dq;

    // ---- cycle counter ----
    integer cyc = 0;
    always @(posedge clk_mach) cyc = cyc + 1;

    // ==================================================================
    // Stimulus: ONE separated WE pulse == ONE push (rising-edge detected).
    // Driven at negedge so the level is stable across the sampling posedge.
    // ==================================================================
    task automatic wpulse(input integer player, input [17:0] addr,
                          input [7:0] data, input aux);
        begin
            @(negedge clk_mach);
            if (player == 0) begin a_we = 1'b1; a_addr = addr; a_di = data; a_aux = aux; end
            else             begin b_we = 1'b1; b_addr = addr; b_di = data; b_aux = aux; end
            @(negedge clk_mach);
            if (player == 0) a_we = 1'b0; else b_we = 1'b0;   // deassert (separation)
            @(negedge clk_mach);
        end
    endtask

    // Hold a read aperture: a_addr=target, a_we=0 (so consumes are reads).
    task automatic hold_read(input integer player, input [17:0] addr, input aux);
        begin
            @(negedge clk_mach);
            if (player == 0) begin a_addr = addr; a_we = 1'b0; a_aux = aux; end
            else             begin b_addr = addr; b_we = 1'b0; b_aux = aux; end
        end
    endtask

    // ---- forwarded-read capture monitor (player A) ----
    // rd_grant_a at edge E => a_do captures at E; sampled at E+1. Record the
    // captured lower/upper byte for grants made while a_we=0 (a read).
    reg        capA_valid = 1'b0;
    reg [7:0]  capA_lo = 8'd0, capA_hi = 8'd0;
    reg [15:0] capA_addr = 16'd0;
    reg        grantA_prev = 1'b0;
    reg [15:0] grantA_addr = 16'd0;
    always @(posedge clk_mach) begin
        grantA_prev  <= rd_grant_a && !a_we;
        grantA_addr  <= a_addr[15:0];
        if (grantA_prev) begin
            capA_valid <= 1'b1;
            capA_lo    <= sched_do_a[7:0];
            capA_hi    <= sched_do_a[15:8];
            capA_addr  <= grantA_addr;
        end
    end

    integer fail = 0;
    integer t;

    // ==================================================================
    initial begin
        // wait out reset + CE stagger
        wait (machine_reset_base == 1'b0);
        wait (ce_done == 1'b1);
        repeat (16) @(posedge clk_mach);
        stress_drv = cfg_stress[7:0];

        $display("CTL harness: delta=%0d depth=%0d cyc=%0d stress=%0d",
                 cfg_delta, FIFO_DEPTH, cfg_cyc, cfg_stress);

        // ----------------------------------------------------------------
        // FWD - same-address newest-match forwarding (player A, main lane)
        // ----------------------------------------------------------------
        if (cfg_fwd) begin
            integer fw_base, fw_seen, fw_val;
            reg [7:0] fw_exp;
            fw_base = dbg_fw;      // baseline BEFORE any write (all FWD forwarding counts)
            stress_drv = 8'd255;   // max pending window (> loop bound => no commit mid-loop)
            // three writes to X=$0400, main lane, distinct data
            wpulse(0, {2'b00, 16'h0400}, 8'hA1, 1'b0);
            wpulse(0, {2'b00, 16'h0400}, 8'hB2, 1'b0);
            wpulse(0, {2'b00, 16'h0400}, 8'hC3, 1'b0);
            // FIFO_DEPTH<3 cannot retain all three (the 3rd write legitimately
            // overflows a full queue under stress=255), so the newest RETAINED
            // entry is D2; forward must still return newest-retained, never oldest.
            fw_exp = (FIFO_DEPTH >= 3) ? 8'hC3 : 8'hB2;
            // open a read aperture on X (main lane) and wait for a forwarded grant
            hold_read(0, {2'b00, 16'h0400}, 1'b0);
            capA_valid = 1'b0;
            fw_seen = 0; fw_val = -1;
            // Loop bound 200 < stress 255: the write stays pending for the whole
            // loop, so the captured read is necessarily a FORWARDING event (not a
            // post-commit chip read). This removes the delta/phase sensitivity
            // (ce_done wait differs by 1 cyc between delta=3/4) that failed the
            // first cut at delta=4 - there the captured grant landed after commit.
            for (t = 0; t < 200 && !fw_seen; t = t + 1) begin
                @(posedge clk_mach);
                if (capA_valid && (capA_addr == 16'h0400)) begin
                    fw_seen = 1; fw_val = capA_lo;
                end
            end
            if (!fw_seen) begin
                fail = fail + 1;
                $display("FAIL fwd: no forwarded read of X within window");
            end else if (fw_val !== fw_exp) begin
                fail = fail + 1;
                $display("FAIL fwd: newest-match wrong: got %02h expected %02h (depth=%0d; D1=A1 D2=B2 D3=C3, depth<3 overflows D3)", fw_val, fw_exp, FIFO_DEPTH);
            end else if (dbg_fw <= fw_base) begin
                fail = fail + 1;
                $display("FAIL fwd: dbg_fw did not advance (%0d -> %0d)", fw_base, dbg_fw);
            end else begin
                $display("PASS fwd: newest-match %02h forwarded (depth=%0d, newest retained); dbg_fw %0d -> %0d",
                         fw_val, FIFO_DEPTH, fw_base, dbg_fw);
            end
            stress_drv = 8'd0;    // back to production
            repeat (400) @(posedge clk_mach);
        end

        // ----------------------------------------------------------------
        // LANE - opposite byte lanes forward independently (player A)
        // Pending writes to the SAME address on the main (aux=0) and aux
        // (aux=1) lanes; a read of X must forward D1 on the lower byte and
        // D2 on the upper byte (per-lane write-first, apple2e_ram_bank parity).
        // ----------------------------------------------------------------
        if (cfg_lane) begin
            integer ln_seen;
            reg [7:0] ln_lo, ln_hi;
            stress_drv = 8'd255;
            wpulse(0, {2'b00, 16'h0500}, 8'hD1, 1'b0);   // main lane (bk=0)
            wpulse(0, {2'b00, 16'h0500}, 8'hD2, 1'b1);   // aux lane  (bk=1)
            hold_read(0, {2'b00, 16'h0500}, 1'b0);
            capA_valid = 1'b0;
            ln_seen = 0; ln_lo = 8'hFF; ln_hi = 8'hFF;
            for (t = 0; t < 200 && !ln_seen; t = t + 1) begin
                @(posedge clk_mach);
                if (capA_valid && (capA_addr == 16'h0500)) begin
                    ln_seen = 1; ln_lo = capA_lo; ln_hi = capA_hi;
                end
            end
            if (!ln_seen) begin
                fail = fail + 1;
                $display("FAIL lane: no read of X within pending window");
            end else if (ln_lo !== 8'hD1 || ln_hi !== 8'hD2) begin
                fail = fail + 1;
                $display("FAIL lane: lo=%02h hi=%02h expected D1/D2 (per-lane forward)", ln_lo, ln_hi);
            end else begin
                $display("PASS lane: opposite lanes forwarded main=D1 aux=D2");
            end
            stress_drv = 8'd0;
            repeat (400) @(posedge clk_mach);
        end

        // ----------------------------------------------------------------
        // FULL - intentional full-boundary: fill then push at full (P3 RED)
        // With stress_delay=255 commits are held, so pushes fill the FIFO and
        // the next pushes hit the reject-at-full path (overflow++). Current
        // RTL REJECTS a push at full even if a pop is pending - the RED
        // behavior P3 will replace with per-player accept-on-simultaneous-pop.
        // ----------------------------------------------------------------
        if (cfg_full) begin
            integer ovf_base, i, expect_rej;
            stress_drv = 8'd255;
            ovf_base = dbg_overflow;
            // push depth+4 writes to player A (only `depth` accepted; rest reject)
            for (i = 0; i < FIFO_DEPTH + 4; i = i + 1)
                wpulse(0, {2'b00, 16'h1000 + i[15:0]}, 8'h5A, 1'b0);
            expect_rej = 4;   // depth+4 pushed, depth accepted => 4 rejected
            repeat (8) @(posedge clk_mach);
            if ((dbg_overflow - ovf_base) !== expect_rej) begin
                fail = fail + 1;
                $display("FAIL full: overflow delta %0d expected %0d (depth=%0d)",
                         dbg_overflow - ovf_base, expect_rej, FIFO_DEPTH);
            end else begin
                $display("PASS full: reject-at-true-full (no simultaneous pop) confirmed, overflow delta=%0d (push+pop acceptance is FULLPOP's job)",
                         dbg_overflow - ovf_base);
            end
            stress_drv = 8'd0;
            repeat (600) @(posedge clk_mach);
        end

        // ----------------------------------------------------------------
        // FULLPOP - P3 push+pop-at-full coincidence monitor (statistical).
        // Bug: pre-fix the push guard `qa_n != DEPTH_N` REJECTED a push at full
        // even when a simultaneous same-player commit freed that slot (write
        // lost + overflow++). Fix: a_room = room OR same-player pop this edge.
        // A one-shot deterministic coincidence is fragile - commit_dec needs
        // safe3=1, which the timing generators give only during non-consume bus
        // phases (both machines, 3-deep cascade). So: fill A to full, release
        // stress, hammer A-only pushes (toggle a_we => a push every 2 cycles) so
        // the queue stays full while commits fire in safe3 windows, and count
        // edges where dbg_overflow AND dbg_phys_a BOTH advance:
        //   PRE-FIX (RED):   overflow++ on EVERY push-at-full (even one whose
        //                    slot a same-edge pop just freed) => coincidences > 0
        //   POST-FIX (GREEN): a pop makes a_room=1 => that push is admitted
        //                    (a_rej=0) => a_rej and an A-pop are mutually
        //                    exclusive => coincidences == 0 (B idle => overflow
        //                    is a_rej only). Invariant logical==phys+overflow
        //                    (pend drained) confirms no write is lost either way.
        // ----------------------------------------------------------------
        if (cfg_fullpop) begin
            integer fp_i, fp_coinc, fp_ovf0, fp_phys0, fp_log0, fp_pend_base;
            integer fp_ovf_prev, fp_phys_prev, fp_pend;
            stress_drv = 8'd255;                 // hold commits while filling
            for (fp_i = 0; fp_i < FIFO_DEPTH; fp_i = fp_i + 1)
                wpulse(0, {2'b00, 16'h2000 + fp_i[15:0]}, 8'hF0 + fp_i[7:0], 1'b0);
            repeat (4) @(posedge clk_mach);      // settle; commits still held
            if (dbg_pend_a !== FIFO_DEPTH) begin
                fail = fail + 1;
                $display("FAIL fullpop: setup - A not full (pend=%0d expected %0d)",
                         dbg_pend_a, FIFO_DEPTH);
            end else begin
                fp_ovf0 = dbg_overflow; fp_phys0 = dbg_phys_a; fp_log0 = dbg_logical_a;
                fp_pend_base = dbg_pend_a;   // fill entries queued at baseline (== DEPTH)
                fp_ovf_prev = dbg_overflow; fp_phys_prev = dbg_phys_a;
                fp_coinc = 0;
                stress_drv = 8'd0;               // release commits
                // Hammer: toggle a_we at each negedge => rising edge (push) every
                // 2 cycles; count edges where overflow AND phys_a both advance.
                for (fp_i = 0; fp_i < 2000; fp_i = fp_i + 1) begin
                    @(negedge clk_mach);
                    a_addr = {2'b00, 16'h2000 + fp_i[15:0]};
                    a_di   = fp_i[7:0];
                    a_we   = ~a_we;
                    @(posedge clk_mach);
                    #1;                          // NBAs settled
                    if ((dbg_overflow != fp_ovf_prev) && (dbg_phys_a != fp_phys_prev))
                        fp_coinc = fp_coinc + 1;
                    fp_ovf_prev = dbg_overflow;
                    fp_phys_prev = dbg_phys_a;
                end
                a_we = 1'b0;
                // Drain: let pending commit, then verify no write was lost.
                fp_pend = 0;
                while (dbg_pend_a != 0 && fp_pend < 20000) begin
                    @(posedge clk_mach); fp_pend = fp_pend + 1;
                end
                if (fp_coinc !== 0) begin
                    fail = fail + 1;
                    $display("FAIL fullpop: %0d push-at-full edges coincided with an A-pop (overflow&&phys_a same edge) - RED: pre-fix rejects a push even when a same-player pop frees the slot",
                             fp_coinc);
                end else if ((dbg_logical_a - fp_log0) + fp_pend_base !== (dbg_phys_a - fp_phys0) + (dbg_overflow - fp_ovf0) + dbg_pend_a || dbg_pend_a !== 0) begin
                    fail = fail + 1;
                    $display("FAIL fullpop: lost writes after hammer: logical=%0d +pend_base=%0d != phys=%0d +overflow=%0d +pend_end=%0d",
                             dbg_logical_a - fp_log0, fp_pend_base, dbg_phys_a - fp_phys0, dbg_overflow - fp_ovf0, dbg_pend_a);
                end else begin
                    $display("PASS fullpop: 0 push-at-full/A-pop coincidences over 2000-cyc hammer (P3 admits push+pop at full); logical=%0d phys=%0d overflow=%0d pend=0 - no loss, GREEN",
                             dbg_logical_a - fp_log0, dbg_phys_a - fp_phys0, dbg_overflow - fp_ovf0);
                end
            end
            stress_drv = 8'd0;
            repeat (200) @(posedge clk_mach);
        end

        // ----------------------------------------------------------------
        // WRAP - FIFO pointer wrap preserves every accepted write (player A)
        // Push 4*DEPTH writes at a SUSTAINABLE rate (offered < commit capacity,
        // so qa_w/qa_r wrap ~4 times without overflow), drain, then verify the
        // lost-write invariant: accepted (logical - overflow) all committed and
        // pending drained to 0. A pointer-wrap bug would lose/duplicate writes.
        // ----------------------------------------------------------------
        if (cfg_wrap) begin
            integer wr_l0, wr_p0, wr_o0, wr_i, wr_dwait;
            stress_drv = 8'd0;   // production
            wr_l0 = dbg_logical_a; wr_p0 = dbg_phys_a; wr_o0 = dbg_overflow;
            for (wr_i = 0; wr_i < 4 * FIFO_DEPTH; wr_i = wr_i + 1) begin
                wpulse(0, {2'b00, 16'h4000 + wr_i[15:0]}, wr_i[7:0], 1'b0);
                repeat (6) @(posedge clk_mach);   // idle: keep the offered rate sustainable
            end
            wr_dwait = 0;   // drain: wait for pending to empty (bounded)
            while (dbg_pend_a != 0 && wr_dwait < 20000) begin
                @(posedge clk_mach);
                wr_dwait = wr_dwait + 1;
            end
            if ((dbg_logical_a - wr_l0) !== (dbg_phys_a - wr_p0) + (dbg_overflow - wr_o0)
                || dbg_pend_a !== 0) begin
                fail = fail + 1;
                $display("FAIL wrap: lost writes: logical=%0d phys=%0d overflow=%0d pend=%0d",
                         dbg_logical_a - wr_l0, dbg_phys_a - wr_p0,
                         dbg_overflow - wr_o0, dbg_pend_a);
            end else begin
                $display("PASS wrap: %0d pushes wrapped qa_w %0d times; accepted=%0d all committed, pend drained, none lost",
                         4 * FIFO_DEPTH, (4 * FIFO_DEPTH) / FIFO_DEPTH,
                         dbg_logical_a - wr_l0);
            end
        end

        // ----------------------------------------------------------------
        // PRIO - in-flight commit window has priority; new commits never
        // overlap (simultaneous A+B demand). win_valid_o (W1) pulses must be
        // >= 3 cycles apart: the W0(dec)->W1(we low)->W2(tail) pipeline plus
        // the ~win_d & ~win_d2 commit gate forbid a second commit starting
        // inside an in-flight window. (Interpretation of "simultaneous
        // current-write priority": the current write's window is exclusive.)
        // ----------------------------------------------------------------
        if (cfg_prio) begin
            integer pr_i, pr_cnt, pr_last, pr_min, pr_gap;
            stress_drv = 8'd0;
            // build simultaneous A+B pending demand
            for (pr_i = 0; pr_i < 30; pr_i = pr_i + 1) begin
                wpulse(0, {2'b00, 16'h5000 + pr_i[15:0]}, 8'h33, 1'b0);
                wpulse(1, {2'b00, 16'h6000 + pr_i[15:0]}, 8'h44, 1'b1);
            end
            // observe commit-window spacing while the demand drains. Use a
            // monitor-local counter (pr_cnt), NOT the global cyc: cyc is
            // incremented by a separate always@(posedge) block (blocking =),
            // and reading it here races that increment on the same edge (+-1),
            // which fabricated a false "gap 2" at delta=4 (delta=3 read 4).
            // pr_cnt advances exactly once per observed posedge, so gaps are
            // cycle-exact. The RTL commit gate (~win_d & ~win_d2) deterministically
            // forces commit_dec spacing >= 3, hence win_valid_o spacing >= 3.
            pr_cnt = 0; pr_last = -1000; pr_min = 100000;
            for (pr_i = 0; pr_i < 8000; pr_i = pr_i + 1) begin
                @(posedge clk_mach);
                pr_cnt = pr_cnt + 1;
                if (win_valid_o) begin
                    pr_gap = pr_cnt - pr_last;
                    if (pr_gap < pr_min) pr_min = pr_gap;
                    pr_last = pr_cnt;
                end
            end
            if (pr_min < 3) begin
                fail = fail + 1;
                $display("FAIL prio: commit windows overlap (min win_valid_o gap %0d < 3)", pr_min);
            end else begin
                $display("PASS prio: commit windows non-overlapping (min gap %0d >= 3) under simultaneous A+B load", pr_min);
            end
        end

        // ----------------------------------------------------------------
        // CAP - continuous dual-machine capacity across horizontal extensions
        // ----------------------------------------------------------------
        if (cfg_cap) begin
            longint  eligible, pend_hi_a, pend_hi_b;
            integer  cap_a0, cap_b0, cwait0, cap_cyc0;
            reg      run;
            reg [15:0] cap_a_addr, cap_b_addr;
            stress_drv = 8'd0;   // production behavior
            cap_a0 = dbg_phys_a; cap_b0 = dbg_phys_b;
            cwait0 = dbg_cwait_max; cap_cyc0 = cyc;
            eligible = 0; pend_hi_a = 0; pend_hi_b = 0;
            cap_a_addr = 16'h2000; cap_b_addr = 16'h3000;
            run = 1'b1;
            fork
                begin
                    // eligible-window proxy: both machines consume-free at
                    // stage 1; plus occupancy high-water until the window ends
                    while (run) begin
                        @(posedge clk_mach);
                        if (!pred_cons_a && !pred_cons_b) eligible = eligible + 1;
                        if (dbg_pend_a > pend_hi_a) pend_hi_a = dbg_pend_a;
                        if (dbg_pend_b > pend_hi_b) pend_hi_b = dbg_pend_b;
                        if (cyc - cap_cyc0 >= cfg_cyc) run = 1'b0;
                    end
                end
                begin
                    // continuous write stream: alternate A/B, walking addresses
                    while (run) begin
                        wpulse(0, {2'b00, cap_a_addr}, 8'h11, 1'b0);
                        cap_a_addr = cap_a_addr + 16'd1;
                        wpulse(1, {2'b00, cap_b_addr}, 8'h22, 1'b1);
                        cap_b_addr = cap_b_addr + 16'd1;
                    end
                end
            join
            $display("CAP delta=%0d depth=%0d cyc=%0d eligible=%0d commits=%0d thr_per_kcyc=%0d cwait_max=%0d physA=%0d physB=%0d pendHiA=%0d pendHiB=%0d conflict=%0d overflow=%0d",
                     cfg_delta, FIFO_DEPTH, cyc - cap_cyc0, eligible,
                     (dbg_phys_a - cap_a0) + (dbg_phys_b - cap_b0),
                     (((dbg_phys_a - cap_a0) + (dbg_phys_b - cap_b0)) * 1000) /
                        ((cyc - cap_cyc0 > 0) ? (cyc - cap_cyc0) : 1),
                     dbg_cwait_max - cwait0, dbg_phys_a - cap_a0, dbg_phys_b - cap_b0,
                     pend_hi_a, pend_hi_b, dbg_conflict, dbg_overflow);
            // fairness sanity gate: a machine that committed nothing is broken
            if ((dbg_phys_a - cap_a0) == 0 || (dbg_phys_b - cap_b0) == 0) begin
                fail = fail + 1;
                $display("FAIL cap: a machine committed nothing (fairness broken)");
            end
        end

        // ---- final report (Fix-1 conventions) ----
        repeat (64) @(posedge clk_mach);
        if (fail == 0)
            $display("PASS versus-4b1-ctl: delta=%0d depth=%0d - all selected tests passed",
                     cfg_delta, FIFO_DEPTH);
        else
            $display("FAIL versus-4b1-ctl: %0d failing check(s)", fail);
        $finish;
    end

endmodule