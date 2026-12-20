//
// tb_versus_4b.sv - Versus Stage 4B DIFFERENTIAL test: the experimental
// shared SRAM scheduler (tb/sram_scheduler.v) vs two golden oracle banks.
//
// Expert-review directive (2026-12-14): TWO REAL apple2 machines; the
// candidate shared SRAM drives the ACTUAL machine RAM inputs; two independent
// golden banks SHADOW the machines' raw request streams as the oracle;
// compare at EVERY actual CPU/video consumption edge; nonidentical patterns
// per player. Required zeros: mismatches, missed deadlines (predictor
// validator), cross-player corruption, bus contention, lost/duplicate
// writes, invalid byte enables.
//
// Structure (extends the proven tb_versus_4a skeleton):
//  * one-time machine_ce startup stagger at +DELTA (default 4 = the 4A.1
//    provisional selection; 3 is the parameterized alternative).
//  * ss word5 observation feeds the scheduler's combinational predictor
//    (ss_addr held at 5 during measurement; injection tasks restore 5).
//  * Oracle banks take sweep_start=0: the chip model (Verilator 2-state)
//    and the banks (ram_zero_64k.hex) both power up zeroed, so no sweep is
//    needed and no sweep/chip divergence can occur.
//  * Program injection is DUAL: bytes poke the chip model (backdoor, while
//    frozen) AND the oracle bank (manager port) so candidate and oracle
//    hold identical contents; PC/sequencer via the shared ss_wren strobe
//    with per-machine wdata.
//  * Programs (verified EXECUTING in 4A.1 - the wdc65c02 core retires one
//    bus access per PHI0 falling edge, so hammer loops run at ~1 bus
//    access/14 clocks, NOT real-6502 rates; 4A measured ~1 write/126-168
//    cycles for these loops):
//      A @ $0300: LDA #$41; LDX #$00; loop: STA $0400,X; PHA; INX; JMP
//      B @ $0600: LDX #$00; loop: INC $0500,X (RMW); INX; JMP
//    +LANEDIV puts B in the AUX bank (word3 RAMRD/RAMWRT=1) so BOTH chip
//    byte lanes and both oracle banks carry live traffic.
//
// Toolchain notes (5.050): the runner provides the make shim / TMP exports /
// VERILATOR_ROOT / CWD=verilog / strip-before-exec; exit code comes from the
// ^PASS/^FAIL log line.
`timescale 1ns/1ps
module tb_versus_4b1 #(
    parameter integer FIFO_DEPTH = 8   // 4C correction #1: COMPILE-time depth
);                                     // override (verilator -GFIFO_DEPTH=2|4|8)

    localparam real PM_HALF = 34.9207;   // 14.31818 MHz half-period (ns)

    // ---- machine clock ----
    reg clk_mach = 1'b0;
    initial begin
        #4000;
        forever #(PM_HALF) clk_mach = ~clk_mach;
    end

    // ---- reset / reboot (shipping pattern) ----
    reg  machine_reset_base = 1'b1;
    reg  osk_cold_req = 1'b0, mount_rise = 1'b0, force_cold_req = 1'b0;
    wire cold_reset_m, ram_clear_m, swp_done;
    wire machine_reset = machine_reset_base | cold_reset_m;

    reboot_ctl #(.HOLD_CYCLES(64)) u_reboot (
        .clk(clk_mach), .rst(machine_reset_base),
        .reboot_opt(1'b1), .mount_rise(mount_rise),
        .osk_cold_req(osk_cold_req), .force_cold_req(force_cold_req),
        .clr_done(swp_done),
        .cold_reset(cold_reset_m), .ram_clear(ram_clear_m)
    );

    // ---- scenario config (plusargs) ----
    integer cfg_delta = 4;        // 4A.1 provisional; 3 = parameterized alt
    integer cfg_cyc   = 500000;   // acceptance runs use +CYCLES=5000000
    reg     cfg_lanediv = 1'b0;   // +LANEDIV: B runs in the AUX bank
    integer cfg_fwdelay = 0;      // +FWDELAY=<n>: stress the forwarding window
    reg     cfg_perturb = 1'b0;   // +PERTURB: independent A cpu-wait/stall mid-run
    reg     cfg_warmrst = 1'b0;   // +WARMRST (P5/D4): warm-reset A independently mid-run
    reg     cfg_timing  = 1'b0;   // +TIMING (P6/D5): timing-margin checker on the chip pins

    // ---- machine_ce one-time startup stagger (4A F1 mechanism) ----
    reg [31:0] ce_cnt = 32'd0;
    reg        ceA_r = 1'b0, ceB_r = 1'b0, ce_done = 1'b0;
    always @(posedge clk_mach or posedge machine_reset_base) begin
        if (machine_reset_base) begin
            ce_cnt <= 32'd0; ceA_r <= 1'b0; ceB_r <= 1'b0; ce_done <= 1'b0;
        end else if (!ce_done) begin
            ceA_r <= 1'b1;                                   // A: immediately
            ceB_r <= (ce_cnt >= cfg_delta);                  // B: +delta
            if (ce_cnt >= cfg_delta) ce_done <= 1'b1;
            ce_cnt <= ce_cnt + 32'd1;
        end
    end
    // ce_A/ce_B are defined after ss_addr (below, at the ss5 observation mux)
    // so they can be gated during ss_addr observation diversion - expert P1-2:
    // freeze the timing HAL and pause the scheduler while the predictor's
    // word5 is held, so the held word5 cannot go stale.
    // P5 (D4): warm_rst_a gives machine A an INDEPENDENT warm reset while B
    // keeps running. It must NOT touch machine_reset_base, so the one-time ce
    // stagger (ce_done) stays latched and is not reapplied ("preserve the delta
    // stagger"). reset_B is deliberately unchanged - A's reset cannot reach B.
    reg  warm_rst_a = 1'b0;
    wire reset_A = machine_reset | ~ce_done | warm_rst_a;
    wire reset_B = machine_reset | ~ce_done;

    // ---- machine RAM wires (candidate path) ----
    wire [17:0] a_ram_addr; wire [7:0] a_ram_di; wire [15:0] sched_do_a;
    wire        a_ram_aux, a_ram_we; wire [15:0] a_addr; wire a_cpu_we;
    wire [7:0]  a_io_sel, a_dev_sel;
    wire        a_clk2m, a_pz, a_video, a_hbl, a_vbl;
    wire        a_text_mode, a_hgr_mode, a_early_video, a_run_fill_ok;
    wire        a_col_line, a_hgr80_mode, a_gr2, a_col80, a_dhires;
    wire        a_read_key, a_spk; wire [7:0] a_K; wire [3:0] a_an; wire [63:0] a_t65;
    wire [17:0] b_ram_addr; wire [7:0] b_ram_di; wire [15:0] sched_do_b;
    wire        b_ram_aux, b_ram_we; wire [15:0] b_addr; wire b_cpu_we;
    wire [7:0]  b_io_sel, b_dev_sel;
    wire        b_clk2m, b_pz, b_video, b_hbl, b_vbl;
    wire        b_text_mode, b_hgr_mode, b_early_video, b_run_fill_ok;
    wire        b_col_line, b_hgr80_mode, b_gr2, b_col80, b_dhires;
    wire        b_read_key, b_spk; wire [7:0] b_K; wire [3:0] b_an; wire [63:0] b_t65;
    wire [15:0] gold_do_a, gold_do_b;   // oracle expected values

    wire [7:0] a_pd = 8'h00;   // no disk controller mounted
    wire [7:0] b_pd = 8'h00;

    // ---- ss bus (word5 held for scheduler observation during measurement) ----
    reg  [9:0]  ss_addr = 10'd5;
    reg  [63:0] ss_wdata_a = 64'd0, ss_wdata_b = 64'd0;
    reg         ss_wren  = 1'b0;
    wire [63:0] ss_rdata_a, ss_rdata_b;

    // Expert finding 4: freeze_both / set_pc_seq / set_lanes divert ss_addr off
    // word5 while the scheduler's predictor reads ss_rdata directly, which would
    // present it with a non-timing word during injection/drain. Hold the last
    // valid word5 and feed it whenever ss_addr != 5. The monitor's consume
    // detection still uses ss_rdata directly (ss_addr=5 throughout measurement).
    reg [63:0] ss5_hold_a = 64'd0, ss5_hold_b = 64'd0;
    always @(posedge clk_mach) begin
        if (ss_addr == 10'd5) begin
            ss5_hold_a <= ss_rdata_a;
            ss5_hold_b <= ss_rdata_b;
        end
    end
    wire [63:0] ss5_feed_a = (ss_addr == 10'd5) ? ss_rdata_a : ss5_hold_a;
    wire [63:0] ss5_feed_b = (ss_addr == 10'd5) ? ss_rdata_b : ss5_hold_b;

    // Expert P1-2: gate machine_ce while ss_addr is diverted off word5.
    // Freezing machine_ce stops the timing HAL, so the held word5 (ss5_hold)
    // cannot go stale, and the same gate pauses the scheduler (ce_a/ce_b) so
    // no active transaction runs during the observation diversion. timing_
    // generator processes ss_wren programming writes independent of machine_ce
    // (its if-branch precedes the else-if(machine_ce) HAL branch), so program
    // injection is unaffected. ce_A/ce_B resume live the instant ss_addr=5.
    wire ss_diverting = (ss_addr != 10'd5);
    wire ce_A = ceA_r & ~ss_diverting;
    wire ce_B = ceB_r & ~ss_diverting;

    reg tb_stall_a = 1'b0, tb_stall_b = 1'b0;
    reg cpu_wait_a = 1'b0;          // 4B.1-B +PERTURB: independent A wait states

    reg [19:0] blink_cnt = 20'd0;
    always @(posedge clk_mach) blink_cnt <= blink_cnt + 1'b1;
    wire flash_clk = blink_cnt[19];

    // ---- oracle manager-port registers (program injection into banks) ----
    reg         ssram_bank_a = 1'b0;
    reg  [15:0] ssram_addr_a = 16'h0;
    reg         ssram_rd_a   = 1'b0;
    reg         ssram_wr_a   = 1'b0;
    reg  [7:0]  ssram_wdata_a= 8'h0;
    reg         ssram_bank_b = 1'b0;
    reg  [15:0] ssram_addr_b = 16'h0;
    reg         ssram_rd_b   = 1'b0;
    reg         ssram_wr_b   = 1'b0;
    reg  [7:0]  ssram_wdata_b= 8'h0;

    // ==================================================================
    // CANDIDATE: experimental shared SRAM scheduler + chip model
    // ==================================================================
    wire [16:0] sram_a;
    wire [15:0] sram_dq;
    wire [15:0] dq_in, dq_out;   // scheduler split DQ (Stage 4C Track 1a)
    wire        dq_oe;
    wire        sram_oe_n, sram_we_n, sram_ub_n, sram_lb_n;
    wire        pc_a_w, pc_b_w, rga_w, rgb_w, dqdrive_w, winv_w, wino_w;
    wire [31:0] dbg_log_a, dbg_log_b, dbg_phy_a, dbg_phy_b;
    wire [31:0] dbg_ovf, dbg_cfl, dbg_cwm;
    wire [31:0] dbg_fw_w;
    wire [31:0] dbg_pend_a_w, dbg_pend_b_w;
    wire [15:0] dbg_caddr;

    sram_scheduler #(.FIFO_DEPTH(FIFO_DEPTH)) u_sched (
        .clk(clk_mach), .ce_a(ce_A), .ce_b(ce_B),
        .a_we(a_ram_we), .a_addr(a_ram_addr), .a_di(a_ram_di), .a_aux(a_ram_aux),
        .a_ss5(ss5_feed_a), .a_do(sched_do_a),
        .b_we(b_ram_we), .b_addr(b_ram_addr), .b_di(b_ram_di), .b_aux(b_ram_aux),
        .b_ss5(ss5_feed_b), .b_do(sched_do_b),
        .sram_a(sram_a), .dq_in(dq_in), .dq_out(dq_out), .dq_oe(dq_oe),
        .sram_oe_n(sram_oe_n), .sram_we_n(sram_we_n),
        .sram_ub_n(sram_ub_n), .sram_lb_n(sram_lb_n),
        .pred_cons_a(pc_a_w), .pred_cons_b(pc_b_w),
        .rd_grant_a(rga_w), .rd_grant_b(rgb_w),
        .dq_drive_o(dqdrive_w), .win_valid_o(winv_w), .win_owner_o(wino_w),
        .dbg_logical_a(dbg_log_a), .dbg_logical_b(dbg_log_b),
        .dbg_phys_a(dbg_phy_a), .dbg_phys_b(dbg_phy_b),
        .dbg_overflow(dbg_ovf), .dbg_conflict(dbg_cfl),
        .dbg_cwait_max(dbg_cwm), .dbg_fw(dbg_fw_w),
        .dbg_pend_a(dbg_pend_a_w), .dbg_pend_b(dbg_pend_b_w),
        .dbg_commit_addr(dbg_caddr), .stress_delay(cfg_fwdelay[7:0])
    );

    sram_model_2016 u_chip (
        .a(sram_a), .dq(sram_dq), .oe_n(sram_oe_n), .we_n(sram_we_n),
        .ub_n(sram_ub_n), .lb_n(sram_lb_n)
    );

    // Physical DQ tri-state bridge (prototype of the Stage 4C ownership wrapper):
    // ONE physical assign to the inout net -- scheduler dq_out when dq_oe, chip
    // read data returns on dq_in. Mirrors the production top-level tri-state.
    assign sram_dq = dq_oe ? dq_out : 16'hZZZZ;
    assign dq_in   = sram_dq;

    // ==================================================================
    // ORACLE: golden banks shadow each machine's RAW request stream; their
    // m_ram_do is the expected value at consume edges. Manager ports
    // receive the same program bytes that poke the chip model.
    // ==================================================================
    apple2e_ram_bank u_goldA (
        .clk(clk_mach),
        .m_ram_we(a_ram_we), .m_ram_addr(a_ram_addr), .m_ram_di(a_ram_di),
        .m_ram_aux(a_ram_aux), .m_ram_do(gold_do_a),
        .sweep_start(1'b0), .sweep_done(),
        .ss_ram_bank(ssram_bank_a), .ss_ram_addr(ssram_addr_a),
        .ss_ram_rd(ssram_rd_a), .ss_ram_wr(ssram_wr_a),
        .ss_ram_wdata(ssram_wdata_a), .mgr_ram_rdata()
    );
    apple2e_ram_bank u_goldB (
        .clk(clk_mach),
        .m_ram_we(b_ram_we), .m_ram_addr(b_ram_addr), .m_ram_di(b_ram_di),
        .m_ram_aux(b_ram_aux), .m_ram_do(gold_do_b),
        .sweep_start(1'b0), .sweep_done(),
        .ss_ram_bank(ssram_bank_b), .ss_ram_addr(ssram_addr_b),
        .ss_ram_rd(ssram_rd_b), .ss_ram_wr(ssram_wr_b),
        .ss_ram_wdata(ssram_wdata_b), .mgr_ram_rdata()
    );

    // P6 (D5) +TIMING: timing-margin checker on the chip pins - the dynamic
    // leg of the Finding-8 turnaround audit (DQ ownership + ordering) plus the
    // numeric margin report. Samples at negedge (settled controls). The ideal
    // model stays the differential reference; this only adds the timing leg.
    sram_timing_checker u_timing (
        .clk       (clk_mach),
        .enable    (cfg_timing),
        .we_n      (sram_we_n),
        .oe_n      (sram_oe_n),
        .dq_drive  (dqdrive_w),
        .rd_lo_en  (u_chip.rd_lo_en),
        .rd_hi_en  (u_chip.rd_hi_en)
    );

    // ==================================================================
    // Two REAL machines; their RAM data inputs come from the CANDIDATE
    // scheduler (this is the differential under test).
    // ==================================================================
    apple2 m1 (
        .CLK_14M(clk_mach), .CLK_2M(a_clk2m),
        .PALMODE(1'b0), .ROMSWITCH(1'b0), .CPU_WAIT(cpu_wait_a),
        .PHASE_ZERO(a_pz), .PHASE_ZERO_R(), .PHASE_ZERO_F(),
        .FLASH_CLK(flash_clk),
        .reset(reset_A), .cpu(1'b1), .STALL(tb_stall_a),
        .ADDR(a_addr), .ram_addr(a_ram_addr), .D(a_ram_di), .ram_do(sched_do_a),
        .aux(a_ram_aux), .PD(a_pd), .CPU_WE(a_cpu_we),
        .IRQ_n(1'b1), .NMI_n(1'b1), .ram_we(a_ram_we),
        .VIDEO(a_video), .COLOR_LINE(a_col_line), .RUN_FILL_OK(a_run_fill_ok),
        .TEXT_MODE(a_text_mode), .EARLY_VIDEO(a_early_video), .HGR_MODE(a_hgr_mode),
        .HGR80_MODE(a_hgr80_mode), .GR2(a_gr2), .COL80(a_col80), .DHIRES_MODE(a_dhires),
        .HBL(a_hbl), .VBL(a_vbl),
        .K(a_K), .READ_KEY(a_read_key), .AKD(1'b0), .AN(a_an), .GAMEPORT(8'h00),
        .PDL_STROBE(), .STB(),
        .IO_SELECT(a_io_sel), .DEVICE_SELECT(a_dev_sel), .IO_STROBE(),
        .ioctl_addr(25'h0), .ioctl_data(8'h00), .ioctl_index(8'h00),
        .ioctl_download(1'b0), .ioctl_wr(1'b0), .saturn_5_inslot(1'b0),
        .speaker(a_spk),
        .DBG_T65_REGS(a_t65), .DBG_DI(), .DBG_ROM_ADDR(), .DBG_ROM_OUT(),
        .ss_addr(ss_addr), .ss_wdata(ss_wdata_a), .ss_wren(ss_wren), .ss_rdata(ss_rdata_a),
        .machine_ce(ce_A), .cpu_frozen(),
        .Z80_EN(1'b0), .Z80_A(16'h0), .Z80_DO(8'h00), .Z80_WE(1'b0), .CPU_DI()
    );
    apple2 m2 (
        .CLK_14M(clk_mach), .CLK_2M(b_clk2m),
        .PALMODE(1'b0), .ROMSWITCH(1'b0), .CPU_WAIT(1'b0),
        .PHASE_ZERO(b_pz), .PHASE_ZERO_R(), .PHASE_ZERO_F(),
        .FLASH_CLK(flash_clk),
        .reset(reset_B), .cpu(1'b1), .STALL(tb_stall_b),
        .ADDR(b_addr), .ram_addr(b_ram_addr), .D(b_ram_di), .ram_do(sched_do_b),
        .aux(b_ram_aux), .PD(b_pd), .CPU_WE(b_cpu_we),
        .IRQ_n(1'b1), .NMI_n(1'b1), .ram_we(b_ram_we),
        .VIDEO(b_video), .COLOR_LINE(b_col_line), .RUN_FILL_OK(b_run_fill_ok),
        .TEXT_MODE(b_text_mode), .EARLY_VIDEO(b_early_video), .HGR_MODE(b_hgr_mode),
        .HGR80_MODE(b_hgr80_mode), .GR2(b_gr2), .COL80(b_col80), .DHIRES_MODE(b_dhires),
        .HBL(b_hbl), .VBL(b_vbl),
        .K(b_K), .READ_KEY(b_read_key), .AKD(1'b0), .AN(b_an), .GAMEPORT(8'h00),
        .PDL_STROBE(), .STB(),
        .IO_SELECT(b_io_sel), .DEVICE_SELECT(b_dev_sel), .IO_STROBE(),
        .ioctl_addr(25'h0), .ioctl_data(8'h00), .ioctl_index(8'h00),
        .ioctl_download(1'b0), .ioctl_wr(1'b0), .saturn_5_inslot(1'b0),
        .speaker(b_spk),
        .DBG_T65_REGS(b_t65), .DBG_DI(), .DBG_ROM_ADDR(), .DBG_ROM_OUT(),
        .ss_addr(ss_addr), .ss_wdata(ss_wdata_b), .ss_wren(ss_wren), .ss_rdata(ss_rdata_b),
        .machine_ce(ce_B), .cpu_frozen(),
        .Z80_EN(1'b0), .Z80_A(16'h0), .Z80_DO(8'h00), .Z80_WE(1'b0), .CPU_DI()
    );

    // ==================================================================
    // Scenario tasks
    // ==================================================================
    // Freeze both CPUs at a clean point + clear held write strobes.
    task automatic freeze_both;
        begin
            tb_stall_a = 1'b1; tb_stall_b = 1'b1;
            repeat (4) @(negedge clk_mach);
            ss_wren    = 1'b1;
            ss_addr    = 10'd2;
            ss_wdata_a = {47'd0, 1'b0, 1'b0, 1'b0, 1'b1, 1'b0, 1'b1, 1'b0, 1'b0, 1'b0, 8'h00};
            ss_wdata_b = ss_wdata_a;
            @(negedge clk_mach);
            ss_wren = 1'b0;
            ss_addr = 10'd5;    // restore the observation word
        end
    endtask

    // Divergent hammer programs (verified executing in 4A.1).
    reg [7:0] prog_a [0:15];
    reg [7:0] prog_b [0:15];
    initial begin
        // A @ $0300 (15B): LDA #$41; LDX #$00; loop: STA $0400,X;
        // LDA $0400,X (READBACK of the address just written - the write-first
        // forwarding stimulus); PHA (stack push); INX; JMP
        prog_a[0]=8'hA9; prog_a[1]=8'h41;
        prog_a[2]=8'hA2; prog_a[3]=8'h00;
        prog_a[4]=8'h9D; prog_a[5]=8'h00; prog_a[6]=8'h04;    // STA $0400,X
        prog_a[7]=8'hAD; prog_a[8]=8'h00; prog_a[9]=8'h04;    // LDA $0400,X
        prog_a[10]=8'h48;                                     // PHA
        prog_a[11]=8'hE8;                                     // INX
        prog_a[12]=8'h4C; prog_a[13]=8'h04; prog_a[14]=8'h03; // JMP $0304
        // B @ $0600 (9B): LDX #$00; loop: INC $0500,X (RMW); INX; JMP
        prog_b[0]=8'hA2; prog_b[1]=8'h00;
        prog_b[2]=8'hFE; prog_b[3]=8'h00; prog_b[4]=8'h05;
        prog_b[5]=8'hE8;
        prog_b[6]=8'h4C; prog_b[7]=8'h02; prog_b[8]=8'h06;
    end

    // Inject one program: bytes go to BOTH the chip model (backdoor poke,
    // safe while frozen - no chip write in flight) and the oracle bank
    // (manager port), so candidate and oracle hold identical contents.
    // lane=0 -> main (mem_lo / bank0); lane=1 -> aux (mem_hi / bank1).
    // player selects the chip region bit (sram_a[16]).
    task automatic inject_prog(input [15:0] pc, input [7:0] prog [0:15],
                               input integer len, input player, input lane);
        integer i;
        reg [16:0] pa;
        begin
            for (i = 0; i < len; i = i + 1) begin
                @(negedge clk_mach);
                pa = {player, pc + i[15:0]};
                if (lane == 1'b0) u_chip.poke(pa, prog[i], 8'h00);
                else              u_chip.poke(pa, 8'h00, prog[i]);
                if (player == 1'b0) begin
                    ssram_wr_a = 1'b1; ssram_bank_a = lane;
                    ssram_addr_a = pc + i[15:0]; ssram_wdata_a = prog[i];
                end else begin
                    ssram_wr_b = 1'b1; ssram_bank_b = lane;
                    ssram_addr_b = pc + i[15:0]; ssram_wdata_b = prog[i];
                end
            end
            @(negedge clk_mach);
            ssram_wr_a = 1'b0; ssram_wr_b = 1'b0;
        end
    endtask

    // PC/sequencer/clean-bus words: shared ss_wren strobe, per-machine wdata.
    task automatic set_pc_seq;
        begin
            @(negedge clk_mach);
            ss_wren = 1'b1; ss_addr = 10'd0;
            ss_wdata_a = {16'h0300, 8'h00, 8'h00, 8'h00, 8'hFD, 8'b00110100, 8'h00};
            ss_wdata_b = {16'h0600, 8'h00, 8'h00, 8'h00, 8'hFD, 8'b00110100, 8'h00};
            @(negedge clk_mach);
            ss_addr = 10'd1;
            ss_wdata_a = {8'h00, 16'h0000, 6'd0, 1'b0, 1'b1, 1'b0, 1'b0,
                          1'b0, 1'b0, 1'b0, 8'h00, 3'd0, 16'h0300};
            ss_wdata_b = {8'h00, 16'h0000, 6'd0, 1'b0, 1'b1, 1'b0, 1'b0,
                          1'b0, 1'b0, 1'b0, 8'h00, 3'd0, 16'h0600};
            @(negedge clk_mach);
            ss_addr = 10'd2;   // clean bus (we=0), shared
            ss_wdata_a = {47'd0, 1'b0, 1'b0, 1'b0, 1'b1, 1'b0, 1'b1,
                          1'b0, 1'b0, 1'b0, 8'h00};
            ss_wdata_b = ss_wdata_a;
            @(negedge clk_mach);
            ss_wren = 1'b0; ss_addr = 10'd5;
        end
    endtask

    // +LANEDIV word3 soft switches: A stays main (RAMRD/RAMWRT=0), B goes
    // aux (RAMRD/RAMWRT=1); both text40 (sw bit0). The strobe writes BOTH
    // machines, so A gets a known-consistent state too.
    task automatic set_lanes;
        begin
            @(negedge clk_mach);
            ss_wren = 1'b1; ss_addr = 10'd3;
            ss_wdata_a = {41'd0, 1'b0, 1'b1, 1'b0, 1'b0, 1'b0, 1'b0,
                          1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0,
                          1'b0, 1'b0, 8'h01};
            ss_wdata_b = {41'd0, 1'b0, 1'b1, 1'b0, 1'b0, 1'b0, 1'b0,
                          1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0,
                          1'b1, 1'b1, 8'h01};
            @(negedge clk_mach);
            ss_wren = 1'b0; ss_addr = 10'd5;
        end
    endtask

    // ==================================================================
    // Comparison + validation monitor
    // ==================================================================
    reg mon_en = 1'b0;
    integer cyc = 0;
    // Actual consumes decoded from ss word5 (trusted path; ss_addr=5 held).
    wire cons_a_act = ce_A & ss_rdata_a[21] & ~ss_rdata_a[20] & ss_rdata_a[19] & ~ss_rdata_a[18];
    wire cons_b_act = ce_B & ss_rdata_b[21] & ~ss_rdata_b[20] & ss_rdata_b[19] & ~ss_rdata_b[18];

    integer mm_a = 0, mm_b = 0;
    integer consa_n = 0, consb_n = 0;
    integer cpu_a = 0, vid_a = 0, cpu_b = 0, vid_b = 0;
    integer pbad_a = 0, pbad_b = 0;
    reg     pva_d = 1'b0, pvb_d = 1'b0;
    integer xchk_c = 0;
    integer content_n = 0, invbe_n = 0, badbe_n = 0, playerbad_n = 0;
    integer tb_commits = 0;
    integer fr_a = 0, fr_b = 0;
    reg     av_d = 1'b0, bv_d = 1'b0;
    integer first_mm_cyc = 0;
    reg [15:0] first_mm_a = 16'h0, first_mm_ga = 16'h0;
    reg [15:0] first_mm_b = 16'h0, first_mm_gb = 16'h0;
    integer fail = 0;

    // ==================================================================
    // 4B.1 HARDENING instrumentation (TB-side only; nothing here is ever in
    // a synthesis path). Expert review 2026-12-14 findings 1/2/5/6.
    // ==================================================================
    // F2: FIFO high-water marks - dbg_pend_a/b export CURRENT occupancy, so
    //     the TB samples it every cycle and keeps the max (a real high-water).
    integer hw_a = 0, hw_b = 0;
    // F1: per-write latency = logical acceptance (machine we rising edge) ->
    //     physical commit. The scheduler's cwait_max resets on EITHER player's
    //     commit (inter-service gap, not transaction age); these TB timestamps
    //     measure the true age of each queued write. Max per player.
    longint lat_max_a = 0, lat_max_b = 0;
    // F5: per-player transaction scoreboard. Expected-write queues packed as
    //     {7'd0, aux, dat[7:0], addr[15:0]} (32-bit); parallel push-timestamp
    //     queues. A physical commit pops the player's head and compares the
    //     chip-pin address / byte lane / data against the expected write.
    int     expq_a[$], expq_b[$];
    longint tsq_a[$], tsq_b[$];
    integer tb_push_a = 0, tb_push_b = 0;
    integer sb_mism = 0, sb_spur = 0;
    integer sb_mism_addr = 0, sb_mism_lane = 0, sb_mism_data = 0;
    reg     a_we_nq = 1'b0, b_we_nq = 1'b0;
    integer ncyc = 0;                 // negedge cycle counter (timestamps)
    reg     track_en = 1'b0;          // scoreboard active (measurement->drain)
    // scoreboard scratch (module level: avoids block-scope decl quirks).
    // Widths match their sources so the pin-capture / unpack assignments are
    // width-exact (expert finding 5 - clears the 9 WIDTHEXPAND warnings).
    reg        sb_player, sb_lb_en, sb_ub_en, sb_eaux;  // 1-bit
    reg [15:0] sb_caddr, sb_eaddr;                       // 16-bit
    reg [7:0]  sb_cdat,  sb_edat;                        // 8-bit
    integer    sb_e;                                  // packed elem (32-bit)
    longint    sb_ts, sb_lat, sb_lat_cyc;             // $time ns stamps + cycle latency
    // F6: drain + full-compare results. drain_ok is 1-bit (expert finding 5 -
    // clears the 2 WIDTHTRUNC `!drain_ok` warnings).
    reg     drain_ok = 1'b0;
    integer dwait = 0, hang_a = 0, hang_b = 0, cmp_mm = 0;
    // F3: saturation - per-player physical-commit counts + max inter-commit gap
    // (starvation proxy); commit rate derived at report time. "Eligible write
    // slot" starvation would need safe3 visibility (a scheduler export); the
    // per-player commit gap is the observable proxy for now.
    integer com_a = 0, com_b = 0;
    integer maxgap_a = 0, maxgap_b = 0, last_com_a = 0, last_com_b = 0;
    integer sat_gap;
    reg     com_a_init = 1'b0, com_b_init = 1'b0;
    // 4B.1-B +PERTURB (expert finding 3): B-unaffected evidence is measured
    // DURING the perturbation window, not just overall (consb_n != 0 is too weak).
    integer pert_cyc0 = 0, pert_consb0 = 0, pert_consb = 0, pert_cyc = 0;
    // Expert P1-3: unperturbed baseline reference for the B-unaffected gate -
    // B consumption over the clean interval before the perturb window - plus
    // longint scratch for the overflow-safe rate compare.
    integer pert_ref_cyc0 = 0, pert_ref_consb0 = 0, pert_ref_cyc = 0, pert_ref_consb = 0;
    longint pert_lb = 0, pert_rb = 0;
    // P5 (D4) +WARMRST metrics: baseline (clean interval before the warm
    // reset), the reset window, A's activity at release vs after reboot.
    integer wrm_cyc0 = 0, wrm_consB0 = 0;
    integer wrm_cyc = 0, wrm_consB = 0, wrm_consA_rel = 0, wrm_consA_after = 0;
    integer wrm_ref_cyc = 0, wrm_ref_consb = 0;
    integer wrm_ce_ok = 1;
    longint wrm_lb = 0, wrm_rb = 0;

    always @(posedge clk_mach) begin
        // Predictor validator pipeline: the prediction made during cycle n
        // (for cons n+1) is compared against the actual cons at edge n+2.
        pva_d <= pc_a_w;
        pvb_d <= pc_b_w;
        if (mon_en) begin
            cyc = cyc + 1;
            if (cyc > 4) begin    // skip pipeline-priming cycles
                if (pva_d !== cons_a_act) pbad_a = pbad_a + 1;
                if (pvb_d !== cons_b_act) pbad_b = pbad_b + 1;
            end
            // Observation path: hier vs ss (4A.1 fix #1 pattern)
            if (ss_rdata_a[21] !== m1.timing.AX || ss_rdata_a[20] !== m1.timing.CAS_N ||
                ss_rdata_a[19] !== m1.timing.RAS_N || ss_rdata_a[18] !== m1.timing.Q3) xchk_c++;
            if (ss_rdata_b[21] !== m2.timing.AX || ss_rdata_b[20] !== m2.timing.CAS_N ||
                ss_rdata_b[19] !== m2.timing.RAS_N || ss_rdata_b[18] !== m2.timing.Q3) xchk_c++;
            // Complete frames (VBL rising edge)
            if (a_vbl & ~av_d) fr_a = fr_a + 1;
            av_d <= a_vbl;
            if (b_vbl & ~bv_d) fr_b = fr_b + 1;
            bv_d <= b_vbl;
            // Compare at EVERY actual CPU/video consumption edge: the
            // machine latches ram_do at this very edge (apple2.v
            // RAM_data_latch), so pre-edge do vs oracle do is exactly the
            // value the machine will use.
            if (cons_a_act) begin
                consa_n = consa_n + 1;
                if (a_pz) cpu_a = cpu_a + 1; else vid_a = vid_a + 1;
                if (sched_do_a !== gold_do_a) begin
                    if (mm_a == 0) begin
                        first_mm_cyc = cyc; first_mm_a = sched_do_a; first_mm_ga = gold_do_a;
                    end
                    mm_a = mm_a + 1;
                end
            end
            if (cons_b_act) begin
                consb_n = consb_n + 1;
                if (b_pz) cpu_b = cpu_b + 1; else vid_b = vid_b + 1;
                if (sched_do_b !== gold_do_b) begin
                    if (mm_b == 0) begin first_mm_b = sched_do_b; first_mm_gb = gold_do_b; end
                    mm_b = mm_b + 1;
                end
            end
            // Bus integrity (cycle-sampled; the model's gate wires exist
            // for exactly these checks - Verilator is two-state).
            if ((u_chip.rd_lo_en | u_chip.rd_hi_en) & dqdrive_w) content_n++;
            if (u_chip.rd_be_invalid) invbe_n++;
            if (winv_w && !(sram_ub_n ^ sram_lb_n)) badbe_n++;
            if (winv_w && (sram_a[16] !== wino_w)) playerbad_n++;
            if (rga_w && (sram_a[16] !== 1'b0)) playerbad_n++;
            if (rgb_w && (sram_a[16] !== 1'b1)) playerbad_n++;
            // F2: FIFO high-water (current occupancy sampled every cycle)
            if (dbg_pend_a_w > hw_a) hw_a = dbg_pend_a_w;
            if (dbg_pend_b_w > hw_b) hw_b = dbg_pend_b_w;
        end
    end

    // Independent commit count: the chip model commits on WE# RISE edges.
    always @(posedge sram_we_n) begin
        tb_commits = tb_commits + 1;
        // Expert finding 6: the physical commit is this WE# RISE (the SRAM
        // latches on it), not the W1 midpoint used for the lane-stable
        // content compare. Latency = push stamp ($time, ns) to here, in
        // machine-cycle equivalents (period 69.84 ns). FIFO order pairs the
        // stamps (one commit at a time); player = sram_a[16], stable across
        // the window and checked equal to wino_w by the winv_w monitor.
        if (track_en) begin
            if (sram_a[16]) begin
                if (tsq_b.size() > 0) begin
                    sb_ts      = tsq_b.pop_front();
                    sb_lat     = $time - sb_ts;                 // ns
                    sb_lat_cyc = (sb_lat * 100 + 3492) / 6984;  // /69.84, rounded
                    if (sb_lat_cyc > lat_max_b) lat_max_b = sb_lat_cyc;
                end
            end else begin
                if (tsq_a.size() > 0) begin
                    sb_ts      = tsq_a.pop_front();
                    sb_lat     = $time - sb_ts;
                    sb_lat_cyc = (sb_lat * 100 + 3492) / 6984;
                    if (sb_lat_cyc > lat_max_a) lat_max_a = sb_lat_cyc;
                end
            end
        end
    end

    // ==================================================================
    // 4B.1 F1/F5: push/commit tracking + per-player scoreboard.
    // NEGEDGE-sampled (race-free: machine we + chip pins are stable
    // mid-cycle). A physical commit is captured during the stable WE#-LOW
    // phase (W1, win_d high): sram_a / byte-lane enables / dq are proven
    // stable across the whole 3-cycle window, so these equal the values at
    // the WE# edges. Content is compared here; per expert finding 6 the
    // LATENCY commit reference is the WE# RISE (posedge sram_we_n block).
    // ==================================================================
    always @(negedge clk_mach) begin
        ncyc = ncyc + 1;
        if (track_en) begin
            // ---- logical-write pushes: machine we rising edges ----
            if (a_ram_we & ~a_we_nq) begin
                expq_a.push_back({7'd0, a_ram_aux, a_ram_di, a_ram_addr[15:0]});
                tsq_a.push_back($time);   // finding 6: ns stamp; latency ref = WE# rise
                tb_push_a = tb_push_a + 1;
            end
            a_we_nq = a_ram_we;
            if (b_ram_we & ~b_we_nq) begin
                expq_b.push_back({7'd0, b_ram_aux, b_ram_di, b_ram_addr[15:0]});
                tsq_b.push_back($time);
                tb_push_b = tb_push_b + 1;
            end
            b_we_nq = b_ram_we;
            // ---- physical commits: one window (W1) per commit ----
            if (winv_w) begin
                sb_player = sram_a[16];
                sb_caddr  = sram_a[15:0];
                // active-low lane enables: a lane is ENABLED when its pin is 0.
                // sb_lb_en/sb_ub_en are 1-bit regs, so `~pin` is width-exact
                // (the 4B.1-A first-run -1/-2 bug came from inverting a 1-bit
                // pin into a 32-bit integer: zero-extended THEN complemented).
                sb_lb_en  = ~sram_lb_n;
                sb_ub_en  = ~sram_ub_n;
                // Expert finding 1: sample the PHYSICALLY ENABLED byte lane, not
                // always dq[7:0]. The chip commits dq[7:0]->mem_lo (lb_n=0) /
                // dq[15:8]->mem_hi (ub_n=0); a write enables exactly one lane.
                sb_cdat   = sb_lb_en ? sram_dq[7:0] : sram_dq[15:8];
                // F3 saturation (measurement window only): per-player commit
                // count + max inter-commit gap (starvation proxy). sb_player =
                // sram_a[16] = commit_owner, stable across the whole window.
                if (mon_en) begin
                    if (sb_player == 0) begin
                        com_a = com_a + 1;
                        if (!com_a_init) begin last_com_a = ncyc; com_a_init = 1'b1; end
                        else begin
                            sat_gap = ncyc - last_com_a;
                            if (sat_gap > maxgap_a) maxgap_a = sat_gap;
                            last_com_a = ncyc;
                        end
                    end else begin
                        com_b = com_b + 1;
                        if (!com_b_init) begin last_com_b = ncyc; com_b_init = 1'b1; end
                        else begin
                            sat_gap = ncyc - last_com_b;
                            if (sat_gap > maxgap_b) maxgap_b = sat_gap;
                            last_com_b = ncyc;
                        end
                    end
                end
                if (sb_player == 0) begin
                    if (expq_a.size() == 0) begin
                        sb_spur = sb_spur + 1;
                    end else begin
                        sb_e = expq_a.pop_front();   // content only; latency ref = WE# rise
                        sb_eaddr = sb_e[15:0]; sb_edat = sb_e[23:16]; sb_eaux = sb_e[24];
                        if (sb_eaddr !== sb_caddr) begin sb_mism_addr = sb_mism_addr + 1; sb_mism = sb_mism + 1; end
                        if (sb_eaux == 0) begin if (!(sb_lb_en == 1 && sb_ub_en == 0)) begin sb_mism_lane = sb_mism_lane + 1; sb_mism = sb_mism + 1; end end
                        else             begin if (!(sb_ub_en == 1 && sb_lb_en == 0)) begin sb_mism_lane = sb_mism_lane + 1; sb_mism = sb_mism + 1; end end
                        if (sb_edat !== sb_cdat) begin sb_mism_data = sb_mism_data + 1; sb_mism = sb_mism + 1; end
                    end
                end else begin
                    if (expq_b.size() == 0) begin
                        sb_spur = sb_spur + 1;
                    end else begin
                        sb_e = expq_b.pop_front();   // content only; latency ref = WE# rise
                        sb_eaddr = sb_e[15:0]; sb_edat = sb_e[23:16]; sb_eaux = sb_e[24];
                        if (sb_eaddr !== sb_caddr) begin sb_mism_addr = sb_mism_addr + 1; sb_mism = sb_mism + 1; end
                        if (sb_eaux == 0) begin if (!(sb_lb_en == 1 && sb_ub_en == 0)) begin sb_mism_lane = sb_mism_lane + 1; sb_mism = sb_mism + 1; end end
                        else             begin if (!(sb_ub_en == 1 && sb_lb_en == 0)) begin sb_mism_lane = sb_mism_lane + 1; sb_mism = sb_mism + 1; end end
                        if (sb_edat !== sb_cdat) begin sb_mism_data = sb_mism_data + 1; sb_mism = sb_mism + 1; end
                    end
                end
            end
        end
    end

    // ==================================================================
    initial begin
        integer i;
        if ($value$plusargs("DELTA=%d",  cfg_delta)) ;
        if ($value$plusargs("CYCLES=%d", cfg_cyc))   ;
        if ($value$plusargs("FWDELAY=%d", cfg_fwdelay)) ;
        if ($test$plusargs("LANEDIV"))   cfg_lanediv = 1'b1;
        if ($test$plusargs("PERTURB"))   cfg_perturb = 1'b1;
        if ($test$plusargs("WARMRST"))   cfg_warmrst = 1'b1;
        if ($test$plusargs("TIMING"))    cfg_timing  = 1'b1;

        $display("=== tb_versus_4b1 (hardening): delta=%0d cycles=%0d lanediv=%0d ===",
                 cfg_delta, cfg_cyc, cfg_lanediv);

        // power-on: hold reset; chip model + oracle banks power up zeroed
        machine_reset_base = 1'b1;
        repeat (8) @(posedge clk_mach);
        machine_reset_base = 1'b0;

        // 4B.1: scoreboard/latency tracking is active from the START of machine
        // execution (boot onward), NOT just the measurement window. stress_delay
        // can defer a commit hundreds of cycles past its push (fwstress measured
        // lat_max=525, FIFO high-water=8), so a write pushed in the spin-up / late
        // boot can still be PENDING when the window opens. Tracking must begin
        // before any write that might commit inside the window, or the expected
        // queue desyncs from the commit stream (the fwstress first-run failure).
        // Push and commit are both tracked on this one continuous window, so
        // boot/stagger traffic cannot desync them (ram_we=0 while in reset).
        track_en = 1'b1;

        // stagger + boot settle (ROM runs on zeroed RAM; ss word5 observed)
        repeat (3000) @(posedge clk_mach);

        // freeze + dual-inject the divergent programs
        freeze_both;
        inject_prog(16'h0300, prog_a, 15, 1'b0, 1'b0);        // A: main lane
        inject_prog(16'h0600, prog_b, 9, 1'b1, cfg_lanediv);  // B: main or aux
        set_pc_seq;
        if (cfg_lanediv) set_lanes;

        // execution sanity: the oracle banks hold the program bytes
        $write("INJ-VERIFY A@0300:");
        for (i = 0; i < 15; i = i + 1)
            $write(" %02h", u_goldA.ram_main[16'h0300 + i[15:0]]);
        $write(" | B@0600:");
        for (i = 0; i < 9; i = i + 1)
            if (cfg_lanediv) $write(" %02h", u_goldB.ram_aux[16'h0600 + i[15:0]]);
            else             $write(" %02h", u_goldB.ram_main[16'h0600 + i[15:0]]);
        $display("");

        // release + spin up the loops
        tb_stall_a = 1'b0; tb_stall_b = 1'b0;
        repeat (200) @(posedge clk_mach);

        // measurement window
        mon_en = 1'b1;
        ss_addr = 10'd5;
        // Expert P1-3: record the unperturbed baseline start; the clean
        // interval below (before the perturb window) defines the reference rate.
        pert_ref_cyc0 = cyc; pert_ref_consb0 = consb_n;
        repeat (cfg_cyc/2) @(posedge clk_mach);
        // 4B.1-B +PERTURB: program-preserving perturbations on machine A
        // mid-run (CPU wait states, then stall). The one-time ce stagger is
        // latched (ce_done) and must NOT be reapplied; machine B must stay
        // unaffected; the scheduler differential (mm/collide) must hold.
        if (cfg_perturb) begin
            pert_ref_cyc = cyc - pert_ref_cyc0; pert_ref_consb = consb_n - pert_ref_consb0;
            pert_cyc0 = cyc; pert_consb0 = consb_n;
            cpu_wait_a = 1'b1; repeat (cfg_cyc/8) @(posedge clk_mach); cpu_wait_a = 1'b0;
            repeat (cfg_cyc/8) @(posedge clk_mach);
            tb_stall_a = 1'b1; repeat (cfg_cyc/8) @(posedge clk_mach); tb_stall_a = 1'b0;
            pert_consb = consb_n - pert_consb0;
            pert_cyc   = cyc - pert_cyc0;
        end
        // P5 (D4) +WARMRST: warm-reset machine A INDEPENDENTLY mid-run while B
        // keeps running with pending/in-flight writes. A returns to the ROM
        // reset vector and reboots (its traffic changes, per the D4 note); the
        // golden banks shadow A's actual writes, so the differential stays valid.
        // Requirements: the one-time ce stagger stays latched (NOT reapplied),
        // B is unaffected, and A resumes (reboots) after release.
        if (cfg_warmrst) begin
            wrm_ref_cyc   = cyc - pert_ref_cyc0;         // clean-interval baseline
            wrm_ref_consb = consb_n - pert_ref_consb0;
            wrm_cyc0 = cyc; wrm_consB0 = consb_n;
            warm_rst_a = 1'b1;                           // assert A's independent reset
            repeat (64) @(posedge clk_mach);             // hold for a clean reset
            warm_rst_a = 1'b0;                           // release -> A fetches ROM vector
            wrm_consA_rel = consa_n;                     // A activity at the release instant
            repeat (cfg_cyc/8) @(posedge clk_mach);      // settle: A reboots, B keeps running
            wrm_cyc = cyc - wrm_cyc0;
            wrm_consB = consb_n - wrm_consB0;
            wrm_consA_after = consa_n;
            if (ce_done !== 1'b1) wrm_ce_ok = 0;         // stagger must NOT be reapplied
        end
        repeat (cfg_cyc/2) @(posedge clk_mach);
        mon_en = 1'b0;

        // ---- 4B.1 F6: freeze, drain the write queues, retire the physical
        //      windows, then compare the FULL 262144-byte SRAM against both
        //      golden banks. Catches writes to addresses never read back and
        //      wrong lane / wrong lower address / wrong player bit, which the
        //      consume-edge compare alone cannot see. ----
        freeze_both;
        drain_ok = 0; dwait = 0;
        while (!drain_ok && dwait < 5000) begin
            @(posedge clk_mach);
            dwait = dwait + 1;
            if ((dbg_pend_a_w == 0) && (dbg_pend_b_w == 0) && (winv_w == 1'b0)) begin
                repeat (8) @(posedge clk_mach);   // retire win_d2 tail + last commits
                drain_ok = 1;
            end
        end
        track_en = 1'b0;
        hang_a = expq_a.size();
        hang_b = expq_b.size();
        cmp_mm = 0;
        for (i = 0; i < 65536; i = i + 1) begin
            if (u_chip.mem_lo[i]       !== u_goldA.ram_main[i]) cmp_mm = cmp_mm + 1;
            if (u_chip.mem_hi[i]       !== u_goldA.ram_aux[i])  cmp_mm = cmp_mm + 1;
            if (u_chip.mem_lo[65536+i] !== u_goldB.ram_main[i]) cmp_mm = cmp_mm + 1;
            if (u_chip.mem_hi[65536+i] !== u_goldB.ram_aux[i])  cmp_mm = cmp_mm + 1;
        end

        // ---- report ----
        $display("STATS delta=%0d cyc=%0d consA=%0d consB=%0d cpuA=%0d vidA=%0d cpuB=%0d vidB=%0d",
                 cfg_delta, cyc, consa_n, consb_n, cpu_a, vid_a, cpu_b, vid_b);
        $display("WRITES logicalA=%0d logicalB=%0d physA=%0d physB=%0d pendA=%0d pendB=%0d tb_commits=%0d cwait_max=%0d overflow=%0d fw_fwd=%0d fwdelay=%0d",
                 dbg_log_a, dbg_log_b, dbg_phy_a, dbg_phy_b, dbg_pend_a_w, dbg_pend_b_w,
                 tb_commits, dbg_cwm, dbg_ovf, dbg_fw_w, cfg_fwdelay);
        $display("LATENCY lat_maxA=%0d lat_maxB=%0d | HW hwA=%0d hwB=%0d depth=%0d | PUSH pushA=%0d pushB=%0d",
                 lat_max_a, lat_max_b, hw_a, hw_b, FIFO_DEPTH, tb_push_a, tb_push_b);
        $display("SCOREBOARD sb_mism=%0d (addr=%0d lane=%0d data=%0d) sb_spur=%0d hangA=%0d hangB=%0d | DRAIN ok=%0d dwait=%0d | FULLCMP cmp_mm=%0d/262144",
                 sb_mism, sb_mism_addr, sb_mism_lane, sb_mism_data, sb_spur, hang_a, hang_b, drain_ok, dwait, cmp_mm);
        $display("SATURATION comA=%0d comB=%0d totcom=%0d maxgapA=%0d maxgapB=%0d cyc=%0d com_per_kcyc=%0d",
                 com_a, com_b, com_a + com_b, maxgap_a, maxgap_b, cyc,
                 (cyc > 0) ? ((com_a + com_b) * 1000) / cyc : 0);
        if (cfg_perturb)
            $display("PERTURB B-inside-window consb=%0d over %0d cyc (nominal ~%0d; disruption floor = half nominal)",
                     pert_consb, pert_cyc, pert_cyc / 7);
        if (cfg_warmrst)
            $display("WARMRST A-reset window %0d cyc | B consb=%0d (baseline %0d/%0d cyc) | A consA %0d(release)->%0d(after) | ce_done_ok=%0d",
                     wrm_cyc, wrm_consB, wrm_ref_consb, wrm_ref_cyc, wrm_consA_rel, wrm_consA_after, wrm_ce_ok);
        $display("GATES mmA=%0d mmB=%0d pbadA=%0d pbadB=%0d conflict=%0d xchk=%0d contend=%0d invbe=%0d badbe=%0d playerbad=%0d framesA=%0d framesB=%0d",
                 mm_a, mm_b, pbad_a, pbad_b, dbg_cfl, xchk_c, content_n, invbe_n, badbe_n,
                 playerbad_n, fr_a, fr_b);
        if (mm_a != 0 || mm_b != 0)
            $display("  first mismatch: A cyc=%0d sched=%04h gold=%04h | B sched=%04h gold=%04h",
                     first_mm_cyc, first_mm_a, first_mm_ga, first_mm_b, first_mm_gb);

        // ---- verdict gates (expert: ALL must be zero) ----
        if (mm_a != 0 || mm_b != 0) begin
            fail = 1; $display("FAIL gate: m_ram_do mismatch at consume edges (A=%0d B=%0d)", mm_a, mm_b);
        end
        if (pbad_a != 0 || pbad_b != 0) begin
            fail = 1; $display("FAIL gate: predictor validator (A=%0d B=%0d)", pbad_a, pbad_b);
        end
        if (dbg_ovf != 0) begin
            fail = 1; $display("FAIL gate: FIFO overflow - lost writes (%0d)", dbg_ovf);
        end
        if (dbg_log_a != dbg_phy_a + dbg_pend_a_w || dbg_log_b != dbg_phy_b + dbg_pend_b_w) begin
            fail = 1; $display("FAIL gate: lost write - logical != physical+pending (A %0d vs %0d+%0d, B %0d vs %0d+%0d)",
                               dbg_log_a, dbg_phy_a, dbg_pend_a_w, dbg_log_b, dbg_phy_b, dbg_pend_b_w);
        end
        if (tb_commits != (dbg_phy_a + dbg_phy_b)) begin
            fail = 1; $display("FAIL gate: independent commit count %0d != %0d",
                               tb_commits, dbg_phy_a + dbg_phy_b);
        end
        if (dbg_cfl != 0) begin
            fail = 1; $display("FAIL gate: read conflict - both predicted same cycle (%0d)", dbg_cfl);
        end
        if (cfg_fwdelay != 0 && dbg_fw_w == 0) begin
            fail = 1; $display("FAIL gate: forwarding stress ran but forwarding never fired (fwdelay=%0d)", cfg_fwdelay);
        end
        if (xchk_c != 0) begin
            fail = 1; $display("FAIL gate: observation path hier-vs-ss (%0d)", xchk_c);
        end
        if (content_n != 0) begin
            fail = 1; $display("FAIL gate: bus contention - chip drove while FPGA drove (%0d)", content_n);
        end
        if (cfg_timing) begin
            u_timing.report;
            if (u_timing.overlap_n != 0 || u_timing.r2w_viol_n != 0 || u_timing.w2r_viol_n != 0) begin
                fail = 1; $display("FAIL gate: timing-margin checker - overlap=%0d r2w_viol=%0d w2r_viol=%0d (DQ ownership / turnaround ordering)",
                                   u_timing.overlap_n, u_timing.r2w_viol_n, u_timing.w2r_viol_n);
            end
        end
        if (invbe_n != 0 || badbe_n != 0) begin
            fail = 1; $display("FAIL gate: invalid byte enables (model=%0d window=%0d)", invbe_n, badbe_n);
        end
        if (playerbad_n != 0) begin
            fail = 1; $display("FAIL gate: player bit / region violation (%0d)", playerbad_n);
        end
        if (fr_a == 0 || fr_b == 0) begin
            fail = 1; $display("FAIL gate: no complete frames counted (A=%0d B=%0d)", fr_a, fr_b);
        end
        if (cfg_warmrst) begin
            // A warm-resets mid-run and reboots to ROM/monitor, so its TOTAL
            // write count is intentionally below the hammer-rate floor (it only
            // runs prog_a for the pre-reset half). The scheduler-integrity gates
            // still cover A; check that A wrote at all and B held hammer rate.
            if (dbg_log_a == 0 || dbg_log_b * 400 < cyc) begin
                fail = 1; $display("FAIL gate: warm-reset write sanity (logA=%0d logB=%0d cyc=%0d) - A must write pre-reset, B at hammer rate",
                                   dbg_log_a, dbg_log_b, cyc);
            end
        end else if (dbg_log_a * 400 < cyc || dbg_log_b * 400 < cyc) begin
            fail = 1; $display("FAIL gate: write programs not at hammer rate (logA=%0d logB=%0d cyc=%0d)",
                               dbg_log_a, dbg_log_b, cyc);
        end
        // 4B.1-B +PERTURB (expert finding 3): B must be unaffected THROUGHOUT
        // the perturbation - measure B's consume rate INSIDE the window, not just
        // consb_n != 0 overall. Nominal B consume rate is ~1 per 7 cycles; the
        // disruption floor is half that. The stagger must not be reapplied.
        if (cfg_perturb) begin
            if (pert_consb == 0) begin
                fail = 1; $display("FAIL gate: perturb - B stopped consuming during perturbation (consb=%0d over %0d cyc)", pert_consb, pert_cyc);
            end else if (pert_ref_cyc == 0 || pert_ref_consb == 0) begin
                fail = 1; $display("FAIL gate: perturb - no clean baseline captured (ref_consb=%0d over %0d cyc)", pert_ref_consb, pert_ref_cyc);
            end else begin
                // Expert P1-3: compare in-window B consumption against B's OWN
                // unperturbed baseline rate (clean interval before the window),
                // not a fixed 1/7 nominal that tolerates ~50% disruption. B's
                // timing is independent of A's perturbation, so the baseline is
                // a valid independent reference. Require >= 90% of the
                // baseline-expectation; overflow-safe via longint scratch.
                pert_lb = pert_consb;
                pert_lb = pert_lb * pert_ref_cyc * 10;
                pert_rb = pert_ref_consb;
                pert_rb = pert_rb * pert_cyc * 9;
                if (pert_lb < pert_rb) begin
                    fail = 1; $display("FAIL gate: perturb - B consume rate disrupted: in-window %0d/%0d cyc vs unperturbed baseline %0d/%0d cyc (<90%%)", pert_consb, pert_cyc, pert_ref_consb, pert_ref_cyc);
                end
            end
            if (ce_done !== 1'b1) begin
                fail = 1; $display("FAIL gate: perturb - ce stagger was reapplied (ce_done=%0d)", ce_done);
            end
        end
        // P5 (D4) +WARMRST gates: (1) the one-time ce stagger must NOT be
        // reapplied by A's warm reset; (2) B must be unaffected (consume rate
        // >= 90% of its own clean baseline, same floor as PERTURB); (3) A must
        // resume (reboot) after release. B's write integrity through the reset
        // is covered by the shared scoreboard/overflow/contention/FULLCMP gates.
        if (cfg_warmrst) begin
            if (!wrm_ce_ok) begin
                fail = 1; $display("FAIL gate: warm-reset - ce stagger was reapplied (ce_done=%0d)", ce_done);
            end
            if (wrm_consB == 0) begin
                fail = 1; $display("FAIL gate: warm-reset - B stopped during A reset (consb=%0d over %0d cyc)", wrm_consB, wrm_cyc);
            end else if (wrm_ref_cyc == 0 || wrm_ref_consb == 0) begin
                fail = 1; $display("FAIL gate: warm-reset - no clean baseline captured (ref_consb=%0d over %0d cyc)", wrm_ref_consb, wrm_ref_cyc);
            end else begin
                wrm_lb = wrm_consB;
                wrm_lb = wrm_lb * wrm_ref_cyc * 10;
                wrm_rb = wrm_ref_consb;
                wrm_rb = wrm_rb * wrm_cyc * 9;
                if (wrm_lb < wrm_rb) begin
                    fail = 1; $display("FAIL gate: warm-reset - B consume rate disrupted: in-window %0d/%0d cyc vs baseline %0d/%0d cyc (<90%%)", wrm_consB, wrm_cyc, wrm_ref_consb, wrm_ref_cyc);
                end
            end
            if (wrm_consA_after <= wrm_consA_rel) begin
                fail = 1; $display("FAIL gate: warm-reset - A did not resume after release (consA %0d -> %0d)", wrm_consA_rel, wrm_consA_after);
            end
        end
        // ---- 4B.1 hardening gates (F1 latency / F2 high-water / F5 scoreboard
        //      / F6 drain + full compare) ----
        if (sb_mism != 0) begin
            fail = 1; $display("FAIL gate: scoreboard addr/lane/data mismatch (%0d)", sb_mism);
        end
        if (sb_spur != 0) begin
            fail = 1; $display("FAIL gate: spurious commit - no expected write (%0d)", sb_spur);
        end
        if (cmp_mm != 0) begin
            fail = 1; $display("FAIL gate: full 262144-byte SRAM compare mismatch (%0d)", cmp_mm);
        end
        if (!drain_ok) begin
            fail = 1; $display("FAIL gate: drain timeout - queues/window not retired (dwait=%0d)", dwait);
        end
        if (hang_a != 0 || hang_b != 0) begin
            fail = 1; $display("FAIL gate: hanging writes after drain (A=%0d B=%0d)", hang_a, hang_b);
        end
        if (hw_a > FIFO_DEPTH || hw_b > FIFO_DEPTH) begin
            fail = 1; $display("FAIL gate: FIFO high-water exceeds depth %0d (hwA=%0d hwB=%0d)", FIFO_DEPTH, hw_a, hw_b);
        end
        if (lat_max_a >= 10000 || lat_max_b >= 10000) begin
            fail = 1; $display("FAIL gate: write latency runaway (latA=%0d latB=%0d)", lat_max_a, lat_max_b);
        end
        if (fail == 0)
            $display("PASS versus-4b1 hardening: delta=%0d cyc=%0d frames A=%0d B=%0d - ALL GATES ZERO (base + latency/highwater/scoreboard/drain/full-compare)",
                     cfg_delta, cyc, fr_a, fr_b);
        else
            $display("FAIL versus-4b1 hardening: see gates above");
        $finish;
    end
endmodule
