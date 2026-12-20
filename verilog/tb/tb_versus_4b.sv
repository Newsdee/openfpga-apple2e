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
module tb_versus_4b;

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
    wire ce_A = ceA_r;
    wire ce_B = ceB_r;
    wire reset_A = machine_reset | ~ce_done;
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

    reg tb_stall_a = 1'b0, tb_stall_b = 1'b0;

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

    sram_scheduler #(.FIFO_DEPTH(8)) u_sched (
        .clk(clk_mach), .ce_a(ce_A), .ce_b(ce_B),
        .a_we(a_ram_we), .a_addr(a_ram_addr), .a_di(a_ram_di), .a_aux(a_ram_aux),
        .a_ss5(ss_rdata_a), .a_do(sched_do_a),
        .b_we(b_ram_we), .b_addr(b_ram_addr), .b_di(b_ram_di), .b_aux(b_ram_aux),
        .b_ss5(ss_rdata_b), .b_do(sched_do_b),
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

    // ==================================================================
    // Two REAL machines; their RAM data inputs come from the CANDIDATE
    // scheduler (this is the differential under test).
    // ==================================================================
    apple2 m1 (
        .CLK_14M(clk_mach), .CLK_2M(a_clk2m),
        .PALMODE(1'b0), .ROMSWITCH(1'b0), .CPU_WAIT(1'b0),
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
        end
    end

    // Independent commit count: the chip model commits on WE# RISE edges.
    always @(posedge sram_we_n) tb_commits = tb_commits + 1;

    // ==================================================================
    initial begin
        integer i;
        if ($value$plusargs("DELTA=%d",  cfg_delta)) ;
        if ($value$plusargs("CYCLES=%d", cfg_cyc))   ;
        if ($value$plusargs("FWDELAY=%d", cfg_fwdelay)) ;
        if ($test$plusargs("LANEDIV"))   cfg_lanediv = 1'b1;

        $display("=== tb_versus_4b: delta=%0d cycles=%0d lanediv=%0d ===",
                 cfg_delta, cfg_cyc, cfg_lanediv);

        // power-on: hold reset; chip model + oracle banks power up zeroed
        machine_reset_base = 1'b1;
        repeat (8) @(posedge clk_mach);
        machine_reset_base = 1'b0;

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
        repeat (cfg_cyc) @(posedge clk_mach);
        mon_en = 1'b0;

        // ---- report ----
        $display("STATS delta=%0d cyc=%0d consA=%0d consB=%0d cpuA=%0d vidA=%0d cpuB=%0d vidB=%0d",
                 cfg_delta, cyc, consa_n, consb_n, cpu_a, vid_a, cpu_b, vid_b);
        $display("WRITES logicalA=%0d logicalB=%0d physA=%0d physB=%0d pendA=%0d pendB=%0d tb_commits=%0d cwait_max=%0d overflow=%0d fw_fwd=%0d fwdelay=%0d",
                 dbg_log_a, dbg_log_b, dbg_phy_a, dbg_phy_b, dbg_pend_a_w, dbg_pend_b_w,
                 tb_commits, dbg_cwm, dbg_ovf, dbg_fw_w, cfg_fwdelay);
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
        if (invbe_n != 0 || badbe_n != 0) begin
            fail = 1; $display("FAIL gate: invalid byte enables (model=%0d window=%0d)", invbe_n, badbe_n);
        end
        if (playerbad_n != 0) begin
            fail = 1; $display("FAIL gate: player bit / region violation (%0d)", playerbad_n);
        end
        if (fr_a == 0 || fr_b == 0) begin
            fail = 1; $display("FAIL gate: no complete frames counted (A=%0d B=%0d)", fr_a, fr_b);
        end
        if (dbg_log_a * 400 < cyc || dbg_log_b * 400 < cyc) begin
            fail = 1; $display("FAIL gate: write programs not at hammer rate (logA=%0d logB=%0d cyc=%0d)",
                               dbg_log_a, dbg_log_b, cyc);
        end
        if (fail == 0)
            $display("PASS versus-4b differential: delta=%0d cyc=%0d frames A=%0d B=%0d - ALL GATES ZERO (mismatch/predictor/conflict/contention/lost-write/byte-enable/player-bit)",
                     cfg_delta, cyc, fr_a, fr_b);
        else
            $display("FAIL versus-4b differential: see gates above");
        $finish;
    end
endmodule
