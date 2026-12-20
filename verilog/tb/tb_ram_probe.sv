// tb_ram_probe.sv - Stage 1 probe (characterization precursor, NOT a gate).
//
// Purpose:
//   1. Validate that hierarchical references into the DUT (m1.timing.H,
//      m1.VIDEO_DL_LATCH, ...) actually TRACK under --binary --timing on
//      this toolchain. The workspace AGENTS.md warns hierarchical refs can
//      read stale/constant values; if they do, the Stage-1 monitors must
//      fall back to the ss_rdata observation words (ss_addr 3/4/5/6)
//      instead.
//   2. Cross-check the ss_rdata observation path against the hierarchical
//      refs at the same instant (ss_addr=5 word must equal the timing
//      regs; ss_addr=4 must equal VIDEO_DL_LATCH/CPU_DL).
//   3. Smoke: power-on boot (no disk -> whatever the autostart ROM does),
//      RAM zero-fill state, sweep NOT running at power-on (reboot_ctl
//      first-mount suppression), CPU PC advancing (ss_addr=0 read).
//
// DUT = shipping apple2 + shipping apple2e_ram_bank + shipping reboot_ctl,
// wired exactly like apf_stream_video_top (tb_u6_boot pattern, minus the
// WOZ/SDRAM machinery - no disk mounted, PD tied to 0).
//
// Build/run: verilog/run_tb_ram_probe.sh  (CWD must be verilog/ for the
// CWD-relative $readmemh ROM paths: rtl/roms/{apple2e,video2,ram_zero_64k}.hex)
`timescale 1ns/1ps
module tb_ram_probe;

    // ------------------------------------------------------------------
    // machine clock: 14.31818 MHz (69.8413 ns period). initial-forever
    // form is the proven shape on this build (AGENTS.md: always #p clk
    // <= ~clk re-fires posedge processes pathologically).
    // ------------------------------------------------------------------
    localparam real PM_HALF = 34.9207;
    reg clk_mach = 1'b0;
    initial begin
        #4000;                      // start low like tb_u6_boot
        forever #(PM_HALF) clk_mach = ~clk_mach;
    end

    // ------------------------------------------------------------------
    // reset / reboot control (shipping pattern: machine_reset = base | cold)
    // ------------------------------------------------------------------
    reg machine_reset_base = 1'b1;
    reg osk_cold_req  = 1'b0;
    reg mount_rise    = 1'b0;
    wire cold_reset_m, ram_clear_m, swp_done;
    wire machine_reset = machine_reset_base | cold_reset_m;

    reboot_ctl #(.HOLD_CYCLES(64)) u_reboot (
        .clk(clk_mach), .rst(machine_reset_base),
        .reboot_opt(1'b1), .mount_rise(mount_rise),
        .osk_cold_req(osk_cold_req), .force_cold_req(1'b0),
        .clr_done(swp_done),
        .cold_reset(cold_reset_m), .ram_clear(ram_clear_m)
    );

    // ------------------------------------------------------------------
    // machine <-> RAM wiring (mirrors apf_stream_video_top u_ram_bank)
    // ------------------------------------------------------------------
    wire [15:0] m_ram_addr;
    wire [7:0]  m_ram_di;
    wire [15:0] m_ram_do;
    wire        m_ram_aux, m_ram_we;

    apple2e_ram_bank u_ram (
        .clk(clk_mach),
        .m_ram_we(m_ram_we), .m_ram_addr(m_ram_addr), .m_ram_di(m_ram_di),
        .m_ram_aux(m_ram_aux), .m_ram_do(m_ram_do),
        .sweep_start(ram_clear_m), .sweep_done(swp_done),
        .ss_ram_bank(1'b0), .ss_ram_addr(16'h0), .ss_ram_rd(1'b0),
        .ss_ram_wr(1'b0), .ss_ram_wdata(8'h0), .mgr_ram_rdata()
    );

    wire [15:0] m_addr;
    wire [7:0]  m_pd;
    wire        m_cpu_we;
    wire [7:0]  m_io_sel, m_dev_sel;
    // no disk controller mounted: slot-6 data bus reads 0 (tb_u6 pattern)
    assign m_pd = ((m_dev_sel[6] | m_io_sel[6])) ? 8'h00 : 8'h00;

    wire m_clk2m, m_pz, m_pzr, m_pzf;
    wire m_video, m_hbl, m_vbl;
    wire m_text_mode, m_hgr_mode, m_early_video, m_run_fill_ok;
    wire m_col_line, m_hgr80_mode, m_gr2, m_col80_out, m_dhires;
    wire m_read_key, m_spk;
    wire [7:0] m_K, m_an;
    wire [3:0] m_pdl_n, m_stb_n;
    wire [7:0] m_io_str_n;
    wire [63:0] m_t65;

    // ~1 Hz flash clock (cursor blink only)
    reg [19:0] blink_cnt = 20'd0;
    always @(posedge clk_mach) blink_cnt <= blink_cnt + 1'b1;
    wire flash_clk = blink_cnt[19];

    // ss observation bus - single driver (the probe process); wren off.
    reg  [9:0]  ss_addr = 10'd0;
    reg  [63:0] ss_wdata = 64'd0;
    reg         ss_wren  = 1'b0;
    wire [63:0] ss_rdata;

    apple2 m1 (
        .CLK_14M(clk_mach), .CLK_2M(m_clk2m),
        .PALMODE(1'b0), .ROMSWITCH(1'b0), .CPU_WAIT(1'b0),
        .PHASE_ZERO(m_pz), .PHASE_ZERO_R(m_pzr), .PHASE_ZERO_F(m_pzf),
        .FLASH_CLK(flash_clk),
        .reset(machine_reset), .cpu(1'b1),
        .STALL(1'b0),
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
        .machine_ce(1'b1), .cpu_frozen(),
        .Z80_EN(1'b0), .Z80_A(16'h0), .Z80_DO(8'h00), .Z80_WE(1'b0), .CPU_DI()
    );

    // ------------------------------------------------------------------
    // stimulus
    // ------------------------------------------------------------------
    initial begin
        // power-on: hold base reset a few cycles, then release.
        // reboot_ctl: no mount edge -> NO sweep at power-on (first-mount
        // suppression); RAM state = $readmemh zero-fill.
        @(negedge clk_mach);
        machine_reset_base = 1'b0;
        $display("PROBE t=%0t: base reset released", $time);
        #(30_000_000);   // 30 ms of sim (~430k machine cycles: boot + frames)
        $display("PROBE t=%0t: done", $time);
        $finish;
    end

    // ------------------------------------------------------------------
    // probe process: every 1 ms, print hierarchical refs vs ss_rdata words
    // ------------------------------------------------------------------
    reg [63:0] ss5, ss4, ss0;
    integer mismatches = 0;
    initial begin
        forever begin
            #1_000_000;   // 1 ms
            // --- word 5: timing state (COLOR_REF,PHI0,AX,CAS_N,RAS_N,Q3,
            //             VID7M,CLK_7M,V,H) ---
            ss_addr = 10'd5; ss_wren = 1'b0; #1;
            ss5 = ss_rdata;
            // --- word 4: {READ_KEY, PHASE_ZERO_D, VIDEO_DL_LATCH, CPU_DL} ---
            ss_addr = 10'd4; #1;
            ss4 = ss_rdata;
            // --- word 0: CPU regs {PC,A,X,Y,S,flags,IR} (wdc65c02) ---
            ss_addr = 10'd0; #1;
            ss0 = ss_rdata;

            $display("PROBE t=%0t H=%0d V=%0d PHI0=%b AX=%b CAS=%b RAS=%b Q3=%b | pz=%b addr=%04h we=%b aux=%b do=%04h | hier: H=%0d AX=%b CAS=%b RAS=%b Q3=%b VDL=%04h CDL=%02b | ss5: PHI0=%b AX=%b CAS=%b RAS=%b Q3=%b H=%0d V=%0d | ss4: VDL=%04h CDL=%02b | PC=%04h",
                $time,
                m1.timing.H, m1.timing.V, m1.timing.PHI0, m1.timing.AX, m1.timing.CAS_N, m1.timing.RAS_N, m1.timing.Q3,
                m_pz, m_ram_addr[15:0], m_ram_we, m_ram_aux, m_ram_do,
                m1.timing.H, m1.timing.AX, m1.timing.CAS_N, m1.timing.RAS_N, m1.timing.Q3,
                m1.VIDEO_DL_LATCH, m1.CPU_DL,
                ss5[22], ss5[21], ss5[20], ss5[19], ss5[18], ss5[6:0], ss5[15:7],
                ss4[23:8], ss4[7:0],
                ss0[63:48]);

            // cross-check: hierarchical timing regs vs ss word 5
            if (m1.timing.AX     !== ss5[21] ||
                m1.timing.CAS_N  !== ss5[20] ||
                m1.timing.RAS_N  !== ss5[19] ||
                m1.timing.Q3     !== ss5[18] ||
                m1.timing.PHI0   !== ss5[22] ||
                m1.timing.H      !== {33'd0, ss5[6:0]}[6:0] ||
                m1.timing.V      !== ss5[15:7]) begin
                mismatches = mismatches + 1;
                $display("PROBE t=%0t HIER-vs-SS5 MISMATCH #%0d", $time, mismatches);
            end
            // cross-check: hierarchical latches vs ss word 4
            if (m1.VIDEO_DL_LATCH !== ss4[23:8] || m1.CPU_DL !== ss4[7:0]) begin
                mismatches = mismatches + 1;
                $display("PROBE t=%0t HIER-vs-SS4 MISMATCH #%0d", $time, mismatches);
            end
        end
    end

    // sanity: any $readmem failure shows up as all-zero RAM; spot-check a
    // few addresses after boot settles (ROM-side check: PC should leave $FFFC)
    initial begin
        #25_000_000;
        $display("PROBE t=%0t: RAM spot-check main[0000]=%02h main[0400]=%02h aux[0000]=%02h (expect 00 from zero-fill unless software wrote)",
            $time, u_ram.ram_main[0], u_ram.ram_main[1024], u_ram.ram_aux[0]);
    end

endmodule