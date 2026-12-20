//
// tb_versus_4a.sv - Versus Stage 4A CHARACTERIZATION (timing/occupancy only).
//
// Expert-review FIRST TASK (2026-12-14): before building the production
// transaction scheduler, MEASURE how two real Apple II machines' RAM-access
// patterns behave under a timing-grid stagger, to fix the stagger delta and
// the physical-service spacing with evidence, not assumption.
//
// tb_sram_arb is hereby RECLASSIFIED: it was a READ-ONLY mathematical-
// feasibility model of idealized consume grids. It did NOT model the stateful
// sram_backend write pipeline (multi-cycle WE pulses + registered hold tails),
// physical SRAM occupancy, write-first forwarding, or read/write turnaround.
// It is feasibility-only, NOT proof of full arbitration. This harness runs TWO
// REAL `apple2` cores against independent golden banks.
//
// Expert findings under test:
//  F1 timing_generator.v has NO reset; timing state advances ONLY under
//     machine_ce. A CPU-reset-delay stagger does NOT stagger RAM consume.
//     The stagger must gate machine_ce (one-time at startup, while the CPUs
//     are still in reset). MODE=neg proves F1 (reset-only stagger must still
//     collide); MODE=ce proves the fix (ce stagger separates the grids).
//  F2 sram_backend is stateful; a separated consume grid does NOT bound
//     physical occupancy. Measured here: write-pulse occupancy + minimum
//     physical service spacing + worst-case read/write schedule.
//  F3 dual-region clear needs > 262144 cycles vs reboot_ctl's 18-bit timeout
//     - noted for the Versus startup FSM (not exercised here; each machine
//     keeps its own golden bank, zero-filled by the bank's initial block).
//
// ONE CONFIG PER RUN (the ce stagger is one-time and must not be reapplied
// per cold reset). The runner sweeps configs via plusargs:
//   +DELTA=<n>        stagger delta in machine cycles (default 3)
//   +NEGCTRL          reset-only negative control (ce=1 both, reset_B delayed)
//   +CYCLES=<n>       measurement window length (default 50000)
//
// Observation WITHOUT editing pinned machine files: per-machine ss_rdata word
// 5 exposes timing state (AX=bit21, CAS_N=bit20, RAS_N=bit19, Q3=bit18,
// PHI0=bit22, V=[15:7], H=[6:0]). The monitor uses hierarchical refs (the
// proven tb_ram_contract shape) and CROSS-CHECKS them against ss word5 at
// startup; a mismatch is reported (hier refs can freeze under --binary
// --timing). Consume condition (apple2.v:308): machine_ce & AX & ~CAS_N &
// RAS_N & ~Q3. RAM is delivered BEFORE the consumption edge (T+1).
//
// Toolchain (5.050): no expression part-selects; `expect` unused; exit code
// derived from the ^PASS/^FAIL log line by the runner.
`timescale 1ns/1ps
module tb_versus_4a;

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
    integer cfg_delta = 3;
    reg     cfg_neg   = 1'b0;
    integer cfg_cyc   = 500000;   // FIX #3 (4A.1): >=500k for characterization
    reg     cfg_modetest = 1'b0;   // +MODETEST : different video modes A/B (A2/R1)
    reg     cfg_stalltest = 1'b0;  // +STALLTEST: stall A mid-window, verify B unaffected
    reg     cfg_writetest = 1'b0;  // +WWRITE   : force dense simultaneous writes (F2 pressure)
    reg     cfg_robusttest = 1'b0; // +ROBUST   : independent A cpu-reset/cpu-wait/stall, no re-stagger
    reg     cfg_wtraffic  = 1'b0;  // +WTRAFFIC : dense DIVERGENT per-player write traffic + interrupts

    // FIX #2 (4A.1): mode-pair table for +MODETEST. sw bits: [0]TEXT [1]MIXED
    // [3]HIRES [7]DHIRES(=AN[3]); COL80 is ss-word3 BIT 16 (a separate reg, not
    // a sw bit). TRUE DHGR = HIRES|DHIRES + COL80 (the old sw=0x88/c80=0 was the
    // HGR+DHIRES QUIRK state / HGR80_MODE, NOT 80-col DHGR). Grids: pure HGR =
    // 560; 80-col text / DHGR / quirk-HGR = 720 early grid.
    localparam integer NPAIR = 4;
    integer   pi_m;
    integer   mode_bad = 0;
    reg [7:0] pair_sw_a [0:NPAIR-1];
    reg [7:0] pair_sw_b [0:NPAIR-1];
    reg       pair_c80_a [0:NPAIR-1];
    reg       pair_c80_b [0:NPAIR-1];

    // ==================================================================
    // machine_ce one-time startup stagger (F1 mechanism).
    //  ce mode : ce_A high at ce_cnt=0, ce_B high at ce_cnt=delta; both latch
    //            high; CPUs held in reset until the stagger completes.
    //  neg mode: ce_A=ce_B=1 immediately (timing grids ALIGNED), reset_B held
    //            `delta` longer on release -> consume must STILL collide (F1).
    // ==================================================================
    reg [31:0] ce_cnt = 32'd0;
    reg        ceA_r = 1'b0, ceB_r = 1'b0, ce_done = 1'b0;
    always @(posedge clk_mach or posedge machine_reset_base) begin
        if (machine_reset_base) begin
            ce_cnt <= 32'd0; ceA_r <= 1'b0; ceB_r <= 1'b0; ce_done <= 1'b0;
        end else if (!ce_done) begin
            // ce_A effective from ce_cnt=1 (registered); ce_B effective from
            // ce_cnt=delta+1 -> true grid offset = delta cycles. (An earlier
            // `>= delta-1` form delivered offset delta-1: the ce-d1 run measured
            // offset 0 and collided - the off-by-one this fixes.)
            ceA_r <= 1'b1;                                  // A: immediately
            ceB_r <= cfg_neg ? 1'b1 : (ce_cnt >= cfg_delta); // B: +delta (neg: aligned)
            if (ce_cnt >= cfg_delta) ce_done <= 1'b1;       // one-time done
            ce_cnt <= ce_cnt + 32'd1;
        end
    end
    wire ce_A = ceA_r;
    wire ce_B = ceB_r;

    // reset sequencing
    reg [31:0] rst_cnt = 32'd0;
    reg        holdB   = 1'b1;
    always @(posedge clk_mach or posedge machine_reset_base) begin
        if (machine_reset_base) begin
            rst_cnt <= 32'd0; holdB <= 1'b1;
        end else begin
            rst_cnt <= rst_cnt + 32'd1;
            // neg mode: hold B's CPU reset `delta` longer than A's
            holdB <= (rst_cnt >= cfg_delta) ? 1'b0 : 1'b1;
        end
    end
    // ce mode: hold BOTH CPUs until the ce stagger completes (expert: stagger
    //          "while CPUs remain in reset"). neg mode: A free, B held longer.
    wire reset_A = machine_reset | tb_reset_a | (cfg_neg ? 1'b0 : ~ce_done);
    wire reset_B = machine_reset | tb_reset_b | (cfg_neg ? holdB  : ~ce_done);

    // ==================================================================
    // two machines + independent golden banks + per-machine ss wdata
    // ==================================================================
    // FIX #6 (4A.1): RAM address wires are 18 bits to match apple2.ram_addr
    // [17:0] and apple2e_ram_bank.m_ram_addr [17:0] (was [15:0] -> truncated).
    wire [17:0] a_ram_addr; wire [7:0] a_ram_di; wire [15:0] a_ram_do;
    wire        a_ram_aux, a_ram_we; wire [15:0] a_addr; wire a_cpu_we;
    wire [7:0]  a_io_sel, a_dev_sel;
    wire        a_clk2m, a_pz, a_video, a_hbl, a_vbl;
    wire        a_text_mode, a_hgr_mode, a_early_video, a_run_fill_ok;
    wire        a_col_line, a_hgr80_mode, a_gr2, a_col80, a_dhires;
    wire        a_read_key, a_spk; wire [7:0] a_K, a_an; wire [63:0] a_t65;
    wire [17:0] b_ram_addr; wire [7:0] b_ram_di; wire [15:0] b_ram_do;
    wire        b_ram_aux, b_ram_we; wire [15:0] b_addr; wire b_cpu_we;
    wire [7:0]  b_io_sel, b_dev_sel;
    wire        b_clk2m, b_pz, b_video, b_hbl, b_vbl;
    wire        b_text_mode, b_hgr_mode, b_early_video, b_run_fill_ok;
    wire        b_col_line, b_hgr80_mode, b_gr2, b_col80, b_dhires;
    wire        b_read_key, b_spk; wire [7:0] b_K, b_an; wire [63:0] b_t65;

    wire [7:0] a_pd = 8'h00;   // no disk controller mounted
    wire [7:0] b_pd = 8'h00;

    reg  [9:0]  ss_addr = 10'd0;
    reg  [63:0] ss_wdata_a = 64'd0, ss_wdata_b = 64'd0;
    reg         ss_wren  = 1'b0;
    wire [63:0] ss_rdata_a, ss_rdata_b;

    reg tb_stall_a = 1'b0, tb_stall_b = 1'b0;
    // FIX #3c/#4 (4A.1): independent per-machine perturbations that must NOT
    // re-apply the one-time ce stagger (ce_done is latched; these do not touch
    // ce_cnt). tb_reset_* pulses one CPU; cpu_wait_* inserts wait states;
    // irq/nmi_* drive interrupt sequences.
    reg tb_reset_a = 1'b0, tb_reset_b = 1'b0;
    reg cpu_wait_a = 1'b0, cpu_wait_b = 1'b0;
    reg irq_n_a = 1'b1, nmi_n_a = 1'b1, irq_n_b = 1'b1, nmi_n_b = 1'b1;
    wire a_cpu_frozen, b_cpu_frozen;

    reg [19:0] blink_cnt = 20'd0;
    always @(posedge clk_mach) blink_cnt <= blink_cnt + 1'b1;
    wire flash_clk = blink_cnt[19];

    // golden bank A (zero-filled by its initial block at time 0). Manager port
    // exposed as TB regs so +WWRITE can inject a write-hammer program.
    reg         ssram_bank_a = 1'b0;
    reg  [15:0] ssram_addr_a = 16'h0;
    reg         ssram_rd_a   = 1'b0;
    reg         ssram_wr_a   = 1'b0;
    reg  [7:0]  ssram_wdata_a= 8'h0;
    apple2e_ram_bank u_ramA (
        .clk(clk_mach),
        .m_ram_we(a_ram_we), .m_ram_addr(a_ram_addr), .m_ram_di(a_ram_di),
        .m_ram_aux(a_ram_aux), .m_ram_do(a_ram_do),
        .sweep_start(ram_clear_m), .sweep_done(),
        .ss_ram_bank(ssram_bank_a), .ss_ram_addr(ssram_addr_a),
        .ss_ram_rd(ssram_rd_a), .ss_ram_wr(ssram_wr_a),
        .ss_ram_wdata(ssram_wdata_a), .mgr_ram_rdata()
    );
    // golden bank B
    reg         ssram_bank_b = 1'b0;
    reg  [15:0] ssram_addr_b = 16'h0;
    reg         ssram_rd_b   = 1'b0;
    reg         ssram_wr_b   = 1'b0;
    reg  [7:0]  ssram_wdata_b= 8'h0;
    apple2e_ram_bank u_ramB (
        .clk(clk_mach),
        .m_ram_we(b_ram_we), .m_ram_addr(b_ram_addr), .m_ram_di(b_ram_di),
        .m_ram_aux(b_ram_aux), .m_ram_do(b_ram_do),
        .sweep_start(ram_clear_m), .sweep_done(),
        .ss_ram_bank(ssram_bank_b), .ss_ram_addr(ssram_addr_b),
        .ss_ram_rd(ssram_rd_b), .ss_ram_wr(ssram_wr_b),
        .ss_ram_wdata(ssram_wdata_b), .mgr_ram_rdata()
    );

    apple2 m1 (
        .CLK_14M(clk_mach), .CLK_2M(a_clk2m),
        .PALMODE(1'b0), .ROMSWITCH(1'b0), .CPU_WAIT(cpu_wait_a),
        .PHASE_ZERO(a_pz), .PHASE_ZERO_R(), .PHASE_ZERO_F(),
        .FLASH_CLK(flash_clk),
        .reset(reset_A), .cpu(1'b1), .STALL(tb_stall_a),
        .ADDR(a_addr), .ram_addr(a_ram_addr), .D(a_ram_di), .ram_do(a_ram_do),
        .aux(a_ram_aux), .PD(a_pd), .CPU_WE(a_cpu_we),
        .IRQ_n(irq_n_a), .NMI_n(nmi_n_a), .ram_we(a_ram_we),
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
        .machine_ce(ce_A), .cpu_frozen(a_cpu_frozen),
        .Z80_EN(1'b0), .Z80_A(16'h0), .Z80_DO(8'h00), .Z80_WE(1'b0), .CPU_DI()
    );
    apple2 m2 (
        .CLK_14M(clk_mach), .CLK_2M(b_clk2m),
        .PALMODE(1'b0), .ROMSWITCH(1'b0), .CPU_WAIT(cpu_wait_b),
        .PHASE_ZERO(b_pz), .PHASE_ZERO_R(), .PHASE_ZERO_F(),
        .FLASH_CLK(flash_clk),
        .reset(reset_B), .cpu(1'b1), .STALL(tb_stall_b),
        .ADDR(b_addr), .ram_addr(b_ram_addr), .D(b_ram_di), .ram_do(b_ram_do),
        .aux(b_ram_aux), .PD(b_pd), .CPU_WE(b_cpu_we),
        .IRQ_n(irq_n_b), .NMI_n(nmi_n_b), .ram_we(b_ram_we),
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
        .machine_ce(ce_B), .cpu_frozen(b_cpu_frozen),
        .Z80_EN(1'b0), .Z80_A(16'h0), .Z80_DO(8'h00), .Z80_WE(1'b0), .CPU_DI()
    );

    // ==================================================================
    // monitor: consume edges + write occupancy + service spacing
    // ==================================================================
    wire consA = ce_A & m1.timing.AX & ~m1.timing.CAS_N &  m1.timing.RAS_N & ~m1.timing.Q3;
    wire consB = ce_B & m2.timing.AX & ~m2.timing.CAS_N &  m2.timing.RAS_N & ~m2.timing.Q3;

    // F2: physical write-occupancy window (chip busy) = ram_we pulse + the
    // registered tail sram_backend adds (its chip window spans wr_active_d/d2,
    // ~pulse+2). A machine's write OCCUPIES the shared chip; the other
    // machine's consume landing in that window cannot be served -> deadline
    // miss. This is why separated consume grids are NOT sufficient (F2).
    localparam integer WR_TAIL = 2;
    integer postA_cnt = 0, postB_cnt = 0;
    wire occA = a_ram_we | (postA_cnt > 0);
    wire occB = b_ram_we | (postB_cnt > 0);

    integer cyc = 0;
    // FIX #3 (4A.1): complete-frame count (VBL rising edge = one frame).
    integer frA_cnt = 0, frB_cnt = 0;
    reg     a_vbl_d = 1'b0, b_vbl_d = 1'b0;
    // FIX #5 (4A.1): write-pulse stability (addr/data/bank must HOLD across a
    // logical write pulse -> the scheduler can latch owner+addr+data+be once per
    // transaction) and CPU-vs-video consume split (PHASE_ZERO 1=CPU 0=video;
    // request-valid edge + per-type service spacing = deadline-margin data).
    integer we_stab_bad_a = 0, we_stab_bad_b = 0;
    integer cpu_consA_cnt = 0, vid_consA_cnt = 0, cpu_consB_cnt = 0, vid_consB_cnt = 0;
    integer cpu_sep_min = 999999, vid_sep_min = 999999;
    integer cpu_last = -1, vid_last = -1;
    reg     we_prev_a = 1'b0, we_prev_b = 1'b0;
    reg [17:0] we_addr_lat_a, we_addr_lat_b;
    reg [7:0]  we_di_lat_a,  we_di_lat_b;
    reg        we_aux_lat_a, we_aux_lat_b;
    // FIX #4: phase-1 capture (clean divergent-write window) kept across the
    // interrupt poke + B-survival window (which reset_stats would otherwise clear).
    integer wt_wrA, wt_wrB, wt_ww, wt_blkA, wt_blkB, wt_stabA, wt_stabB, wt_collide;
    integer collide_cnt, consA_cnt, consB_cnt;
    integer sep_min, lastA, lastB;
    integer wrA_run, wrB_run, wrA_max, wrB_max;
    integer spacing_min, lastSvcA, lastSvcB;
    integer wrA_cnt, wrB_cnt;
    reg mon_en = 1'b0;

    integer dtmp;
    // F2 occupancy / block / contention stats
    integer blkA_cnt, blkB_cnt;                 // consumes blocked by other's write occupancy
    integer contention_cnt;                     // cycles both machines need/occupy the chip
    integer ww_cnt;                             // cycles BOTH machines write-occupy (write/write contention)
    integer occA_run, occB_run, occA_max, occB_max;   // occupancy window length (pulse+tail)
    always @(posedge clk_mach) begin
        if (mon_en) begin
            cyc = cyc + 1;
            // FIX #1 (4A.1): CONTINUOUS both-machine observation-path cross-check
            // (ss_addr held at 5 during the window). Hier refs that diverge from
            // ss word5 mean the consume detection below is untrusted.
            if (ss_addr == 10'd5) begin
                if (ss_rdata_a[21] !== m1.timing.AX || ss_rdata_a[20] !== m1.timing.CAS_N ||
                    ss_rdata_a[19] !== m1.timing.RAS_N || ss_rdata_a[18] !== m1.timing.Q3) xchk_cont++;
                if (ss_rdata_b[21] !== m2.timing.AX || ss_rdata_b[20] !== m2.timing.CAS_N ||
                    ss_rdata_b[19] !== m2.timing.RAS_N || ss_rdata_b[18] !== m2.timing.Q3) xchk_cont++;
            end
            // FIX #3 (4A.1): complete-frame count (VBL rising edge = 1 frame)
            if (a_vbl & ~a_vbl_d) frA_cnt++;
            a_vbl_d <= a_vbl;
            if (b_vbl & ~b_vbl_d) frB_cnt++;
            b_vbl_d <= b_vbl;
            // FIX #5: CPU-vs-video consume split (PHASE_ZERO 1=CPU 0=video).
            // Per-type min spacing = the tightest service deadline each group
            // imposes (RAM is delivered BEFORE the consume edge, T+1).
            if (consA && a_pz) begin
                cpu_consA_cnt++;
                if (cpu_last >= 0) begin dtmp = cyc - cpu_last; if (dtmp<0) dtmp=-dtmp; if (dtmp<cpu_sep_min) cpu_sep_min=dtmp; end
                cpu_last = cyc;
            end else if (consA) begin
                vid_consA_cnt++;
                if (vid_last >= 0) begin dtmp = cyc - vid_last; if (dtmp<0) dtmp=-dtmp; if (dtmp<vid_sep_min) vid_sep_min=dtmp; end
                vid_last = cyc;
            end
            if (consB && b_pz) cpu_consB_cnt++;
            else if (consB)    vid_consB_cnt++;
            // FIX #5: write-pulse stability. Latch addr/data/bank at the pulse
            // rising edge; any change while ram_we stays high is a violation
            // (would mean one physical pulse spans >1 logical write).
            if (a_ram_we) begin
                if (!we_prev_a) begin we_addr_lat_a = a_ram_addr; we_di_lat_a = a_ram_di; we_aux_lat_a = a_ram_aux; end
                else if (a_ram_addr !== we_addr_lat_a || a_ram_di !== we_di_lat_a || a_ram_aux !== we_aux_lat_a)
                    we_stab_bad_a++;
                we_prev_a = 1'b1;
            end else we_prev_a = 1'b0;
            if (b_ram_we) begin
                if (!we_prev_b) begin we_addr_lat_b = b_ram_addr; we_di_lat_b = b_ram_di; we_aux_lat_b = b_ram_aux; end
                else if (b_ram_addr !== we_addr_lat_b || b_ram_di !== we_di_lat_b || b_ram_aux !== we_aux_lat_b)
                    we_stab_bad_b++;
                we_prev_b = 1'b1;
            end else we_prev_b = 1'b0;
            if (consA) begin
                consA_cnt = consA_cnt + 1;
                if (lastB >= 0) begin
                    dtmp = cyc - lastB; if (dtmp < 0) dtmp = -dtmp;
                    if (dtmp < sep_min) sep_min = dtmp;
                end
                lastA = cyc;
            end
            if (consB) begin
                consB_cnt = consB_cnt + 1;
                if (lastA >= 0) begin
                    dtmp = cyc - lastA; if (dtmp < 0) dtmp = -dtmp;
                    if (dtmp < sep_min) sep_min = dtmp;
                end
                lastB = cyc;
            end
            if (consA && consB) collide_cnt = collide_cnt + 1;
            // write-pulse occupancy
            if (a_ram_we) begin wrA_run = wrA_run + 1; if (wrA_run > wrA_max) wrA_max = wrA_run; end
            else begin if (wrA_run > 0) wrA_cnt = wrA_cnt + 1; wrA_run = 0; end
            if (b_ram_we) begin wrB_run = wrB_run + 1; if (wrB_run > wrB_max) wrB_max = wrB_run; end
            else begin if (wrB_run > 0) wrB_cnt = wrB_cnt + 1; wrB_run = 0; end
            // F2: write-occupancy windows + consume-block + contention
            if (a_ram_we) postA_cnt <= WR_TAIL; else if (postA_cnt > 0) postA_cnt <= postA_cnt - 1;
            if (b_ram_we) postB_cnt <= WR_TAIL; else if (postB_cnt > 0) postB_cnt <= postB_cnt - 1;
            occA_run = occA ? occA_run + 1 : 0; if (occA_run > occA_max) occA_max = occA_run;
            occB_run = occB ? occB_run + 1 : 0; if (occB_run > occB_max) occB_max = occB_run;
            if (consA && occB) blkA_cnt = blkA_cnt + 1;   // A's consume blocked by B's write
            if (consB && occA) blkB_cnt = blkB_cnt + 1;   // B's consume blocked by A's write
            if ((consA || occA) && (consB || occB)) contention_cnt = contention_cnt + 1;
            if (occA && occB) ww_cnt = ww_cnt + 1;   // write/write contention
            // physical service spacing (consume or write = a service to that machine)
            if (consA || a_ram_we) begin
                if (lastSvcB >= 0) begin
                    dtmp = cyc - lastSvcB; if (dtmp < 0) dtmp = -dtmp;
                    if (dtmp < spacing_min) spacing_min = dtmp;
                end
                lastSvcA = cyc;
            end
            if (consB || b_ram_we) begin
                if (lastSvcA >= 0) begin
                    dtmp = cyc - lastSvcA; if (dtmp < 0) dtmp = -dtmp;
                    if (dtmp < spacing_min) spacing_min = dtmp;
                end
                lastSvcB = cyc;
            end
        end
    end

    // ---- scenario helper tasks (freeze / mode injection) ----
    // mode_word: ss-word-3 layout per tb_ram_contract set_mode. sw bits:
    // [0]TEXT [1]MIXED [3]HIRES [7]DHIRES(=AN[3]); COL80 is word3 BIT 16.
    // FIX #2 (4A.1): col80 is a PARAMETER (true DHGR needs COL80=1, not the
    // quirk state). Defaults: hram_bank1=0 hram_wr_n=1 hram_read=0 altzp=0
    // store80=0 ramwrt=1 ramrd=1.
    function [63:0] mode_word(input [7:0] sw_bits, input col80);
        mode_word = {41'd0, 1'b0, 1'b1, 1'b0, 1'b0, 1'b0, 1'b0,
                     col80, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0,
                     1'b1, 1'b1, sw_bits};
    endfunction

    // Freeze both CPUs at a clean point (STALL + clear held write strobe via
    // word 2; a frozen CPU can hold we=1 -> ram_we every PHASE_ZERO=1 cycle).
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
            ss_addr = 10'd0;
        end
    endtask

    // Inject DIFFERENT display modes into A and B in one ss-word3 strobe
    // (per-machine wdata). FIX #2 (4A.1): col80 per machine (true DHGR).
    task automatic set_modes(input [7:0] sw_a, input [7:0] sw_b,
                             input col80_a, input col80_b);
        begin
            ss_addr    = 10'd3;
            ss_wdata_a = mode_word(sw_a, col80_a);
            ss_wdata_b = mode_word(sw_b, col80_b);
            @(negedge clk_mach);
            ss_wren = 1'b1;
            @(negedge clk_mach);
            ss_wren = 1'b0;
            ss_addr = 10'd0;
        end
    endtask

    // FIX #2 (4A.1): assert the injected modes actually DECODED. Direct soft-
    // switch mappings: TEXT_MODE=sw[0], DHIRES_MODE=AN[3]=sw[7], COL80=c80.
    // HGR_MODE/EARLY_VIDEO are derived (reported for context). mode_bad counts
    // mismatches - a wrong-mode "collide=0" would be trivial/unmeaningful.
    task automatic assert_modes(input integer idx);
        begin
            if (a_text_mode !== pair_sw_a[idx][0] || a_dhires !== pair_sw_a[idx][7] ||
                a_col80 !== pair_c80_a[idx]) begin
                mode_bad++;
                $display("MODE-ASSERT FAIL pair%0d A: text=%0d(exp %0d) dhgr=%0d(exp %0d) col80=%0d(exp %0d) hgr=%0d early=%0d",
                         idx, a_text_mode, pair_sw_a[idx][0], a_dhires, pair_sw_a[idx][7],
                         a_col80, pair_c80_a[idx], a_hgr_mode, a_early_video);
            end
            if (b_text_mode !== pair_sw_b[idx][0] || b_dhires !== pair_sw_b[idx][7] ||
                b_col80 !== pair_c80_b[idx]) begin
                mode_bad++;
                $display("MODE-ASSERT FAIL pair%0d B: text=%0d(exp %0d) dhgr=%0d(exp %0d) col80=%0d(exp %0d) hgr=%0d early=%0d",
                         idx, b_text_mode, pair_sw_b[idx][0], b_dhires, pair_sw_b[idx][7],
                         b_col80, pair_c80_b[idx], b_hgr_mode, b_early_video);
            end
        end
    endtask

    // write-hammer program (6502 @ $0300): LDX #$00; loop: STX $0400; INX;
    // JMP loop -> a RAM write every ~9 cycles (dense write pressure for +WWRITE).
    reg [7:0] prog_w [0:15];
    initial begin
        prog_w[0]=8'hA2; prog_w[1]=8'h00;                   // LDX #$00
        prog_w[2]=8'h8E; prog_w[3]=8'h00; prog_w[4]=8'h04;  // STX $0400
        prog_w[5]=8'hE8;                                    // INX
        prog_w[6]=8'h4C; prog_w[7]=8'h02; prog_w[8]=8'h03;  // JMP $0302
    end

    // FIX #4 (4A.1): DIVERGENT per-player write-traffic programs.
    // prog_a ($0300, 12B): LDA #$41; LDX #$00; loop: STA $0400,X (repeated
    //   store, varying addr); PHA (stack push -> $01xx); INX; JMP loop.
    // prog_b ($0600, 9B):  LDX #$00; loop: INC $0500,X (RMW read-modify-write);
    //   INX; JMP loop.  Different pattern + address per player.
    reg [7:0] prog_a [0:15];
    reg [7:0] prog_b [0:15];
    initial begin
        prog_a[0]=8'hA9; prog_a[1]=8'h41;                          // LDA #$41
        prog_a[2]=8'hA2; prog_a[3]=8'h00;                          // LDX #$00
        prog_a[4]=8'h9D; prog_a[5]=8'h00; prog_a[6]=8'h04;         // STA $0400,X
        prog_a[7]=8'h48;                                           // PHA (stack push)
        prog_a[8]=8'hE8;                                           // INX
        prog_a[9]=8'h4C; prog_a[10]=8'h04; prog_a[11]=8'h03;       // JMP $0304
        prog_b[0]=8'hA2; prog_b[1]=8'h00;                          // LDX #$00
        prog_b[2]=8'hFE; prog_b[3]=8'h00; prog_b[4]=8'h05;         // INC $0500,X (RMW)
        prog_b[5]=8'hE8;                                           // INX
        prog_b[6]=8'h4C; prog_b[7]=8'h02; prog_b[8]=8'h06;         // JMP $0602
    end

    // Inject prog_w into BOTH golden banks + set PC/sequencer via ss words
    // 0/1/2 (tb_ram_contract pattern). ss_wren is shared and ss_wdata_a==b, so
    // one strobe injects both machines identically (no cross-corruption).
    // Does NOT release STALL - the scenario releases both after injecting
    // (simultaneous start). len bytes from prog_w[0..len-1] at pc.
    task automatic inject_program_both(input [15:0] pc, input integer len);
        integer i;
        begin
            for (i = 0; i < len; i = i + 1) begin
                @(negedge clk_mach);
                ssram_wr_a = 1'b1; ssram_bank_a = 1'b0;
                ssram_addr_a = pc + i[15:0]; ssram_wdata_a = prog_w[i];
                ssram_wr_b = 1'b1; ssram_bank_b = 1'b0;
                ssram_addr_b = pc + i[15:0]; ssram_wdata_b = prog_w[i];
            end
            @(negedge clk_mach);
            ssram_wr_a = 1'b0; ssram_wr_b = 1'b0;
            ss_wren = 1'b1; ss_addr = 10'd0;   // word 0: {PC,A,X,Y,S,flags,IR}
            ss_wdata_a = {pc, 8'h00, 8'h00, 8'h00, 8'hFD, 8'b00110100, 8'h00};
            ss_wdata_b = ss_wdata_a;
            @(negedge clk_mach);
            ss_addr = 10'd1;                    // word 1: clean S_FETCH sequencer
            ss_wdata_a = {8'h00, 16'h0000, 6'd0, 1'b0, 1'b1, 1'b0, 1'b0,
                          1'b0, 1'b0, 1'b0, 8'h00, 3'd0, pc};
            ss_wdata_b = ss_wdata_a;
            @(negedge clk_mach);
            ss_addr = 10'd2;                    // word 2: clean bus (we=0)
            ss_wdata_a = {47'd0, 1'b0, 1'b0, 1'b0, 1'b1, 1'b0, 1'b1, 1'b0, 1'b0, 1'b0, 8'h00};
            ss_wdata_b = ss_wdata_a;
            @(negedge clk_mach);
            ss_wren = 1'b0; ss_addr = 10'd0;
        end
    endtask

    // FIX #4 (4A.1): inject DIFFERENT programs into A (prog_a@pc_a) and B
    // (prog_b@pc_b). Program bytes go to each golden bank via its own manager
    // port; the PC/sequencer words use the shared ss_wren strobe but per-machine
    // ss_wdata_a/ss_wdata_b, so one strobe sets different PCs. Does NOT release
    // STALL. len_a=12 (prog_a), len_b=9 (prog_b); B writes are guarded to len_b.
    task automatic inject_program_pair(input [15:0] pc_a, input [15:0] pc_b);
        integer i;
        begin
            for (i = 0; i < 12; i = i + 1) begin
                @(negedge clk_mach);
                ssram_wr_a = 1'b1; ssram_bank_a = 1'b0;
                ssram_addr_a = pc_a + i[15:0]; ssram_wdata_a = prog_a[i];
                if (i < 9) begin
                    ssram_wr_b = 1'b1; ssram_bank_b = 1'b0;
                    ssram_addr_b = pc_b + i[15:0]; ssram_wdata_b = prog_b[i];
                end else ssram_wr_b = 1'b0;
            end
            @(negedge clk_mach);
            ssram_wr_a = 1'b0; ssram_wr_b = 1'b0;
            @(negedge clk_mach);
            ss_wren = 1'b1; ss_addr = 10'd0;   // word 0: per-machine {PC,A,X,Y,S,flags,IR}
            ss_wdata_a = {pc_a, 8'h00, 8'h00, 8'h00, 8'hFD, 8'b00110100, 8'h00};
            ss_wdata_b = {pc_b, 8'h00, 8'h00, 8'h00, 8'hFD, 8'b00110100, 8'h00};
            @(negedge clk_mach);
            ss_addr = 10'd1;                    // word 1: per-machine clean S_FETCH sequencer
            ss_wdata_a = {8'h00, 16'h0000, 6'd0, 1'b0, 1'b1, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 8'h00, 3'd0, pc_a};
            ss_wdata_b = {8'h00, 16'h0000, 6'd0, 1'b0, 1'b1, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 8'h00, 3'd0, pc_b};
            @(negedge clk_mach);
            ss_addr = 10'd2;                    // word 2: clean bus (we=0, shared)
            ss_wdata_a = {47'd0, 1'b0, 1'b0, 1'b0, 1'b1, 1'b0, 1'b1, 1'b0, 1'b0, 1'b0, 8'h00};
            ss_wdata_b = ss_wdata_a;
            @(negedge clk_mach);
            ss_wren = 1'b0; ss_addr = 10'd0;
        end
    endtask

    // ---- ss word5 vs hier-ref cross-check (observation-path validation) ----
    // FIX #1 (4A.1): was machine-A-only, ONCE. Now (a) the startup check covers
    // BOTH machines, and (b) the monitor cross-checks BOTH machines CONTINUOUSLY
    // every measured cycle (xchk_cont) against ss_rdata word5, with ss_addr held
    // at 5 during the window. Hier refs can freeze under --binary --timing; a
    // nonzero xchk_cont means consume detection is untrusted -> FAIL.
    integer xchk_bad = 0;    // startup snapshot, both machines
    integer xchk_cont = 0;   // continuous, both machines, during measurement
    task automatic cross_check;
        reg [63:0] wa, wb;
        begin
            ss_addr = 10'd5; ss_wren = 1'b0;
            repeat (4) @(posedge clk_mach);
            wa = ss_rdata_a; wb = ss_rdata_b;
            if (wa[21] !== m1.timing.AX    || wa[20] !== m1.timing.CAS_N ||
                wa[19] !== m1.timing.RAS_N || wa[18] !== m1.timing.Q3) xchk_bad++;
            if (wb[21] !== m2.timing.AX    || wb[20] !== m2.timing.CAS_N ||
                wb[19] !== m2.timing.RAS_N || wb[18] !== m2.timing.Q3) xchk_bad++;
        end
    endtask

    task automatic reset_stats;
        begin
            collide_cnt=0; consA_cnt=0; consB_cnt=0; sep_min=999999;
            lastA=-1; lastB=-1; wrA_max=0; wrB_max=0; wrA_run=0; wrB_run=0;
            wrA_cnt=0; wrB_cnt=0; spacing_min=999999; lastSvcA=-1; lastSvcB=-1;
            blkA_cnt=0; blkB_cnt=0; contention_cnt=0; ww_cnt=0;
            occA_run=0; occB_run=0; occA_max=0; occB_max=0;
            postA_cnt=0; postB_cnt=0; xchk_cont=0;
            frA_cnt=0; frB_cnt=0; a_vbl_d=1'b0; b_vbl_d=1'b0;
            we_stab_bad_a=0; we_stab_bad_b=0;
            cpu_consA_cnt=0; vid_consA_cnt=0; cpu_consB_cnt=0; vid_consB_cnt=0;
            cpu_sep_min=999999; vid_sep_min=999999; cpu_last=-1; vid_last=-1;
            we_prev_a=1'b0; we_prev_b=1'b0;
        end
    endtask

    // ==================================================================
    initial begin
        if ($value$plusargs("DELTA=%d",   cfg_delta)) ;
        if ($value$plusargs("CYCLES=%d",  cfg_cyc))   ;
        if ($test$plusargs("NEGCTRL"))    cfg_neg   = 1'b1;
        if ($test$plusargs("MODETEST"))   cfg_modetest = 1'b1;
        if ($test$plusargs("STALLTEST"))  cfg_stalltest = 1'b1;
        if ($test$plusargs("WWRITE"))     cfg_writetest = 1'b1;
        if ($test$plusargs("ROBUST"))     cfg_robusttest = 1'b1;
        if ($test$plusargs("WTRAFFIC"))   cfg_wtraffic  = 1'b1;

        // FIX #2 (4A.1): mode-pair table. sw: [0]TEXT [1]MIXED [3]HIRES [7]DHIRES.
        // pair0 true-DHGR(0x88,c80=1) vs text40; pair1 text80(0x01,c80=1) vs
        // pure-HGR(0x08); pair2 mixed(0x0A) vs true-DHGR; pair3 pure-HGR vs text80.
        pair_sw_a[0]=8'h88; pair_c80_a[0]=1'b1;  pair_sw_b[0]=8'h01; pair_c80_b[0]=1'b0;
        pair_sw_a[1]=8'h01; pair_c80_a[1]=1'b1;  pair_sw_b[1]=8'h08; pair_c80_b[1]=1'b0;
        pair_sw_a[2]=8'h0A; pair_c80_a[2]=1'b0;  pair_sw_b[2]=8'h88; pair_c80_b[2]=1'b1;
        pair_sw_a[3]=8'h08; pair_c80_a[3]=1'b0;  pair_sw_b[3]=8'h01; pair_c80_b[3]=1'b1;

        $display("=== tb_versus_4a: scen=%s delta=%0d cycles=%0d ===",
                 cfg_neg ? "NEG-CTRL" : cfg_modetest ? "MODE-TEST" :
                 cfg_stalltest ? "STALL-TEST" : cfg_writetest ? "WWRITE" :
                 cfg_robusttest ? "ROBUST" : cfg_wtraffic ? "WTRAFFIC" :
                 "CE-STAGGER", cfg_delta, cfg_cyc);

        // power-on: hold reset; golden banks zero-filled by their initial blocks
        machine_reset_base = 1'b1;
        repeat (8) @(posedge clk_mach);
        machine_reset_base = 1'b0;

        // let the ce stagger + boot settle, then validate the observation path
        repeat (3000) @(posedge clk_mach);
        cross_check;
        $display("XCHK hier-vs-ss5 mismatches=%0d (expect 0)", xchk_bad);

        // scenario setup
        if (cfg_modetest) begin
            // FIX #2 (4A.1): cycle the mode pairs, ASSERT decoded modes, measure
            // collide per pair. The one-time ce stagger is already latched
            // (ce_done), so changing modes never re-applies it - that survival is
            // exactly what R1 mode-congruence tests. Each pair gets its window.
            for (pi_m = 0; pi_m < NPAIR; pi_m = pi_m + 1) begin
                freeze_both;
                set_modes(pair_sw_a[pi_m], pair_sw_b[pi_m], pair_c80_a[pi_m], pair_c80_b[pi_m]);
                repeat (4) @(posedge clk_mach);
                assert_modes(pi_m);
                tb_stall_a = 1'b0; tb_stall_b = 1'b0;   // run in the injected mode
                reset_stats; ss_addr = 10'd5; ss_wren = 1'b0; mon_en = 1'b1;
                repeat (cfg_cyc/2) @(posedge clk_mach);
                mon_en = 1'b0;
                $display("MODE-PAIR %0d: A(sw=%h c80=%0d) B(sw=%h c80=%0d) collide=%0d sep_min=%0d consA=%0d consB=%0d xchk=%0d",
                         pi_m, pair_sw_a[pi_m], pair_c80_a[pi_m], pair_sw_b[pi_m], pair_c80_b[pi_m],
                         collide_cnt, sep_min, consA_cnt, consB_cnt, xchk_bad + xchk_cont);
            end
            if (mode_bad != 0)
                $display("FAIL mode-test: %0d mode assertion(s) failed - injected modes did not decode (mode_bad=%0d)", mode_bad, mode_bad);
            else if ((xchk_bad + xchk_cont) != 0)
                $display("FAIL mode-test: observation-path xchk=%0d", xchk_bad + xchk_cont);
            else
                $display("PASS mode-congruence: %0d pairs asserted+measured (true DHGR/Text80/HGR/mixed); see MODE-PAIR collide lines", NPAIR);
            $finish;
        end

        // FIX #3c (4A.1): independent CPU-reset / CPU_WAIT / STALL on machine A,
        // applied sequentially inside one window. The one-time ce stagger must
        // NOT be reapplied (ce_done stays latched; tb_reset_* does not touch
        // ce_cnt) and machine B must stay unaffected (consB>0, collide=0).
        if (cfg_robusttest) begin
            reset_stats; ss_addr = 10'd5; ss_wren = 1'b0; mon_en = 1'b1;
            repeat (cfg_cyc/6) @(posedge clk_mach);
            tb_reset_a = 1'b1; repeat (4) @(posedge clk_mach); tb_reset_a = 1'b0;                 // independent CPU reset
            repeat (cfg_cyc/6) @(posedge clk_mach);
            cpu_wait_a = 1'b1; repeat (cfg_cyc/6) @(posedge clk_mach); cpu_wait_a = 1'b0;          // wait states
            repeat (cfg_cyc/6) @(posedge clk_mach);
            tb_stall_a = 1'b1; repeat (cfg_cyc/6) @(posedge clk_mach); tb_stall_a = 1'b0;          // stall
            repeat (cfg_cyc/6) @(posedge clk_mach);
            mon_en = 1'b0;
            $display("ROBUST delta=%0d: collide=%0d consA=%0d consB=%0d ce_done=%0d (A reset/cpu-wait/stall applied in sequence)",
                     cfg_delta, collide_cnt, consA_cnt, consB_cnt, ce_done);
            if (ce_done !== 1'b1)
                $display("FAIL robust: ce_done=%0d - the one-time stagger was reapplied", ce_done);
            else if (collide_cnt != 0)
                $display("FAIL robust: collide=%0d during A perturbations - consume grids realigned", collide_cnt);
            else if (consB_cnt == 0)
                $display("FAIL robust: consB=%0d - machine B was affected by A perturbations", consB_cnt);
            else
                $display("PASS robust: delta=%0d survived independent A cpu-reset/cpu-wait/stall; collide=0 consB=%0d (B unaffected, stagger not reapplied)",
                         cfg_delta, consB_cnt);
            $finish;
        end

        // FIX #4 (4A.1): dense DIVERGENT per-player write traffic. A: repeated
        // STA $0400,X + PHA stack-push; B: RMW INC $0500,X - different pattern
        // and address per player. Phase 1 measures clean density + pulse
        // stability (#5); phase 2 pokes an interrupt sequence (IRQ on A, NMI on
        // B); phase 3 confirms B is still consuming (not hung). Machines read
        // their OWN golden banks here (no real shared chip), so this bounds the
        // worst-case WRITE DEMAND the Stage 4B scheduler must absorb.
        if (cfg_wtraffic) begin
            freeze_both;
            inject_program_pair(16'h0300, 16'h0600);
            tb_stall_a = 1'b0; tb_stall_b = 1'b0;   // release -> both run their loops
            repeat (200) @(posedge clk_mach);        // spin up the loops
            // phase 1: clean divergent write traffic
            reset_stats; ss_addr = 10'd5; ss_wren = 1'b0; mon_en = 1'b1;
            repeat (cfg_cyc) @(posedge clk_mach);
            mon_en = 1'b0;
            wt_wrA=wrA_cnt; wt_wrB=wrB_cnt; wt_ww=ww_cnt; wt_blkA=blkA_cnt; wt_blkB=blkB_cnt;
            wt_stabA=we_stab_bad_a; wt_stabB=we_stab_bad_b; wt_collide=collide_cnt;
            // phase 2: interrupt sequence poke (vector target is ROM/config-dependent)
            irq_n_a = 1'b0; nmi_n_b = 1'b0;
            repeat (8) @(posedge clk_mach);
            irq_n_a = 1'b1; nmi_n_b = 1'b1;
            repeat (cfg_cyc/10) @(posedge clk_mach);
            // phase 3: B-survival (still consuming after the interrupt sequence)
            reset_stats; mon_en = 1'b1;
            repeat (cfg_cyc/10) @(posedge clk_mach);
            mon_en = 1'b0;
            $display("WTRAFFIC delta=%0d: wrA=%0d wrB=%0d ww=%0d blkA=%0d blkB=%0d stabA=%0d stabB=%0d collide=%0d | post-interrupt consB=%0d consA=%0d",
                     cfg_delta, wt_wrA, wt_wrB, wt_ww, wt_blkA, wt_blkB, wt_stabA, wt_stabB,
                     wt_collide, consB_cnt, consA_cnt);
            if ((xchk_bad + xchk_cont) != 0)
                $display("FAIL wtraffic: xchk=%0d", xchk_bad + xchk_cont);
            else if (wt_wrA == 0 || wt_wrB == 0)
                $display("FAIL wtraffic: injection did not start write loops (wrA=%0d wrB=%0d)", wt_wrA, wt_wrB);
            else if (consB_cnt == 0)
                $display("FAIL wtraffic: machine B stopped consuming after the interrupt sequence (consB=%0d)", consB_cnt);
            else
                $display("PASS wtraffic: delta=%0d divergent writes A(store+stack)=%0d B(rmw)=%0d ww=%0d stab_bad A=%0d B=%0d collide=%0d; B survived interrupts (consB=%0d)",
                         cfg_delta, wt_wrA, wt_wrB, wt_ww, wt_stabA, wt_stabB, wt_collide, consB_cnt);
            $finish;
        end

        if (cfg_writetest) begin
            freeze_both;
            inject_program_both(16'h0300, 9);
            tb_stall_a = 1'b0; tb_stall_b = 1'b0;   // release both -> simultaneous write loops
            repeat (200) @(posedge clk_mach);        // spin up the loops
        end

        // measurement window (STALLTEST: stall A mid-window, verify B unaffected)
        reset_stats;
        ss_addr = 10'd5; ss_wren = 1'b0;   // FIX #1: hold word5 for continuous xchk
        mon_en = 1'b1;
        if (cfg_stalltest) begin
            repeat (cfg_cyc/2) @(posedge clk_mach);
            tb_stall_a = 1'b1;
            repeat (cfg_cyc/4) @(posedge clk_mach);
            tb_stall_a = 1'b0;
            repeat (cfg_cyc/4) @(posedge clk_mach);
        end else begin
            repeat (cfg_cyc) @(posedge clk_mach);
        end
        mon_en = 1'b0;

        $display("STATS mode=%s delta=%0d cyc=%0d collide=%0d consA=%0d consB=%0d sep_min=%0d spacing_min=%0d wrA_max=%0d wrB_max=%0d wrA_cnt=%0d wrB_cnt=%0d blkA=%0d blkB=%0d contend=%0d ww=%0d occA_max=%0d occB_max=%0d",
                 cfg_neg ? "NEG" : "CE", cfg_delta, cyc, collide_cnt, consA_cnt,
                 consB_cnt, sep_min, spacing_min, wrA_max, wrB_max, wrA_cnt, wrB_cnt,
                 blkA_cnt, blkB_cnt, contention_cnt, ww_cnt, occA_max, occB_max);
        $display("XCHK startup=%0d continuous=%0d (expect 0/0) | FRAMES A=%0d B=%0d", xchk_bad, xchk_cont, frA_cnt, frB_cnt);
        $display("STAB mid-pulse addr/data/bank changes: A=%0d B=%0d | CONSUME cpuA=%0d vidA=%0d cpuB=%0d vidB=%0d cpu_sep_min=%0d vid_sep_min=%0d",
                 we_stab_bad_a, we_stab_bad_b, cpu_consA_cnt, vid_consA_cnt, cpu_consB_cnt, vid_consB_cnt,
                 cpu_sep_min, vid_sep_min);

        // verdicts per scenario. FIX #6 (4A.1): hard observation-path gate FIRST
        // (startup + continuous, both machines) - if hier refs diverged from ss
        // word5 the run is invalid regardless of scenario. collide is MEASUREMENT
        // DATA except neg-ctrl (must collide).
        if ((xchk_bad + xchk_cont) != 0)
            $display("FAIL observation-path: xchk_bad=%0d xchk_cont=%0d (hier refs diverged from ss word5; consume detection untrusted)", xchk_bad, xchk_cont);
        else if (cfg_neg) begin
            if (collide_cnt > 0 && xchk_bad == 0)
                $display("PASS neg-ctrl: reset-only stagger still collides (%0d) - F1 confirmed", collide_cnt);
            else
                $display("FAIL neg-ctrl: collide=%0d xchk=%0d (expected collide>0, xchk=0)", collide_cnt, xchk_bad);
        end else if (cfg_modetest) begin
            // A2/R1: does the fixed delta offset survive A and B in DIFFERENT
            // display modes? collide==0 -> congruent; collide>0 -> drift.
            if (xchk_bad != 0)
                $display("FAIL mode-test: xchk=%0d (observation invalid)", xchk_bad);
            else if (collide_cnt == 0)
                $display("PASS mode-congruence: delta=%0d holds with A=DHGR/B=text (collide=0 sep_min=%0d consB=%0d)",
                         cfg_delta, sep_min, consB_cnt);
            else
                $display("FAIL mode-drift: delta=%0d collide=%0d across different modes - offset drifts; R1 mitigation needed", cfg_delta, collide_cnt);
        end else if (cfg_stalltest) begin
            if (xchk_bad != 0)
                $display("FAIL stall-test: xchk=%0d", xchk_bad);
            else if (collide_cnt == 0)
                $display("PASS stall-isolation: delta=%0d collide=%0d with A stalled mid-window; consB=%0d consA=%0d (B unaffected)",
                         cfg_delta, collide_cnt, consB_cnt, consA_cnt);
            else
                $display("FAIL stall-isolation: collide=%0d during A stall", collide_cnt);
        end else if (cfg_writetest) begin
            // F2 pressure: dense simultaneous writes from both machines. The
            // machines read their OWN golden banks here (no real shared chip),
            // so this measures the worst-case WRITE DEMAND the production
            // scheduler must absorb: write/write contention (ww), consumes
            // blocked by the other's write (blkA/blkB), total contention.
            if (xchk_bad != 0)
                $display("FAIL write-test: xchk=%0d", xchk_bad);
            else if (wrA_cnt == 0 || wrB_cnt == 0)
                $display("FAIL write-test: injection did not start write loops (wrA=%0d wrB=%0d)", wrA_cnt, wrB_cnt);
            else
                $display("PASS write-pressure: delta=%0d ww=%0d blkA=%0d blkB=%0d contend=%0d wrA=%0d wrB=%0d collide=%0d (write/write + write/read demand)",
                         cfg_delta, ww_cnt, blkA_cnt, blkB_cnt, contention_cnt, wrA_cnt, wrB_cnt, collide_cnt);
        end else begin
            // characterization: collide is MEASUREMENT DATA, not a TB failure.
            if (xchk_bad == 0)
                $display("PASS ce-stagger delta=%0d: collide=%0d sep_min=%0d spacing_min=%0d wrA_max=%0d wrB_max=%0d%s",
                         cfg_delta, collide_cnt, sep_min, spacing_min, wrA_max, wrB_max,
                         (cfg_delta==0 || cfg_delta==7) ? "  [idealized-predicted-collide]" : "");
            else
                $display("FAIL ce-stagger delta=%0d: xchk=%0d (observation path invalid)", cfg_delta, xchk_bad);
        end
        $finish;
    end
endmodule