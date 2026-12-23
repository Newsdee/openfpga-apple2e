// =============================================================================
// tb_versus_top_boot.sv - Phase C integrated boot gate for versus_core_top.
//
// Why this exists (2026-12-16 hardware session): the first two hardware boots
// exposed integration-level failures that every piece-level TB passed:
//   #1 "Error in Framework, Core not ready to run" - startup cold_reset was
//      tied to ~rst_sync[1] (host Reset Exit domain) -> circular deadlock.
//   #2 garbled-screen boot - unexplained; this TB is the sim-side discriminator
//      between "RTL integration bug" and "real-chip interface issue".
// The integrated top had NEVER been simulated before; tb_versus_startup and
// tb_versus_4b1 each tested one half in isolation.
//
// Harness pattern: adapted from verilog/pocket_boot/tb_pocket_boot.sv (same
// core-level port map, fake APF host bridge on negedge clk_74a, 74.25 MHz
// clocks, framebuffer capture on video_pclk). DUT swapped to versus_core_top
// (drop-in port map, proven at the apf_top boundary); SRAM pins go to
// sram_model_2016 instead of being tied off.
//
// Gates (all external-pin observable; no hierarchical refs into the DUT):
//   G1  startup self-test completes: Versus status word (bridge 0x01F02000,
//       bit0=clear_done bit1=fail) shows clear_done=1, fail=0, within budget.
//   G2  Reset Exit (cmd 0x0011) releases the machines: SRAM write activity
//       (we_n edges) above threshold in a window after the write.
//   G3  raster alive: video_vs edges accumulate (frame sync running).
//   G4  video structure report: per-frame white-pixel count + horizontal
//       transition count (noise vs structured screen discriminator).
//   G5  icb command readback dump (observation, not a gate).
// Verdict: PASS/FAIL lines + TB_VERSUS_TOP_BOOT PASS/FAIL.
// =============================================================================
`timescale 1ns/1ps

module tb_versus_top_boot;

    // ------------------------------------------------------------------
    // clocks (13.468 ns = 74.25 MHz, 1ns timescale; initial-forever style)
    // ------------------------------------------------------------------
    reg clk_74a = 1'b0;
    reg clk_74b = 1'b0;
    initial forever #6.734 clk_74a = ~clk_74a;
    initial forever #6.734 clk_74b = ~clk_74b;

    // ------------------------------------------------------------------
    // host bridge (TB-driven; icb consumes on clk_74a)
    // ------------------------------------------------------------------
    reg         bridge_wr   = 1'b0;
    reg         bridge_rd   = 1'b0;
    reg  [31:0] bridge_addr = 32'd0;
    reg  [31:0] bridge_wr_data = 32'd0;
    wire [31:0] bridge_rd_data;

    // ------------------------------------------------------------------
    // platform ties / observation nets
    // ------------------------------------------------------------------
    wire [7:0]  tie8  = 8'hFF;
    wire [3:0]  tie4w = 4'hF;
    wire        tie1  = 1'b1;
    wire [15:0] tie16 = 16'hFFFF;

    // SRAM chip pins <-> behavioral model
    wire [16:0] sram_a;
    wire [15:0] sram_dq_bus;
    wire        sram_oe_n, sram_we_n, sram_ub_n, sram_lb_n;

    // SDRAM pins <-> behavioral model (VERSUS_WOZ: sdram_storage drives
    // these pads; the storage path needs a real chip model to initialize)
    wire [12:0] tb_dram_a;
    wire [1:0]  tb_dram_ba;
    wire [15:0] tb_dram_dq;
    wire [1:0]  tb_dram_dqm;
    wire        tb_dram_clk, tb_dram_cke;
    wire        tb_dram_ras_n, tb_dram_cas_n, tb_dram_we_n;

    // video adapter outputs
    wire [23:0] video_rgb;
    wire        video_pclk, video_pclk90;
    wire        video_de, video_vs, video_hs, video_skip;

    // controllers (L = cont1_key[8], R = cont1_key[9] in the core)
    reg  [31:0] pad_key = 32'd0;
    reg  [31:0] pad_joy = 32'd0;

    // ------------------------------------------------------------------
    // DUT: the Versus dual-machine top (drop-in for stream_video_core_top)
    // ------------------------------------------------------------------
    versus_core_top dut (
        .clk_74a(clk_74a),
        .clk_74b(clk_74b),

        // cartridge / port (unused)
        .cart_tran_bank2(tie8),   .cart_tran_bank2_dir(),
        .cart_tran_bank3(tie8),   .cart_tran_bank3_dir(),
        .cart_tran_bank1(tie8),   .cart_tran_bank1_dir(),
        .cart_tran_bank0(tie4w),  .cart_tran_bank0_dir(),
        .cart_tran_pin30(tie1),   .cart_tran_pin30_dir(),
        .cart_pin30_pwroff_reset(),
        .cart_tran_pin31(tie1),   .cart_tran_pin31_dir(),
        .port_ir_rx(tie1),        .port_ir_tx(),
        .port_ir_rx_disable(),
        .port_tran_si(tie1),      .port_tran_si_dir(),
        .port_tran_so(tie1),      .port_tran_so_dir(),
        .port_tran_sck(tie1),     .port_tran_sck_dir(),
        .port_tran_sd(tie1),      .port_tran_sd_dir(),

        // CRAAM (unused)
        .cram0_a(), .cram0_dq(tie16), .cram0_wait(1'b0),
        .cram0_clk(), .cram0_adv_n(), .cram0_cre(),
        .cram0_ce0_n(), .cram0_ce1_n(), .cram0_oe_n(),
        .cram0_we_n(), .cram0_ub_n(), .cram0_lb_n(),
        .cram1_a(), .cram1_dq(tie16), .cram1_wait(1'b0),
        .cram1_clk(), .cram1_adv_n(), .cram1_cre(),
        .cram1_ce0_n(), .cram1_ce1_n(), .cram1_oe_n(),
        .cram1_we_n(), .cram1_ub_n(), .cram1_lb_n(),

        // SDRAM (idle in the default build; VERSUS_WOZ -> tb_dram_model)
        .dram_a(tb_dram_a), .dram_ba(tb_dram_ba), .dram_dq(tb_dram_dq),
        .dram_dqm(tb_dram_dqm), .dram_clk(tb_dram_clk), .dram_cke(tb_dram_cke),
        .dram_ras_n(tb_dram_ras_n), .dram_cas_n(tb_dram_cas_n), .dram_we_n(tb_dram_we_n),

        // SRAM: the shared 256 KiB chip under test
        .sram_a(sram_a), .sram_dq(sram_dq_bus), .sram_oe_n(sram_oe_n),
        .sram_we_n(sram_we_n), .sram_ub_n(sram_ub_n), .sram_lb_n(sram_lb_n),

        // misc physical
        .vblank(tie1), .dbg_tx(), .dbg_rx(tie1),
        .user1(), .user2(tie1),
        .aux_sda(tie1), .aux_scl(), .vpll_feed(),

        // video
        .video_rgb(video_rgb),
        .video_rgb_clock(video_pclk),
        .video_rgb_clock_90(video_pclk90),
        .video_de(video_de),
        .video_skip(video_skip),
        .video_vs(video_vs),
        .video_hs(video_hs),

        // audio
        .audio_mclk(), .audio_adc(tie1), .audio_dac(), .audio_lrck(),

        // host bridge
        .bridge_endian_little(),
        .bridge_addr(bridge_addr),
        .bridge_rd(bridge_rd),
        .bridge_rd_data(bridge_rd_data),
        .bridge_wr(bridge_wr),
        .bridge_wr_data(bridge_wr_data),

        // controllers
        .cont1_key(pad_key), .cont2_key(32'd0), .cont3_key(32'd0), .cont4_key(32'd0),
        .cont1_joy(pad_joy), .cont2_joy(32'd0), .cont3_joy(32'd0), .cont4_joy(32'd0),
        .cont1_trig(16'd0), .cont2_trig(16'd0), .cont3_trig(16'd0), .cont4_trig(16'd0)
    );

    // ------------------------------------------------------------------
    // behavioral SRAM model (same as the 4B/4B.1 harnesses)
    // ------------------------------------------------------------------
    sram_model_2016 sram_model (
        .a(sram_a), .dq(sram_dq_bus),
        .oe_n(sram_oe_n), .we_n(sram_we_n),
        .ub_n(sram_ub_n), .lb_n(sram_lb_n)
    );

`ifdef VERSUS_WOZ
    // ------------------------------------------------------------------
    // SDRAM chip model for the WOZ storage path (VERSUS_WOZ builds only).
    // por_done tied high (power-on settle elapsed; no fault injection in
    // this harness). The fake APF host does NOT stream a disk.woz image,
    // so the mount never fires - this run proves the stack builds, the
    // storage path initializes and machine A boots WITH the slot-6
    // controller present but unmounted.
    // ------------------------------------------------------------------
    tb_dram_model tb_dram (
        .clk(tb_dram_clk), .cke(tb_dram_cke), .ras(tb_dram_ras_n),
        .cas(tb_dram_cas_n), .we(tb_dram_we_n), .por_done(1'b1),
        .ba(tb_dram_ba), .a(tb_dram_a), .dq(tb_dram_dq), .dqm(tb_dram_dqm),
        .fault_halt(1'b0), .trace_req(1'b0)
    );
`endif

    // ------------------------------------------------------------------
    // framebuffer capture + per-frame structure metrics (pocket_boot pattern,
    // trimmed): white-pixel count and horizontal transitions per frame.
    // Noise screen ~50% white + high transition rate; structured/blank screen
    // is low on both.
    // ------------------------------------------------------------------
    localparam FBW = 720;
    localparam FBH = 256;
    reg [23:0] fb [0:FBW*FBH-1];
    reg [10:0] fc_x, fc_y;
    reg        de_r;
    reg [23:0] px_r;
    integer    white_cnt, trans_cnt, frame_white, frame_trans;
    integer    frame_cnt = 0;
    integer    reported_frames = 0;

    always @(posedge video_pclk) begin
        if (video_de) begin
            if (fc_x < FBW && fc_y < FBH) begin
                fb[fc_y*FBW + fc_x] <= video_rgb;
                white_cnt  = white_cnt  + (video_rgb == 24'hFFFFFF ? 1 : 0);
                trans_cnt  = trans_cnt  + (de_r && (video_rgb != px_r) ? 1 : 0);
            end
            fc_x <= fc_x + 1'b1;
        end
        if (de_r && !video_de) begin
            fc_x <= 11'd0;
            fc_y <= fc_y + 1'b1;
        end
        de_r <= video_de;
        px_r <= video_rgb;
        if (video_vs) begin
            frame_cnt = frame_cnt + 1;
            if (reported_frames < 6) begin
                reported_frames = reported_frames + 1;
                $display("FRAME %0d: white=%0d trans=%0d t_ms=%0.3f",
                         frame_cnt, white_cnt, trans_cnt, $time/1e6);
            end else if ((frame_cnt % 20) == 10) begin
                // text-era progression (2026-12-17): hardware garble was
                // captured seconds after boot; sim must reach that era too
                $display("FRAME %0d: white=%0d trans=%0d t_ms=%0.3f",
                         frame_cnt, white_cnt, trans_cnt, $time/1e6);
            end
            frame_white  = white_cnt;
            frame_trans  = trans_cnt;
            white_cnt = 0;
            trans_cnt = 0;
            fc_x <= 11'd0;
            fc_y <= 11'd0;
        end
    end

    // ------------------------------------------------------------------
    // external liveness monitors
    // ------------------------------------------------------------------
    integer sram_wr_edges = 0;
    integer vs_edges      = 0;
    always @(negedge sram_we_n) sram_wr_edges = sram_wr_edges + 1;
    always @(posedge video_vs)  vs_edges      = vs_edges + 1;

    // ---- DELTA off-by-one measurement (expert verdict 2026-12-18): tap3 vs
    // tap4 of the A-delay pipeline against machine B's HBL/VBL over complete
    // frames, primed after the first frame. The correct tap shows zero
    // mismatches; the off-by-one tap shows ~2 mismatches per line edge.
    integer d3h = 0, d4h = 0, d3v = 0, d4v = 0;
    integer dprimed = 0;
    always @(posedge dut.clk_core_14318) begin
        if (dprimed) begin
            if (dut.a_dly_h[3] !== dut.b_hbl) d3h = d3h + 1;
            if (dut.a_dly_h[4] !== dut.b_hbl) d4h = d4h + 1;
            if (dut.a_dly_b[3] !== dut.b_vbl) d3v = d3v + 1;
            if (dut.a_dly_b[4] !== dut.b_vbl) d4v = d4v + 1;
        end
    end
    // per-machine write-request activity (BOTH machines monitored, expert
    // verdict 2026-12-18): self-test B (GAMEPORT 06) writes constantly, so
    // actB separates the machines without touching the video path.
    integer actA = 0, actB = 0;
    always @(negedge dut.clk_core_14318) begin
        if (dut.a_we) actA = actA + 1;
        if (dut.b_we) actB = actB + 1;
    end

`ifdef VERSUS_WOZ
    // WOZ engine activity counters (mounted-image proof): disk-engine read
    // requests (rising edges of the level request) and bytes the transport
    // streams to the controller (one per wr&&ack cycle).
    integer woz_sd_rd_n = 0, woz_bytes_n = 0;
    reg     woz_sd_rd_d = 1'b0;
    always @(negedge dut.clk_core_14318) begin
        woz_sd_rd_d <= dut.woz_sd_rd;
        if (dut.woz_sd_rd && !woz_sd_rd_d) woz_sd_rd_n = woz_sd_rd_n + 1;
        if (dut.woz_sd_buff_wr && dut.woz_sd_ack) woz_bytes_n = woz_bytes_n + 1;
    end
`endif

`ifdef VERSUS_DUALPLAY
    // ===================================================================
    // Phase 1c dual-play observation (expert verdict 2026-12-21, brief
    // BRIEF_EXPERT_REVIEW_VERSUS_PHASE1C_SIMGATES_2026-12-21). All taps are
    // module-level versus_core_top wires/regs (DUALPLAY block) or transport
    // engine-side ports; sampled on negedge clk_core_14318 like the existing
    // counters to avoid the posedge DUT-update race.
    // ===================================================================

    // ---- B engine activity (mirror of A's woz_sd_rd_n / woz_bytes_n) ----
    integer woz_sd_rd_b_n = 0, woz_bytes_b_n = 0;
    reg     woz_sd_rd_b_d = 1'b0;
    always @(negedge dut.clk_core_14318) begin
        woz_sd_rd_b_d <= dut.woz_sd_rd_b;
        if (dut.woz_sd_rd_b && !woz_sd_rd_b_d) woz_sd_rd_b_n = woz_sd_rd_b_n + 1;
        if (dut.woz_sd_buff_wr_b && dut.woz_sd_ack_b) woz_bytes_b_n = woz_bytes_b_n + 1;
    end

    // ---- CPU-progress counters (expert G4/G5 "CPU progress" metric). The
    //      machine can sit in a READ-ONLY wait loop (VBL / keyboard / disk-
    //      status poll) that never asserts ram_we, so actA/actB (RAM writes)
    //      read 0 even while the CPU executes - the 2026-12-21 DP run hit
    //      exactly this (cpu_late TR lines: a_cpu_addr advancing through
    //      $fcab..$fcae/$60fe with rwe=0 throughout). a_cpu_addr/b_cpu_addr
    //      are the CPU address outputs ([15:0], versus_core_top.v:797/806):
    //      they change on every bus cycle while the CPU runs and FREEZE when
    //      STALL parks the core (the 6502 holds on ce && !stall, wdc65c02:639
    //      / nmos6502:740), so change-counting them gives a sequence-aware
    //      forward / parked-flat / resumed proof that is not blind to
    //      read-only execution. Sampled on negedge clk_core like actA/actB.
    integer progA = 0, progB = 0;
    reg [15:0] progA_d = 16'hxxxx, progB_d = 16'hxxxx;
    reg progA_v = 1'b0, progB_v = 1'b0;
    always @(negedge dut.clk_core_14318) begin
        if (progA_v && (dut.a_cpu_addr !== progA_d)) progA = progA + 1;
        progA_d = dut.a_cpu_addr;
        progA_v = 1'b1;
        if (progB_v && (dut.b_cpu_addr !== progB_d)) progB = progB + 1;
        progB_d = dut.b_cpu_addr;
        progB_v = 1'b1;
    end

    // ---- G1: hold-FSM fall-edge sampler. Expert correction: st_a_r/st_b_r
    //      fall TOGETHER, one clk_core_14318 clock AFTER holding falls (NOT on
    //      holding's own edge; versus_core_top.v:1764 holding<=0 at edge E,
    //      :1767-1768 st<=0 at edge E+1). Capture the first (cold-boot) fall.
    integer dp_edge = 0;
    integer dp_hfall = -1, dp_safall = -1, dp_sbfall = -1;
    reg dp_hold_p = 1'b0, dp_star_p = 1'b0, dp_stbr_p = 1'b0;
    always @(negedge dut.clk_core_14318) begin
        dp_edge = dp_edge + 1;
        if (dp_hold_p && !dut.holding && dp_hfall < 0) dp_hfall = dp_edge;
        if (dp_star_p && !dut.st_a_r  && dp_safall < 0) dp_safall = dp_edge;
        if (dp_stbr_p && !dut.st_b_r  && dp_sbfall < 0) dp_sbfall = dp_edge;
        dp_hold_p = dut.holding;
        dp_star_p = dut.st_a_r;
        dp_stbr_p = dut.st_b_r;
    end

    // ---- G1-c1: PHASE_ZERO toggles while reset is asserted (timing gen runs
    //      on machine_ce, apple2.v:620-654) - confirm in sim per expert.
    integer dp_pz_a_reset = 0, dp_pz_b_reset = 0;
    reg dp_pz_a_p = 1'b0, dp_pz_b_p = 1'b0;
    always @(negedge dut.clk_core_14318) begin
        if (dp_pz_a_p !== dut.a_pz && dut.machine_reset_a) dp_pz_a_reset = dp_pz_a_reset + 1;
        if (dp_pz_b_p !== dut.b_pz && dut.machine_reset_b) dp_pz_b_reset = dp_pz_b_reset + 1;
        dp_pz_a_p = dut.a_pz;
        dp_pz_b_p = dut.b_pz;
    end

    // ---- G2 data scoreboard: per-engine byte capture at the transport
    //      engine-side port (sd_buff_wr = S_DATA strobe, one byte/cycle,
    //      addr 0..511 monotonic; sdram_woz_transport.v:81-88). Latch the
    //      request LBA on wtr_*_req rising; mark a sector FULL when the 512-bit
    //      addr mask is complete; keep the FIRST full block (lba+buf) per
    //      engine. A full-block mask (not a byte count) is the expert's fix for
    //      "sector_done can fire on abort" (transport.v:116-121,147-157).
    //      Cross-engine compare for a common LBA proves B serves the same
    //      fixture data as hardware-verified A: the fetcher maps LBA linearly
    //      (lba*512, sdram_sector_fetch.v:104) over the SAME stored image.
    reg [511:0] dp_a_mask = 512'd0, dp_b_mask = 512'd0;
    reg [7:0]   dp_a_buf [0:511];
    reg [7:0]   dp_b_buf [0:511];
    reg [15:0]  dp_a_lba = 16'd0,  dp_b_lba = 16'd0;
    reg         dp_a_req_p = 1'b0, dp_b_req_p = 1'b0;
    reg         dp_a_full = 0,     dp_b_full = 0;
    reg [15:0]  dp_a_full_lba = 16'hxxxx, dp_b_full_lba = 16'hxxxx;
    reg [7:0]   dp_a_full_buf [0:511];
    reg [7:0]   dp_b_full_buf [0:511];
    reg         dp_overlap = 0;
    reg [15:0]  dp_overlap_lba = 16'hxxxx;
    always @(negedge dut.clk_core_14318) begin
        // request-LBA latch (rising edge of the request level) + overlap detect
        if (dut.wtr_a_req && !dp_a_req_p) dp_a_lba = dut.wtr_a_lba;
        if (dut.wtr_b_req && !dp_b_req_p) dp_b_lba = dut.wtr_b_lba;
        dp_a_req_p = dut.wtr_a_req;
        dp_b_req_p = dut.wtr_b_req;
        if (dut.wtr_a_req && dut.wtr_b_req && (dut.wtr_a_lba == dut.wtr_b_lba)) begin
            dp_overlap = 1; dp_overlap_lba = dut.wtr_a_lba;
        end
        // A byte capture
        if (dut.woz_sd_buff_wr) begin
            dp_a_buf[dut.woz_sd_buff_addr[8:0]] = dut.woz_sd_buff_dout;
            dp_a_mask[dut.woz_sd_buff_addr[8:0]] = 1'b1;
            if (&dp_a_mask && !dp_a_full) begin
                dp_a_full = 1; dp_a_full_lba = dp_a_lba; dp_a_full_buf = dp_a_buf;
            end
        end
        // B byte capture
        if (dut.woz_sd_buff_wr_b) begin
            dp_b_buf[dut.woz_sd_buff_addr_b[8:0]] = dut.woz_sd_buff_dout_b;
            dp_b_mask[dut.woz_sd_buff_addr_b[8:0]] = 1'b1;
            if (&dp_b_mask && !dp_b_full) begin
                dp_b_full = 1; dp_b_full_lba = dp_b_lba; dp_b_full_buf = dp_b_buf;
            end
        end
    end

    // ---- G4/G5 armed park sampler. The TB sets dp_arm=1 just before it
    //      triggers a reload (0082); this records, per machine: the new-load
    //      edge time, the FIRST eligible safe edge, and the STALL-rise time
    //      (park latency + "STALL latches on the first eligible safe edge"),
    //      and samples we / addr[15:12] / ram_we while parked (G5: the §3.1
    //      hammering guard - zero ram_we pulses while STALL is high).
    reg  dp_arm = 0;
    reg  dp_nl_seen = 0, dp_fsa_done = 0, dp_fsb_done = 0, dp_sra_done = 0, dp_srb_done = 0;
    time dp_t_newload = 0, dp_t_fsa = 0, dp_t_fsb = 0, dp_t_sra = 0, dp_t_srb = 0;
    integer dp_park_we_v = 0, dp_park_addr_v = 0, dp_park_ramwe_v = 0;
    integer dp_park_samples = 0;
    always @(negedge dut.clk_core_14318) begin
        if (dp_arm && dp_nl_seen) begin
            if (!dp_fsa_done && dut.safe_a) begin dp_t_fsa = $time; dp_fsa_done = 1; end
            if (!dp_fsb_done && dut.safe_b) begin dp_t_fsb = $time; dp_fsb_done = 1; end
            if (!dp_sra_done && dut.st_a_r)  begin dp_t_sra = $time; dp_sra_done = 1; end
            if (!dp_srb_done && dut.st_b_r)  begin dp_t_srb = $time; dp_srb_done = 1; end
            if (dut.st_a_r || dut.st_b_r) begin   // parked window
                dp_park_samples = dp_park_samples + 1;
                if (dut.a_cpu_we || dut.b_cpu_we) dp_park_we_v   = dp_park_we_v + 1;
                if ((dut.a_cpu_addr[15:12] == 4'hC) ||
                    (dut.b_cpu_addr[15:12] == 4'hC)) dp_park_addr_v = dp_park_addr_v + 1;
                if (dut.a_we || dut.b_we) dp_park_ramwe_v = dp_park_ramwe_v + 1;
            end
        end
        if (dp_arm && !dp_nl_seen && dut.stor_new_load_m) begin
            dp_t_newload = $time; dp_nl_seen = 1;
        end
    end
`endif

`ifdef VERSUS_SCORE
    // ---- Phase 2a integration sampler: count Match Reset pulses in the
    // machine domain (negedge dut.clk_core_14318 settled-value pattern,
    // same as the DP samplers above).
    integer sc_mr_cnt = 0;
    always @(negedge dut.clk_core_14318)
        if (dut.u_score_cfg.match_reset_m === 1'b1) sc_mr_cnt = sc_mr_cnt + 1;
`endif

    // ---- side-by-side rate study (2026-12-18): video_de cycles per output
    // line, reported every 10th frame; feeds the half-screen compression
    // design (buffer sizing / clk budget per line).
    integer de_per_line = 0;
    integer vs_count_rl = 0;
    always @(negedge dut.clk_core_14318) if (video_de) de_per_line = de_per_line + 1;
    always @(posedge video_vs) begin
        vs_count_rl = vs_count_rl + 1;
        if ((vs_count_rl % 5) == 0 && vs_count_rl > 5)
            $display("RATE: de_per_line=%0d t_ms=%0.3f", de_per_line, $time/1e6);
        de_per_line = 0;
        if (dprimed && (vs_count_rl % 5) == 0)
            $display("DELTA mm frame%0d: tap3 hbl=%0d vbl=%0d | tap4 hbl=%0d vbl=%0d",
                     vs_count_rl, d3h, d3v, d4h, d4v);
        d3h = 0; d4h = 0; d3v = 0; d4v = 0;
        dprimed = 1;
    end

    // ---- CPU-qualified monitor (expert review 2026-12-17): the Apple IIe
    // ROM reads $C062 at $C2BB; bit7 set => branch to the $C600 self-test
    // (STA ($02),Y RAM fill). Production GAMEPORT tie 8'h00 must show d7=0
    // on every $C062 read and zero visits to $C600-$C6FF; the retained
    // 8'h06 negative control (+negctl) must show the opposite.
    integer c062_n = 0, c062_d7_n = 0, c6xx_n = 0;
    always @(dut.machine_a.A) begin
        #5;   // let same-cycle data settle inside the machine cycle
        if (dut.machine_a.A == 16'hC062) begin
            c062_n = c062_n + 1;
            if (dut.machine_a.D_IN[7]) c062_d7_n = c062_d7_n + 1;
            if (c062_n <= 6)
                $display("C062READ t=%0t D=%02h d7=%b",
                         $time, dut.machine_a.D_IN, dut.machine_a.D_IN[7]);
        end
        if (dut.machine_a.A >= 16'hC600 && dut.machine_a.A <= 16'hC6FF) begin
            c6xx_n = c6xx_n + 1;
            if (c6xx_n <= 4)
                $display("C6XX-HIT t=%0t A=%04h D=%02h",
                         $time, dut.machine_a.A, dut.machine_a.D_IN);
        end
    end
    // negative control: assert Open+Closed Apple through the retained 8'h06
    initial begin
        if ($test$plusargs("negctl")) begin
            force dut.machine_a.GAMEPORT = 8'h06;
            force dut.machine_b.GAMEPORT = 8'h06;
            $display("NEGCTL: GAMEPORT forced to 8'h06 on both machines");
        end
    end

    // ---- chip-pin activity instrumentation (startup-window discriminator) ----
    // we_n negedges = write pulses reaching the chip; oe_n negedges = read
    // strobes; address changes = walking activity. If we_edges stays ~0 while
    // startup runs, the pin-master mux (sram_owner_wrapper) is not routing the
    // startup side to the chip; if we_edges grows but verify still fails, the
    // read data path (dq bus) is the suspect.
    integer we_startup = 0, oe_startup = 0, a_chg_startup = 0;
    integer we_total   = 0, oe_total   = 0;
    reg [16:0] a_prev;
    reg        a_init  = 1'b0;
    reg        in_startup = 1'b1;
    always @(negedge sram_we_n) begin
        we_total = we_total + 1;
        if (in_startup) we_startup = we_startup + 1;
    end
    always @(negedge sram_oe_n) begin
        oe_total = oe_total + 1;
        if (in_startup) oe_startup = oe_startup + 1;
    end
    always @(sram_a) begin
        if (a_init && (sram_a != a_prev)) begin
            if (in_startup) a_chg_startup = a_chg_startup + 1;
        end
        a_prev = sram_a;
        a_init = 1'b1;
    end

    // ---- first verify-read capture: what does the chip return, at what
    // address? (region-0 expected pattern = addr ^ 16'hA55A). The failure
    // happens at the FIRST verify read, so 8 samples identify the mismatch
    // class: zero (write never landed / chip not driving), wrong address
    // data (address mux), or correct data with a compare/timing issue.
    // ---- first write capture: address + bus data at WE# falling (the chip
    // latches dq at WE# rise, so the bus at this point is what the chip will
    // store). Expected: a=00000 bus=a55a, then 00001/a55b, ... If the bus is
    // Z or 0 here, the write never electrically landed.
    integer wr_idx = 0;
    // level-sensitive (fires on any change, checks level inside): robust
    // against the first-negedge detection artifact of edge-sensitive monitors
    always @(sram_we_n) begin
        if (!sram_we_n && wr_idx < 8) begin
            $display("WRL %0d t=%0t a=%05x bus=%04x lanes ub=%0b lb=%0b",
                     wr_idx, $time, sram_a, sram_dq_bus, sram_ub_n, sram_lb_n);
            wr_idx = wr_idx + 1;
        end
    end

    // watch for ZERO-data writes to word 0 (would identify whatever erases
    // the pattern if mem[0] is written early and zeroed later)
    integer zw_idx = 0;
    always @(sram_we_n) begin
        if (!sram_we_n && (sram_a == 17'd0) && (sram_dq_bus == 16'h0000) &&
            (zw_idx < 8)) begin
            $display("ZERO-WR0 t=%0t lanes ub=%0b lb=%0b", $time, sram_ub_n, sram_lb_n);
            zw_idx = zw_idx + 1;
        end
    end

    integer rd_idx = 0;
    always @(negedge sram_oe_n) begin
        if (rd_idx < 8) begin
            #20;
            $display("RD %0d t=%0t a=%05x bus=%04x exp=%04x",
                     rd_idx, $time, sram_a, sram_dq_bus,
                     (sram_a[16] ? (sram_a[15:0] ^ 16'h5AA5)
                                 : (sram_a[15:0] ^ 16'hA55A)));
            rd_idx = rd_idx + 1;
        end
    end

    // ------------------------------------------------------------------
    // host bridge transaction primitives (pocket_boot pattern: negedge 74a)
    // ------------------------------------------------------------------
    task automatic hb_wr(input [31:0] a, input [31:0] d);
        begin
            @(negedge clk_74a);
            bridge_wr      = 1'b1;
            bridge_addr    = a;
            bridge_wr_data = d;
            @(negedge clk_74a);
            bridge_wr      = 1'b0;
            @(negedge clk_74a);
        end
    endtask

    task automatic hb_rd(input [31:0] a, output [31:0] d);
        begin
            @(negedge clk_74a);
            bridge_rd   = 1'b1;
            bridge_addr = a;
            @(negedge clk_74a);
            bridge_rd   = 1'b0;
            @(posedge clk_74a);
            d = bridge_rd_data;
        end
    endtask

`ifdef VERSUS_WOZ
    // ------------------------------------------------------------------
    // DOS 3.3 System Master fixture: 234,496 B = the card's disk.woz
    // (crc32=74ea1324; hex generated byte-per-line from the apple2e-pocket
    // sd_root Assets copy - see PLAN_VERSUS_WOZ_COLOR_2026-12-19.md).
    // ------------------------------------------------------------------
    reg [7:0] woz_img [0:234495];
    initial $readmemh("tb/golden/dosmaster_full.hex", woz_img);
`endif

    // ------------------------------------------------------------------
    // main sequence
    // ------------------------------------------------------------------
    reg  [31:0] sw;      // Versus status word readback
    reg  [31:0] cmd0;    // icb command-register readback (observation)
    integer     polls;
    integer     wr_base, vs_base;
    integer     fails = 0;
    time        t_clear_done;

    initial begin
        // power-on settle (POR counters + PLL lock + startup start)
        repeat (400) @(posedge clk_74a);   // ~5.4 ms

        // ---- G1: startup self-test completes (clear_done, !fail) ----
        polls = 0;
        t_clear_done = 0;
        while (polls < 3000) begin           // 3000 polls x ~100 us = 300 ms cap
            hb_rd(32'h01F02000, sw);
            if ((polls % 50) == 0) begin
                $display("PIN t_ms=%0.3f we=%0d oe=%0d achg=%0d (sw=%08x)",
                         $time/1e6, we_startup, oe_startup, a_chg_startup, sw);
            end
            if (sw[0]) begin t_clear_done = $time; in_startup = 1'b0; break; end
            if (sw[1]) begin t_clear_done = $time; in_startup = 1'b0; break; end   // fail: stop polling
            polls = polls + 1;
            #100_000;
        end
        if (t_clear_done == 0) begin
            $display("G1 FAIL: clear_done never asserted (status word stuck at %08x)", sw);
            fails = fails + 1;
        end else if (sw[1]) begin
            $display("G1 FAIL: startup self-test FAILED (fail=1) at t_ms=%0.3f", $time/1e6);
            fails = fails + 1;
        end else begin
            $display("G1 PASS: clear_done=1 fail=0 at t_ms=%0.3f (polls=%0d)",
                     $time/1e6, polls);
        end

        // ---- G5 (observation): icb command register readback ----
        hb_rd(32'hF8000000, cmd0);
        $display("OBS: icb cmd0 readback = %08x", cmd0);

`ifdef VERSUS_WOZ
        // ---- WOZ image load (VERSUS_WOZ): stream the DOS 3.3 master through
        // the REAL host protocol (icb parameter regs -> 0082 -> 64MiB window
        // words -> 008F) BEFORE Reset Exit, mirroring the firmware boot flow:
        // machine A then cold-boots with the image already mounted. Pacing is
        // set BELOW the measured store-drain rate (~6.0 MHz = 22.2 ctrl-cyc/word
        // at 133.12 MHz, +wozdiag 2026-12-20): 18 clk_74a periods/word ~= 4.1 MHz
        // keeps the 512-deep no-backpressure FIFO from filling. (The old ~8-period
        // pace matches tb_woz_machine, which passes 2048-word bursts but overflows
        // a 58,624-word burst - long bursts expose the drain margin.) Skipped under
        // +kbdtest: both sections drive the single bridge port and streaming
        // bursts would corrupt the config-write timing.
        if (!$test$plusargs("kbdtest")) begin : woz_load_blk
            integer w;
            integer g1i;
            polls = 0;
            while (!dut.stor_init_done && polls < 3000) begin
                polls = polls + 1;
                #100_000;
            end
            if (!dut.stor_init_done) begin
                $display("WOZGATE FAIL: stor_init_done never asserted (SDRAM storage path dead?)");
                fails = fails + 1;
            end else begin
                $display("WOZLOAD: stor_init_done at t_ms=%0.3f (polls=%0d)", $time/1e6, polls);
                hb_wr(32'hF8000020, 32'd1);              // host_20 = slot id 1 ("woz")
                hb_wr(32'hF8000024, 32'd234496);         // host_24 = file size
                hb_wr(32'hF8000000, {16'h434D, 16'h0082});  // data slot request write
                repeat (50) @(posedge clk_74a);          // icb command processing
                for (w = 0; w < 58624; w = w + 1) begin
                    hb_wr(w*4, {woz_img[4*w], woz_img[4*w+1],
                                woz_img[4*w+2], woz_img[4*w+3]});
                    repeat (16) @(posedge clk_74a);     // 18 cyc/word ~= 4.1 MHz < 6.0 MHz drain
                end
                repeat (20) @(posedge clk_74a);          // last FIFO entry drains
                hb_wr(32'hF8000000, {16'h434D, 16'h008F});  // all complete
                // wait for the coordinator result (machine domain)
                // verify = serialized readback of all 58,624 words (machine domain);
                // the old 500k-poll (6.7 ms) cap predates the full-size image. The
                // loop exits early on res_valid, so the larger cap is free when fast.
                polls = 0;
                while (!dut.stor_res_valid_m && polls < 20_000_000) begin
                    @(posedge clk_74a);
                    polls = polls + 1;
                end
                if (!dut.stor_res_valid_m) begin
                    $display("WOZGATE FAIL: res_valid timeout after 008F");
                    fails = fails + 1;
                end else if (dut.stor_res_code_m !== 2'd0) begin
                    $display("WOZGATE FAIL: res_code=%0d (want 0=OK) fail=%0d at t_ms=%0.3f",
                             dut.stor_res_code_m, dut.stor_res_fail_m, $time/1e6);
                    fails = fails + 1;
                end else begin
                    $display("WOZLOAD: res OK nbytes=%0d at t_ms=%0.3f",
                             dut.stor_res_nbytes_m, $time/1e6);
                    repeat (20) @(posedge clk_74a);     // mount_ctl asserts
                    if (dut.mc_img_mounted !== 1'b1) begin
                        $display("WOZGATE FAIL: mc_img_mounted low (state=%0d)", dut.mc_state);
                        fails = fails + 1;
                    end else if (dut.mc_img_size !== 64'd234496) begin
                        $display("WOZGATE FAIL: img_size=%0d (want 234496)", dut.mc_img_size);
                        fails = fails + 1;
                    end else begin
                        $display("WOZGATE PASS: mounted img_size=%0d state=%0d at t_ms=%0.3f",
                                 dut.mc_img_size, dut.mc_state, $time/1e6);
                    end
`ifdef VERSUS_DUALPLAY
                    // ---- G1: mount-gated dual release (expert D1 option a +
                    //      corrections). Both STALLs must fall TOGETHER, one
                    //      clk_core_14318 clock AFTER holding falls (holding's
                    //      own edge is NOT the STALL edge). G1-c1: PHASE_ZERO
                    //      toggled during the reset-held window (timing gen
                    //      runs on machine_ce, apple2.v:620-654) - confirm in
                    //      sim that safe_a/b could therefore assert STALL.
                    // Observation-window guard: the mount-rise -> holding-fall
                    // -> st-fall chain spans 3 clk_core_14318 edges (~210 ns) but
                    // clk_74a is ~5.2x faster (13.468 ns vs ~69.8 ns), so the
                    // 20-clk_74a mount settle above can end BEFORE the negedge
                    // sampler records the falls. Poll (bounded) for the first
                    // cold-boot fall instead of reading once; if it never lands,
                    // the dp_hfall<0 check below fails with a clear message.
                    g1i = 0;
                    while ((dp_hfall < 0 || dp_safall < 0 || dp_sbfall < 0) && g1i < 400) begin
                        @(posedge clk_74a); g1i = g1i + 1;
                    end
                    $display("DPG1: hfall=%0d safall=%0d sbfall=%0d pz_a_reset=%0d pz_b_reset=%0d",
                             dp_hfall, dp_safall, dp_sbfall, dp_pz_a_reset, dp_pz_b_reset);
                    if (dp_hfall < 0 || dp_safall < 0 || dp_sbfall < 0) begin
                        $display("DPG1 FAIL: hold-FSM fall not observed (hfall=%0d safall=%0d sbfall=%0d)",
                                 dp_hfall, dp_safall, dp_sbfall);
                        fails = fails + 1;
                    end else if (dp_safall != dp_sbfall) begin
                        $display("DPG1 FAIL: STALLs fell apart (safall=%0d sbfall=%0d) - not simultaneous",
                                 dp_safall, dp_sbfall);
                        fails = fails + 1;
                    end else if (dp_safall != dp_hfall + 1) begin
                        $display("DPG1 FAIL: STALL fell at %0d, holding at %0d (want safall==sbfall==hfall+1)",
                                 dp_safall, dp_hfall);
                        fails = fails + 1;
                    end else begin
                        $display("DPG1 PASS: dual release simultaneous (safall==sbfall==hfall+1==%0d)",
                                 dp_safall);
                    end
                    if (dp_pz_a_reset < 1 || dp_pz_b_reset < 1) begin
                        $display("DPG1 FAIL: PHASE_ZERO never toggled during reset (a=%0d b=%0d) - G1-c1 unconfirmed",
                                 dp_pz_a_reset, dp_pz_b_reset);
                        fails = fails + 1;
                    end else begin
                        $display("DPG1 PASS: PHASE_ZERO toggled during reset-held window (a=%0d b=%0d edges)",
                                 dp_pz_a_reset, dp_pz_b_reset);
                    end
`endif
                end
            end
            // +wozdiag: WOZ-load root-cause probe (diagnostic only). Reports the
            // store FIFO high-water + received/committed word counts and exits
            // early, so a diagnosis run ends in minutes (the load resolves ~90ms
            // into the 1s sim) instead of the full ~46min gate sweep. Normal runs
            // (no +wozdiag) are unaffected.
            if ($test$plusargs("wozdiag")) begin
                $display("WOZDIAG hw=%0d recv=%0d comm=%0d ovf=%b rc=%0d rf=%0d t_ms=%0.3f",
                         dut.stor.fifo_high_water, dut.stor.words_received_i,
                         dut.stor.words_committed_i, dut.stor.fifo_overflow,
                         dut.stor_res_code_m, dut.stor_res_fail_m, $time/1e6);
                $finish;
            end
        end else begin
            $display("WOZ: load skipped (+kbdtest run - bridge contention)");
        end
`endif

        // ---- G2: Reset Exit releases the machines ----
        wr_base = sram_wr_edges;
        vs_base = vs_edges;
        hb_wr(32'hF8000000, {16'h434D, 16'h0011});   // cmd 0x0011 = Reset Exit
        repeat (150_000) @(posedge clk_74a);          // ~2 ms settle
        // ---- CPU bus visibility, early (post-Reset-Exit): sane fetches
        // increment the address bus inside ROM; random jumps = runaway.
        begin : cpu_early_blk
            integer i;
            for (i = 0; i < 40; i = i + 1) begin
                @(negedge clk_74a);
                $display("CPU-E t=%0t A=%04h N65A=%04h N65CA=%04h rom_a=%04h rom_o=%02h D=%02h rwe=%b s_a=%04h s_we=%b s_di=%02h",
                         $time, dut.machine_a.A, dut.machine_a.N6502_A,
                         dut.machine_a.N65C02_A, dut.machine_a.rom_addr,
                         dut.machine_a.rom_out, dut.machine_a.D_IN,
                         dut.machine_a.ram_we, dut.a_addr, dut.a_we, dut.a_di);
            end
        end
        // ---- trace-only exit (expert review 2026-12-17): the CPU-qualified
        // proof run stops after ~4 ms of machine run, before the gates.
        // ---- L/R switch exercise (+switchtest, expert verdict 2026-12-18):
        // machine B forced to the ROM self-test (GAMEPORT 06) so the machines
        // are distinguishable (actB separates them); drive SHORT and LONG
        // shoulder presses and watch displayed_player. Both machines' write
        // activity is monitored. Short presses that miss the blanking window
        // are lost with the level-sampled select - the pending-selection
        // register (RTL) must make them survive.
        if ($test$plusargs("switchtest")) begin
            force dut.machine_b.GAMEPORT = 8'h06;
            repeat (500_000) @(posedge clk_74a);     // ~6.7 ms settle
            $display("SW base:   dp=%0b actA=%0d actB=%0d",
                     dut.displayed_player, actA, actB);
            pad_key = 32'h0000_0200;  #5_000;        // SHORT R (5 us)
            pad_key = 32'd0;
            repeat (500_000) @(posedge clk_74a);
            $display("SW shortR: dp=%0b actA=%0d actB=%0d (expect dp=1)",
                     dut.displayed_player, actA, actB);
            pad_key = 32'h0000_0200;  #2_000_000;    // LONG R (2 ms)
            pad_key = 32'd0;
            repeat (500_000) @(posedge clk_74a);
            $display("SW longR:  dp=%0b actA=%0d actB=%0d (expect dp=1)",
                     dut.displayed_player, actA, actB);
            pad_key = 32'h0000_0100;  #2_000_000;    // LONG L (2 ms)
            pad_key = 32'd0;
            repeat (500_000) @(posedge clk_74a);
            $display("SW longL:  dp=%0b actA=%0d actB=%0d (expect dp=0)",
                     dut.displayed_player, actA, actB);
            pad_key = 32'h0000_0100;  #5_000;        // SHORT L (5 us)
            pad_key = 32'd0;
            repeat (500_000) @(posedge clk_74a);
            $display("SW shortL: dp=%0b actA=%0d actB=%0d (expect dp=0)",
                     dut.displayed_player, actA, actB);
            release dut.machine_b.GAMEPORT;
        end
        if ($test$plusargs("trace_only")) begin
            repeat (25_000_000) @ (posedge clk_74a);  // ~337 ms
            // expert §6E: the main test must not terminate before keyboard
            // verification completes - the kbdtest block runs concurrently
            // and can outlast the trace window.
            if ($test$plusargs("kbdtest")) wait (kbdtest_done);
            $display("C062MON: reads=%0d d7set=%0d c6xx_visits=%0d",
                     c062_n, c062_d7_n, c6xx_n);
            $display("TB_TRACE_ONLY DONE");
            // verdict marker (expert §7: the runner requires it; the old
            // trace-only path exited without printing it)
            if (fails == 0) $display("TB_VERSUS_TOP_BOOT PASS");
            else            $display("TB_VERSUS_TOP_BOOT FAIL (%0d gates)", fails);
            $finish;
        end
        // liveness window: 20 ms of SRAM write activity + frame syncs
        repeat (1_500_000) @(posedge clk_74a);        // ~20 ms
        if ((sram_wr_edges - wr_base) > 100)
            $display("G2 PASS: SRAM write activity after Reset Exit = %0d edges",
                     sram_wr_edges - wr_base);
        else begin
            $display("G2 FAIL: SRAM write activity after Reset Exit = %0d (machines not running?)",
                     sram_wr_edges - wr_base);
            fails = fails + 1;
        end
        if ((vs_edges - vs_base) > 0)
            $display("G3 PASS: video frame syncs during liveness window = %0d",
                     vs_edges - vs_base);
        else begin
            $display("G3 FAIL: no video frame syncs after Reset Exit");
            fails = fails + 1;
        end

        // ---- G4: structure report (informational discriminator) ----
        repeat (3_000_000) @(posedge clk_74a);   // ~40 ms: several frames
        $display("G4 REPORT: frames_captured=%0d last_frame white=%0d trans=%0d",
                 frame_cnt, frame_white, frame_trans);

        // ---- text era (2026-12-17): run ~1.2 s past G4 so the machines
        // boot to screen text, then report + dump the final framebuffer to
        // PPM for visual inspection. Hardware garble screenshots were taken
        // seconds after boot; the sim previously never reached that era.
        $display("TEXTERA: running ~1200 ms more...");
        repeat (90_000_000) @(posedge clk_74a);
        @(posedge video_vs);
        #1000;
        $display("TEXTERA: frames=%0d last_frame white=%0d trans=%0d",
                 frame_cnt, frame_white, frame_trans);
        begin : dump_blk
            integer fdp, fx, fy;
            fdp = $fopen("results_tb_versus_top_boot/final_frame.ppm", "wb");
            $fwrite(fdp, "P6\n%0d %0d\n255\n", FBW, FBH);
            for (fy = 0; fy < FBH; fy = fy + 1)
                for (fx = 0; fx < FBW; fx = fx + 1) begin
                    $fwrite(fdp, "%c%c%c", fb[fy*FBW+fx][23:16],
                            fb[fy*FBW+fx][15:8], fb[fy*FBW+fx][7:0]);
                end
            $fclose(fdp);
            $display("TEXTERA: dumped results_tb_versus_top_boot/final_frame.ppm");
        end
        // ---- data-path trace, text era: machine request -> chip pins ->
        // chip contents (peek) -> scheduler return -> CPU data, over ~5 PHI0
        // periods. Pinpoints where corruption enters: a_addr vs sram_a
        // (address mapping), dq vs peek (chip truth), a_di vs dq (scheduler),
        // D vs a_di (machine-side mux).
        begin : cpu_late_blk
            integer i;
            for (i = 0; i < 300; i = i + 1) begin
                @(negedge clk_74a);
                $display("TR t=%0t A=%04h rwe=%b | s_a=%05h oe=%b dq=%04x pk=%04x ga=%b gb=%b | sa=%04h swe=%b ado=%04x",
                         $time, dut.machine_a.A, dut.machine_a.ram_we,
                         sram_a, sram_oe_n, sram_dq_bus, sram_model.peek(sram_a),
                         dut.u_sched.rd_grant_a, dut.u_sched.rd_grant_b,
                         dut.a_addr, dut.a_we, dut.sched_a_do);
            end
        end
        // ---- text-era SRAM contents: sane text in RAM => video-path bug;
        // garbage in RAM => machine/memory-path bug. A-vs-B compare rules out
        // player-bit/scheduler aliasing.
        begin : peek_blk
            integer pi;
            $display("SRAM-TEXTERA: text page (A vs B) and far region:");
            // CORRECTED 2026-12-17 (expert review): physical SRAM words hold
            // main+aux bytes at the SAME Apple II address, so byte $0400 =
            // word 1024 (the earlier 512-based peeks sampled $0200).
            for (pi = 1024; pi < 1064; pi = pi + 4)
                $display("  peek[%0d]=%04x peekB=%04x", pi,
                         sram_model.peek(pi), sram_model.peek(pi + 65536));
            for (pi = 1216; pi < 1228; pi = pi + 4)
                $display("  peek[%0d]=%04x", pi, sram_model.peek(pi));
            for (pi = 0; pi < 8; pi = pi + 1)
                $display("  peek[%0d]=%04x", pi, sram_model.peek(pi));
            for (pi = 60000; pi < 60008; pi = pi + 1)
                $display("  peek[%0d]=%04x", pi, sram_model.peek(pi));
        end

`ifdef VERSUS_DUALPLAY
        // ---- G2: both engines boot + read through the arbiter, with a data
        //      scoreboard (expert D2 option a). A byte count alone is not
        //      sufficient (sector_done can fire on abort - transport.v:116-
        //      121,147-157); require a FULL 512-byte block per engine (addr
        //      mask 0..511 complete) + an OBSERVED request overlap + a
        //      cross-engine data match on a common LBA. Global alternation is
        //      NOT required (the arbiter round-robins only when both request
        //      at the decision point - vs_sector_arbiter.v:138-140);
        //      ownership-through-handover is covered by the arbiter unit TB,
        //      and cross-contamination would surface as a data mismatch here.
        $display("DPG2: A bytes=%0d reqs=%0d | B bytes=%0d reqs=%0d | overlap=%0d lba=%04x | A_full=%0d lba=%04x | B_full=%0d lba=%04x",
                 woz_bytes_n, woz_sd_rd_n, woz_bytes_b_n, woz_sd_rd_b_n,
                 dp_overlap, dp_overlap_lba, dp_a_full, dp_a_full_lba, dp_b_full, dp_b_full_lba);
        if (woz_bytes_b_n < 512) begin
            $display("DPG2 FAIL: engine B streamed %0d bytes (want >= 512 = one block)", woz_bytes_b_n);
            fails = fails + 1;
        end else begin
            $display("DPG2 PASS: engine B active (bytes=%0d reqs=%0d)", woz_bytes_b_n, woz_sd_rd_b_n);
        end
        if (!dp_a_full || !dp_b_full) begin
            $display("DPG2 FAIL: full 512-byte block not captured (A_full=%0d B_full=%0d) - aborted sector?",
                     dp_a_full, dp_b_full);
            fails = fails + 1;
        end else if (!dp_overlap) begin
            $display("DPG2 FAIL: no observed request overlap - DELTA=4 skew alone did not collide; add ONE directed overlap case (not a second sweep)");
            fails = fails + 1;
        end else if (dp_a_full_lba != dp_b_full_lba) begin
            $display("DPG2 FAIL: first full blocks differ (A lba=%04x B lba=%04x; overlap lba=%04x) - need a common COMPLETED LBA for the data compare",
                     dp_a_full_lba, dp_b_full_lba, dp_overlap_lba);
            fails = fails + 1;
        end else begin : dp_cmp_blk
            integer ci;
            integer mism;
            mism = 0;
            for (ci = 0; ci < 512; ci = ci + 1)
                if (dp_a_full_buf[ci] !== dp_b_full_buf[ci]) mism = mism + 1;
            if (mism == 0)
                $display("DPG2 PASS: cross-engine data match on LBA %04x (512/512 bytes identical)", dp_a_full_lba);
            else begin
                $display("DPG2 FAIL: cross-engine mismatch on LBA %04x (%0d/512 bytes differ)", dp_a_full_lba, mism);
                fails = fails + 1;
            end
        end
`endif

        $display("C062MON: reads=%0d d7set=%0d c6xx_visits=%0d",
                 c062_n, c062_d7_n, c6xx_n);
`ifdef VERSUS_WOZ
        // ---- WOZ activity gates: the mounted image must be getting read
        // (a DOS 3.3 boot streams track data through the engine), and machine
        // B must be unaffected by A's floppy.
        if (!$test$plusargs("kbdtest")) begin
            $display("WOZACT: sd_rd_reqs=%0d engine_bytes=%0d actA=%0d actB=%0d c6xx=%0d",
                     woz_sd_rd_n, woz_bytes_n, actA, actB, c6xx_n);
            if (woz_sd_rd_n < 1) begin
                $display("WOZGATE FAIL: zero disk read requests since mount (engine idle?)");
                fails = fails + 1;
            end else if (woz_bytes_n < 512) begin
                $display("WOZGATE FAIL: engine streamed %0d bytes (want >= 512 = one block)",
                         woz_bytes_n);
                fails = fails + 1;
            end else begin
                $display("WOZGATE PASS: engine active (requests=%0d bytes=%0d)",
                         woz_sd_rd_n, woz_bytes_n);
            end
            if (actB < 100) begin
                $display("WOZGATE FAIL: machine B write activity = %0d (B affected?)", actB);
                fails = fails + 1;
            end else begin
                $display("WOZGATE PASS: machine B unaffected (actB=%0d)", actB);
            end
        end
`endif
`ifdef VERSUS_DUALPLAY
        // ---- G3(NOFILE)/G4/G5: hot-reload re-arm with a NOFILE escape.
        //      Expert D3(c)+G4/G5: a zero-size 0082 re-arms the hold
        //      (new_load_m); both CPUs PARK (STALL) with reset INACTIVE; 008F
        //      publishes NOFILE (code 2) -> esc_evt -> dual release -> the CPUs
        //      RESUME IN PLACE (no reset, no fresh boot prompt). Proves
        //      forward-before / flat-while-parked / resumed-after (sequence-
        //      aware progA/progB a_cpu_addr change-count deltas - RAM-write
        //      actA/actB are blind to a read-only wait loop), bounded park
        //      latency latching on the first eligible safe edge, and the §3.1
        //      park hammering guard (zero ram_we while parked). The zero-size
        //      path leaves res_valid low until 008F, so the park window is
        //      TB-controllable (held between 0082 and 008F).
        begin : dp_nofile_blk
            integer pre_a, pre_b, fwd_a, fwd_b;
            integer pk_a, pk_b, pdA, pdB;
            integer po_a, po_b, rs_a, rs_b;
            integer i;
            time park_lat_a, park_lat_b, fselag_a, fselag_b;
            // 1. forward execution before the load + reset inactive
            if (dut.machine_reset_a || dut.machine_reset_b) begin
                $display("DPG4 FAIL: reset active before reload (a=%b b=%b)",
                         dut.machine_reset_a, dut.machine_reset_b);
                fails = fails + 1;
            end
            pre_a = progA; pre_b = progB;
            repeat (2000) @(posedge clk_74a);              // ~27 us running
            fwd_a = progA - pre_a; fwd_b = progB - pre_b;
            if (fwd_a < 2 || fwd_b < 2) begin
                $display("DPG4 FAIL: no forward execution before reload (addr-chg dA=%0d dB=%0d, want >=2)", fwd_a, fwd_b);
                fails = fails + 1;
            end
            // 2. arm the park sampler, trigger the NOFILE reload (zero size)
            dp_arm = 1; dp_nl_seen = 0; dp_fsa_done = 0; dp_fsb_done = 0;
            dp_sra_done = 0; dp_srb_done = 0; dp_park_we_v = 0;
            dp_park_addr_v = 0; dp_park_ramwe_v = 0; dp_park_samples = 0;
            hb_wr(32'hF8000020, 32'd1);                     // slot id 1 (woz)
            hb_wr(32'hF8000024, 32'd0);                     // size 0 -> NOFILE
            hb_wr(32'hF8000000, {16'h434D, 16'h0082});      // 0082: re-arm hold
            // 3. wait for the park (both STALLs asserted)
            i = 0;
            while (!(dut.st_a_r && dut.st_b_r) && i < 20000) begin
                @(posedge clk_74a); i = i + 1;
            end
            if (i >= 20000) begin
                $display("DPG4 FAIL: STALL never asserted after NOFILE 0082 (park timeout)");
                fails = fails + 1;
            end
            // Freeze settle: STALL just asserted; the 6502 cores hold on
            // ce && !stall (wdc65c02:639 / nmos6502:740) so a_cpu_addr is
            // already held, but settle 96 clk_74a (~1.3 us > 1 CPU cycle)
            // so the snapshot is taken on a definitely-frozen bus.
            repeat (96) @(posedge clk_74a);
            pk_a = progA; pk_b = progB;                       // park-start snapshot
            // 4. hold the park window ~5.4 us (no progress), then release (008F)
            repeat (400) @(posedge clk_74a);
            pdA = progA - pk_a; pdB = progB - pk_b;
            if (dut.machine_reset_a || dut.machine_reset_b) begin
                $display("DPG4 FAIL: reset active during park"); fails = fails + 1;
            end
            hb_wr(32'hF8000000, {16'h434D, 16'h008F});      // 008F: publish NOFILE
            // 5. wait for the dual release (STALLs deassert)
            i = 0;
            while ((dut.st_a_r || dut.st_b_r) && i < 20000) begin
                @(posedge clk_74a); i = i + 1;
            end
            if (i >= 20000) begin
                $display("DPG3 FAIL: NOFILE did not release the hold (STALL stuck) - esc_evt missed?");
                fails = fails + 1;
            end
            // 6. resumed execution after release, reset still inactive
            po_a = progA; po_b = progB;
            repeat (2000) @(posedge clk_74a);
            rs_a = progA - po_a; rs_b = progB - po_b;
            if (rs_a < 2 || rs_b < 2) begin
                $display("DPG4 FAIL: no resumed execution after release (addr-chg dA=%0d dB=%0d, want >=2)", rs_a, rs_b);
                fails = fails + 1;
            end
            if (dut.machine_reset_a || dut.machine_reset_b) begin
                $display("DPG4 FAIL: reset active after release (expected resume-in-place, no reset)");
                fails = fails + 1;
            end
            // 7. G3 NOFILE result code
            if (dut.stor_res_code_m !== 2'd2) begin
                $display("DPG3 FAIL: res_code=%0d (want 2=NOFILE for zero-size load)", dut.stor_res_code_m);
                fails = fails + 1;
            end else begin
                $display("DPG3 PASS: zero-size load -> NOFILE (res_code=2), hold released, CPUs resumed in place");
            end
            // 8. G4 park latency + first-eligible-safe-edge lag (per machine)
            park_lat_a = dp_t_sra - dp_t_newload;
            park_lat_b = dp_t_srb - dp_t_newload;
            fselag_a   = dp_t_sra - dp_t_fsa;
            fselag_b   = dp_t_srb - dp_t_fsb;
            $display("DPG4: park_lat A=%0t B=%0t | first-safe-lag A=%0t B=%0t | newload=%0t park_smp=%0d",
                     park_lat_a, park_lat_b, fselag_a, fselag_b, dp_t_newload, dp_park_samples);
            if (dp_t_newload == 0 || dp_t_sra == 0 || dp_t_srb == 0) begin
                $display("DPG4 FAIL: park not captured (newload=%0t sra=%0t srb=%0t)",
                         dp_t_newload, dp_t_sra, dp_t_srb);
                fails = fails + 1;
            end else if (park_lat_a > 3000 || park_lat_b > 3000) begin
                $display("DPG4 FAIL: park latency too large (A=%0t B=%0t, want <= 3000)", park_lat_a, park_lat_b);
                fails = fails + 1;
            end else if (fselag_a > 300 || fselag_b > 300) begin
                $display("DPG4 FAIL: STALL not latched on first eligible safe edge (lag A=%0t B=%0t, want <= 300)", fselag_a, fselag_b);
                fails = fails + 1;
            end else if (pdA != 0 || pdB != 0) begin
                $display("DPG4 FAIL: CPU progress while parked (addr-chg dA=%0d dB=%0d, want 0)", pdA, pdB);
                fails = fails + 1;
            end else begin
                $display("DPG4 PASS: fwd(dA=%0d dB=%0d)/parked(pd=%0d/%0d)/resumed(rs dA=%0d dB=%0d) via a_cpu_addr change-count; park lat<=3000ns; STALL on first safe edge",
                         fwd_a, fwd_b, pdA, pdB, rs_a, rs_b);
            end
            // 9. G5 park hammering guard (§3.1)
            if (dp_park_we_v != 0 || dp_park_addr_v != 0 || dp_park_ramwe_v != 0) begin
                $display("DPG5 FAIL: park violations (we=%0d addr-$Cxxx=%0d ram_we=%0d over %0d samples)",
                         dp_park_we_v, dp_park_addr_v, dp_park_ramwe_v, dp_park_samples);
                fails = fails + 1;
            end else begin
                $display("DPG5 PASS: clean park (0 we / 0 addr-$Cxxx / 0 ram_we over %0d samples)", dp_park_samples);
            end
            dp_arm = 0;
        end
`endif
`ifdef VERSUS_DUALPLAY
        // ---- G3(FAIL): immediate-FAIL publish-window regression (expert
        //      D3(c)). An over-cap declared size (> 64 MiB) with NO streamed
        //      data must publish an IMMEDIATE FAIL (res_code=1) at 0082. The
        //      publish window (sdram_storage.v:945-958) exists because the
        //      immediate-FAIL path re-sets res_valid on the SAME ds0082 edge
        //      that clears it (:928-929): without the window res_valid_m never
        //      falls, the hold FSM's res_rise edge detector misses the
        //      generation, and both CPUs deadlock. Require re-arm -> release
        //      (the esc_evt-driven release PROVES a fresh res_valid_m
        //      low-to-high edge) -> res_code=1 -> resume-in-place (no reset).
        begin : dp_fail_blk
            integer pre_a, pre_b, fwd_a, fwd_b, po_a, po_b, rs_a, rs_b, i;
            if (dut.machine_reset_a || dut.machine_reset_b) begin
                $display("DPG3F FAIL: reset active before FAIL reload"); fails = fails + 1;
            end
            pre_a = progA; pre_b = progB;
            repeat (1000) @(posedge clk_74a);
            fwd_a = progA - pre_a; fwd_b = progB - pre_b;
            if (fwd_a < 2 || fwd_b < 2) begin
                $display("DPG3F FAIL: no forward execution before FAIL reload (addr-chg dA=%0d dB=%0d, want >=2)", fwd_a, fwd_b);
                fails = fails + 1;
            end
            dp_arm = 1; dp_nl_seen = 0; dp_sra_done = 0; dp_srb_done = 0;
            hb_wr(32'hF8000020, 32'd1);
            hb_wr(32'hF8000024, 32'h0400_0001);           // 64 MiB + 1 > SDRAM_CAP
            hb_wr(32'hF8000000, {16'h434D, 16'h0082});     // 0082 -> immediate FAIL
            // wait for hold re-arm (holding==1), then the esc_evt-driven release
            i = 0;
            while (dut.holding !== 1'b1 && i < 4000) begin @(posedge clk_74a); i = i + 1; end
            if (i >= 4000) begin
                $display("DPG3F FAIL: hold never re-armed on over-cap 0082 (new_load_m missed?)");
                fails = fails + 1;
            end
            i = 0;
            while (dut.holding !== 1'b0 && i < 40000) begin @(posedge clk_74a); i = i + 1; end
            if (i >= 40000) begin
                $display("DPG3F FAIL: hold never released - NO fresh res_valid_m edge (publish-window regression!)");
                fails = fails + 1;
            end
            if (dut.stor_res_code_m !== 2'd1) begin
                $display("DPG3F FAIL: res_code=%0d (want 1=FAIL for over-cap size)", dut.stor_res_code_m);
                fails = fails + 1;
            end else begin
                $display("DPG3F PASS: over-cap size -> immediate FAIL (res_code=1); fresh valid edge released the hold");
            end
            // resume-in-place (no reset, no fresh boot prompt)
            po_a = progA; po_b = progB;
            repeat (1500) @(posedge clk_74a);
            rs_a = progA - po_a; rs_b = progB - po_b;
            if (rs_a < 2 || rs_b < 2) begin
                $display("DPG3F FAIL: no resumed execution after FAIL release (addr-chg dA=%0d dB=%0d, want >=2)", rs_a, rs_b);
                fails = fails + 1;
            end
            if (dut.machine_reset_a || dut.machine_reset_b) begin
                $display("DPG3F FAIL: reset active after FAIL release (expected resume-in-place)");
                fails = fails + 1;
            end
            dp_arm = 0;
            $display("DUALPLAY GATES RAN");
        end
`endif
`ifdef VERSUS_SCORE
        // ---- Phase 2a integration gates: score config channel end-to-end
        //      through the real top (expert P2-7 hybrid). The tap capture/
        //      decode logic itself is unit-verified in tb_versus_score_tap.sv
        //      (formats, window edges, aux qualification, multi-cycle and
        //      adjacent-cycle we windows, clears, toggle CDC, mr_last
        //      semantics); these gates prove the IN-TOP wiring: bridge write
        //      -> 74a latch -> toggle-strobe CDC -> machine-domain LUT
        //      sample -> tap instances fed from the real machine ram_we nets.
        //      The real-CPU tap-firing gate (purpose-built WOZ image) is
        //      deferred: no WOZ image builder exists in-tree and a wrong-
        //      bank guess fails silently (P2-6/F6) - it lands with the first
        //      empirically verified title.
        begin : score_gate_blk
            integer i, mr0;
            // IG1: Game Profile write -> machine-domain LUT sample
            hb_wr(32'h01F0002C, 32'd1);
            i = 0;
            while (dut.u_score_cfg.profile_m !== 4'd1 && i < 2000) begin
                @(posedge clk_74a); i = i + 1;
            end
            if (i >= 2000 || dut.u_score_cfg.cfg_en_m !== 1'b1 ||
                dut.u_score_cfg.cfg_addr_m !== 16'h0300 ||
                dut.u_score_cfg.cfg_aux_m !== 1'b0 ||
                dut.u_score_cfg.format_m !== 2'd0) begin
                $display("SCOREG1 FAIL: 0x2C=1 not sampled (profile_m=%0d en=%b addr=%04x aux=%b fmt=%0d, %0d polls)",
                         dut.u_score_cfg.profile_m, dut.u_score_cfg.cfg_en_m,
                         dut.u_score_cfg.cfg_addr_m, dut.u_score_cfg.cfg_aux_m,
                         dut.u_score_cfg.format_m, i);
                fails = fails + 1;
            end else begin
                $display("SCOREG1 PASS: bridge 0x2C=1 -> LE fixture $0300 aux=0 in machine domain (%0d polls)", i);
            end
            // IG2/IG3: Match Reset edge semantics through the bridge path
            // (first pulse; identical RMW rewrite = no edge; 0-write re-arms)
            mr0 = sc_mr_cnt;
            hb_wr(32'h01F00030, 32'd1);
            repeat (300) @(posedge clk_74a);
            if (sc_mr_cnt != mr0 + 1) begin
                $display("SCOREG2 FAIL: first 0x30=1 -> %0d pulses (want 1)", sc_mr_cnt - mr0);
                fails = fails + 1;
            end else begin
                $display("SCOREG2 PASS: match reset pulse observed through CDC (%0d)", sc_mr_cnt - mr0);
            end
            hb_wr(32'h01F00030, 32'd1);      // RMW rewrite: no edge
            hb_wr(32'h01F00030, 32'd0);      // re-arm
            repeat (100) @(posedge clk_74a);
            if (sc_mr_cnt != mr0 + 1) begin
                $display("SCOREG3 FAIL: rewrite/re-arm produced an edge (%0d)", sc_mr_cnt - mr0);
                fails = fails + 1;
            end
            hb_wr(32'h01F00030, 32'd1);      // re-armed press: pulse
            repeat (300) @(posedge clk_74a);
            if (sc_mr_cnt != mr0 + 2) begin
                $display("SCOREG3 FAIL: re-armed press -> %0d pulses (want 2)", sc_mr_cnt - mr0);
                fails = fails + 1;
            end else begin
                $display("SCOREG3 PASS: identical rewrite no-edge, 0-write re-arms, next press pulses");
            end
`ifdef VERSUS_SBS
            // IG6: display enable path (SBS build only): s_score_en gates on
            // the profile AND disp_mode; the leader wires idle on a tie (the
            // DOS-boot window writes nothing at the fixture address - the
            // 2a integration run measured tap=0). Pixel-level rendering is
            // the overlay unit TB's domain (tb_versus_score_ov).
            if (dut.disp_mode !== 2'd0) begin
                $display("SCOREG6 SKIP: disp_mode=%0d (expect 0=SBS at gate time)", dut.disp_mode);
            end else if (dut.s_score_en !== 1'b1) begin
                $display("SCOREG6 FAIL: s_score_en=0 with profile=1, disp_mode=0");
                fails = fails + 1;
            end else if (dut.s_leader_a !== 1'b0 || dut.s_leader_b !== 1'b0) begin
                $display("SCOREG6 FAIL: leader asserted on a tie (a=%b b=%b)", dut.s_leader_a, dut.s_leader_b);
                fails = fails + 1;
            end else begin
                $display("SCOREG6 PASS: display enable path live (profile=1, disp_mode=0, tie -> no leader)");
            end
`endif
            // IG4: profile 0 -> Off (non-vacuous: IG1 proved en=1 before it)
            hb_wr(32'h01F0002C, 32'd0);
            i = 0;
            while (dut.u_score_cfg.profile_m !== 4'd0 && i < 2000) begin
                @(posedge clk_74a); i = i + 1;
            end
            if (i >= 2000 || dut.u_score_cfg.cfg_en_m !== 1'b0) begin
                $display("SCOREG4 FAIL: 0x2C=0 not sampled (profile_m=%0d en=%b, %0d polls)",
                         dut.u_score_cfg.profile_m, dut.u_score_cfg.cfg_en_m, i);
                fails = fails + 1;
            end else begin
                $display("SCOREG4 PASS: profile=0 -> Off (%0d polls)", i);
            end
            // IG5 (informational, not gated): tap observation counts on the
            // real machine ram_we nets. The $0300 fixture window may or may
            // not see DOS-boot writes; printed for the bench record.
            $display("SCOREINFO: tap_a=%0d digits_a=%08x | tap_b=%0d digits_b=%08x",
                     dut.u_score_tap_a.tap_count, dut.u_score_tap_a.score_digits,
                     dut.u_score_tap_b.tap_count, dut.u_score_tap_b.score_digits);
            $display("SCORE GATES RAN");
        end
`endif
        // ---- verdict ----
        if (fails == 0) $display("TB_VERSUS_TOP_BOOT PASS");
        else            $display("TB_VERSUS_TOP_BOOT FAIL (%0d gates)", fails);
        $finish;
    end

    // ---- commit probe: the model prints its first 16 WE#-rise commits
    // (addr/data/lanes) once tb_probe_en is set; arm it just before the
    // first pattern write (~641.5 us) so writes 0..15 are captured.
    initial begin
        #641_000;
        sram_model.tb_probe_en = 1'b1;
    end

    // ---- mem[0] timeline: written early? zeroed later? never written?
    initial begin
        #700_000;
        $display("PEEK t=%0t mem0=%04x mem1=%04x mem2=%04x",
                 $time, sram_model.peek(17'd0), sram_model.peek(17'd1),
                 sram_model.peek(17'd2));
        #9_300_000;
        $display("PEEK t=%0t mem0=%04x", $time, sram_model.peek(17'd0));
        #17_900_000;
        $display("PEEK t=%0t mem0=%04x", $time, sram_model.peek(17'd0));
    end

    // global watchdog (raised for the text-era extension)
    initial begin
        #3_000_000_000;
        $display("TB_VERSUS_TOP_BOOT FAIL (watchdog 3 s)");
        $finish;
    end

    // ==================================================================
    // SBS measurement (Option 3 plan): per-line pixel-rate facts in the
    // 14.318 MHz video domain. Determines the line-buffer width and the
    // pane duplication factor for the side-by-side composer:
    //   act* = clocks with HBL low (candidate active window)
    //   ce*  = machine_ce ticks inside that window (logical pixel rate)
    //   vid* = VIDEO-high counts inside the window (pixel-bit density)
    // Printed for the first lines and at stable checkpoints.
    // ==================================================================
    // SBS measurement v2 (Option 3): window = output video_de (reliable via
    // RATE gate). Per vde-high window count: clocks, ce_a ticks, ce_b ticks,
    // a_video-high clocks, b_video-high clocks. Settles the logical pixel
    // rate per active line (280 vs 560) and the duplication factor.
    integer w_clks = 0, w_cea = 0, w_ceb = 0, w_vida = 0, w_vidb = 0;
    integer w_n = 0;
    integer l_hbhi = 0, l_hblo = 0;   // whole-line HBL duty between vde falls
    reg [95:0] rle_a = 0;             // last 96 clocks of a_video (run-length)
    reg vde_d = 0;
    always @(posedge dut.clk_core_14318) begin
        vde_d <= dut.apfv.video_de;
        rle_a <= {rle_a[94:0], dut.a_video};
        if (dut.a_hbl) l_hbhi = l_hbhi + 1; else l_hblo = l_hblo + 1;
        if (dut.apfv.video_de) begin
            w_clks = w_clks + 1;
            if (dut.ce_a) w_cea = w_cea + 1;
            if (dut.ce_b) w_ceb = w_ceb + 1;
            if (dut.a_video) w_vida = w_vida + 1;
            if (dut.b_video) w_vidb = w_vidb + 1;
        end else if (vde_d) begin
            if (w_n >= 2 && w_n < 6) begin
                $display("SBSMEAS win=%0d: clks=%0d cea=%0d ceb=%0d vida=%0d vidb=%0d | line hbhi=%0d hblo=%0d",
                         w_n, w_clks, w_cea, w_ceb, w_vida, w_vidb, l_hbhi, l_hblo);
            end else if (w_n == 100 || w_n == 191) begin
                $display("SBSMEAS win=%0d: clks=%0d cea=%0d ceb=%0d vida=%0d vidb=%0d | line hbhi=%0d hblo=%0d",
                         w_n, w_clks, w_cea, w_ceb, w_vida, w_vidb, l_hbhi, l_hblo);
            end
            if (w_n == 50) $display("SBSRLE win=50 a_video96=%b", rle_a);
            w_n = w_n + 1;
            w_clks = 0; w_cea = 0; w_ceb = 0; w_vida = 0; w_vidb = 0;
            l_hbhi = 0; l_hblo = 0;
        end
    end

`ifdef VERSUS_SBS
    // ==================================================================
    // SBS content gate (Option 3): composer read mapping. Writes duplicate
    // both clocks of a logical px pair into index widx>>1, so pane A output
    // at window clock c must equal the PREVIOUS line's a_video_al at clock
    // 2*c; pane B at clock c equals previous line's b_video at 2*(c-280).
    // Mismatch counters reset per reported checkpoint; zero = PASS.
    // ==================================================================
    reg  [559:0] sbs_cur_a = 0, sbs_cur_b = 0, sbs_prev_a = 0, sbs_prev_b = 0;
    integer      sbs_c = 0;
    integer      sbs_mm0 = 0, sbs_mm1 = 0, sbs_mm2 = 0, sbs_mm3 = 0, sbs_cmp = 0;
    reg          sbs_vd2 = 0;
    // expected source clock for output pixel at window clock k: 2*(k-d),
    // d sweeps apfv internal latency candidates 0..3. The d with mm=0 at
    // the checkpoint is the true read/latency mapping.
    always @(posedge dut.clk_core_14318) begin
        sbs_vd2 <= dut.video_de;
        if (dut.video_de) begin
            sbs_cur_a[sbs_c] <= dut.a_video_al;
            sbs_cur_b[sbs_c] <= dut.b_video;
            sbs_c = sbs_c + 1;
            if (sbs_vd2 && sbs_c > 0) begin
                // Locked mapping (measured 2026-12-18): apfv latency d=1;
                // pane A clock k shows prev line's a_video at clock 2*(k-1);
                // pane B clock k shows prev line's b_video at 2*(k-1-280).
                // Guarded so window-boundary clocks (negative/oversized
                // indices) are skipped instead of reading X.
                if (sbs_c >= 3 && sbs_c < 281) begin
                    sbs_cmp = sbs_cmp + 1;
                    if ((dut.video_rgb != 24'h000000) !==
                        sbs_prev_a[2*(sbs_c-2)])
                        sbs_mm1 = sbs_mm1 + 1;
                end else if (sbs_c >= 283 && sbs_c <= 560) begin
                    sbs_cmp = sbs_cmp + 1;
                    if ((dut.video_rgb != 24'h000000) !==
                        sbs_prev_b[2*(sbs_c-282)])
                        sbs_mm1 = sbs_mm1 + 1;
                end
            end
        end else if (sbs_vd2) begin
            sbs_prev_a <= sbs_cur_a;
            sbs_prev_b <= sbs_cur_b;
            sbs_cur_a  <= 560'd0;
            sbs_cur_b  <= 560'd0;
            sbs_c = 0;
            if (w_n == 100 || w_n == 191) begin
                $display("SBSGATE win=%0d: cmp=%0d mm0=%0d mm1=%0d mm2=%0d mm3=%0d",
                         w_n, sbs_cmp, sbs_mm0, sbs_mm1, sbs_mm2, sbs_mm3);
                sbs_cmp = 0; sbs_mm0 = 0; sbs_mm1 = 0; sbs_mm2 = 0; sbs_mm3 = 0;
            end
        end
    end
`endif

    // ==================================================================
    // +kbdtest gate (PLAN_VERSUS_INPUT_2026-12-18; expanded per second
    // expert review 2026-12-19 §6/§8-P1). INDEPENDENT expectations only:
    // every check compares against a fixed code/window, never against
    // whatever the DUT injected (the old seqB check self-referenced
    // last_inj_b and could not catch a wrong map).
    //   - face glue: ENTER (7'h0D) / SPACE (7'h20) on A and B
    //   - donor D-pad: all four directions on both machines
    //     (cont bit0=up->I 49, bit1=down->M 4D, bit2=left->J 4A,
    //      bit3=right->K 4B per the boot-loaded donor map)
    //   - GAMEPORT bits follow the routed pad word (both mode lights BOTH
    //     machines; off mode zeroes them - checked in the gameport phase)
    //   - kb_mode mux routes/zeroes the K buses; PAD input survives
    //   - follow-mode exclusive delivery (windows 1/2)
    //   - held-button migration BOTH directions + fresh press after release
    //     (hold and fresh phases are SEPARATE windows - expert §6D)
    //   - both routing (pad_mode=1, window 5) and off routing (pad_mode=2:
    //     zero injection on both machines)
    //   - joy2key OFF kills ALL injection, ON resumes
    //   - boot loader: exactly 6 accepted writes per run, idx 0..5 in
    //     order with correct data (transaction monitor); table content
    //     verified after the blank-release
    //   - persisted config across Reset Enter/Exit cycles: writes land
    //     BEFORE Reset Exit, ON Reset Exit, and AFTER Reset Exit
    //   - display cycling with controls still functional (seqA/seqB and
    //     the migrations run AFTER the m1-m4 cycling phase)
    // ==================================================================
    integer g_press_a = 0, g_press_b = 0, g_bfollow = 0, g_bvalid = 0;
    integer g_press_a_sp = 0;               // SPACE on A (face B, follow-A)
    integer g_dpad_a [0:3];                 // 0=up,1=down,2=left,3=right
    integer g_dpad_b [0:3];
    reg     g_gp_ok = 0, g_mux_ok = 0, g_mode_ok = 0, g_j2k_ok = 0;
    reg     g_joff_ok = 0, g_jon_ok = 0;
    reg     g_off_ok = 0;
    integer g_off_a = 0;
    integer g_bf2_before = 0;
    reg     g_m1 = 0, g_m2 = 0, g_m3 = 0, g_m4 = 0;
    integer g_pa_before = 0, g_bf_before = 0, g_norm = 0, g_w2 = 0;
    reg [1:0] g_pre = 2'd0;
    reg [6:0] last_inj_b = 7'h0;
    reg [6:0] last_inj_a = 7'h0;
    reg     kbdtest_done = 0;
    // exclusive-routing windows (expert §6D: hold and fresh-press phases
    // are SEPARATE windows; the old single window counted the fresh press
    // into the zero-expected hold counter)
    reg [3:0] win = 4'd0;  // 1 A-follow, 2 B-follow, 3 mig hold A->B,
                           // 4 mig fresh A->B, 5 broadcast,
                           // 6 mig hold B->A, 7 mig fresh B->A,
                           // 8 cfg probe A (expect none), 9 cfg probe B,
                           // 10 cfg probe C (expect none)
    integer g_inj_a1 = 0, g_inj_b1 = 0, g_kv_a1 = 0, g_kv_b1 = 0;
    integer g_inj_a2 = 0, g_inj_b2 = 0, g_kv_a2 = 0, g_kv_b2 = 0;
    integer g_inj_b3 = 0, g_inj_b4 = 0;
    integer g_bc_a = 0, g_bc_b = 0;
    integer g_inj_a5 = 0, g_inj_a6 = 0;
    integer g_cfg_any = 0, g_cfg_ib = 0, g_cfg_any2 = 0;
    reg g_seqA_ok = 0, g_seqB_ok = 0, g_mig_ok = 0, g_migr_ok = 0;
    reg g_migr2_ok = 0, g_bc_ok = 0, g_jmap_ok = 0, g_idle_ok = 0;
    reg g_cfg_ok = 0, g_stick_ok = 0, g_jmap_tx_ok = 0;
    integer g_i = 0;
    // ---- boot-loader transaction monitor (expert §4: exactly six accepted
    // writes PER LOADER RUN, indices 0..5 in order with correct data). Both
    // j2k instances share the load bus, so each accepted write reaches both
    // machines; the content check verifies per-machine state separately.
    // The loader RE-RUNS after every reset cycle (the config test adds two
    // more runs), so the counter is per-run: a run closes on the jmap_done
    // rising edge (done rises the cycle AFTER the final write is accepted).
    // The old cumulative counter saw 3x6=18 writes and failed a correct
    // design (field report 2026-12-19).
    integer g_jmap_n = 0;         // accepted writes in the CURRENT run
    integer g_jmap_runs = 0;      // completed runs
    integer g_jmap_bad = 0;       // runs failing count/seq/data
    reg g_jmap_seq_ok = 1, g_jmap_dat_ok = 1;  // current-run flags
    reg jmap_done_d = 0;
    always @(posedge dut.clk_core_14318) begin
        if (dut.jmap_load === 1'b1) begin
            if (dut.jmap_idx !== (g_jmap_n % 6)) g_jmap_seq_ok = 0;
            case (dut.jmap_idx)
                4'd0: if (dut.jmap_data !== 8'h4B) g_jmap_dat_ok = 0;
                4'd1: if (dut.jmap_data !== 8'h4A) g_jmap_dat_ok = 0;
                4'd2: if (dut.jmap_data !== 8'h4D) g_jmap_dat_ok = 0;
                4'd3: if (dut.jmap_data !== 8'h49) g_jmap_dat_ok = 0;
                4'd4: if (dut.jmap_data !== 8'h55) g_jmap_dat_ok = 0;
                4'd5: if (dut.jmap_data !== 8'h4F) g_jmap_dat_ok = 0;
                default: g_jmap_seq_ok = 0;
            endcase
            g_jmap_n = g_jmap_n + 1;
        end
        if (dut.jmap_done === 1'b1 && jmap_done_d === 1'b0) begin
            if ((g_jmap_n != 6) || !g_jmap_seq_ok || !g_jmap_dat_ok)
                g_jmap_bad = g_jmap_bad + 1;
            $display("KBDJMAP: run %0d closed: n=%0d seq=%b dat=%b",
                     g_jmap_runs, g_jmap_n, g_jmap_seq_ok, g_jmap_dat_ok);
            g_jmap_runs = g_jmap_runs + 1;
            g_jmap_n = 0;
            g_jmap_seq_ok = 1;
            g_jmap_dat_ok = 1;
        end
        jmap_done_d <= dut.jmap_done;
    end
    // ---- main injection/window monitor
    always @(posedge dut.clk_core_14318) begin
        if (dut.inj_press_a) begin
            last_inj_a <= dut.inj_code_a;
            case (dut.inj_code_a)
                7'h0D: g_press_a    = g_press_a + 1;      // ENTER on A
                7'h20: g_press_a_sp = g_press_a_sp + 1;   // SPACE on A
                7'h49: g_dpad_a[0]  = g_dpad_a[0] + 1;    // up
                7'h4D: g_dpad_a[1]  = g_dpad_a[1] + 1;    // down
                7'h4A: g_dpad_a[2]  = g_dpad_a[2] + 1;    // left
                7'h4B: g_dpad_a[3]  = g_dpad_a[3] + 1;    // right
            endcase
        end
        if (dut.inj_press_b) begin
            last_inj_b <= dut.inj_code_b;
            case (dut.inj_code_b)
                7'h0D: g_bfollow   = g_bfollow + 1;      // ENTER on B
                7'h20: g_press_b   = g_press_b + 1;      // SPACE on B
                7'h49: g_dpad_b[0] = g_dpad_b[0] + 1;
                7'h4D: g_dpad_b[1] = g_dpad_b[1] + 1;
                7'h4A: g_dpad_b[2] = g_dpad_b[2] + 1;
                7'h4B: g_dpad_b[3] = g_dpad_b[3] + 1;
            endcase
        end
        if (win == 4'd1) begin
            if (dut.inj_press_a) g_inj_a1 = g_inj_a1 + 1;
            if (dut.inj_press_b) g_inj_b1 = g_inj_b1 + 1;
            // independent expected ack code: face-A glue always injects ENTER
            if (dut.reads_a && dut.kbus_a[7] && (dut.kbus_a[6:0] == 7'h0D))
                g_kv_a1 = g_kv_a1 + 1;
            if (dut.reads_b && dut.kbus_b[7] && (dut.kbus_b[6:0] == 7'h0D))
                g_kv_b1 = g_kv_b1 + 1;
        end else if (win == 4'd2) begin
            if (dut.inj_press_a) g_inj_a2 = g_inj_a2 + 1;
            if (dut.inj_press_b) g_inj_b2 = g_inj_b2 + 1;
            // independent expected ack code: the stimulus is D-pad LEFT -> J
            if (dut.reads_a && dut.kbus_a[7] && (dut.kbus_a[6:0] == 7'h4A))
                g_kv_a2 = g_kv_a2 + 1;
            if (dut.reads_b && dut.kbus_b[7] && (dut.kbus_b[6:0] == 7'h4A))
                g_kv_b2 = g_kv_b2 + 1;
        end else if (win == 4'd3) begin
            if (dut.inj_press_b) g_inj_b3 = g_inj_b3 + 1;
        end else if (win == 4'd4) begin
            if (dut.inj_press_b) g_inj_b4 = g_inj_b4 + 1;
        end else if (win == 4'd5) begin
            if (dut.inj_press_a) g_bc_a = g_bc_a + 1;
            if (dut.inj_press_b) g_bc_b = g_bc_b + 1;
        end else if (win == 4'd6) begin
            if (dut.inj_press_a) g_inj_a5 = g_inj_a5 + 1;
        end else if (win == 4'd7) begin
            if (dut.inj_press_a) g_inj_a6 = g_inj_a6 + 1;
        end else if (win == 4'd8) begin
            if (dut.inj_press_a || dut.inj_press_b) g_cfg_any = g_cfg_any + 1;
        end else if (win == 4'd9) begin
            if (dut.inj_press_b) g_cfg_ib = g_cfg_ib + 1;
        end else if (win == 4'd10) begin
            if (dut.inj_press_a || dut.inj_press_b) g_cfg_any2 = g_cfg_any2 + 1;
        end
        // CPU ack of the last B injection (bvalid gate)
        if (dut.reads_b && (dut.kbus_b[6:0] == last_inj_b)) g_bvalid = g_bvalid + 1;
    end
    // ---- injection event logger (DIAG run 5): every glue/donor injection
    // with the routing state that produced it. Run 4's test-3 slot (both
    // mode, face B) counted NOTHING on either machine while the counter
    // arithmetic proves every other source landed - only a per-event trace
    // can say which signal lied.
    integer g_inj_log_n = 0;
    always @(posedge dut.clk_core_14318) begin
        if (dut.inj_press_a || dut.inj_press_b) begin
            g_inj_log_n = g_inj_log_n + 1;
            $display("INJE t=%0t n=%0d: a=%b/%h b=%b/%h | padm_m=%0d disp=%b rc=%b arma=%b armb=%b apw=%h bpw=%h c1k=%h jpa=%b/%h jpb=%b/%h en=%b",
                     $time, g_inj_log_n,
                     dut.inj_press_a, dut.inj_code_a, dut.inj_press_b, dut.inj_code_b,
                     dut.pad_mode_m, dut.displayed_player, dut.route_chg_c,
                     dut.arm_a, dut.arm_b, dut.a_pad_word, dut.b_pad_word,
                     dut.cont1_key, dut.j2k_press_a, dut.j2k_code_a,
                     dut.j2k_press_b, dut.j2k_code_b, dut.j2k_en_m);
        end
    end
    // ---- shared-blanking window counter + mode transition log (diagnostic
    // round 2026-12-19: the mode-phase timeouts need window-frequency and
    // transition-timing data. sel_hbl/sel_vbl are the SELECTED machine's
    // registered blanking outputs; per the timing generator VBL spans ~70
    // lines/frame and HBLANK toggles per RAS rise, so windows should recur
    // every line during VBL - the counter proves or disproves that.)
    integer g_vbl_wins = 0;
    reg sel_vbl_d = 0, sel_hbl_d = 0;
    reg [1:0] mode_prev = 2'd0;
    always @(posedge dut.clk_core_14318) begin
        sel_vbl_d <= dut.sel_vbl;
        sel_hbl_d <= dut.sel_hbl;
        if (dut.sel_vbl && dut.sel_hbl && !(sel_vbl_d && sel_hbl_d))
            g_vbl_wins = g_vbl_wins + 1;
        mode_prev <= dut.disp_mode;
        if (dut.disp_mode !== mode_prev)
            $display("KBDMODE t=%0t: mode %0d -> %0d disp=%b pend_a=%b pend_b=%b wins=%0d",
                     $time, mode_prev, dut.disp_mode, dut.displayed_player,
                     dut.pend_a, dut.pend_b, g_vbl_wins);
    end
    // ---- round-2 diagnostics (2026-12-19): R#2/m1 pends starved 30+ ms
    // across ~90-120 windows. These logs discriminate: (a) pend never SET
    // (edge missed - release->press gap shorter than the sync clock),
    // (b) pend SET but windows-with-pend never seen (FSM/codegen view
    // divergence), (c) stale pend_a collision eating pend_b.
    reg pend_a_prev = 0, pend_b_prev = 0;
    reg req_a_prev = 0, req_b_prev = 0;
    reg win_pend_latched = 0;
    reg disp_prev2 = 0;
    always @(posedge dut.clk_core_14318) begin
        if (dut.pend_a !== pend_a_prev) begin
            $display("KBDPEND t=%0t: pend_a %b -> %b (req_a=%b req_a_d=%b mode=%0d wins=%0d)",
                     $time, pend_a_prev, dut.pend_a, dut.req_a, dut.req_a_d,
                     dut.disp_mode, g_vbl_wins);
            pend_a_prev <= dut.pend_a;
        end
        if (dut.pend_b !== pend_b_prev) begin
            $display("KBDPEND t=%0t: pend_b %b -> %b (req_b=%b req_b_d=%b mode=%0d wins=%0d)",
                     $time, pend_b_prev, dut.pend_b, dut.req_b, dut.req_b_d,
                     dut.disp_mode, g_vbl_wins);
            pend_b_prev <= dut.pend_b;
        end
        if (dut.req_a !== req_a_prev) begin
            $display("KBDREQ t=%0t: req_a %b -> %b (cont1=%h mode=%0d)",
                     $time, req_a_prev, dut.req_a, dut.cont1_key, dut.disp_mode);
            req_a_prev <= dut.req_a;
        end
        if (dut.req_b !== req_b_prev) begin
            $display("KBDREQ t=%0t: req_b %b -> %b (cont1=%h mode=%0d)",
                     $time, req_b_prev, dut.req_b, dut.cont1_key, dut.disp_mode);
            req_b_prev <= dut.req_b;
        end
        if (dut.displayed_player !== disp_prev2) begin
            $display("KBDISP t=%0t: displayed %b -> %b (mode=%0d wins=%0d)",
                     $time, disp_prev2, dut.displayed_player, dut.disp_mode, g_vbl_wins);
            disp_prev2 <= dut.displayed_player;
        end
        // first clock of every window burst that sees a pend set
        if (dut.sel_vbl && dut.sel_hbl) begin
            if (!win_pend_latched && (dut.pend_a || dut.pend_b)) begin
                $display("KBDWINP t=%0t: window WITH pend: a=%b b=%b mode=%0d wins=%0d",
                         $time, dut.pend_a, dut.pend_b, dut.disp_mode, g_vbl_wins);
                win_pend_latched = 1;
            end
        end else begin
            win_pend_latched = 0;
        end
    end
    // ---- bounded mode-transition waits (expert §6E: the fixed 40 ms delays
    // made the sequence outlive the watchdog; each wait now ends as soon as
    // the mode actually lands, capped at ~2 frames). Timeouts are LOGGED:
    // a silent timeout desynchronized every downstream phase.
    task automatic wait_mode(input [1:0] want, input integer lim_ns);
        time t0;
        begin
            t0 = $time;
            while ((dut.disp_mode !== want) && (($time - t0) < lim_ns))
                #1000;
            if (dut.disp_mode !== want)
                $display("KBDWM-TO t=%0t: wait_mode(%0d) TIMEOUT cur=%0d disp=%b wins=%0d",
                         $time, want, dut.disp_mode, dut.displayed_player, g_vbl_wins);
            // release-settling gap: a wait can return in ZERO sim time (the
            // mode already landed, so the while condition is false on the
            // first check and no #1000 delay runs). The next press would then
            // land in the SAME instant as the previous release, and the
            // 3-deep synchronizer never samples the release -> req_b_d stays
            // 1 -> the press produces no 0->1 edge and the pend is silently
            // swallowed (field report 2026-12-19: follow R#2 and the m1 R
            // were both lost exactly this way; KBDPEND showed no SET for
            // them). 2 us >> the 70 ns core clock guarantees the release is
            // sampled before the next edge.
            #2_000;
        end
    endtask
    task automatic wait_mode_change(input [1:0] from, input integer lim_ns);
        time t0;
        begin
            t0 = $time;
            while ((dut.disp_mode == from) && (($time - t0) < lim_ns))
                #1000;
            if (dut.disp_mode == from)
                $display("KBDWM-TO t=%0t: wait_mode_change(%0d) TIMEOUT cur=%0d disp=%b wins=%0d",
                         $time, from, dut.disp_mode, dut.displayed_player, g_vbl_wins);
            #2_000;   // release-settling gap (see wait_mode)
        end
    endtask
    // ---- boot-loader blank proof (expert §6A): the old sequence blanked
    // joy_map HUNDREDS OF MS after the loader had already run (its comment
    // claimed t=0), proving nothing and poisoning the later D-pad test.
    // Blank BOTH tables at #1 ns - after the donor's t=0 initial values,
    // so the zeros win - via hierarchical WRITES, not force/release:
    // forcing unpacked-array elements trips a Verilator internal error on
    // the donor's variable-index read (joy_to_key.v:157). With the tables
    // zeroed, the content check can only pass via the loader's writes,
    // and the transaction monitor independently requires exactly 6
    // accepted writes (idx 0..5, correct data) per loader run.
    initial begin : jmap_blank
        #1;
        dut.j2k_a.joy_map[0] = 8'h00;
        dut.j2k_a.joy_map[1] = 8'h00;
        dut.j2k_a.joy_map[2] = 8'h00;
        dut.j2k_a.joy_map[3] = 8'h00;
        dut.j2k_a.joy_map[4] = 8'h00;
        dut.j2k_a.joy_map[5] = 8'h00;
        dut.j2k_b.joy_map[0] = 8'h00;
        dut.j2k_b.joy_map[1] = 8'h00;
        dut.j2k_b.joy_map[2] = 8'h00;
        dut.j2k_b.joy_map[3] = 8'h00;
        dut.j2k_b.joy_map[4] = 8'h00;
        dut.j2k_b.joy_map[5] = 8'h00;
    end
    // ---- kbdtest watchdog (expert §6E): must outlive the sequence. With
    // bounded mode waits the non-diag sequence needs ~200-350 ms; the diag
    // build adds the ~333 ms stick-decay measurement.
`ifdef VERSUS_DIAG_IN
    initial begin
        #900_000_000;
        if ($test$plusargs("kbdtest") && !kbdtest_done)
            $fatal(1, "KBDTEST did not complete before sim end");
    end
`else
    initial begin
        #415_000_000;
        if ($test$plusargs("kbdtest") && !kbdtest_done)
            $fatal(1, "KBDTEST did not complete before sim end");
    end
`endif
    initial begin
        if ($test$plusargs("kbdtest")) begin
            wait (dut.clear_done === 1'b1);
            #50000;
            // face A -> ENTER on machine A
            force dut.cont1_key = 32'h00000010;
            #5000;
            force dut.cont1_key = 32'h00000000;
            #5000;
            // face B -> SPACE on machine A
            force dut.cont1_key = 32'h00000020;
            #5000;
            force dut.cont1_key = 32'h00000000;
            #5000;
            // BOTH mode via REAL aligned bridge write (expert: the bridge
            // forces pmp_addr[1:0]=00, so config addresses are 4-aligned;
            // owner decision 2026-12-19: pad_mode 1 = both, 2 = off - the
            // old per-player/cont2 mode is gone). Face B in both mode must
            // land SPACE on A AND B (g_press_b coverage).
            // RESET-EXIT GUARD (run-6 root cause, KBDDBG3-proven): kbdtest
            // starts at clear_done, but the host Reset Exit (main sequence)
            // lands ~50 us later - reset_n is STILL LOW here. A config
            // write in that window lands by design (the clk_74a capture has
            // no reset interaction) and synch passes it, but padm_prev/
            // disp_prev are reset-held at 0, so route_chg_c asserts and
            // STAYS asserted until release: arm_*_eff=0 consumes the press
            // edge (c?b_d latches the word, run-6 press-peak dump: rc=1 for
            // 10+ us with c1bd=1/ina=0) and no fresh edge ever follows.
            // The RTL is hardware-correct (runtime writes land with
            // reset_n high; a pre-Exit write self-heals sub-us after
            // release; presses during reset are meaningless - the machines
            // aren't polling) - this is TB sequencing. Wait for release.
            wait (dut.reset_n === 1'b1);
            #10_000;
            hb_wr(32'h01F00028, 32'd1);
            #2_000;
            // DIAG (run 5): did the mode write land and the arms re-arm?
            $display("KBDDBG3 t=%0t: post-write padm=%0d padm_m=%0d rc=%b arma=%b armb=%b apw=%h bpw=%h",
                     $time, dut.pad_mode, dut.pad_mode_m, dut.route_chg_c,
                     dut.arm_a, dut.arm_b, dut.a_pad_word, dut.b_pad_word);
            #8_000;
            force dut.cont1_key = 32'h00000020;
            #2_000;
            // DIAG (run 5): press-peak state. c1b_d/c2b_d=1 + an INJE log
            // line proves the edge fired; c1b_d=0 with apw/bpw[5]=1 and
            // arms=1 would finger the edge logic itself; apw/bpw[5]=0 is a
            // propagation failure; padm_m=0 is a lost config write.
            $display("KBDDBG3 t=%0t: press-peak c1k=%h c1k_m=%h padm_m=%0d rc=%b arma=%b armb=%b apw=%h bpw=%h c1bd=%b c2bd=%b en=%b ina=%b ia=%h inb=%b ib=%h",
                     $time, dut.cont1_key, dut.cont1_key_m, dut.pad_mode_m,
                     dut.route_chg_c, dut.arm_a, dut.arm_b, dut.a_pad_word,
                     dut.b_pad_word, dut.c1b_d, dut.c2b_d, dut.j2k_en_m,
                     dut.inj_press_a, dut.inj_code_a, dut.inj_press_b, dut.inj_code_b);
            #3_000;
            force dut.cont1_key = 32'h00000000;
            #5000;
            hb_wr(32'h01F00028, 32'd0);
            // settling: the pad_mode route change disarms the arm logic until
            // the routed word is neutral; pressing DURING the disarm window
            // suppresses the first edge (expert P0-1 semantics - a button held
            // across a route change must not phantom-press). Let the word sit
            // neutral so the arms re-load before the sweep starts.
            #10_000;
            // ---- D-pad sweep on A (follow mode, displayed=A): all four
            // directions with INDEPENDENT expected codes per the boot-
            // loaded donor map (up=I 49, down=M 4D, left=J 4A, right=K
            // 4B; cont bit0/1/2/3 map to joy bits 3/2/1/0). The monitor's
            // per-direction counters gate each one. (Expert §6B: the old
            // single test forced 0x04 = LEFT while claiming "right".)
            force dut.cont1_key = 32'h00000001;   // up    -> I
            #5000;
            force dut.cont1_key = 32'h00000000;
            #5000;
            force dut.cont1_key = 32'h00000002;   // down  -> M
            #5000;
            force dut.cont1_key = 32'h00000000;
            #5000;
            force dut.cont1_key = 32'h00000004;   // left  -> J
            #5000;
            force dut.cont1_key = 32'h00000000;
            #5000;
            force dut.cont1_key = 32'h00000008;   // right -> K
            #5000;
            force dut.cont1_key = 32'h00000000;
            #5000;
            // ---- D-pad sweep on B (BOTH mode: cont1 -> A AND B; owner
            // decision 2026-12-19 replaces the old per-player cont2 sweep.
            // Each direction must land on B's counters; the simultaneous
            // A increments are harmless - the A sweep above already gated
            // g_dpad_a.)
            hb_wr(32'h01F00028, 32'd1);
            #10_000;
            force dut.cont1_key = 32'h00000001;   // up    -> I on B
            #5000;
            force dut.cont1_key = 32'h00000000;
            #5000;
            force dut.cont1_key = 32'h00000002;   // down  -> M on B
            #5000;
            force dut.cont1_key = 32'h00000000;
            #5000;
            force dut.cont1_key = 32'h00000004;   // left  -> J on B
            #5000;
            force dut.cont1_key = 32'h00000000;
            #5000;
            force dut.cont1_key = 32'h00000008;   // right -> K on B
            #5000;
            force dut.cont1_key = 32'h00000000;
            #5000;
            hb_wr(32'h01F00028, 32'd0);
            #10_000;
            // ---- follow mode, REAL presses only: R,R cycles SBS -> Full A
            // -> Full B (displayed=1); bounded waits replace the fixed 40 ms
            // delays (expert §6E). Then a P1 face edge must reach machine B.
            force dut.cont1_key = 32'h00000200;   // R
            #20_000;
            force dut.cont1_key = 32'h00000000;
            wait_mode(2'd1, 30_000_000);          // SBS -> Full A
            force dut.cont1_key = 32'h00000200;   // R
            #20_000;
            force dut.cont1_key = 32'h00000000;
            wait_mode(2'd2, 30_000_000);          // Full A -> Full B
            $display("KBDPH t=%0t: follow done mode=%0d disp=%b padm=%0d arm_a=%b arm_b=%b wins=%0d",
                     $time, dut.disp_mode, dut.displayed_player, dut.pad_mode_m,
                     dut.arm_a, dut.arm_b, g_vbl_wins);
            force dut.cont1_key = 32'h00000010;   // face A on B -> ENTER
            #5_000;
            force dut.cont1_key = 32'h00000000;
            #5_000;
            // gameport follows the ROUTED pad word (owner decision
            // 2026-12-19): BOTH mode -> cont1 faces light BOTH machines'
            // gameport bits; OFF mode -> zeroed (checked below with the
            // faces HELD, so the zero provably comes from the routing)
            hb_wr(32'h01F00028, 32'd1);
            #10_000;
            force dut.cont1_key = 32'h00000030;   // face A + face B
            #5000;
            // Read the GAMEPORT pins at the MACHINE instances (top-level wire
            // refs dut.gameport_* hit the known Verilator hierarchical-freeze
            // quirk: 0x10 is unreachable from the live bit mapping).
            g_gp_ok = (dut.machine_a.GAMEPORT[1] === 1'b1) &&
                      (dut.machine_a.GAMEPORT[2] === 1'b1) &&
                      (dut.machine_b.GAMEPORT[1] === 1'b1) &&
                      (dut.machine_b.GAMEPORT[2] === 1'b1);
            $display("KBDDBG: ga=%b gb=%b",
                     dut.machine_a.GAMEPORT, dut.machine_b.GAMEPORT);
            force dut.cont1_key = 32'h00000000;
            #5000;
            // OFF mode: routed words zeroed -> gameport silent
            hb_wr(32'h01F00028, 32'd2);
            #10_000;
            force dut.cont1_key = 32'h00000030;   // faces held while OFF
            #5000;
            g_gp_ok = g_gp_ok &&
                      (dut.machine_a.GAMEPORT[1] === 1'b0) &&
                      (dut.machine_a.GAMEPORT[2] === 1'b0) &&
                      (dut.machine_b.GAMEPORT[1] === 1'b0) &&
                      (dut.machine_b.GAMEPORT[2] === 1'b0);
            force dut.cont1_key = 32'h00000000;
            hb_wr(32'h01F00028, 32'd0);
            #10_000;
            // kb_mode=1 (A only) via real write: USB gated for B, but PAD
            // input must SURVIVE (expert: gate USB before conversion, never
            // the post-merge K). displayed=1 after the follow phase, so the
            // surviving P1 edge injects on B (g_bfollow delta).
            hb_wr(32'h01F00020, 32'd1);
            #20000;
            g_bf_before = g_bfollow;
            force dut.cont1_key = 32'h00000010;
            #5000;
            force dut.cont1_key = 32'h00000000;
            #5000;
            g_mux_ok = (g_bfollow > g_bf_before);
            $display("KBDDBG mux t=%0t: bfb=%0d bfol=%0d arm_a=%b arm_b=%b rc=%b padm=%0d disp=%b j2k_en=%b apw=%h bpw=%h",
                     $time, g_bf_before, g_bfollow, dut.arm_a, dut.arm_b,
                     dut.route_chg_c, dut.pad_mode_m, dut.displayed_player,
                     dut.j2k_en_m, dut.a_pad_word, dut.b_pad_word);
            hb_wr(32'h01F00020, 32'd0);
            #5000;
            // Joy2Key off must stop ALL injection (donor D-pad codes AND the
            // glue face keys); on resumes (field report #16).
            hb_wr(32'h01F00024, 32'd0);
            #20000;
            g_bf2_before = g_bfollow;
            force dut.cont1_key = 32'h00000010;
            #5000;
            force dut.cont1_key = 32'h00000000;
            #5000;
            g_joff_ok = (g_bfollow == g_bf2_before);
            hb_wr(32'h01F00024, 32'd1);
            #20000;
            force dut.cont1_key = 32'h00000010;
            #5000;
            force dut.cont1_key = 32'h00000000;
            #5000;
            g_jon_ok = (g_bfollow > g_bf2_before);
            g_j2k_ok = g_joff_ok && g_jon_ok;
            $display("KBDDBG j2k t=%0t: joff=%b jon=%b bfb2=%0d bfol=%0d arm_b=%b j2k_en=%b disp=%b mode=%0d",
                     $time, g_joff_ok, g_jon_ok, g_bf2_before, g_bfollow,
                     dut.arm_b, dut.j2k_en_m, dut.displayed_player, dut.disp_mode);
            // ---- display-mode cycle: R forward / L backward, applied at
            // the shared blanking; bounded waits (expert §6E). Normalize to
            // SBS first: earlier phases left the mode elsewhere.
            g_norm = 0;
            while ((dut.disp_mode != 2'd0) && (g_norm < 3)) begin
                g_norm = g_norm + 1;
                g_pre = dut.disp_mode;
                force dut.cont1_key = 32'h00000200;
                #20_000;
                force dut.cont1_key = 32'h00000000;
                wait_mode_change(g_pre, 30_000_000);
            end
            // R: SBS -> Full A
            force dut.cont1_key = 32'h00000200;
            #20_000;
            force dut.cont1_key = 32'h00000000;
            wait_mode(2'd1, 30_000_000);
            g_m1 = (dut.disp_mode == 2'd1);
            // R: Full A -> Full B
            force dut.cont1_key = 32'h00000200;
            #20_000;
            force dut.cont1_key = 32'h00000000;
            wait_mode(2'd2, 30_000_000);
            g_m2 = (dut.disp_mode == 2'd2);
            // R: Full B -> SBS
            force dut.cont1_key = 32'h00000200;
            #20_000;
            force dut.cont1_key = 32'h00000000;
            wait_mode(2'd0, 30_000_000);
            g_m3 = (dut.disp_mode == 2'd0);
            // L: SBS -> Full B
            force dut.cont1_key = 32'h00000100;
            #20_000;
            force dut.cont1_key = 32'h00000000;
            wait_mode(2'd2, 30_000_000);
            g_m4 = (dut.disp_mode == 2'd2);
            g_mode_ok = g_m1 && g_m2 && g_m3 && g_m4;
            // ---- BOTH routing (pad_mode=1; owner decision 2026-12-19 -
            // the old broadcast encoding was pad_mode=2): one P1 press
            // injects on BOTH machines (expert P1: broadcast coverage)
            hb_wr(32'h01F00028, 32'd1);
            #20_000;
            win = 4'd5;
            force dut.cont1_key = 32'h00000010;   // face A
            #5_000;
            force dut.cont1_key = 32'h00000000;
            #50_000;
            win = 4'd0;
            g_bc_ok = (g_bc_a >= 1) && (g_bc_b >= 1);
            hb_wr(32'h01F00028, 32'd0);
            #5_000;
            // ---- OFF routing injection check (pad_mode=2): face AND
            // D-pad presses inject NOTHING on either machine (global-delta
            // check, the j2k-off pattern; no win counters involved). Runs
            // right after the both-mode phase while disp=Full B.
            hb_wr(32'h01F00028, 32'd2);
            #20_000;
            g_off_a = g_press_a + g_press_a_sp + g_bfollow + g_press_b +
                      g_dpad_a[0] + g_dpad_a[1] + g_dpad_a[2] + g_dpad_a[3] +
                      g_dpad_b[0] + g_dpad_b[1] + g_dpad_b[2] + g_dpad_b[3];
            force dut.cont1_key = 32'h00000010;   // face A
            #5_000;
            force dut.cont1_key = 32'h00000000;
            #5_000;
            force dut.cont1_key = 32'h00000004;   // dpad left
            #5_000;
            force dut.cont1_key = 32'h00000000;
            #50_000;
            g_off_ok = ((g_press_a + g_press_a_sp + g_bfollow + g_press_b +
                         g_dpad_a[0] + g_dpad_a[1] + g_dpad_a[2] + g_dpad_a[3] +
                         g_dpad_b[0] + g_dpad_b[1] + g_dpad_b[2] + g_dpad_b[3])
                        == g_off_a);
            $display("KBDDBG off t=%0t: off_ok=%b padm=%0d arm_a=%b arm_b=%b",
                     $time, g_off_ok, dut.pad_mode_m, dut.arm_a, dut.arm_b);
            hb_wr(32'h01F00028, 32'd0);
            #10_000;
            // ---- exclusive routing A-follow (displayed=0): L takes mode
            // 2 -> 1 (Full A forces displayed=0)
            force dut.cont1_key = 32'h00000100;   // L
            #20_000;
            force dut.cont1_key = 32'h00000000;
            wait_mode(2'd1, 30_000_000);
            $display("KBDPH t=%0t: seqA start mode=%0d disp=%b padm=%0d wins=%0d",
                     $time, dut.disp_mode, dut.displayed_player, dut.pad_mode_m, g_vbl_wins);
            // drain pending keyboard acks BEFORE the window: (a) the
            // broadcast phase's ENTER on B was acked by B's CPU ~9 ms later
            // - inside win 1 - poisoning the kv_b1==0 exclusive-delivery
            // gate (run 2: ia1=1 ib1=0 ka1=1 BUT kb1=1 from the stale
            // broadcast ack); (b) the machines need ~140 ms after Reset
            // Exit to finish boot and enter the prompt keyboard-poll loop
            // (reads only pulses there): run 3 reached seqA at 95 ms,
            // mid-boot - drain-TO ka7=1 kb7=1, ka1=0, kb2=0. Polling
            // starts ~225 ms absolute (C6XX boot landmark 214.4 ms), so
            // the 200 ms cap lets the drain double as the boot warm-up:
            // kbus[7]=0 on both means every pending key was consumed by a
            // polling CPU.
            g_w2 = 0;
            while (((dut.kbus_a[7] !== 1'b0) || (dut.kbus_b[7] !== 1'b0)) &&
                   (g_w2 < 200)) begin
                #1_000_000;
                g_w2 = g_w2 + 1;
            end
            if ((dut.kbus_a[7] !== 1'b0) || (dut.kbus_b[7] !== 1'b0))
                $display("KBDDBG drain-TO t=%0t: ka7=%b kb7=%b",
                         $time, dut.kbus_a[7], dut.kbus_b[7]);
            win = 4'd1;
            g_idle_ok = (dut.reads_a === 1'b0) && (dut.reads_b === 1'b0);
            force dut.cont1_key = 32'h00000010;   // face A -> ENTER on A
            #5_000;
            force dut.cont1_key = 32'h00000000;
            // bounded wait for the A CPU ack of ENTER (the ack gate must not
            // depend on a fixed 50 us lottery)
            g_w2 = 0;
            while ((g_kv_a1 < 1) && (g_w2 < 40)) begin
                #1_000_000;
                g_w2 = g_w2 + 1;
            end
            win = 4'd0;
            #5_000;
            // idle_ok is informational only: in a POLLING machine (the
            // warm-up drain guarantees one) the firmware reads $C0F0
            // continuously, so a single-instant reads sample is a lottery -
            // exclusive delivery is proven by ia1/ib1 + the kv acks.
            g_seqA_ok = (g_inj_a1 == 1) && (g_inj_b1 == 0) &&
                        (g_kv_a1 >= 1) && (g_kv_b1 == 0);
            // ---- exclusive routing B-follow (displayed=1): R: mode 1 -> 2.
            // Stimulus is D-pad LEFT (0x04) -> must inject J (7'h4A) on B
            // ONLY; the ack check uses the FIXED expected code, not
            // last_inj_b (expert §6B: the old test forced 0x04 while
            // claiming "right" and accepted whatever the DUT produced).
            force dut.cont1_key = 32'h00000200;   // R
            #20_000;
            force dut.cont1_key = 32'h00000000;
            wait_mode(2'd2, 30_000_000);
            // drain before win 2 as well (mirror of the win-1 drain above;
            // 200 ms boot warm-up cap - see the win-1 comment)
            g_w2 = 0;
            while (((dut.kbus_a[7] !== 1'b0) || (dut.kbus_b[7] !== 1'b0)) &&
                   (g_w2 < 200)) begin
                #1_000_000;
                g_w2 = g_w2 + 1;
            end
            if ((dut.kbus_a[7] !== 1'b0) || (dut.kbus_b[7] !== 1'b0))
                $display("KBDDBG drain-TO t=%0t: ka7=%b kb7=%b",
                         $time, dut.kbus_a[7], dut.kbus_b[7]);
            win = 4'd2;
            force dut.cont1_key = 32'h00000004;   // dpad LEFT -> J on B
            #5_000;
            force dut.cont1_key = 32'h00000000;
            g_w2 = 0;
            while ((g_kv_b2 < 1) && (g_w2 < 40)) begin
                #1_000_000;
                g_w2 = g_w2 + 1;
            end
            win = 4'd0;
            #5_000;
            g_seqB_ok = (g_inj_b2 == 1) && (g_inj_a2 == 0) &&
                        (g_kv_b2 >= 1) && (g_kv_a2 == 0);
            // ---- held-button migration A->B (expert §6C/§6D): state is
            // Full B; L takes mode 2 -> 1 (Full A, displayed=0). Hold face
            // A, press R WITHOUT releasing (0x210 = R + held face), wait
            // for the ACTUAL transition to Full B (bounded; 20 us does not
            // guarantee reaching blanking), expect ZERO B injections during
            // hold+transition (win 3), then release, fresh press, expect
            // exactly ONE B injection (win 4 - the old code counted both
            // phases into one window).
            force dut.cont1_key = 32'h00000100;   // L: Full B -> Full A
            #20_000;
            force dut.cont1_key = 32'h00000000;
            wait_mode(2'd1, 30_000_000);
            win = 4'd3;
            force dut.cont1_key = 32'h00000010;   // hold face A on A
            #5_000;
            force dut.cont1_key = 32'h00000210;   // + R while held (0x210)
            wait_mode(2'd2, 30_000_000);          // Full A -> Full B
            #20_000;                              // held through the window
            win = 4'd4;
            force dut.cont1_key = 32'h00000000;   // release -> re-arm
            #20_000;
            force dut.cont1_key = 32'h00000010;   // fresh press on B
            #5_000;
            force dut.cont1_key = 32'h00000000;
            #50_000;
            win = 4'd0;
            g_mig_ok  = (g_inj_b3 == 0);          // hold+transition: zero
            g_migr_ok = (g_inj_b4 == 1);          // fresh press: exactly one
            // ---- held-button migration B->A (expert P1: BOTH directions):
            // state is Full B (displayed=1). Hold face A (injects on B),
            // press L while held (0x110) -> Full A (displayed=0); expect
            // ZERO A injections during hold+transition (win 6), fresh press
            // after release -> exactly ONE on A (win 7).
            win = 4'd6;
            force dut.cont1_key = 32'h00000110;   // face A held + L
            #5_000;
            wait_mode(2'd1, 30_000_000);          // Full B -> Full A
            #20_000;
            win = 4'd7;
            force dut.cont1_key = 32'h00000000;   // release -> re-arm
            #20_000;
            force dut.cont1_key = 32'h00000010;   // fresh press on A
            #5_000;
            force dut.cont1_key = 32'h00000000;
            #50_000;
            win = 4'd0;
            g_migr2_ok = (g_inj_a5 == 0) && (g_inj_a6 == 1);
`ifdef VERSUS_DIAG_IN
            // ---- diagnostic stick duration (expert P1): the win-7 fresh
            // press set the INJA indicator (stk_ia) with its 20-frame
            // counter; count the vertical-blank starts until it clears
            // (expect STICK_FRAMES=20, tolerance 15-30).
            begin : stick_meas
                integer sv;
                time t0;
                sv = 0;
                t0 = $time;
                while ((dut.stk_ia !== 1'b1) && (($time - t0) < 5_000_000))
                    #1000;                        // 5 ms cap: event must be lit
                while ((dut.stk_ia === 1'b1) && (sv < 40)) begin
                    @(posedge dut.sel_vbl);
                    if (dut.stk_ia === 1'b1) sv = sv + 1;
                end
                g_stick_ok = (sv >= 15) && (sv <= 30);
                $display("DIAGSTICK: vbls=%0d ok=%b (expect ~20)", sv, g_stick_ok);
            end
`endif
            // ---- boot-map verification: the t=0 blank + release-before-
            // first-write means the values below can ONLY have come from the
            // loader; the transaction monitor required exactly 6 accepted
            // writes per run with idx 0..5 and correct data.
            begin : jmap_chk
                reg [7:0] exp_map [0:5];
                exp_map[0] = 8'h4B; exp_map[1] = 8'h4A; exp_map[2] = 8'h4D;
                exp_map[3] = 8'h49; exp_map[4] = 8'h55; exp_map[5] = 8'h4F;
                // the AND-accumulation must START from 1: g_jmap_ok is
                // declared 0 and 0 && anything = 0 could never pass.
                g_jmap_ok = 1;
                for (g_i = 0; g_i < 6; g_i = g_i + 1)
                    g_jmap_ok = g_jmap_ok &&
                        ((dut.j2k_a.joy_map[g_i] == exp_map[g_i]) &&
                         (dut.j2k_b.joy_map[g_i] == exp_map[g_i]));
            end
            // every completed loader run must have exactly 6 accepted writes
            // with idx 0..5 and correct data (per-run monitor above)
            g_jmap_tx_ok = (g_jmap_runs >= 1) && (g_jmap_bad == 0);
            // ---- persisted config across reset (expert §3: all three write
            // timings, each with a discriminating probe). Reset Enter (cmd
            // 0x0010) re-asserts reset_n; warm reset never re-enters startup
            // (header finding 5), so the machines restart without a re-clear.
            // CYCLE 1 - case 1 (written DURING reset): j2k OFF + pad_mode=1.
            //   probe A: j2k OFF must suppress ALL injection (the old
            //   default-load hack re-fired ON over the menu write).
            //   probe B - case 3 (written AFTER Reset Exit): j2k ON restores
            //   injection; pad_mode=1 (case-1 write) = BOTH routing, so the
            //   cont1 face press must inject on B (a lost write would leave
            //   pad_mode=0 follow + displayed=A after the reset -> A only
            //   -> g_cfg_ib stays 0 and the gate catches it).
            // CYCLE 2 - case 2 (written ON Reset Exit): j2k OFF issued
            //   immediately after the Exit cmd must suppress injection
            //   (a lost boundary write would leave cycle-1's ON in place).
            hb_wr(32'hF8000000, {16'h434D, 16'h0010});   // Reset Enter
            wait (dut.reset_n === 1'b0);
            #100_000;
            hb_wr(32'h01F00024, 32'd0);                   // case 1: j2k OFF
            hb_wr(32'h01F00028, 32'd1);                   // case 1: pad_mode=1
            hb_wr(32'hF8000000, {16'h434D, 16'h0011});   // Reset Exit
            #200_000;                                     // settle
            win = 4'd8;
            force dut.cont1_key = 32'h00000010;   // probe A: j2k OFF -> none
            #5_000;
            force dut.cont1_key = 32'h00000000;
            #50_000;
            win = 4'd0;
            hb_wr(32'h01F00024, 32'd1);                   // case 3: j2k ON
            #20_000;
            win = 4'd9;
            force dut.cont1_key = 32'h00000010;   // probe B: pad_mode=1 BOTH -> B
            #5_000;
            force dut.cont1_key = 32'h00000000;
            #50_000;
            win = 4'd0;
            hb_wr(32'hF8000000, {16'h434D, 16'h0010});   // Reset Enter (cycle 2)
            wait (dut.reset_n === 1'b0);
            #50_000;
            hb_wr(32'hF8000000, {16'h434D, 16'h0011});   // Reset Exit
            hb_wr(32'h01F00024, 32'd0);                   // case 2: boundary OFF
            #200_000;                                     // settle
            win = 4'd10;
            force dut.cont1_key = 32'h00000010;   // probe C: boundary OFF -> none
            #5_000;
            force dut.cont1_key = 32'h00000000;
            #50_000;
            win = 4'd0;
            hb_wr(32'h01F00024, 32'd1);                   // restore j2k ON
            hb_wr(32'h01F00028, 32'd0);                   // restore pad_mode=0
            g_cfg_ok = (g_cfg_any == 0) && (g_cfg_ib >= 1) && (g_cfg_any2 == 0);
            // ---- verdict (binding per expert review 2026-12-19)
            $display("KBDXTRA: seqA=%b seqB=%b mig=%b/%b/%b bc=%b off=%b jmap=%b tx=%b(runs=%0d bad=%0d) cfg=%b(any=%0d/%0d ib=%0d) stick=%b",
                     g_seqA_ok, g_seqB_ok, g_mig_ok, g_migr_ok, g_migr2_ok,
                     g_bc_ok, g_off_ok, g_jmap_ok, g_jmap_tx_ok, g_jmap_runs,
                     g_jmap_bad, g_cfg_ok, g_cfg_any, g_cfg_any2, g_cfg_ib,
                     g_stick_ok);
            $display("KBDXTRA2: seqA(idle=%b ia1=%0d ib1=%0d ka1=%0d kb1=%0d) seqB(ia2=%0d ib2=%0d ka2=%0d kb2=%0d) wins=%0d",
                     g_idle_ok, g_inj_a1, g_inj_b1, g_kv_a1, g_kv_b1,
                     g_inj_a2, g_inj_b2, g_kv_a2, g_kv_b2, g_vbl_wins);
            kbdtest_done = 1;
            begin : verdict
                integer bad = 0;
                if (g_press_a < 1)    bad = bad + 1;   // ENTER on A
                if (g_press_a_sp < 1) bad = bad + 1;   // SPACE on A
                if (g_press_b < 1)    bad = bad + 1;   // SPACE on B
                if (g_bfollow < 1)    bad = bad + 1;   // ENTER on B
                if (g_bvalid < 1)     bad = bad + 1;   // B CPU ack
                if ((g_dpad_a[0] < 1) || (g_dpad_a[1] < 1) ||
                    (g_dpad_a[2] < 1) || (g_dpad_a[3] < 1)) bad = bad + 1;
                if ((g_dpad_b[0] < 1) || (g_dpad_b[1] < 1) ||
                    (g_dpad_b[2] < 1) || (g_dpad_b[3] < 1)) bad = bad + 1;
                if (!g_gp_ok)   bad = bad + 1;
                if (!g_mux_ok)  bad = bad + 1;
                if (!g_mode_ok) bad = bad + 1;
                if (!g_j2k_ok)  bad = bad + 1;
                if (!g_seqA_ok) bad = bad + 1;
                if (!g_seqB_ok) bad = bad + 1;
                if (!g_mig_ok || !g_migr_ok) bad = bad + 1;
                if (!g_migr2_ok) bad = bad + 1;
                if (!g_bc_ok)   bad = bad + 1;
                if (!g_off_ok)  bad = bad + 1;
                if (!g_jmap_ok || !g_jmap_tx_ok) bad = bad + 1;
                if (!g_cfg_ok)  bad = bad + 1;
`ifdef VERSUS_DIAG_IN
                if (!g_stick_ok) bad = bad + 1;
`endif
                $display("KBDGATE: pressA=%0d pressA_sp=%0d pressB=%0d dpadA(u/d/l/r)=%0d/%0d/%0d/%0d dpadB(u/d/l/r)=%0d/%0d/%0d/%0d bfollow=%0d bvalid=%0d gp=%b mux=%b mode=%b(m1=%b m2=%b m3=%b m4=%b) j2k=%b",
                         g_press_a, g_press_a_sp, g_press_b,
                         g_dpad_a[0], g_dpad_a[1], g_dpad_a[2], g_dpad_a[3],
                         g_dpad_b[0], g_dpad_b[1], g_dpad_b[2], g_dpad_b[3],
                         g_bfollow, g_bvalid, g_gp_ok, g_mux_ok, g_mode_ok,
                         g_m1, g_m2, g_m3, g_m4, g_j2k_ok);
                if (bad == 0) begin
                    $display("KBDTEST PASS");
                end else begin
                    $display("KBDTEST FAIL (%0d checks)", bad);
                    $fatal(1, "KBDTEST FAIL (binding per expert review 2026-12-19)");
                end
            end
        end
    end

endmodule
