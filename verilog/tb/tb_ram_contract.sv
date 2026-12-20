// tb_ram_contract.sv - Stage 1 RAM-contract characterization (Versus project).
//
// PURPOSE (PLAN_MULTI_CORE_2026-12-13.md Stage 1, owner-authorized
// 2026-12-13): measure the EXACT machine-side RAM contract of the shipping
// apple2 + apple2e_ram_bank so the external-SRAM backend (Stage 2) gets a
// measured acceptance spec:
//   - consumption instants (RAM_data_latch: AX & ~CAS_N & RAS_N & ~Q3,
//     PHASE_ZERO==0 -> VIDEO_DL_LATCH, ==1 -> CPU_DL). The bank is a
//     ONE-STAGE registered read (machine inputs are direct wires): the
//     consumption at edge k uses bus value A[k-1] (sampled pre-edge at
//     k-1). Measured structure: PHI0 period = 14 machine cycles = one
//     7-cycle CPU group (pz=1) + one 7-cycle video group (pz=0); each
//     group holds ONE address for 7 bus samples and cond fires on the
//     group's LAST sample, so the address is established lat=7 edges
//     before consumption (one-off 6/4-edge minima occur at mode and
//     injection transitions). The binding SRAM deadline is the
//     conservative scheme: register A[k-1] at edge k-1, data needed at k
//     -> 1 machine period (69.84 ns) vs tAA 55 ns.
//   - latency histograms per consumer + per display mode,
//   - write pulse widths, read/write turnaround edge gaps,
//   - phase rates (PHI0/Q3/H-step), condition duty, address-change spacing,
//   - worst-case CPU patterns via injected hammer programs,
//   - cold-reset sweep duration + post-sweep behavior (SRAM clear path).
//
//   Characterization ONLY: no production RTL changes, no Quartus, no commits.
//   DUT wiring mirrors tb_ram_probe (validated 2026-12-13: hierarchical refs
//   TRACK under --binary --timing, zero mismatches vs the ss_rdata words;
//   a startup cross-check re-verifies before any measurement).
//
// CONTROL (shipping mechanisms only):
//   - display modes: ss_addr=3 word (soft_switches, STORE80/COL80/RAMRD/
//     RAMWRT/ALTZP/HRAM_*), 1-cycle ss_wren strobe. Bit map verified against
//     the apple2.v softswitches_IIe/hram_ctrl blocks and the ss_rdata mux.
//   - RAM seeding / program bytes: apple2e_ram_bank manager port (1 byte/cycle).
//   - CPU programs: STALL -> freeze_cpu clears a held write strobe (word2
//     bit10; a frozen CPU can hold we=1 and ram_we would then fire on every
//     PHASE_ZERO==1 cycle) -> write words 0/1/2 to a clean S_FETCH boundary
//     (the core-documented restore usage) -> release STALL.
//   - HRAM_READ (word3 bit19) is set ONLY for the language-card scenario:
//     HRAM_READ_EN outranks ROM_SELECT in the D_IN mux, so with it set the
//     CPU cannot fetch from ROM (reset clears it, so vector fetch is safe).
//
// Build/run: verilog/run_tb_ram_contract.sh. CWD must be verilog/ (the DUT's
// $readmemh ROM paths are CWD-relative). The runner STRIPS the exe: the host
// endpoint layer denies exec of freshly linked unstripped large PEs
// (verified 2026-12-13; the stripped variant runs clean).
//
// Output: stdout (captured to obj_dir_tb_ram_contract/run.log by the
// runner). Scenario blocks print a "=== name ===" header, then STATS/HIST
// lines from scen_dump. Grep-friendly METRIC lines close the run.
`timescale 1ns/1ps
module tb_ram_contract;

    // ------------------------------------------------------------------
    // machine clock: 14.31818 MHz (69.8413 ns period). initial-forever is
    // the proven shape on this build (AGENTS.md).
    // ------------------------------------------------------------------
    localparam real PM_HALF = 34.9207;
    localparam integer PER_PS = 69841;   // machine period in ps (report math)

    reg clk_mach = 1'b0;
    initial begin
        #4000;
        forever #(PM_HALF) clk_mach = ~clk_mach;
    end

    // ------------------------------------------------------------------
    // reset / reboot control (shipping pattern, same as tb_ram_probe)
    // ------------------------------------------------------------------
    reg machine_reset_base = 1'b1;
    reg osk_cold_req   = 1'b0;
    reg mount_rise     = 1'b0;
    reg force_cold_req = 1'b0;
    wire cold_reset_m, ram_clear_m, swp_done;
    wire machine_reset = machine_reset_base | cold_reset_m;

    reboot_ctl #(.HOLD_CYCLES(64)) u_reboot (
        .clk(clk_mach), .rst(machine_reset_base),
        .reboot_opt(1'b1), .mount_rise(mount_rise),
        .osk_cold_req(osk_cold_req), .force_cold_req(force_cold_req),
        .clr_done(swp_done),
        .cold_reset(cold_reset_m), .ram_clear(ram_clear_m)
    );

    // ------------------------------------------------------------------
    // DUT wiring (mirrors tb_ram_probe / apf_stream_video_top)
    // ------------------------------------------------------------------
    wire [15:0] m_ram_addr;
    wire [7:0]  m_ram_di;
    wire [15:0] m_ram_do;
    wire        m_ram_aux, m_ram_we;

    reg         tb_ss_ram_bank  = 1'b0;
    reg  [15:0] tb_ss_ram_addr  = 16'h0;
    reg         tb_ss_ram_rd    = 1'b0;
    reg         tb_ss_ram_wr    = 1'b0;
    reg  [7:0]  tb_ss_ram_wdata = 8'h0;

    apple2e_ram_bank u_ram (
        .clk(clk_mach),
        .m_ram_we(m_ram_we), .m_ram_addr(m_ram_addr), .m_ram_di(m_ram_di),
        .m_ram_aux(m_ram_aux), .m_ram_do(m_ram_do),
        .sweep_start(ram_clear_m), .sweep_done(swp_done),
        .ss_ram_bank(tb_ss_ram_bank), .ss_ram_addr(tb_ss_ram_addr),
        .ss_ram_rd(tb_ss_ram_rd), .ss_ram_wr(tb_ss_ram_wr),
        .ss_ram_wdata(tb_ss_ram_wdata), .mgr_ram_rdata()
    );

    wire [15:0] m_addr;
    wire        m_cpu_we;
    wire [7:0]  m_io_sel, m_dev_sel;
    assign m_pd = 8'h00;   // no disk controller mounted

    wire m_clk2m, m_pz, m_pzr, m_pzf;
    wire m_video, m_hbl, m_vbl;
    wire m_text_mode, m_hgr_mode, m_early_video, m_run_fill_ok;
    wire m_col_line, m_hgr80_mode, m_gr2, m_col80_out, m_dhires;
    wire m_read_key, m_spk;
    wire [7:0] m_K, m_an;
    wire [63:0] m_t65;

    reg [19:0] blink_cnt = 20'd0;
    always @(posedge clk_mach) blink_cnt <= blink_cnt + 1'b1;
    wire flash_clk = blink_cnt[19];

    // ss bus - single owner: the control tasks / scenario engine below.
    reg  [9:0]  ss_addr = 10'd0;
    reg  [63:0] ss_wdata = 64'd0;
    reg         ss_wren  = 1'b0;
    wire [63:0] ss_rdata;

    reg tb_stall = 1'b0;
    wire m_cpu_frozen;

    apple2 m1 (
        .CLK_14M(clk_mach), .CLK_2M(m_clk2m),
        .PALMODE(1'b0), .ROMSWITCH(1'b0), .CPU_WAIT(1'b0),
        .PHASE_ZERO(m_pz), .PHASE_ZERO_R(m_pzr), .PHASE_ZERO_F(m_pzf),
        .FLASH_CLK(flash_clk),
        .reset(machine_reset), .cpu(1'b1),
        .STALL(tb_stall),
        .ADDR(m_addr), .ram_addr(m_ram_addr), .D(m_ram_di), .ram_do(m_ram_do),
        .aux(m_ram_aux), .PD(m_pd), .CPU_WE(m_cpu_we),
        .IRQ_n(1'b1), .NMI_n(1'b1), .ram_we(m_ram_we),
        .VIDEO(m_video), .COLOR_LINE(m_col_line), .RUN_FILL_OK(m_run_fill_ok),
        .TEXT_MODE(m_text_mode), .EARLY_VIDEO(m_early_video), .HGR_MODE(m_hgr_mode),
        .HGR80_MODE(m_hgr80_mode), .GR2(m_gr2), .COL80(m_col80_out), .DHIRES_MODE(m_dhires),
        .HBL(m_hbl), .VBL(m_vbl),
        .K(m_K), .READ_KEY(m_read_key), .AKD(1'b0), .AN(m_an),
        .GAMEPORT(8'h00),
        .PDL_STROBE(), .STB(),
        .IO_SELECT(m_io_sel), .DEVICE_SELECT(m_dev_sel), .IO_STROBE(),
        .ioctl_addr(25'h0), .ioctl_data(8'h00), .ioctl_index(8'h00),
        .ioctl_download(1'b0), .ioctl_wr(1'b0), .saturn_5_inslot(1'b0),
        .speaker(m_spk),
        .DBG_T65_REGS(m_t65), .DBG_DI(), .DBG_ROM_ADDR(), .DBG_ROM_OUT(),
        .ss_addr(ss_addr), .ss_wdata(ss_wdata), .ss_wren(ss_wren), .ss_rdata(ss_rdata),
        .machine_ce(1'b1), .cpu_frozen(m_cpu_frozen),
        .Z80_EN(1'b0), .Z80_A(16'h0), .Z80_DO(8'h00), .Z80_WE(1'b0), .CPU_DI()
    );

    // ------------------------------------------------------------------
    // monitor state (single writer: the always block below)
    // ------------------------------------------------------------------
    integer cyc = 0;                 // posedge index

    // pre-edge samples of the current edge
    reg        s_pz, s_ax, s_cas, s_ras, s_q3, s_wndw, s_we, s_aux;
    reg [6:0]  s_h;
    reg [8:0]  s_v;
    reg [15:0] s_addr;
    reg [15:0] s_do;
    reg [15:0] s_vdl;
    reg [7:0]  s_cdl;

    // previous-edge saved values: the address the core consumes at THIS
    // edge is the bus value of the PREVIOUS cycle (ram_bank registers at
    // T-1, the core latches at T -> consumption at edge k uses the address
    // observed at edge k-1).
    reg [15:0] addr_prev = 16'h0;
    integer    run_start_prev = 0;

    // address-run tracking (observed at the current edge)
    reg [15:0] cur_addr = 16'h0;
    integer    run_start = 0;
    integer    last_run_start = -1;

    // measurement gate: 0 during TB-injection phases (seed, program bytes,
    // freeze, reset pulses) so they never pollute the stats
    reg        mon_en = 1'b0;

    // per-scenario event counters (reset by scen_start)
    integer    vid_ev = 0, cpu_ev = 0;
    integer    vid_lat_min = 999999, vid_lat_max = 0, vid_lat_sum = 0;
    integer    cpu_lat_min = 999999, cpu_lat_max = 0, cpu_lat_sum = 0;
    integer    vid_hist [0:24];
    integer    cpu_hist [0:24];
    integer    vid_in_win = 0, vid_out_win = 0;
    integer    cpu_in_win = 0, cpu_out_win = 0;

    // write tracking
    integer    wr_ev = 0, wr_main_n = 0, wr_aux_n = 0;
    integer    wr_run = 0, wr_run_max = 0, wr_pulse1 = 0;
    integer    cond_last = -1, last_we_edge = -1;
    integer    cond2we_min = 999999, we2cond_min = 999999;
    integer    we_cons = 0;
    integer    we_addr_eq = 0;      // co-occur cycles with wr addr == read addr
    integer    wr_a4 = 0, wr_a1 = 0, wr_other = 0;  // write target pages
    integer    wr_exc_budget = 0;   // write-triggered excerpt dumps left

    // condition / phase tracking
    integer    cond_count = 0, cond_run = 0, cond_run_max = 0, cond_gap_min = 999999;
    integer    pz_rise_last = -1, pz_fall_last = -1;
    integer    pz_period_min = 999999, pz_period_max = 0;
    integer    q3_rise_last = -1;
    integer    q3_period_min = 999999, q3_period_max = 0;
    reg        prev_q3 = 1'b0;
    integer    hchg_last = -1;
    integer    h_period_min = 999999, h_period_max = 0;
    reg [6:0]  prev_h = 7'h7f;
    reg        pz_prev = 1'b0;
    integer    pz1_run = 0, pz1_run_max = 0;
    integer    pz0_run = 0, pz0_run_max = 0;
    integer    run_gap_min = 999999, run_gap_max = 0, run_changes = 0;

    // data-path spot check (seeded-pattern era only, informational)
    integer    data_checks = 0, data_bad = 0;
    reg        data_check_en = 1'b0;
    reg        chk_pend = 1'b0;
    reg [15:0] chk_addr = 16'h0;

    // soft-switch drift sampling (natural-CPU scenarios)
    reg [7:0]  soft_last = 8'h0;
    integer    soft_drifts = 0;

    // global extremes (excerpt triggers + final report)
    integer    g_vid_lat_min = 999999, g_cpu_lat_min = 999999;
    integer    g_run_gap_min = 999999;
    integer    g_cond2we_min = 999999, g_we2cond_min = 999999;
    integer    g_data_checks = 0, g_data_bad = 0;

    // rolling excerpt buffer: last EXCERPT_N edges
    localparam integer EXCERPT_N = 24;
    integer    exc_cyc  [0:EXCERPT_N-1];
    reg [15:0] exc_addr [0:EXCERPT_N-1];
    reg [8:0]  exc_flags[0:EXCERPT_N-1];  // {pz,ax,cas,ras,q3,we,aux,wndw,cond}
    reg [6:0]  exc_h    [0:EXCERPT_N-1];
    reg [8:0]  exc_v    [0:EXCERPT_N-1];
    integer    exc_idx = 0;
    integer    exc_valid = 0;

    // scenario bookkeeping
    integer    scen_cyc_start = 0;
    integer    trace_budget = 0;   // CPU-TRACE lines left (S2a diagnostic only)

    // ------------------------------------------------------------------
    // the monitor. Sections 1-3 (sampling, address runs, phase rates) run
    // always; sections 4-7 (events, writes, data checks, excerpts) are
    // gated by mon_en.
    // ------------------------------------------------------------------
    always @(posedge clk_mach) begin : monitor
        reg        cond;
        integer    lat, g1;
        reg [8:0]  f;

        // 1) sample pre-edge values
        s_pz   = m_pz;
        s_ax   = m1.timing.AX;
        s_cas  = m1.timing.CAS_N;
        s_ras  = m1.timing.RAS_N;
        s_q3   = m1.timing.Q3;
        s_h    = m1.timing.H;
        s_v    = m1.timing.V;
        s_wndw = m1.timing.WNDW_N;
        s_addr = m_ram_addr[15:0];
        s_we   = m_ram_we;
        s_aux  = m_ram_aux;
        s_do   = m_ram_do;
        s_vdl  = m1.VIDEO_DL_LATCH;
        s_cdl  = m1.CPU_DL;

        cyc = cyc + 1;

        // 2) address-run tracking: if the observed value changed vs the
        //    previous edge, its run began at cyc-1 (the edge at which the
        //    bus value actually moved).
        if (s_addr !== cur_addr) begin
            run_start = cyc - 1;
            run_changes = run_changes + 1;
            if (last_run_start >= 0) begin
                g1 = run_start - last_run_start;
                if (g1 >= 0 && g1 < run_gap_min) run_gap_min = g1;
                if (g1 >= 0 && g1 > run_gap_max) run_gap_max = g1;
                if (g1 >= 0 && g1 < g_run_gap_min) g_run_gap_min = g1;
            end
            last_run_start = run_start;
            cur_addr = s_addr;
        end

        // 3) phase-rate metrics (machine constants; track always)
        if (s_pz !== pz_prev) begin
            if (s_pz) begin
                if (pz_rise_last >= 0) begin
                    g1 = cyc - pz_rise_last;
                    if (g1 < pz_period_min) pz_period_min = g1;
                    if (g1 > pz_period_max) pz_period_max = g1;
                end
                pz_rise_last = cyc;
            end else begin
                if (pz_fall_last >= 0) begin
                    g1 = cyc - pz_fall_last;
                    if (g1 < pz_period_min) pz_period_min = g1;
                    if (g1 > pz_period_max) pz_period_max = g1;
                end
                pz_fall_last = cyc;
            end
        end
        pz_prev = s_pz;
        if (s_pz) begin
            pz1_run = pz1_run + 1;
            if (pz1_run > pz1_run_max) pz1_run_max = pz1_run;
            pz0_run = 0;
        end else begin
            pz0_run = pz0_run + 1;
            if (pz0_run > pz0_run_max) pz0_run_max = pz0_run;
            pz1_run = 0;
        end
        if (s_q3 !== prev_q3) begin
            if (s_q3) begin
                if (q3_rise_last >= 0) begin
                    g1 = cyc - q3_rise_last;
                    if (g1 < q3_period_min) q3_period_min = g1;
                    if (g1 > q3_period_max) q3_period_max = g1;
                end
                q3_rise_last = cyc;
            end
            prev_q3 = s_q3;
        end
        if (s_h !== prev_h) begin
            if (hchg_last >= 0) begin
                g1 = cyc - hchg_last;
                if (g1 < h_period_min) h_period_min = g1;
                if (g1 > h_period_max) h_period_max = g1;
            end
            hchg_last = cyc;
            prev_h = s_h;
        end
        // soft-switch drift sampling (every 4096 cycles)
        if ((cyc % 4096) == 0 && m1.soft_switches !== soft_last) begin
            soft_last = m1.soft_switches;
            soft_drifts = soft_drifts + 1;
            if (soft_drifts <= 20)
                $display("SOFT-DRIFT cyc=%0d soft=%02h", cyc, soft_last);
        end

        cond = s_ax & (~s_cas) & s_ras & (~s_q3);

        // 7) excerpt buffer push (always; BEFORE the event blocks so a dump
        //    triggered at this edge includes this edge in its window)
        f = {s_pz, s_ax, s_cas, s_ras, s_q3, s_we, s_aux, s_wndw, cond};
        exc_cyc[exc_idx]   = cyc;
        exc_addr[exc_idx]  = s_addr;
        exc_flags[exc_idx] = f;
        exc_h[exc_idx]     = s_h;
        exc_v[exc_idx]     = s_v;
        exc_idx = (exc_idx + 1) % EXCERPT_N;
        if (exc_valid < EXCERPT_N) exc_valid = exc_valid + 1;

        if (mon_en) begin
            // 4a) resolve the PREVIOUS edge's data-check pend BEFORE any new
            //     set this edge: s_vdl here = the latch value captured at the
            //     previous edge = the consumption being checked (resolving on
            //     the set edge itself would compare the STALE previous value).
            if (chk_pend) begin
                chk_pend = 1'b0;
                if (data_check_en) begin
                    data_checks = data_checks + 1;
                    g_data_checks = g_data_checks + 1;
                    if (s_vdl[7:0] !== (chk_addr[7:0] ^ 8'hA5) ||
                        s_vdl[15:8] !== (chk_addr[7:0] ^ 8'h5A)) begin
                        data_bad = data_bad + 1;
                        g_data_bad = g_data_bad + 1;
                        if (data_bad <= 8)
                            $display("DATA-CHECK cyc=%0d addr=%04h exp main=%02h aux=%02h got main=%02h aux=%02h",
                                cyc, chk_addr, chk_addr[7:0] ^ 8'hA5, chk_addr[7:0] ^ 8'h5A,
                                s_vdl[7:0], s_vdl[15:8]);
                    end
                end
            end

            // 4b) consumption events
            if (cond) begin
                cond_count = cond_count + 1;
                cond_run = cond_run + 1;
                if (cond_run > cond_run_max) cond_run_max = cond_run;
                if (cond_last >= 0) begin
                    g1 = cyc - cond_last;
                    if (g1 < cond_gap_min) cond_gap_min = g1;
                end
                cond_last = cyc;
                if (s_we) begin
                    we_cons = we_cons + 1;
                    // write at this edge uses A[k]; the read consumption at
                    // this edge uses A[k-1]. Equal <=> no bus change this edge
                    // <=> same-address read+write (bank write-first bypass).
                    if (s_addr == addr_prev) we_addr_eq = we_addr_eq + 1;
                end
                if (last_we_edge >= 0) begin
                    g1 = cyc - last_we_edge;
                    if (g1 >= 0 && g1 < we2cond_min) we2cond_min = g1;
                    if (g1 >= 0 && g1 < g_we2cond_min) g_we2cond_min = g1;
                end
                lat = cyc - run_start_prev;
                if (s_pz == 1'b0) begin
                    // VIDEO consumption (PHASE_ZERO==0 -> VIDEO_DL_LATCH)
                    vid_ev = vid_ev + 1;
                    vid_lat_sum = vid_lat_sum + lat;
                    if (lat < vid_lat_min) begin
                        vid_lat_min = lat;
                        if (lat < g_vid_lat_min) begin
                            g_vid_lat_min = lat;
                            dump_excerpt(1, cyc, lat);
                        end
                    end
                    if (lat > vid_lat_max) vid_lat_max = lat;
                    if (lat >= 0 && lat <= 24) vid_hist[lat] = vid_hist[lat] + 1;
                    if (s_wndw == 1'b0) vid_in_win = vid_in_win + 1;
                    else                vid_out_win = vid_out_win + 1;
                    if (data_check_en) begin
                        chk_pend = 1'b1;
                        chk_addr = addr_prev;
                    end
                end else begin
                    // CPU consumption (PHASE_ZERO==1 -> CPU_DL)
                    cpu_ev = cpu_ev + 1;
                    if (trace_budget > 0) begin
                        trace_budget = trace_budget - 1;
                        $display("CPU-TRACE cyc=%0d addr=%04h", cyc, s_addr);
                    end
                    cpu_lat_sum = cpu_lat_sum + lat;
                    if (lat < cpu_lat_min) begin
                        cpu_lat_min = lat;
                        if (lat < g_cpu_lat_min) begin
                            g_cpu_lat_min = lat;
                            dump_excerpt(2, cyc, lat);
                        end
                    end
                    if (lat > cpu_lat_max) cpu_lat_max = lat;
                    if (lat >= 0 && lat <= 24) cpu_hist[lat] = cpu_hist[lat] + 1;
                    if (s_wndw == 1'b0) cpu_in_win = cpu_in_win + 1;
                    else                cpu_out_win = cpu_out_win + 1;
                end
            end else begin
                cond_run = 0;
            end

            // 5) write tracking (ram_we pre-edge -> array write commits
            //    at this edge; we-run = consecutive we cycles = pulse width)
            if (s_we) begin
                last_we_edge = cyc;
                wr_run = wr_run + 1;
                if (wr_run == 1) begin
                    wr_ev = wr_ev + 1;
                    if (s_aux) wr_aux_n = wr_aux_n + 1;
                    else       wr_main_n = wr_main_n + 1;
                    // where do the writes go? ($04xx hammer vs $01xx stack)
                    if (s_addr[15:8] == 8'h04)      wr_a4 = wr_a4 + 1;
                    else if (s_addr[15:8] == 8'h01) wr_a1 = wr_a1 + 1;
                    else                            wr_other = wr_other + 1;
                    if (cond_last >= 0) begin
                        g1 = cyc - cond_last;
                        if (g1 >= 0 && g1 < cond2we_min) cond2we_min = g1;
                        if (g1 >= 0 && g1 < g_cond2we_min) g_cond2we_min = g1;
                    end
                end
                if (wr_run > wr_run_max) wr_run_max = wr_run;
            end else begin
                // pulse END (first we=0 sample after the run): dump the full
                // pulse - the ring window now includes the current edge.
                if (wr_run >= 2 && wr_exc_budget > 0) begin
                    wr_exc_budget = wr_exc_budget - 1;
                    dump_excerpt(4, cyc, wr_run);
                end
                if (wr_run == 1) wr_pulse1 = wr_pulse1 + 1;
                wr_run = 0;
            end

        end

        // 8) save previous-edge values for the next edge's consumption
        addr_prev      = s_addr;
        run_start_prev = run_start;
    end

    // ------------------------------------------------------------------
    // excerpt dump: which=1 video, which=2 CPU. Prints the last EXCERPT_N
    // edges around the event (cycle-by-cycle timing diagram).
    // ------------------------------------------------------------------
    task automatic dump_excerpt(input integer which, input integer at_cyc,
                                input integer lat);
        integer i, idx, n;
        reg [8:0] f;
        begin
            if (which == 1)
                $display("EXCERPT: video min-latency event cyc=%0d lat=%0d:", at_cyc, lat);
            else if (which == 2)
                $display("EXCERPT: cpu min-latency event cyc=%0d lat=%0d:", at_cyc, lat);
            else
                $display("EXCERPT: write-pulse-END len=%0d at cyc=%0d:", lat, at_cyc);
            n = (exc_valid < EXCERPT_N) ? exc_valid : EXCERPT_N;
            for (i = 1; i <= n; i = i + 1) begin
                idx = (exc_idx - n + i + 2*EXCERPT_N) % EXCERPT_N;
                f = exc_flags[idx];
                $display("  cyc=%0d addr=%04h pz=%b ax=%b cas=%b ras=%b q3=%b we=%b aux=%b wndw=%b cond=%b H=%0d V=%0d",
                    exc_cyc[idx], exc_addr[idx],
                    f[8], f[7], f[6], f[5], f[4], f[3], f[2], f[1], f[0],
                    exc_h[idx], exc_v[idx]);
            end
        end
    endtask

    // ------------------------------------------------------------------
    // control tasks (all use shipping mechanisms only)
    // ------------------------------------------------------------------

    // Freeze the CPU at a clean point: STALL, then clear any held write
    // strobe via word 2 (a frozen CPU can hold we=1; ram_we would then fire
    // on every PHASE_ZERO==1 cycle and corrupt RAM/stats). Word 2 clean:
    // {irq_l2,irq_l1,rst_seq,nmi_sync,nop1_hold,int_i_mask,we,sync,
    //  vector_pull,dout} = 0,0,0,1,0,1,0,0,0,0.
    task automatic freeze_cpu;
        begin
            tb_stall = 1'b1;
            repeat (4) @(negedge clk_mach);
            ss_wren  = 1'b1;
            ss_addr  = 10'd2;
            ss_wdata = {47'd0, 1'b0, 1'b0, 1'b0, 1'b1, 1'b0, 1'b1,
                        1'b0, 1'b0, 1'b0, 8'h00};
            @(negedge clk_mach);
            ss_wren = 1'b0;
            ss_addr = 10'd0;
        end
    endtask

    // Display-mode / bank-register injection via the ss_addr=3 word.
    // Bit map verified against apple2.v (softswitches_IIe, hram_ctrl and
    // the ss_rdata mux):
    //   [22]HRAM_BANK1 [21]HRAM_WR_N [20]HRAM_PRE_WR [19]HRAM_READ
    //   [18]speaker_sig [17]SF_D [16]COL80 [15]ALTCHAR [14]ALTZP [13]C8ROM
    //   [12]C3ROM [11]STORE80 [10]CXROM [9]RAMWRT [8]RAMRD [7:0]soft
    // soft: [0]TEXT [1]MIXED [2]PAGE2 [3]HIRES [7:4]AN (AN[3]=soft[7]=DHIRES)
    task automatic set_mode(input [7:0] sw_bits, input col80, input store80,
                            input ramrd, input ramwrt, input altzp,
                            input hram_bank1, input hram_read, input hram_wr_n);
        reg [63:0] w;
        begin
            w = {41'd0, hram_bank1, hram_wr_n, 1'b0, hram_read, 1'b0, 1'b0,
                 col80, 1'b0, altzp, 1'b0, 1'b0, store80, 1'b0,
                 ramwrt, ramrd, sw_bits};
            @(negedge clk_mach);
            ss_wren  = 1'b1;
            ss_addr  = 10'd3;
            ss_wdata = w;
            @(negedge clk_mach);
            ss_wren = 1'b0;
        end
    endtask

    // Seed both banks with an address-dependent pattern via the manager
    // port (1 byte/cycle): main[a] = a[7:0]^A5, aux[a] = a[7:0]^5A. The
    // pattern makes the consumed byte identify its bank+address, so the
    // data-path spot check can verify T+1 alignment.
    task automatic seed_ram;
        integer i;
        begin
            for (i = 0; i < 65536; i = i + 1) begin
                @(negedge clk_mach);
                tb_ss_ram_wr    = 1'b1;
                tb_ss_ram_bank  = 1'b0;
                tb_ss_ram_addr  = i[15:0];
                tb_ss_ram_wdata = i[7:0] ^ 8'hA5;
            end
            for (i = 0; i < 65536; i = i + 1) begin
                @(negedge clk_mach);
                tb_ss_ram_wr    = 1'b1;
                tb_ss_ram_bank  = 1'b1;
                tb_ss_ram_addr  = i[15:0];
                tb_ss_ram_wdata = i[7:0] ^ 8'h5A;
            end
            @(negedge clk_mach);
            tb_ss_ram_wr = 1'b0;
            // Margin: the last manager write commits at the NEXT posedge; with
            // zero slack it can land ON the first measured edge, and its
            // write-first bypass value then appears on m_ram_do (observed
            // 2026-12-13: one spurious DATA-CHECK at the S0 boundary - got
            // {aux=di, main=ram_main[0xFFFF]} exactly).
            repeat (8) @(negedge clk_mach);
        end
    endtask

    // Inject a 6502 program and start it at a clean S_FETCH boundary.
    // PRECONDITION: CPU frozen (freeze_cpu). Program bytes go in through
    // the manager port; words 0/1/2 then set PC + registers + a clean
    // sequencer (state=S_FETCH=0, nmi_last=1, I=1, we=0) - the core's
    // documented "restore while stalled" usage. STALL releases at the end.
    task automatic inject_program(input [15:0] pc, input [7:0] prog [0:15],
                                  input integer prog_len);
        integer i;
        begin
            for (i = 0; i < prog_len; i = i + 1) begin
                @(negedge clk_mach);
                tb_ss_ram_wr    = 1'b1;
                tb_ss_ram_bank  = 1'b0;
                tb_ss_ram_addr  = pc + i[15:0];
                tb_ss_ram_wdata = prog[i];
            end
            @(negedge clk_mach);
            tb_ss_ram_wr = 1'b0;
            // word 0: {PC,A,X,Y,S,flags,IR} - clean regs, S=$FD, I=1
            ss_wren  = 1'b1;
            ss_addr  = 10'd0;
            ss_wdata = {pc, 8'h00, 8'h00, 8'h00, 8'hFD, 8'b00110100, 8'h00};
            @(negedge clk_mach);
            // word 1: {dl,ea,state,nmi_pending,nmi_last,int_active,
            //         int_is_nmi,in_wai,in_stp,idx_carry,idx_reg,nop8_cnt,addr}
            ss_addr  = 10'd1;
            ss_wdata = {8'h00, 16'h0000, 6'd0, 1'b0, 1'b1, 1'b0, 1'b0,
                        1'b0, 1'b0, 1'b0, 8'h00, 3'd0, pc};
            @(negedge clk_mach);
            // word 2: clean bus registers (we=0)
            ss_addr  = 10'd2;
            ss_wdata = {47'd0, 1'b0, 1'b0, 1'b0, 1'b1, 1'b0, 1'b1,
                        1'b0, 1'b0, 1'b0, 8'h00};
            @(negedge clk_mach);
            ss_wren = 1'b0;
            ss_addr = 10'd0;
            tb_stall = 1'b0;
            repeat (2) @(negedge clk_mach);
            // Readback: verify the program bytes landed (main bank).
            $write("  INJ-VERIFY @%04h:", pc);
            for (i = 0; i < prog_len; i = i + 1)
                $write(" %02h", u_ram.ram_main[pc + i[15:0]]);
            $display("");
        end
    endtask

    // ------------------------------------------------------------------
    // scenario engine
    // ------------------------------------------------------------------
    task automatic scen_start(input integer budget_cyc);
        integer i;
        begin
            mon_en = 1'b1;
            scen_cyc_start = cyc;
            vid_ev = 0; cpu_ev = 0;
            vid_lat_min = 999999; vid_lat_max = 0; vid_lat_sum = 0;
            cpu_lat_min = 999999; cpu_lat_max = 0; cpu_lat_sum = 0;
            vid_in_win = 0; vid_out_win = 0; cpu_in_win = 0; cpu_out_win = 0;
            for (i = 0; i <= 24; i = i + 1) begin
                vid_hist[i] = 0; cpu_hist[i] = 0;
            end
            wr_ev = 0; wr_main_n = 0; wr_aux_n = 0; wr_run = 0;
            wr_run_max = 0; wr_pulse1 = 0;
            cond2we_min = 999999; we2cond_min = 999999; we_cons = 0;
            cond_count = 0; cond_run_max = 0; cond_gap_min = 999999;
            cond_last = -1; last_we_edge = -1;
            run_gap_min = 999999; run_gap_max = 0; run_changes = 0; last_run_start = -1;
            data_checks = 0; data_bad = 0; chk_pend = 1'b0;
            we_addr_eq = 0; wr_exc_budget = 2;
            wr_a4 = 0; wr_a1 = 0; wr_other = 0;
            repeat (budget_cyc) @(negedge clk_mach);
        end
    endtask

    task automatic scen_dump;
        integer i;
        integer dur;
        begin
            mon_en = 1'b0;
            dur = cyc - scen_cyc_start;
            $display("  STATS cyc=%0d dur=%0d | vid_ev=%0d cpu_ev=%0d",
                cyc, dur, vid_ev, cpu_ev);
            $display("  STATS vid lat min=%0d max=%0d avg=%0d | cpu lat min=%0d max=%0d avg=%0d",
                vid_lat_min, vid_lat_max, (vid_ev != 0 ? vid_lat_sum / vid_ev : 0),
                cpu_lat_min, cpu_lat_max, (cpu_ev != 0 ? cpu_lat_sum / cpu_ev : 0));
            $display("  STATS vid in/out win=%0d/%0d | cpu in/out win=%0d/%0d",
                vid_in_win, vid_out_win, cpu_in_win, cpu_out_win);
            $display("  STATS wr n=%0d main=%0d aux=%0d a4=%0d a1=%0d oth=%0d pulse1=%0d maxrun=%0d | cond2we=%0d we2cond=%0d condwe=%0d weadreq=%0d",
                wr_ev, wr_main_n, wr_aux_n, wr_a4, wr_a1, wr_other, wr_pulse1, wr_run_max,
                cond2we_min, we2cond_min, we_cons, we_addr_eq);
            $display("  STATS cond duty=%0d/%0d maxrun=%0d gapmin=%0d | addr runs=%0d gapmin=%0d gapmax=%0d",
                cond_count, dur, cond_run_max, cond_gap_min, run_changes, run_gap_min, run_gap_max);
            $display("  STATS data checks=%0d bad=%0d", data_checks, data_bad);
            $display("  HIST vid:");
            for (i = 0; i <= 24; i = i + 1)
                if (vid_hist[i] != 0) $display("    lat=%0d n=%0d", i, vid_hist[i]);
            $display("  HIST cpu:");
            for (i = 0; i <= 24; i = i + 1)
                if (cpu_hist[i] != 0) $display("    lat=%0d n=%0d", i, cpu_hist[i]);
        end
    endtask

    // ------------------------------------------------------------------
    // hammer programs (6502, executed from RAM at $0300)
    // ------------------------------------------------------------------
    reg [7:0] prog_w   [0:15];
    reg [7:0] prog_r   [0:15];
    reg [7:0] prog_rmw [0:15];
    reg [7:0] prog_x   [0:15];
    reg [7:0] prog_lc  [0:15];
    integer   plen;

    // ------------------------------------------------------------------
    // main scenario sequence
    // ------------------------------------------------------------------
    initial begin : main_seq
        integer   w_i;
        integer   sweep_start_cyc, sweep_done_cyc, sweep_release_cyc;

        $display("TB: tb_ram_contract start");

        // ---- startup cross-check: hierarchical refs vs ss word 5 ----
        // (tb_ram_probe validated this path 2026-12-13; re-verify here so a
        //  frozen-ref run fails loudly instead of reporting garbage.)
        repeat (100) @(negedge clk_mach);
        ss_addr = 10'd5; #1;
        if (ss_rdata[21] !== m1.timing.AX   || ss_rdata[20] !== m1.timing.CAS_N ||
            ss_rdata[19] !== m1.timing.RAS_N || ss_rdata[18] !== m1.timing.Q3 ||
            ss_rdata[22] !== m1.timing.PHI0) begin
            $display("FATAL: hier-vs-ss5 cross-check failed - refs untrusted in this run");
            $finish(1);
        end
        $display("XCHECK: hier-vs-ss5 OK (cyc=%0d)", cyc);

        // ---- seed RAM with the address pattern (reset held) ----
        seed_ram;
        if (u_ram.ram_main[0] !== 8'hA5 || u_ram.ram_main[1] !== 8'hA4 ||
            u_ram.ram_aux[0]  !== 8'h5A || u_ram.ram_aux[1]  !== 8'h5B ||
            u_ram.ram_main[16'h0400] !== 8'hA5 || u_ram.ram_aux[16'h0400] !== 8'h5A)
            $display("SEED-WARN: spot check FAILED main0=%02h main1=%02h aux0=%02h aux1=%02h",
                u_ram.ram_main[0], u_ram.ram_main[1], u_ram.ram_aux[0], u_ram.ram_aux[1]);
        else
            $display("SEED: done + spot-check OK (cyc=%0d)", cyc);

        machine_reset_base = 1'b0;
        $display("RESET: released (cyc=%0d)", cyc);

        // ---- S0: natural boot, CPU running, no injection ----
        $display("=== S0_boot_idle (natural, CPU in ROM loop) ===");
        data_check_en = 1'b1;
        scen_start(100_000);
        scen_dump;

        // ---- S1: display-mode sweep, CPU frozen (video-only stats) ----
        // Re-seed first: S0's natural ROM boot wrote ~90 bytes, so the
        // pattern is no longer uniform there; the frozen-CPU windows then
        // verify the consumption model against a clean pattern (bad must be
        // 0 in S1). Manager-port writes do not touch the machine bus.
        seed_ram;
        freeze_cpu;
        set_mode(8'h01, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b1); // TEXT
        $display("=== S1a_text40 (frozen) ===");
        scen_start(480_000);
        scen_dump;
        set_mode(8'h01, 1'b1, 1'b1, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b1); // +COL80+STORE80
        $display("=== S1b_text80 (frozen) ===");
        scen_start(480_000);
        scen_dump;
        set_mode(8'h08, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b1); // HIRES
        $display("=== S1c_hgr (frozen) ===");
        scen_start(480_000);
        scen_dump;
        set_mode(8'h0C, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b1); // HIRES+PAGE2
        $display("=== S1d_hgr_p2 (frozen) ===");
        scen_start(480_000);
        scen_dump;
        set_mode(8'h88, 1'b1, 1'b1, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b1); // HIRES|DHIRES+COL80+STORE80
        $display("=== S1e_dhgr (frozen) ===");
        scen_start(480_000);
        scen_dump;
        set_mode(8'h8C, 1'b1, 1'b1, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b1); // +PAGE2
        $display("=== S1f_dhgr_p2 (frozen) ===");
        scen_start(480_000);
        scen_dump;
        set_mode(8'h0A, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b1); // MIXED+HIRES
        $display("=== S1g_mixed (frozen) ===");
        scen_start(480_000);
        scen_dump;
        set_mode(8'h01, 1'b0, 1'b0, 1'b1, 1'b0, 1'b0, 1'b0, 1'b0, 1'b1); // TEXT+RAMRD (aux reads)
        $display("=== S1h_auxread (frozen) ===");
        scen_start(480_000);
        scen_dump;

        // ---- S2: injected CPU programs (CPU running) ----
        data_check_en = 1'b0;   // programs write the seeded pattern away

        // P_W: write hammer. $0300: LDA #$55; LDX #$00;
        //      $0304: STA $0400,X; INX; BNE $0304; JMP $0300
        prog_w[0]=8'hA9;  prog_w[1]=8'h55;
        prog_w[2]=8'hA2;  prog_w[3]=8'h00;
        prog_w[4]=8'h9D;  prog_w[5]=8'h00;  prog_w[6]=8'h04;
        prog_w[7]=8'hE8;
        prog_w[8]=8'hD0;  prog_w[9]=8'hFA;
        prog_w[10]=8'h4C; prog_w[11]=8'h00; prog_w[12]=8'h03;
        plen = 13;
        set_mode(8'h01, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b1); // text40
        freeze_cpu;
        inject_program(16'h0300, prog_w, plen);
        $display("=== S2a_write_hammer (STA $0400,X loop) ===");
        trace_budget = 40;
        scen_start(40_000);
        scen_dump;

        // P_R: read hammer. LDA $0400,X / INX / BNE $0302 / JMP $0300
        prog_r[0]=8'hA2;  prog_r[1]=8'h00;
        prog_r[2]=8'hBD;  prog_r[3]=8'h00;  prog_r[4]=8'h04;
        prog_r[5]=8'hE8;
        prog_r[6]=8'hD0;  prog_r[7]=8'hFA;
        prog_r[8]=8'h4C;  prog_r[9]=8'h00;  prog_r[10]=8'h03;
        plen = 11;
        freeze_cpu;
        inject_program(16'h0300, prog_r, plen);
        $display("=== S2b_read_hammer (LDA $0400,X loop) ===");
        scen_start(40_000);
        scen_dump;

        // P_RMW: INC $0400,X loop (read+write per access - worst turnaround)
        prog_rmw[0]=8'hA2; prog_rmw[1]=8'h00;
        prog_rmw[2]=8'hFE; prog_rmw[3]=8'h00; prog_rmw[4]=8'h04;
        prog_rmw[5]=8'hE8;
        prog_rmw[6]=8'hD0; prog_rmw[7]=8'hFA;
        prog_rmw[8]=8'h4C; prog_rmw[9]=8'h00; prog_rmw[10]=8'h03;
        plen = 11;
        freeze_cpu;
        inject_program(16'h0300, prog_rmw, plen);
        $display("=== S2c_rmw_hammer (INC $0400,X loop) ===");
        scen_start(40_000);
        scen_dump;

        // P_X: cross-bank alternate. STORE80=1,PAGE2=1 -> $0400 = AUX;
        //      $0200 (RAMWRT=0) = MAIN. LDA/STA both, JMP loop.
        prog_x[0]=8'hAD;  prog_x[1]=8'h00;  prog_x[2]=8'h04;   // LDA $0400 (aux)
        prog_x[3]=8'hAD;  prog_x[4]=8'h00;  prog_x[5]=8'h02;   // LDA $0200 (main)
        prog_x[6]=8'h8D;  prog_x[7]=8'h00;  prog_x[8]=8'h04;   // STA $0400 (aux)
        prog_x[9]=8'h8D;  prog_x[10]=8'h00; prog_x[11]=8'h02;  // STA $0200 (main)
        prog_x[12]=8'h4C; prog_x[13]=8'h00; prog_x[14]=8'h03;  // JMP $0300
        plen = 15;
        set_mode(8'h05, 1'b1, 1'b1, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b1); // TEXT|PAGE2+COL80+STORE80
        freeze_cpu;
        inject_program(16'h0300, prog_x, plen);
        $display("=== S2d_xbank (LDA/STA $0400 aux + $0200 main) ===");
        scen_start(40_000);
        scen_dump;

        // P_LC: language-card banking. HRAM_READ=1, HRAM_WR_N=0 (writes to
        //       $Dxxx enabled), ALTZP=0 (-> main bank). Hammer $D000/$D100;
        //       HRAM_BANK1 toggled between sub-windows (BANK1=1 remaps
        //       $D000->$C000, $D100->$C100 per CPU_RAM_ADDR).
        prog_lc[0]=8'hAD;  prog_lc[1]=8'h00;  prog_lc[2]=8'hD0;   // LDA $D000
        prog_lc[3]=8'hAD;  prog_lc[4]=8'h00;  prog_lc[5]=8'hD1;   // LDA $D100
        prog_lc[6]=8'h8D;  prog_lc[7]=8'h00;  prog_lc[8]=8'hD0;   // STA $D000
        prog_lc[9]=8'h8D;  prog_lc[10]=8'h00; prog_lc[11]=8'hD1;  // STA $D100
        prog_lc[12]=8'h4C; prog_lc[13]=8'h00; prog_lc[14]=8'h03;  // JMP $0300
        plen = 15;
        set_mode(8'h01, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b1, 1'b0); // BANK1=0
        freeze_cpu;
        inject_program(16'h0300, prog_lc, plen);
        $display("=== S2e_lc_bank0 (HRAM_READ=1, WR_N=0, BANK1=0) ===");
        scen_start(20_000);
        scen_dump;
        set_mode(8'h01, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b1, 1'b1, 1'b0); // BANK1=1
        $display("--- S2e_lc_bank1 (HRAM_BANK1=1, same program) ---");
        scen_start(20_000);
        scen_dump;

        // ---- S3: reset behavior ----
        // Warm reset: base-reset pulse, RAM retained, CPU reboots from ROM.
        freeze_cpu;
        $display("=== S3a_warm_reset ===");
        machine_reset_base = 1'b1;
        repeat (200) @(negedge clk_mach);
        machine_reset_base = 1'b0;
        scen_start(50_000);
        scen_dump;

        // Cold reset: osk_cold_req -> RAM sweep + hold. Measure durations,
        // sample the contract DURING the sweep, verify the clear.
        $display("=== S3b_cold_reset_sweep ===");
        osk_cold_req = 1'b1;
        @(negedge clk_mach);
        osk_cold_req = 1'b0;
        w_i = 0;
        while ((ram_clear_m !== 1'b1) && (w_i < 1000)) begin
            @(negedge clk_mach); w_i = w_i + 1;
        end
        if (ram_clear_m !== 1'b1) $display("SWEEP-ERR: ram_clear never rose");
        sweep_start_cyc = cyc;
        // 60K-cycle measurement window INSIDE the 131K sweep
        scen_start(60_000);
        scen_dump;
        w_i = 0;
        while ((swp_done !== 1'b1) && (w_i < 200_000)) begin
            @(negedge clk_mach); w_i = w_i + 1;
        end
        sweep_done_cyc = cyc;
        w_i = 0;
        while ((cold_reset_m !== 1'b0) && (w_i < 1000)) begin
            @(negedge clk_mach); w_i = w_i + 1;
        end
        sweep_release_cyc = cyc;
        $display("SWEEP: start=%0d done=%0d release=%0d | sweep_cyc=%0d hold_cyc=%0d",
            sweep_start_cyc, sweep_done_cyc, sweep_release_cyc,
            sweep_done_cyc - sweep_start_cyc, sweep_release_cyc - sweep_done_cyc);
        if (u_ram.ram_main[16'h0400] !== 8'h00 || u_ram.ram_aux[16'h0400] !== 8'h00 ||
            u_ram.ram_main[16'hFFFF] !== 8'h00 || u_ram.ram_aux[16'hFFFF] !== 8'h00)
            $display("SWEEP-WARN: RAM not cleared main400=%02h aux400=%02h mainFFFF=%02h",
                u_ram.ram_main[16'h0400], u_ram.ram_aux[16'h0400], u_ram.ram_main[16'hFFFF]);
        else
            $display("SWEEP: RAM cleared OK (spot check)");
        repeat (1000) @(negedge clk_mach);
        $display("--- S3b post-cold-reset run ---");
        scen_start(50_000);
        scen_dump;

        // ---- S4: sustained worst case: DHGR video + cross-bank program ----
        plen = 15;
        set_mode(8'h8C, 1'b1, 1'b1, 1'b0, 1'b0, 1'b0, 1'b0, 1'b0, 1'b1); // DHGR+P2
        freeze_cpu;
        inject_program(16'h0300, prog_x, plen);
        $display("=== S4_sustained (DHGR video + cross-bank program) ===");
        scen_start(200_000);
        scen_dump;

        // ---- final report ----
        $display("=== FINAL ===");
        $display("METRIC machine_period_ps=%0d", PER_PS);
        $display("NOTE: budget_ps = (lat_min-1)*period - 55000 ps tAA (AS6C2016-55BIN); deduct tCO/PCB/tSU for the real margin.");
        if (g_vid_lat_min < 999999)
            $display("METRIC vid_lat_min_global=%0d budget_ps=%0d",
                g_vid_lat_min, (g_vid_lat_min - 1) * PER_PS - 55000);
        else
            $display("METRIC vid_lat_min_global=NA");
        if (g_cpu_lat_min < 999999)
            $display("METRIC cpu_lat_min_global=%0d budget_ps=%0d",
                g_cpu_lat_min, (g_cpu_lat_min - 1) * PER_PS - 55000);
        else
            $display("METRIC cpu_lat_min_global=NA");
        $display("METRIC pz_period min=%0d max=%0d | q3_period min=%0d max=%0d | h_period min=%0d max=%0d",
            pz_period_min, pz_period_max, q3_period_min, q3_period_max,
            h_period_min, h_period_max);
        $display("METRIC pz1_run_max=%0d pz0_run_max=%0d", pz1_run_max, pz0_run_max);
        $display("METRIC cond_gap_min=%0d cond_run_max=%0d | g_run_gap_min=%0d",
            cond_gap_min, cond_run_max, g_run_gap_min);
        $display("METRIC g_cond2we_min=%0d g_we2cond_min=%0d", g_cond2we_min, g_we2cond_min);
        $display("METRIC soft_drifts=%0d | g_data_checks=%0d g_data_bad=%0d",
            soft_drifts, g_data_checks, g_data_bad);
        $display("METRIC total_cyc=%0d", cyc);
        $display("DONE: tb_ram_contract finished");
        $finish;
    end

endmodule