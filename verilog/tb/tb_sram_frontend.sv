//
// tb_sram_frontend.sv - Versus Stage 2 differential TB (S2.5).
//
// DUT: `apple2_memory_frontend` BACKEND_SEL=1 (`sram_backend` +
// `sram_model_2016` chip model) vs GOLDEN: BACKEND_SEL=0 (shipping
// `apple2e_ram_bank`, M10K). Both frontends receive IDENTICAL machine-bus
// and manager-port stimulus; every posedge compares m_ram_do and
// mgr_ram_rdata. A full `machine/apple2` natural-traffic pair (P6) exercises
// real CPU+video consumption shapes.
//
// Comparator timing convention (posedge, blocking reads pre-update):
//   stimulus sets the bus at NEGEDGE; at edge k+1 the comparator reads
//   do (= f(B_k), updated at edge k) and hist_* (= B_k, loaded at edge k)
//   -> a consistent (bus-cycle, response) pair. Mask registers lag by the
//   same edge; sweep windows are >>100k cycles so the lag is immaterial
//   (a 4-cycle guard follows each done rise).
//
// MASKING RULES (values proven never-consumed; see progress file §8):
//   M1. Write cycles (hist_we=1): compare the WRITTEN half only. The
//       non-written half differs structurally (bank reads the opposite
//       array; backend sees FPGA-driven dq while the chip is disabled).
//       Never consumed: writes are PHASE_ZERO-gated (CPU group only) and
//       the CPU consumes the written half per aux; video consumption never
//       coincides with a write cycle (Stage 1 structure).
//   M2. Sweep windows (sweep_start rise until each done rise + 4-cycle
//       guard): m_ram_do comparison fully masked - cosmetic (screen
//       blanked by cold_reset; bank shows sweep-walk data, backend shows
//       bypass-0 / chip-off). Sweep is compared FUNCTIONALLY (P5: cleared
//       contents + done handshake + timing report), not cycle-exact.
//   M3. Manager cycles (ss_ram_rd/ss_ram_wr active, or the write window's
//       2-cycle tail - the chip window extends past the manager's 1-cycle
//       wr assertion): do skipped - the machine is frozen during manager
//       use, machine-side do is don't-care (single-port chip serves the
//       manager read address with priority; the bank's dual read ports
//       serve both; during the write tail the chip is off and do holds the
//       bypass echo). Manager correctness is gated by the per-cycle rdata
//       equivalence + mgr_check expected values instead.
//   M4. Post-write transient (previous bus cycles were a write): do
//       skipped for up to TWO cycles after the pulse - the backend's
//       registered chip window (commit one cycle after pulse end) + gated
//       do capture diverge from the bank there. NEVER consumption edges
//       (the CPU group ended at the pulse; video consumption is >= 6
//       cycles later - Stage 1). The mask is narrow: a three-cycle
//       divergence still fails.
//   Everything else: both halves + mgr_ram_rdata compared every cycle.
//
// Phases: P0 seed (spaced manager writes - consecutive mgr writes would
// hold we_n low; that limitation is progress O5, v1-deferred savestate),
// P1 read walk, P2 write hammer (pulse widths 2..9, same-address aliasing,
// RMW, opposite bank, back-to-back min spacing), P3 turnaround stress,
// P4 manager protocol (spaced writes + read walks, both banks),
// P5 sweep (functional + ref/dut cycle report), P6 machine-attached
// natural traffic (second frontend pair + apple2, ROM boot).
//
// Address/data convention (Stage 1): main[a] = a^A5, aux[a] = a^5A.
`timescale 1ns/1ps
module tb_sram_frontend;

    localparam real PM_HALF = 34.9207;   // 14.31818 MHz machine clock

    logic clk = 1'b0;
    initial begin
        #4000;
        forever #(PM_HALF) clk = ~clk;
    end

    integer cyc = 0;
    always @(posedge clk) cyc <= cyc + 1;

    // ---- TB-driven bus stimulus (P0-P5); machine-driven for the P6 pair --
    logic        bus_we   = 1'b0;
    logic [17:0] bus_addr = 18'd0;
    logic [7:0]  bus_di   = 8'd0;
    logic        bus_aux  = 1'b0;
    logic        sweep_start = 1'b0;
    // manager port stimulus
    logic        mgr_bank = 1'b0;
    logic [15:0] mgr_addr = 16'd0;
    logic        mgr_rd   = 1'b0;
    logic        mgr_wr   = 1'b0;
    logic [7:0]  mgr_wdata = 8'd0;

    // ---- golden pair: shipping M10K bank ----
    wire [15:0] do_ref;
    wire        done_ref;
    wire [7:0]  rdata_ref;
    apple2_memory_frontend #(.BACKEND_SEL(0)) u_ref (
        .clk          (clk),
        .m_ram_we     (bus_we_eff),
        .m_ram_addr   (bus_addr_eff),
        .m_ram_di     (bus_di_eff),
        .m_ram_aux    (bus_aux_eff),
        .m_ram_do     (do_ref),
        .sweep_start  (sweep_start_eff),
        .sweep_done   (done_ref),
        .ss_ram_bank  (mgr_bank),
        .ss_ram_addr  (mgr_addr),
        .ss_ram_rd    (mgr_rd),
        .ss_ram_wr    (mgr_wr),
        .ss_ram_wdata (mgr_wdata),
        .mgr_ram_rdata(rdata_ref),
        .player_id    (1'b0),
        .sram_a       (),
        .sram_dq      (),
        .sram_oe_n    (),
        .sram_we_n    (),
        .sram_ub_n    (),
        .sram_lb_n    ()
    );

    // ---- DUT pair: SRAM backend + chip model ----
    wire [15:0] do_dut;
    wire        done_dut;
    wire [7:0]  rdata_dut;
    wire [16:0] sram_a_c;
    wire [15:0] sram_dq_c;
    wire        sram_oe_n_c, sram_we_n_c, sram_ub_n_c, sram_lb_n_c;
    apple2_memory_frontend #(.BACKEND_SEL(1)) u_dut (
        .clk          (clk),
        .m_ram_we     (bus_we_eff),
        .m_ram_addr   (bus_addr_eff),
        .m_ram_di     (bus_di_eff),
        .m_ram_aux    (bus_aux_eff),
        .m_ram_do     (do_dut),
        .sweep_start  (sweep_start_eff),
        .sweep_done   (done_dut),
        .ss_ram_bank  (mgr_bank),
        .ss_ram_addr  (mgr_addr),
        .ss_ram_rd    (mgr_rd),
        .ss_ram_wr    (mgr_wr),
        .ss_ram_wdata (mgr_wdata),
        .mgr_ram_rdata(rdata_dut),
        .player_id    (1'b0),
        .sram_a       (sram_a_c),
        .sram_dq      (sram_dq_c),
        .sram_oe_n    (sram_oe_n_c),
        .sram_we_n    (sram_we_n_c),
        .sram_ub_n    (sram_ub_n_c),
        .sram_lb_n    (sram_lb_n_c)
    );
    sram_model_2016 u_model (
        .a    (sram_a_c),
        .dq   (sram_dq_c),
        .oe_n (sram_oe_n_c),
        .we_n (sram_we_n_c),
        .ub_n (sram_ub_n_c),
        .lb_n (sram_lb_n_c)
    );

    // ---- comparator ----
    integer mism_do = 0;
    integer mism_rdata = 0;
    integer tb_errors = 0;
    integer cmp_cyc = 0;
    integer bad_re_cyc = 0;      // read cycles with BOTH byte enables high
    integer contention_cyc = 0;  // cycles: model read lane + FPGA drive together
    logic   hist_we, hist_aux, hist_mgr_rd, hist_mgr_wr, hist_mgr_wr2, hist_mgr_wr3, hist_we2, hist_we3;
    logic [17:0] hist_addr;
    logic   ref_mask = 1'b0, dut_mask = 1'b0;
    logic   done_ref_q = 1'b0, done_dut_q = 1'b0;
    logic   ref_pending = 1'b0, dut_pending = 1'b0;
    integer ref_guard = 0, dut_guard = 0;
    logic   sweep_start_q = 1'b0;
    integer phase_id = 0;
    string  phase_name = "init";

    // ---- bus-hygiene checks (expert review 2026-12-14) ----
    // Mid-cycle (negedge) sampling so the combinational controls are stable.
    // rd_be_invalid: read commanded with both byte enables high - the real
    // chip floats both lanes there (the hardware static defect). Contention:
    // a model read lane driving while the backend drives dq. Both Verilator-
    // invisible (two-state Z), hence explicit counters.
    always @(negedge clk) begin
        if (u_model.rd_be_invalid) bad_re_cyc <= bad_re_cyc + 1;
        if ((u_model.rd_lo_en || u_model.rd_hi_en) && u_dut.g_sram.u_sram.dq_drive)
                                    contention_cyc <= contention_cyc + 1;
    end

    always @(posedge clk) begin
        // sweep-window tracking: mask set on the sweep_start RISE (edge);
        // cleared 5 cycles after the done RISE. done is a one-shot pulse:
        // a level-gated countdown (if (mask && done)) stalls when done
        // falls mid-count and leaves the mask stuck - that lost all 150K
        // P6 natural-traffic comparisons in the first passing run.
        if (sweep_start_eff && !sweep_start_q) begin
            ref_mask <= 1'b1;
            dut_mask <= 1'b1;
        end
        sweep_start_q <= sweep_start_eff;
        if (done_ref && !done_ref_q) begin
            ref_guard   <= 5;
            ref_pending <= 1'b1;
        end
        done_ref_q <= done_ref;
        if (ref_pending) begin
            if (ref_guard > 0) ref_guard <= ref_guard - 1;
            else begin
                ref_pending <= 1'b0;
                ref_mask   <= 1'b0;
            end
        end
        if (done_dut && !done_dut_q) begin
            dut_guard   <= 5;
            dut_pending <= 1'b1;
        end
        done_dut_q <= done_dut;
        if (dut_pending) begin
            if (dut_guard > 0) dut_guard <= dut_guard - 1;
            else begin
                dut_pending <= 1'b0;
                dut_mask   <= 1'b0;
            end
        end

        // do comparison (M1/M2/M3/M4 masking; hist_* = bus of the compared cycle)
        if (!ref_mask && !dut_mask && !hist_mgr_rd && !hist_mgr_wr && !hist_mgr_wr2
            && !hist_mgr_wr3 && !hist_we2 && !hist_we3) begin
            cmp_cyc <= cmp_cyc + 1;
            if (hist_we) begin
                if (hist_aux) begin
                    if (do_ref[15:8] !== do_dut[15:8]) begin
                        mism_do <= mism_do + 1;
                        if (mism_do < 8)
                            $display("MISMATCH-DO cyc=%0d phase=%0s addr=%04h aux=1 (write cycle) ref=%02h dut=%02h",
                                     cyc, phase_name, hist_addr[15:0], do_ref[15:8], do_dut[15:8]);
                    end
                end else begin
                    if (do_ref[7:0] !== do_dut[7:0]) begin
                        mism_do <= mism_do + 1;
                        if (mism_do < 8)
                            $display("MISMATCH-DO cyc=%0d phase=%0s addr=%04h aux=0 (write cycle) ref=%02h dut=%02h",
                                     cyc, phase_name, hist_addr[15:0], do_ref[7:0], do_dut[7:0]);
                    end
                end
            end else begin
                if (do_ref !== do_dut) begin
                    mism_do <= mism_do + 1;
                    if (mism_do < 8)
                        $display("MISMATCH-DO cyc=%0d phase=%0s addr=%04h aux=%0b (read cycle) ref=%04h dut=%04h",
                                 cyc, phase_name, hist_addr[15:0], hist_aux, do_ref, do_dut);
                end
            end
        end

        // manager rdata comparison (always valid: both hold when idle)
        if (rdata_ref !== rdata_dut) begin
            mism_rdata <= mism_rdata + 1;
            if (mism_rdata < 8)
                $display("MISMATCH-RDATA cyc=%0d phase=%0s bank=%0b addr=%04h ref=%02h dut=%02h",
                         cyc, phase_name, mgr_bank, mgr_addr, rdata_ref, rdata_dut);
        end

        // bus history for the next edge's comparison
        hist_we   <= bus_we_eff;
        hist_we2  <= hist_we;
        hist_we3  <= hist_we2;
        hist_aux  <= bus_aux_eff;
        hist_addr <= bus_addr_eff;
        hist_mgr_rd <= mgr_rd;
        hist_mgr_wr <= mgr_wr;
        hist_mgr_wr2 <= hist_mgr_wr;
        hist_mgr_wr3 <= hist_mgr_wr2;
    end

    integer p1_trace_budget = 0;
    always @(posedge clk) begin
        if (p1_trace_budget > 0 && phase_id == 1) begin
            p1_trace_budget = p1_trace_budget - 1;
            $display("P1-P cyc=%0d bus_addr=%05h bus_we=%b do_ref=%04h do_dut=%04h bank_addrf=%04h dut_sram_a=%05h",
                     cyc, bus_addr, bus_we, do_ref, do_dut,
                     u_ref.g_m10k.u_bank.m_ram_addr_f[15:0], sram_a_c);
        end
    end

    // ------------------------------------------------------------------
    // Stimulus state, helpers, and phase bodies (P0-P5; P6 + orchestration
    // in __PART3__)
    // ------------------------------------------------------------------
    integer mism_exp = 0;          // expected-value failures (checked on ref)
    integer ref_sweep_cyc = 0;
    integer dut_sweep_cyc = 0;
    integer zero_seen = 0;
    logic [15:0] lfsr = 16'hACE1;

    function automatic [7:0] exp_main(input [15:0] a);
        exp_main = a ^ 8'hA5;
    endfunction
    function automatic [7:0] exp_aux(input [15:0] a);
        exp_aux = a ^ 8'h5A;
    endfunction

    task automatic lfsr_step;
        begin
            lfsr = {lfsr[14:0], lfsr[15] ^ lfsr[13] ^ lfsr[12] ^ lfsr[10]};
        end
    endtask

    task automatic bus_idle;
        begin
            @(negedge clk);
            bus_we = 1'b0; bus_aux = 1'b0; bus_di = 8'h00; bus_addr = 18'd0;
            mgr_wr = 1'b0; mgr_rd = 1'b0;
        end
    endtask

    // Write pulse of `width` cycles (width clamped to >= 2: the backend's
    // dq drive skips the first pulse cycle for bus-turnaround clearance -
    // Stage 1 measured machine pulses as never 1 cycle, 7 typical).
    task automatic bus_write(input [15:0] a, input [7:0] d,
                             input logic aux, input integer width);
        integer i;
        integer w;
        begin
            w = (width < 2) ? 2 : width;
            @(negedge clk);
            bus_addr = {2'b00, a}; bus_di = d; bus_aux = aux; bus_we = 1'b1;
            for (i = 1; i < w; i = i + 1) @(negedge clk);
            @(negedge clk);
            bus_we = 1'b0;
        end
    endtask

    task automatic bus_read(input [15:0] a, input integer cycles);
        integer i;
        integer c;
        begin
            c = (cycles < 1) ? 1 : cycles;
            @(negedge clk);
            bus_addr = {2'b00, a}; bus_we = 1'b0;
            for (i = 1; i < c; i = i + 1) @(negedge clk);
        end
    endtask

    // RMW shape (INC $0400,X): read cycles then a same-address write pulse,
    // adjacent (the machine's read phase followed by its write group).
    task automatic bus_rmw(input [15:0] a, input [7:0] d, input logic aux);
        begin
            bus_read(a, 2);
            bus_write(a, d, aux, 2);
        end
    endtask

    // Spaced manager write: 1 write cycle + 1 idle. Consecutive mgr writes
    // would hold we_n low (no chip commit edge) - progress O5 limitation,
    // v1-deferred savestate; the TB paces writes like a compliant client.
    task automatic mgr_write(input logic bank, input [15:0] a, input [7:0] d);
        begin
            @(negedge clk);
            mgr_bank = bank; mgr_addr = a; mgr_wdata = d; mgr_wr = 1'b1;
            @(negedge clk);
            mgr_wr = 1'b0;
        end
    endtask

    // Manager read + expected-value check on the REF side (dut covered by
    // the per-cycle equivalence comparator). rd on T, data T+1, held until
    // the next rd; sampled two negedges after assertion.
    task automatic mgr_check(input logic bank, input [15:0] a, input [7:0] exp);
        begin
            @(negedge clk);
            mgr_bank = bank; mgr_addr = a; mgr_rd = 1'b1;
            @(negedge clk);
            mgr_rd = 1'b0;
            @(negedge clk);
            if (rdata_ref !== exp) begin
                mism_exp <= mism_exp + 1;
                if (mism_exp < 8)
                    $display("EXP-MISMATCH-MGR cyc=%0d phase=%0s bank=%0b addr=%04h ref=%02h exp=%02h",
                             cyc, phase_name, bank, a, rdata_ref, exp);
            end
        end
    endtask

    // Consecutive manager reads (reads need no spacing - no we_n involved).
    task automatic mgr_read_burst(input logic bank, input [15:0] a0,
                                  input integer n, output integer nonzero);
        integer i;
        begin
            nonzero = 0;
            for (i = 0; i < n; i = i + 1) begin
                @(negedge clk);
                mgr_bank = bank; mgr_addr = a0 + i[15:0]; mgr_rd = 1'b1;
                // rdata during cycle i+1 = data[a0+i]; equivalence is checked
                // per-cycle by the comparator; zero-count on ref side here
                @(negedge clk);
                if (rdata_ref !== 8'h00) nonzero = nonzero + 1;
            end
            @(negedge clk);
            mgr_rd = 1'b0;
        end
    endtask

    // ---- P0: seed both banks (spaced mgr writes), verify samples ----
    task automatic p0_seed;
        integer a;
        begin
            phase_id = 0; phase_name = "P0_seed";
            for (a = 0; a < 65536; a = a + 1) begin
                mgr_write(1'b0, a[15:0], a[7:0] ^ 8'hA5);
                mgr_write(1'b1, a[15:0], a[7:0] ^ 8'h5A);
            end
            mgr_check(1'b0, 16'h0000, exp_main(16'h0000));
            mgr_check(1'b0, 16'h0400, exp_main(16'h0400));
            mgr_check(1'b0, 16'hFFFF, exp_main(16'hFFFF));
            mgr_check(1'b1, 16'h0000, exp_aux(16'h0000));
            mgr_check(1'b1, 16'h0400, exp_aux(16'h0400));
            mgr_check(1'b1, 16'hFFFF, exp_aux(16'hFFFF));
            // content probes: bank arrays (hierarchical) + chip words
            $display("P0-PROBE bank: main[00fb]=%02h main[0001]=%02h main[0000]=%02h aux[00fb]=%02h aux[0001]=%02h",
                     u_ref.g_m10k.u_bank.ram_main[16'h00FB],
                     u_ref.g_m10k.u_bank.ram_main[16'h0001],
                     u_ref.g_m10k.u_bank.ram_main[16'h0000],
                     u_ref.g_m10k.u_bank.ram_aux[16'h00FB],
                     u_ref.g_m10k.u_bank.ram_aux[16'h0001]);
            $display("P0-PROBE chip: w[00fb]=%04h w[0001]=%04h w[0000]=%04h",
                     u_model.peek(17'h000FB), u_model.peek(17'h00001), u_model.peek(17'h00000));
            $display("P0: seeded 2x64K via spaced manager writes (%0d cycles)", cyc);
        end
    endtask

    // ---- P1: bus read walk, clean state -> BOTH halves expected ----
    task automatic p1_read_walk;
        integer a;
        integer dbg_p1 = 0;
        integer dbg_t = 0;
        logic [15:0] exp2;
        begin
            phase_id = 1; phase_name = "P1_read_walk";
            bus_idle;
            // posedge-level address trace over the first reads (budget set
            // here; the always block below fires while phase_id==1): where
            // does the address narrow (both memories show pattern(addr&1))?
            p1_trace_budget = 24;
            for (a = 0; a < 65536; a = a + 251) begin
                bus_read(a[15:0], 3);
                exp2 = {exp_aux(a[15:0]), exp_main(a[15:0])};
                if (dbg_p1 < 8) begin
                    $display("P1-DBG a=%04h bus_addr=%05h do_ref=%04h do_dut=%04h exp=%04h",
                             a[15:0], bus_addr, do_ref, do_dut, exp2);
                    dbg_p1 = dbg_p1 + 1;
                end
                if (do_ref !== exp2) begin
                    mism_exp <= mism_exp + 1;
                    if (mism_exp < 8)
                        $display("EXP-MISMATCH cyc=%0d phase=%0s addr=%04h ref=%04h exp=%04h",
                                 cyc, phase_name, a[15:0], do_ref, exp2);
                end
            end
            $display("P1: read walk done (%0d cycles)", cyc);
        end
    endtask

    // ---- P2: write hammer - Stage 1 shapes (widths 2..9, aliasing,
    //      RMW, both banks); written-half expected check inline ----
    task automatic p2_write_hammer;
        integer i, w, rlen;
        logic [15:0] a;
        logic [7:0] dval;
        logic auxsel;
        begin
            phase_id = 2; phase_name = "P2_write_hammer";
            bus_idle;
            for (i = 0; i < 2000; i = i + 1) begin
                lfsr_step;
                a = lfsr;
                w = 2 + (lfsr[3:0] % 8);          // 2..9 (Stage 1 range)
                rlen = 2 + (lfsr[2:0] % 3);       // read-back length
                dval = {lfsr[7:0]};
                auxsel = lfsr[4];
                bus_write(a, dval, auxsel, w);
                bus_read(a, rlen);                // aliasing: read same addr
                if (auxsel) begin
                    if (do_ref[15:8] !== dval) begin
                        mism_exp <= mism_exp + 1;
                        if (mism_exp < 8)
                            $display("EXP-MISMATCH cyc=%0d phase=%0s addr=%04h aux-half ref=%02h exp=%02h",
                                     cyc, phase_name, a, do_ref[15:8], dval);
                    end
                end else begin
                    if (do_ref[7:0] !== dval) begin
                        mism_exp <= mism_exp + 1;
                        if (mism_exp < 8)
                            $display("EXP-MISMATCH cyc=%0d phase=%0s addr=%04h main-half ref=%02h exp=%02h",
                                     cyc, phase_name, a, do_ref[7:0], dval);
                    end
                end
                if ((i % 7) == 0)
                    bus_rmw(a + 16'h1111, ~dval, lfsr[5]);
            end
            $display("P2: write hammer done (%0d cycles)", cyc);
        end
    endtask

    // ---- P3: turnaround stress - min-spacing read/write alternation ----
    task automatic p3_turnaround;
        integer i;
        logic [15:0] a1, a2;
        begin
            phase_id = 3; phase_name = "P3_turnaround";
            bus_idle;
            for (i = 0; i < 500; i = i + 1) begin
                lfsr_step; a1 = lfsr;
                lfsr_step; a2 = lfsr;
                bus_read(a1, 1);                  // 1-cycle read
                bus_write(a2, lfsr[7:0], lfsr[0], 2);  // adjacent 2-cycle pulse
            end
            $display("P3: turnaround stress done (%0d cycles)", cyc);
        end
    endtask

    // ---- P4: manager protocol - spaced writes, then full read walks ----
    task automatic p4_manager;
        integer i, nz0, nz1;
        logic [15:0] a;
        begin
            phase_id = 4; phase_name = "P4_manager";
            bus_idle;
            for (i = 0; i < 400; i = i + 1) begin
                lfsr_step;
                a = lfsr;
                mgr_write(lfsr[0], a, {lfsr[7:0]} ^ 8'h3C);
            end
            // let the last write's chip-window tail drain before reading
            repeat (2) @(negedge clk);
            mgr_read_burst(1'b0, 16'h0000, 65536, nz0);
            repeat (2) @(negedge clk);
            mgr_read_burst(1'b1, 16'h0000, 65536, nz1);
            $display("P4: manager walks done (nonzero ref bytes: main=%0d aux=%0d - expected nonzero, P4 wrote patterns)",
                     nz0, nz1);
        end
    endtask

    // ---- P5: sweep - functional clearing + ref/dut timing report ----
    task automatic p5_sweep;
        integer guard;
        integer nz1;
        integer sweep_t0;
        begin
            phase_id = 5; phase_name = "P5_sweep";
            bus_idle;
            @(negedge clk);
            sweep_start = 1'b1;
            sweep_t0 = cyc;
            guard = 0;
            while (!done_ref && guard < 400000) begin
                @(posedge clk); guard = guard + 1;
            end
            ref_sweep_cyc = cyc - sweep_t0;
            if (guard >= 400000) begin
                $display("FATAL: ref sweep did not complete (cyc=%0d)", cyc);
                tb_errors = tb_errors + 1;
                sweep_start = 1'b0;
                return;
            end
            guard = 0;
            while (!done_dut && guard < 600000) begin
                @(posedge clk); guard = guard + 1;
            end
            dut_sweep_cyc = cyc - sweep_t0;
            if (guard >= 600000) begin
                $display("FATAL: dut sweep did not complete (cyc=%0d)", cyc);
                tb_errors = tb_errors + 1;
                sweep_start = 1'b0;
                return;
            end
            @(negedge clk);
            sweep_start = 1'b0;
            $display("P5: SWEEP ref_cyc=%0d dut_cyc=%0d ratio=%0.2f (expect ~131075 / ~131074 - dual-lane sweep matches the shipping duration class)",
                     ref_sweep_cyc, dut_sweep_cyc,
                     real'(dut_sweep_cyc) / real'(ref_sweep_cyc));
            // functional: both banks fully cleared -> mgr walks, ref-side
            // zero count must be 0 (dut equivalence per-cycle via comparator)
            repeat (2) @(negedge clk);   // drain the last sweep-write tail
            mgr_read_burst(1'b0, 16'h0000, 65536, zero_seen);
            mgr_read_burst(1'b1, 16'h0000, 65536, nz1);
            if (zero_seen != 0 || nz1 != 0) begin
                $display("FATAL: sweep left nonzero bytes (main=%0d aux=%0d)", zero_seen, nz1);
                tb_errors = tb_errors + 1;
                return;
            end
            $display("P5: sweep cleared both banks OK");
        end
    endtask

    // ------------------------------------------------------------------
    // P6: machine-attached natural traffic. The machine drives the SAME
    // frontend pair through the bus mux below (one comparison path covers
    // every phase). A second reboot_ctl exercises the cold-reset sweep on
    // both backends: clr_done is taken from the DUT's done. The dual-lane
    // sweep walker keeps the shipping duration class (~131,074 cycles), so
    // the STOCK CLR_TIMEOUT=262,144 fits with 2x headroom - no override
    // (first-run bug O6: a 300,000 override truncated through reboot_ctl's
    // 18-bit CLR_MAX localparam and dropped ram_clear mid-sweep).
    // ------------------------------------------------------------------
    logic p6_active = 1'b0;
    wire  bus_we_eff      = p6_active ? p6_we   : bus_we;
    wire [17:0] bus_addr_eff = p6_active ? p6_addr : bus_addr;
    wire [7:0]  bus_di_eff      = p6_active ? p6_di   : bus_di;
    wire  bus_aux_eff     = p6_active ? p6_aux  : bus_aux;
    wire  sweep_start_eff = p6_active ? p6_ram_clear : sweep_start;

    // machine bus nets
    wire [17:0] p6_addr;
    wire [7:0]  p6_di;
    wire [15:0] p6_do;
    wire        p6_aux, p6_we;
    wire [15:0] p6_cpu_addr;
    wire        p6_cpu_we;

    // reset / reboot (shipping pattern, mirrors tb_ram_contract)
    reg  p6_reset_base = 1'b1;
    reg  p6_osk_cold   = 1'b0;
    wire p6_cold_reset, p6_ram_clear;
    wire p6_machine_reset = p6_reset_base | p6_cold_reset;

    reboot_ctl #(.HOLD_CYCLES(64)) u_reboot6 (
        .clk(clk), .rst(p6_reset_base),
        .reboot_opt(1'b1), .mount_rise(1'b0),
        .osk_cold_req(p6_osk_cold), .force_cold_req(1'b0),
        .clr_done(done_dut),            // the DUT sweep gates release
        .cold_reset(p6_cold_reset), .ram_clear(p6_ram_clear)
    );

    reg  [19:0] p6_blink = 20'd0;
    always @(posedge clk) p6_blink <= p6_blink + 1'b1;
    wire p6_flash_clk = p6_blink[19];

    // P6 diagnostics: edge-watch ram_clear / done_dut / cold_reset while the
    // machine phase owns the bus (pinpoints sweep-handshake failures).
    always @(p6_ram_clear)    if (p6_active) $display("P6-DIAG: ram_clear -> %b at cyc=%0d", p6_ram_clear, cyc);
    always @(done_dut)        if (p6_active) $display("P6-DIAG: done_dut -> %b at cyc=%0d", done_dut, cyc);
    always @(p6_cold_reset)   if (p6_active) $display("P6-DIAG: cold_reset -> %b at cyc=%0d", p6_cold_reset, cyc);

    wire [7:0] p6_pd = 8'h00;           // no disk controller mounted
    wire p6_clk2m, p6_video, p6_hbl, p6_vbl;
    wire p6_text_mode, p6_hgr_mode, p6_early_video, p6_run_fill_ok;
    wire p6_col_line, p6_hgr80_mode, p6_gr2, p6_col80, p6_dhires;
    wire p6_read_key, p6_spk;
    wire [7:0] p6_K, p6_an, p6_io_sel, p6_dev_sel;
    wire [63:0] p6_t65;

    apple2 m6 (
        .CLK_14M(clk), .CLK_2M(p6_clk2m),
        .PALMODE(1'b0), .ROMSWITCH(1'b0), .CPU_WAIT(1'b0),
        .PHASE_ZERO(), .PHASE_ZERO_R(), .PHASE_ZERO_F(),
        .FLASH_CLK(p6_flash_clk),
        .reset(p6_machine_reset), .cpu(1'b1),
        .STALL(1'b0),
        .ADDR(p6_cpu_addr), .ram_addr(p6_addr), .D(p6_di), .ram_do(p6_do),
        .aux(p6_aux), .PD(p6_pd), .CPU_WE(p6_cpu_we),
        .IRQ_n(1'b1), .NMI_n(1'b1), .ram_we(p6_we),
        .VIDEO(p6_video), .COLOR_LINE(p6_col_line), .RUN_FILL_OK(p6_run_fill_ok),
        .TEXT_MODE(p6_text_mode), .EARLY_VIDEO(p6_early_video), .HGR_MODE(p6_hgr_mode),
        .HGR80_MODE(p6_hgr80_mode), .GR2(p6_gr2), .COL80(p6_col80), .DHIRES_MODE(p6_dhires),
        .HBL(p6_hbl), .VBL(p6_vbl),
        .K(8'h00), .READ_KEY(p6_read_key), .AKD(1'b0), .AN(p6_an),
        .GAMEPORT(8'h00),
        .PDL_STROBE(), .STB(),
        .IO_SELECT(p6_io_sel), .DEVICE_SELECT(p6_dev_sel), .IO_STROBE(),
        .ioctl_addr(25'h0), .ioctl_data(8'h00), .ioctl_index(8'h00),
        .ioctl_download(1'b0), .ioctl_wr(1'b0), .saturn_5_inslot(1'b0),
        .speaker(p6_spk),
        .DBG_T65_REGS(p6_t65), .DBG_DI(), .DBG_ROM_ADDR(), .DBG_ROM_OUT(),
        .ss_addr(10'd0), .ss_wdata(64'd0), .ss_wren(1'b0), .ss_rdata(),
        .machine_ce(1'b1), .cpu_frozen(),
        .Z80_EN(1'b0), .Z80_A(16'h0), .Z80_DO(8'h00), .Z80_WE(1'b0), .CPU_DI()
    );

    task automatic p6_machine_traffic;
        integer guard;
        begin
            phase_id = 6; phase_name = "P6_machine";
            // hand the bus to the machine (machine held in base reset)
            @(negedge clk);
            p6_active = 1'b1;
            p6_reset_base = 1'b1;
            repeat (50) @(negedge clk);
            // release base reset, then request the COLD reset (sweep both
            // backends; the tb_ram_contract S3b ordering: pulse after the
            // base reset is released)
            p6_reset_base = 1'b0;
            @(negedge clk);
            p6_osk_cold = 1'b1;
            @(negedge clk);
            p6_osk_cold = 1'b0;
            guard = 0;
            while ((p6_ram_clear !== 1'b1) && (guard < 2000)) begin
                @(negedge clk); guard = guard + 1;
            end
            if (p6_ram_clear !== 1'b1) begin
                $display("FATAL: P6 ram_clear never rose (cyc=%0d)", cyc);
                tb_errors = tb_errors + 1;
                return;
            end
            $display("P6: ram_clear rose at cyc=%0d - dual-lane sweep running", cyc);
            guard = 0;
            while ((done_dut !== 1'b1) && (guard < 600000)) begin
                @(negedge clk); guard = guard + 1;
            end
            if (done_dut !== 1'b1) begin
                $display("FATAL: P6 dut sweep never completed (cyc=%0d ram_clear=%b cold_reset=%b)",
                         cyc, p6_ram_clear, p6_cold_reset);
                tb_errors = tb_errors + 1;
                return;
            end
            $display("P6: dut sweep done at cyc=%0d (clr_done=done_dut gates release)", cyc);
            guard = 0;
            while ((p6_machine_reset !== 1'b0) && (guard < 2000)) begin
                @(negedge clk); guard = guard + 1;
            end
            if (p6_machine_reset !== 1'b0) begin
                $display("FATAL: P6 machine_reset stuck (cyc=%0d)", cyc);
                tb_errors = tb_errors + 1;
                return;
            end
            $display("P6: machine released at cyc=%0d - natural traffic window", cyc);
            // ROM boot + CPU + video consumption shapes (comparison active
            // outside the masked sweep windows)
            repeat (150000) @(posedge clk);
            $display("P6-END ref_mask=%b dut_mask=%b ref_guard=%0d dut_guard=%0d done_ref=%b done_dut=%b cmp_cyc=%0d p6_active=%b",
                     ref_mask, dut_mask, ref_guard, dut_guard, done_ref, done_dut, cmp_cyc, p6_active);
            $display("P6: natural traffic done (total cyc=%0d)", cyc);
            @(negedge clk);
            p6_active = 1'b0;
        end
    endtask

    // synthesis translate_off
    // Pin-level diagnostic: first 24 active-stimulus cycles show exactly
    // what the chip sees (bus/mgr stimulus + DUT SRAM pin state).
    reg  dbg_en = 1'b1;
    integer dbg_cnt = 0;
    always @(posedge clk) begin
        if (dbg_en && (bus_we || mgr_wr || sweep_start) && (dbg_cnt < 24)) begin
            $display("DBG cyc=%0d bus(we=%b addr=%05h di=%02h aux=%b) mgr(b=%b a=%04h rd=%b wr=%b wd=%02h) | pins a=%05h dq=%04h oe_n=%b we_n=%b ub_n=%b lb_n=%b",
                     cyc, bus_we, bus_addr, bus_di, bus_aux,
                     mgr_bank, mgr_addr, mgr_rd, mgr_wr, mgr_wdata,
                     sram_a_c, sram_dq_c, sram_oe_n_c, sram_we_n_c, sram_ub_n_c, sram_lb_n_c);
            dbg_cnt = dbg_cnt + 1;
        end
    end
    // synthesis translate_on

    // ------------------------------------------------------------------
    // Orchestration + final report
    // ------------------------------------------------------------------
    initial begin : main_seq
        u_model.tb_probe_en = 1'b1;   // trace the first 16 chip commits
        repeat (10) @(negedge clk);
        p0_seed;
        p1_read_walk;
        p2_write_hammer;
        p3_turnaround;
        p4_manager;
        p5_sweep;
        bus_idle;
        p6_machine_traffic;
        $display("METRIC cmp_cyc=%0d mism_do=%0d mism_rdata=%0d mism_exp=%0d",
                 cmp_cyc, mism_do, mism_rdata, mism_exp);
        $display("METRIC sweep ref_cyc=%0d dut_cyc=%0d", ref_sweep_cyc, dut_sweep_cyc);
        $display("METRIC bus bad_re_cyc=%0d contention_cyc=%0d", bad_re_cyc, contention_cyc);
        if (mism_do != 0 || mism_rdata != 0 || mism_exp != 0 || tb_errors != 0
            || bad_re_cyc != 0 || contention_cyc != 0) begin
            $display("FAIL tb_sram_frontend: do=%0d rdata=%0d exp=%0d errors=%0d bad_re=%0d contention=%0d",
                     mism_do, mism_rdata, mism_exp, tb_errors, bad_re_cyc, contention_cyc);
            $finish(1);
        end else begin
            // else-branch, not fall-through: in this Verilator --timing build
            // $finish(1) does NOT stop the sequential initial block - a bare
            // fall-through printed PASS after FAIL and the trailing
            // argument-less $finish reset the exit code to 0.
            $display("PASS tb_sram_frontend: %0d compared cycles, 0 mismatches (do/rdata/expected), 0 invalid read enables, 0 contention cycles",
                     cmp_cyc);
            $display("DONE: tb_sram_frontend finished");
            $finish;
        end
    end

endmodule
