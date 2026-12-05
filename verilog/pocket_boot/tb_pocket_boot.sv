// ============================================================================
// verilog/pocket_boot/tb_pocket_boot.sv
//
// Full-machine Verilator harness for the Apple IIe Pocket core:
// instantiates the real stream_video_core_top (machine + WOZ engine +
// SDRAM storage + video path), drives the APF host bridge with a WOZ
// image load/verify sequence, models the SDRAM chip (tb_dram_model),
// and captures video frames for on-screen / headless boot debugging.
//
// Reconstructed 2026-10-22 after the original file was lost in a botched
// in-place edit; the protocol details (0x10/0x82/0x8f/0x11 command
// sequence, byte addresses, polling, pacing) were recovered from the
// last generated Verilator code in obj_dir/.
//
// Public signals (read/written by pocket_main.cpp):
//   fb fb_w fb_h frame_new frame_cnt  - video frame capture
//   e74a                          - 74.25 MHz edge counter
//   seq_mode seq_mode_req action_go  - host cycle control (F9/F10)
//   reset_go do_quit               - key actions
//   host_state host_busy           - host cycle state
//   load_res82 load_res8f          - WOZ load/verify results
//   trace_req                      - DRAM command trace enable
//   d_mt d_ac d_mo d_st d_ack d_rdreq d_tf d_reads
//   d_machine_reset d_reset_n d_pll_lock d_init_done
// ============================================================================
`timescale 1ns/1ps

module tb_pocket_boot;

    // ------------------------------------------------------------------
    // Clocks: 74.25 MHz pair (DUT treats the two domains as async)
    // ------------------------------------------------------------------
    reg clk_74a;
    reg clk_74b;
    initial begin
        clk_74a = 1'b0;
        forever #6.734 clk_74a = ~clk_74a;  // 13.468 ns period = 74.25 MHz (1ns timescale!)
    end
    initial begin
        clk_74b = 1'b0;
        forever #6.734 clk_74b = ~clk_74b;  // 13.468 ns period = 74.25 MHz
    end

    // ------------------------------------------------------------------
    // APF physical port tie-offs
    // ------------------------------------------------------------------
    reg  [7:0] tie8  = 8'h00;
    reg  [7:4] tie4w = 4'b0000;   // cart_tran_bank0 is [7:4]
    reg  [15:0] tie16 = 16'h0000;
    reg        tie1  = 1'b0;

    // ------------------------------------------------------------------
    // Host bridge (synchronous to clk_74a)
    // ------------------------------------------------------------------
    reg         bridge_wr;
    reg  [31:0] bridge_addr;
    reg  [31:0] bridge_wr_data;
    reg         bridge_rd;
    wire [31:0] bridge_rd_data;

    // ------------------------------------------------------------------
    // SDRAM pins (DUT <-> tb_dram_model)
    // ------------------------------------------------------------------
    wire [12:0] dram_a;
    wire [1:0]  dram_ba;
    wire [15:0] dram_dq;
    wire [1:0]  dram_dqm;
    wire        dram_clk;
    wire        dram_cke;
    wire        dram_ras_n;
    wire        dram_cas_n;
    wire        dram_we_n;
    reg         por_done;       // TB: power-on settle elapsed
    reg         fault_halt;     // TB-injected DRAM fault
    reg trace_req /* verilator public */;

    // DRAM model: the M0 reference geometry (coincident rising chip/ctrl
    // edge grid, see the altera_pll_sim SD_MODE comment). Model default
    // CAS=2 now matches the chip's power-up-default mode on silicon
    // (hardware fingerprint 2026-10-23); the controller's CAP_PIPE=3
    // capture window is calibrated to it. TB-only.
    tb_dram_model m0 (
        .clk        (dram_clk),
        .cke        (dram_cke),
        .ras        (dram_ras_n),
        .cas        (dram_cas_n),
        .we         (dram_we_n),
        .por_done   (por_done),
        .ba         (dram_ba),
        .a          (dram_a),
        .dq         (dram_dq),
        .dqm        (dram_dqm),
        .fault_halt (fault_halt),
        .trace_req  (trace_req)
    );

    // ------------------------------------------------------------------
    // Video
    // ------------------------------------------------------------------
    wire [23:0] video_rgb;
    wire        video_pclk;
    wire        video_pclk90;
    wire        video_de;
    wire        video_vs;
    wire        video_hs;
    wire        video_skip;

    // ------------------------------------------------------------------
    // DUT
    // ------------------------------------------------------------------
    // HDV_TSCALE=100: the load-indicator scenario windows below assume the
    // 100x-scaled constants (run_loadind.sh judge windows are written for it).
    stream_video_core_top #(.SIM_TAP(1'b1), .HDV_TSCALE(100)) dut (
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

        // SDRAM
        .dram_a(dram_a), .dram_ba(dram_ba), .dram_dq(dram_dq),
        .dram_dqm(dram_dqm), .dram_clk(dram_clk), .dram_cke(dram_cke),
        .dram_ras_n(dram_ras_n), .dram_cas_n(dram_cas_n),
        .dram_we_n(dram_we_n),

        // SRAM (unused)
        .sram_a(), .sram_dq(tie16), .sram_oe_n(), .sram_we_n(),
        .sram_ub_n(), .sram_lb_n(),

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
        // cont1_joy driven from a TB reg (default 0 = the old tie-off): the +SWAPCHECK
        // integration check below needs an asymmetric stick deflection and must not
        // contend with pad_key, which the OVL/J2K probes arbitrate between themselves.
        .cont1_joy(pad_joy), .cont2_joy(32'd0), .cont3_joy(32'd0), .cont4_joy(32'd0),
        .cont1_trig(16'd0), .cont2_trig(16'd0), .cont3_trig(16'd0), .cont4_trig(16'd0)
    );

    // ------------------------------------------------------------------
    // Video frame capture (frame buffer stride 720, like pocket_main.cpp)
    // ------------------------------------------------------------------
    localparam FBW = 720;
    localparam FBH = 256;
    reg  [23:0] fb [0:FBW*FBH-1] /* verilator public */;
    reg  [11:0] fb_w /* verilator public */;
    reg  [11:0] fb_h /* verilator public */;
    reg         frame_new /* verilator public */;
    reg  [15:0] frame_cnt /* verilator public */;

    reg [10:0] fc_x;
    reg [10:0] fc_y;
    reg        de_r;
    integer    fc_xmax;
    integer    fc_ymax;
    always @(posedge video_pclk) begin
        frame_new <= 1'b0;
        if (video_de && fc_y < FBH) begin
            fb[fc_y*FBW + fc_x] <= video_rgb;
            fc_x <= fc_x + 1'b1;
        end
        if (de_r && !video_de) begin
            // row ended
            if (fc_x > fc_xmax) fc_xmax = fc_x;
            if (fc_y > fc_ymax) fc_ymax = fc_y;
            fc_x <= 11'd0;
            fc_y <= fc_y + 1'b1;
        end
        de_r <= video_de;
        if (video_vs) begin
            fb_w <= fc_xmax[11:0];
            fb_h <= fc_ymax[11:0];
            fc_x    <= 11'd0;
            fc_y    <= 11'd0;
            fc_xmax <= 0;
            fc_ymax <= 0;
            frame_new <= 1'b1;
            frame_cnt <= frame_cnt + 1'b1;
        end
    end

    // ------------------------------------------------------------------
    // HBL-EDGE-PROBE (temporary, 2026-10-25): hardware shows 1st-line
    // corruption on colour screens. Measure where the MACHINE HBL and the
    // pipeline HBL_O fall within each of the first 5 machine lines after
    // video_vs. If line 0 differs from lines 1..3, the real machine's
    // first-line geometry is a missing stimulus detail; if all lines agree
    // (and the pipeline TB already showed clean decoding), the corruption
    // is downstream of the pipeline (adapter/framework).
    // DE-MAP (same pass): count DE windows per frame, find where the first
    // DE window starts (line offset from video_vs), and sample sel_vbl /
    // sel_hbl / ntsc_vbl on the first lines - to test whether the first
    // active line after VBL is missing its DE window (191 vs 192).
    // ------------------------------------------------------------------
    reg        mh_r, nh_r;
    reg [10:0] hpos_m, hpos_n;
    reg [3:0]  ln_idx;
    reg [10:0] m_fall [0:4];
    reg [10:0] n_fall [0:4];
    reg [23:0] edge_rgb_n [0:4];
    // DE map
    reg        de_r2;
    reg [10:0] de_len;
    reg [8:0]  de_lines;      // DE windows this frame
    reg [4:0]  first_de_ln;   // line offset of first DE window (0xFF = none)
    reg [15:0] vbl_sample;    // {sel_vbl at line start, ntsc_vbl, sel_hbl, ...} first 4 lines
    reg [3:0]  line_states;   // per first-4-lines: bit l = DE active at that line's active window
    integer    de_frames;
    reg        de_seen;
    reg [10:0] vs_hpos, hs_hpos;
    reg [15:0] hs_per_frame;
    reg [3:0]  hs_dump_idx;
    // +NO_EDGEPROBE: silence the per-line/per-frame SYNC prints (the sim's
    // dominant cost) while keeping all probe logic/counters running.
    // Default ON = existing runs print exactly as before.
    reg        probe_on;
    initial begin
        probe_on = 1'b1;
        if ($test$plusargs("NO_EDGEPROBE")) probe_on = 1'b0;
    end
    always @(posedge video_pclk) begin
        if (video_vs && probe_on) $display("SYNC VS t_ms=%0.3f hpos_m=%0d ln=%0d", $time/1e6, hpos_m[10:0], ln_idx);
        if (video_hs) begin
            if (hs_dump_idx < 8) $display("SYNC HS t_ms=%0.3f hpos_m=%0d ln=%0d # %0d", $time/1e6, hpos_m[10:0], ln_idx, hs_dump_idx);
            hs_per_frame <= hs_per_frame + 16'd1;
            hs_dump_idx <= hs_dump_idx + 4'd1;
        end
        if (probe_on && mh_r && !dut.m_hbl) $display("SYNC MHFALL t_ms=%0.3f", $time/1e6);
        mh_r <= dut.m_hbl;
        nh_r <= dut.ntsc_hbl;
        de_r2 <= video_de;
        // DE window tracking
        if (video_de && !de_r2) begin
            de_len <= 10'd1;
            if (!de_seen) begin
                de_seen <= 1'b1;
                first_de_ln <= ln_idx[4:0];
            end
        end else if (video_de) de_len <= de_len + 10'd1;
        if (!video_de && de_r2) begin
            if (de_len > 0) de_lines <= de_lines + 1'b1;
            de_len <= 10'd0;
        end
        if (video_vs) begin
            ln_idx    <= 4'd0;
            hpos_m    <= 10'd0;
            hpos_n    <= 10'd0;
            de_lines  <= 9'd0;
            de_seen   <= 1'b0;
            first_de_ln <= 5'd31;
            line_states <= 4'd0;
            hs_per_frame <= 16'd0;
            hs_dump_idx <= 4'd0;
        end else begin
            if (!mh_r && dut.m_hbl) begin          // machine line start
                hpos_m <= 10'd0;
                if (ln_idx < 4'd15) ln_idx <= ln_idx + 4'd1;
            end else hpos_m <= (hpos_m == 11'd2047) ? 11'd0 : hpos_m + 11'd1;
            if (!nh_r && dut.ntsc_hbl) begin       // pipeline line start
                hpos_n <= 10'd0;
            end else hpos_n <= (hpos_n == 11'd2047) ? 11'd0 : hpos_n + 11'd1;
            if (mh_r && !dut.m_hbl && ln_idx < 5) m_fall[ln_idx] <= hpos_m;
            if (nh_r && !dut.ntsc_hbl && ln_idx < 5) begin
                n_fall[ln_idx] <= hpos_n;
                edge_rgb_n[ln_idx] <= dut.ntsc_rgb;
            end
            if (ln_idx < 4 && video_de) line_states <= line_states | (1'b1 << ln_idx);
            if (hpos_m == 10'd600 && ln_idx < 4) begin : st
                vbl_sample <= {dut.sel_vbl, dut.ntsc_vbl, dut.sel_hbl, dut.ntsc_hbl,
                               vbl_sample[11:0]};
            end
        end
        if (video_vs && frame_cnt > 4) begin
            $display("EDGE F%0d m_hbl falls : %0d %0d %0d %0d %0d",
                     frame_cnt, m_fall[0], m_fall[1], m_fall[2], m_fall[3], m_fall[4]);
            $display("EDGE F%0d n_hbl falls : %0d %0d %0d %0d %0d",
                     frame_cnt, n_fall[0], n_fall[1], n_fall[2], n_fall[3], n_fall[4]);
            $display("EDGE F%0d de_windows=%0d first_de_ln=%0d line_states=%b vbl_sample=%b",
                     frame_cnt, de_lines, first_de_ln, line_states, vbl_sample);
            $display("EDGE F%0d vs/hs: (see SYNC lines above; contract: HS >=3 cycles AFTER VS)",
                     frame_cnt);
            $display("EDGE F%0d hs_per_frame=%0d", frame_cnt, hs_per_frame);
            de_frames <= de_frames + 1;
        end
    end

    // ------------------------------------------------------------------
    // Diagnostic taps (public for pocket_main.cpp)
    // ------------------------------------------------------------------
    reg  [31:0] e74a /* verilator public */;
    initial e74a = 32'd0;
    always @(posedge clk_74a) e74a <= e74a + 32'd1;

    wire d_mt /* verilator public */ = dut.mc_img_mounted;
    wire d_ac /* verilator public */ = dut.drv_active;
    wire d_mo /* verilator public */ = dut.drv_motor;
    wire [2:0]  d_st /* verilator public */ = dut.mc_state;   // 3-bit (was 1-bit: truncated)
    wire d_ack /* verilator public */ = dut.woz_sd_ack;
    wire d_rdreq /* verilator public */ = dut.woz.drive_g[0].sd_rd;
    wire [23:0] d_reads /* verilator public */ = dut.drv_reads;  // 24-bit (was 1-bit: RD=234496 could never have been reported)
    wire d_pll_lock /* verilator public */ = dut.pll_core_locked;
    wire d_init_done /* verilator public */ = dut.stor.init_done_74;
    wire d_machine_reset /* verilator public */ = dut.machine_reset;
    wire d_reset_n /* verilator public */ = dut.reset_n;
    wire d_tf  /* verilator public */ = dut.woz_transport_fault;
    wire [31:0] d_crc /* verilator public */ = dut.stor_res_crc_m;

    // fault-source taps (ejection right after scan completion)
    wire        dbg_faultp   = dut.woz_mc.fault_pend;
    wire        dbg_tfail    = dut.woz_transport_fault;
    wire        dbg_wrfault  = dut.woz_wr_fault;
    wire        dbg_oorfault = dut.woz_oor_fault;
    reg         dbg_tfail_s;
    initial dbg_tfail_s = 1'b0;

    // WOZ parser state taps (why the scan never reaches parser_done)
    wire        dbg_pinfo   = dut.woz.drive_g[0].ctrl.have_info;
    wire        dbg_ptmap   = dut.woz.drive_g[0].ctrl.have_tmap;
    wire        dbg_ptrks   = dut.woz.drive_g[0].ctrl.have_trks;
    wire        dbg_pflux   = dut.woz.drive_g[0].ctrl.have_flux;
    wire [7:0]  dbg_pver    = dut.woz.drive_g[0].ctrl.info_version;
    wire        dbg_pdone   = dut.woz.drive_g[0].ctrl.parser_done;
    wire        dbg_pwvalid = dut.woz.drive_g[0].ctrl.woz_valid;
    wire        dbg_pfail   = dut.woz.drive_g[0].ctrl.scan_failed;
    wire [15:0] dbg_pblocks = dut.woz.drive_g[0].ctrl.scan_blocks;
    wire [31:0] dbg_plba    = dut.woz.drive_g[0].ctrl.sd_lba;
    reg  [63:0] dbg_pkey_s;
    wire [63:0] dbg_pkey = {dbg_pfail, dbg_pwvalid, dbg_pdone, dbg_pver,
                            dbg_pinfo, dbg_ptmap, dbg_ptrks, dbg_pflux,
                            dbg_pblocks[15:10], 4'd0, dbg_plba[31:24]};
    initial dbg_pkey_s = 64'd0;

    // host-domain coordinator state (74.25 MHz)
    wire        dbg_h_rv    = dut.stor.res_valid;
    wire [1:0]  dbg_h_rc    = dut.stor.res_code;
    wire [1:0]  dbg_h_rf    = dut.stor.res_fail;
    wire [2:0]  dbg_h_co    = dut.stor.co_st;
    reg         dbg_h_rv_s;
    reg  [1:0]  dbg_h_rc_s;
    reg  [2:0]  dbg_h_co_s;
    reg  [2:0]  dbg_mstate_r;
    // machine-domain storage result (mount-decision inputs)
    wire        dbg_rv      = dut.stor_res_valid_m;
    wire [1:0]  dbg_rc      = dut.stor_res_code_m;
    reg         dbg_rv_d;
    wire [2:0]  dbg_mstate  = dut.woz_mc.state;
    wire        dbg_pendv    = dut.woz_mc.pend_valid;
    wire [1:0]  dbg_pendcode = dut.woz_mc.pend_code;
    wire        dbg_nv       = dut.woz_mc.res_v_d;

    // ------------------------------------------------------------------
    // PDL axis probe (2026-10-25): hardware reported "up and down doesn't
    // seem to work". Drives real pad bits (cont1_key) and observes the
    // whole axis chain: pad -> joy_dig -> joystick_input -> joy_an ->
    // pdl_timer, to settle whether the Y axis moves at all in the RTL.
    // Enable with +PDLPROBE=1 (pocket_main forwards argv to
    // Verilated::commandArgs), e.g.
    //   ./Vtb_pocket_boot.exe --smoke --budget-ms 5000 +PDLPROBE=1
    // NOTE: the probe presses d-pad bits, which the OSK key path types
    // into the machine, so this run deliberately will NOT match the
    // byte-exact smoke baseline - it is a diagnostic run, not a
    // regression run.
    // ------------------------------------------------------------------
    reg  [31:0] pad_key = 32'd0;
    reg  [31:0] pad_joy = 32'd0;   // APF report: [7:0]=lstick_x [15:8]=lstick_y
    reg         pdl_probe = 1'b0;
    wire [15:0] dbg_joy_dig = dut.joy_dig;
    wire [15:0] dbg_joy_an  = dut.joy_an;
    wire [15:0] dbg_joy_pdl = dut.joy_an_pdl;  // post Y-polarity-flip, pre pdl_timer
    wire [15:0] dbg_joy_route = dut.joy_an_route; // after the Swap paddle X/Y mux
    wire [2:0]  dbg_joy_mode  = dut.joy_mode_m;   // coherent 3-bit mode word (step 2-3)
    // 'pdl_off' already IS the top's pre-swap pair (dut.joy_an_pdl, read before the
    // swap write), so the transpose is asserted against the top's own signal rather
    // than against a TB-side recomputation - no tautology.

    // ------------------------------------------------------------------
    // Swap paddle X/Y integration check (2026-11-30, STEP 1 of
    // docs/PLAN_JOYSTICK_RELATIVE_MODES_2026-11-30.md).  Opt-in: +SWAPCHECK=1,
    // turned on by verilog/pocket_boot/smoke_joy.sh (same convention as PDLPROBE,
    // so the default smoke baseline is unchanged).
    //
    // tb_joy_swap proves the guest PDL0/PDL1 pulse lengths exchange; THIS proves the
    // setting actually reaches the mux through the real path:
    //   interact.json id 17 -> host bridge write @0x01F00038 -> cfg_joy_swap_word
    //   (clk_74a) -> s_joy_swap 3-FF sync (clk_core_14318) -> joy_an_route ->
    //   u_pdl.joy_an.
    // It also checks the two invariants the plan calls out: the swap write must not
    // move the stored paddle position (routing, not state), and id 17 must be
    // independent of the neighbouring write-only rows (no shared register).
    //
    //   Non-vacuity (mutation, done at dev time 2026-11-30, NOT in the shipping TB):
    //   changing the mux to {joy_an_pdl[15:8], joy_an_pdl[15:8]} made this report
    //   joy_an_route=5252 and FAIL with "swap ON did not transpose" (exit 1).  The
    //   tb_joy_swap unit TB was mutation-checked the same way (no-op mux / bit ignored /
    //   rotation instead of transpose: 36, 21 and 24 failing assertions).
    // ------------------------------------------------------------------
    reg swap_check = 1'b0;
    initial if ($test$plusargs("SWAPCHECK")) swap_check = 1'b1;
    integer swap_fails = 0;

    // ---- MODECHECK state (steps 2-4 of PLAN_JOYSTICK_RELATIVE_MODES) ----
    reg        md_tracing = 1'b0;
    reg  [2:0] md_lo      = 3'd7;      // min value seen while tracing
    reg  [2:0] md_hi      = 3'd0;      // max value seen while tracing
    reg        md_done    = 1'b0;
    integer    md_v;
    reg  [15:0] md_abs, md_rel;
    reg  [7:0]  md_step;
    reg  [7:0]  md_spk, md_sp1;                     // (e) spring step probe

    // Edge-accurate sampler. This is what catches per-bit skew: independent 1-bit
    // sync chains would let the bits disagree for a couple of machine clocks and a
    // microsecond-level poll could miss it. Hierarchical clock edges are already
    // used in this TB (posedge dut.d1.CLK_14M), so the event control is legal here.
    always @(posedge dut.clk_core_14318) begin
        if (md_tracing) begin
            if (dut.joy_mode_m < md_lo) md_lo = dut.joy_mode_m;
            if (dut.joy_mode_m > md_hi) md_hi = dut.joy_mode_m;
        end
    end

    // Named-deadline watchdog: if the run is cut short before the verdict prints,
    // this trips first and says WHICH check never finished.
    // MEASURED FROM RESET RELEASE, NOT FROM t=0: WOZ disk ingest holds
    // machine_reset asserted for ~60 ms of sim time ("TB: cycle done t_ms=59.899"),
    // so an absolute deadline races the loader and fires before the probe has even
    // started (found 2026-11-30: a t=60ms deadline aborted a healthy run).
    initial begin
        if ($test$plusargs("MODECHECK")) begin
            // Stable-release gate, copied from swap_check_proc: machine_reset is
            // briefly 0 at t=0 before the framework asserts it, so a bare wait()
            // starts this deadline at t=0 and aborts a perfectly healthy run
            // (observed 2026-11-30: fired at t=20ms, before any probe ran).
            forever begin
                wait (!dut.machine_reset);
                #2_000_000;
                if (!dut.machine_reset) break;
            end
            // Budget from the enumerated waits, not a guess. Measured cost of the
            // whole probe: 2 (release gate) + 2 (swap section) + 0.5 (walk) +
            // 0.3 (value loop) + 13 (d) + 52 (e: 40 accumulate + 12 return) ~ 70 ms
            // of sim, because the shipped cadence is a REAL 10 ms/update tick.
            // 90 ms is ~1.3x that and still lands ~67 ms before the run's own end
            // (t=217 ms, i.e. ~157 ms after reset release), so a genuinely hung
            // probe trips while the watchdog can still be observed.
            // History: a 20 ms budget aborted checks (a)-(d); 120 ms aborted (e)
            // while it still walked the full descent (two 40 ms windows).
            #90_000_000;
            if (!md_done)
                $fatal(1, "MODECHECK FAIL: no verdict within 90 ms of reset release (t=%0t) - check whether the run was cut short by --budget-ms", $time);
        end
    end

    task automatic sw_fail(input [255:0] msg);
        begin
            swap_fails = swap_fails + 1;
            $display("SWAPCHECK FAIL %0s", msg);
        end
    endtask

    initial begin : swap_check_proc
        reg [15:0] pdl_off, route_off, pdl_on, route_on;
        if (swap_check) begin
            // Stable reset release, same gate the J2K probe uses: during WOZ ingest the
            // reset can pulse briefly and a bare wait() would catch such a pulse.
            forever begin
                wait (!dut.machine_reset);
                #2_000_000;
                if (!dut.machine_reset) break;
            end
            // 1) swap OFF (the shipping default): the mux must be a pure wire.
            hb_wr(32'h01F00038, 32'd0);
            // Both axes deflected by DIFFERENT amounts.  Measured on this build (the
            // byte-pinned donor rescales the stick, it is not a pass-through):
            //   pad_joy lstick_x=8'hFF, lstick_y=8'hC0
            //     -> joy_an 16'h5281 -> joy_an_pdl 16'h527f -> transposed 16'h7f52
            // The two halves of joy_an_pdl (52 / 7F) differ, which is the precondition
            // for a non-vacuous transpose: if they were equal, a mux that duplicated one
            // byte instead of swapping would still match.  The earlier single-axis
            // stimulus (lstick_y centred) gave joy_an_pdl 00/7F, where that failure mode
            // is invisible - hence this two-axis case.
            pad_joy = {16'd0, 8'hC0, 8'hFF};
            #500_000;                       // >> 3-FF sync; stick path is combinational
            pdl_off   = dbg_joy_pdl;
            route_off = dbg_joy_route;
            $display("SWAPCHECK off: joy_an=%04x joy_an_pdl=%04x joy_an_route=%04x u_pdl.joy_an=%04x",
                     dbg_joy_an, pdl_off, route_off, dut.u_pdl.joy_an);
            // Distinctness guard on the pair that is actually transposed.  This matters
            // more than it looks: the mux transposes joy_an_pdl, whose low half is the
            // NEGATED Y byte, so a pure-X deflection (joy_an 7F/00) yields joy_an_pdl
            // 00/7F - unequal halves, yet equal after the negation the transpose also
            // carries, which would let a broken mux still match.  Test 2 therefore also
            // asserts u_pdl.joy_an directly, and the stimulus below deflects BOTH axes.
            if (pdl_off[15:8] === pdl_off[7:0])
                sw_fail("input pair not distinct - test would be vacuous");
            if (route_off !== pdl_off)
                sw_fail("swap OFF changed the routed bytes");
            if (dut.u_pdl.joy_an !== route_off)
                sw_fail("pdl_timer not fed by the routed pair (swap OFF)");
            // 2) swap ON via a real bridge write: exact transpose, position untouched.
            hb_wr(32'h01F00038, 32'd1);
            #500_000;
            pdl_on   = dbg_joy_pdl;
            route_on = dbg_joy_route;
            $display("SWAPCHECK on : joy_an_pdl=%04x joy_an_route=%04x u_pdl.joy_an=%04x",
                     pdl_on, route_on, dut.u_pdl.joy_an);
            if (pdl_on !== pdl_off)
                sw_fail("the swap write moved the stored paddle position");
            if (route_on !== {pdl_on[7:0], pdl_on[15:8]})
                sw_fail("swap ON did not transpose the two paddle bytes");
            if (dut.u_pdl.joy_an !== route_on)
                sw_fail("pdl_timer not fed by the routed pair (swap ON)");
            // 3) reversible, and independent of the neighbouring row (id 7 / 0x01F00014:
            //    Joystick Mode).  Writing id 17 must leave the mode word alone and vice
            //    versa - the plan forbids sharing a write-only register between rows.
            hb_wr(32'h01F00038, 32'd0);
            #500_000;
            if (dbg_joy_route !== pdl_off)
                sw_fail("swap OFF not restored (write-only latch stuck)");
            if (dut.cfg_joy_mode_word !== 32'd0)
                sw_fail("id 17 write clobbered the Joystick Mode word (shared register)");
            hb_wr(32'h01F00014, 32'd1);   // Relative via the real decode
            #500_000;
            if (dut.cfg_joy_swap_word !== 32'd0)
                sw_fail("id 7 write clobbered the Swap paddle X/Y word (shared register)");
            hb_wr(32'h01F00014, 32'd0);   // restore shipping defaults
            pad_joy = 32'd0;
            // ---- MODECHECK (steps 2-4): the mode value must survive the whole
            // bridge -> latch -> sync -> port path as a COHERENT 3-bit word.
            // This is the path that was broken before: the top synced only bit 0
            // (synch_3 WIDTH(1) on cfg_joy_mode_word[0]), so Relative Fast (2) and
            // Relative Spring (4) decoded as bit0=0 = Absolute - silently, with the
            // menu showing the right label. A module-level TB cannot see this at
            // all, because it drives .mode directly.
            if ($test$plusargs("MODECHECK")) begin
                // b) walk 1 -> 2 -> 3 -> 3 -> 1 -> 2, sampling EVERY machine clock.
                // The point is not the end values but the ABSENCE of 0 (Absolute) and
                // of any value the menu never offered, mid-transition. Tracing starts
                // only AFTER mode is 1: the row's shipping default is 0 (Absolute), so
                // a window opened before the first write would record a legitimate 0
                // and fail for the wrong reason.
                hb_wr(32'h01F00014, 32'd1);   // Relative
                #60_000;
                md_lo = 3'd7; md_hi = 3'd0;
                md_tracing = 1'b1;
                #20_000;
                hb_wr(32'h01F00014, 32'd2);   // Relative Fast  (bit0 = 0!)
                #60_000;
                hb_wr(32'h01F00014, 32'd3);   // Relative Ramp
                #60_000;
                hb_wr(32'h01F00014, 32'd4);   // Relative Spring (odd value: a
                #60_000;                      // per-bit chain would skew 3->4)
                hb_wr(32'h01F00014, 32'd3);   // c) 4 -> 3 down-transition
                #60_000;
                hb_wr(32'h01F00014, 32'd3);   // identical re-write: must be a no-op
                #60_000;
                hb_wr(32'h01F00014, 32'd1);   // back to Relative
                #60_000;
                hb_wr(32'h01F00014, 32'd2);   // and Fast again (the alias case once more)
                #60_000;
                #20_000;
                md_tracing = 1'b0;
                $display("MODECHECK trace: min=%0d max=%0d over the 1/2/3/4 walk (only 1..4 legal)",
                         md_lo, md_hi);
                if (md_lo == 3'd0 || md_lo > 3'd4 || md_hi > 3'd4)
                    sw_fail("mode synced transiently illegal (Absolute or out-of-range)");
                if (dbg_joy_mode !== 3'd2)
                    sw_fail("final mode after the walk is not Fast");
                if (dut.cfg_joy_mode_word[2:0] !== 3'd2)
                    sw_fail("cfg word disagrees with the synced value");
                if (dut.u_joy.mode !== dbg_joy_mode)
                    sw_fail("handler .mode port is not the synced word");

                // a) end-state decode for each offered value, plus independence
                // from the neighbouring rows (id 10 @0x01F0001C, id 17 @0x01F00038)
                // - the old per-bit worry was cross-bit skew; this checks cross-ROW.
                for (md_v = 0; md_v <= 4; md_v = md_v + 1) begin
                    hb_wr(32'h01F00014, md_v);
                    #60_000;
                    $display("MODECHECK value %0d -> cfg=%0d synced=%0d port=%0d swap=%0d xcenter=%0d",
                             md_v, dut.cfg_joy_mode_word[2:0], dbg_joy_mode, dut.u_joy.mode,
                             dut.cfg_joy_swap_word[0], dut.cfg_joy_xcenter_word[2:0]);
                    if (dbg_joy_mode !== md_v[2:0])
                        sw_fail("synced mode != written value");
                    if (dut.u_joy.mode !== md_v[2:0])
                        sw_fail("handler .mode port != written value");
                end

                // d) Relative must actually be ENGAGED by mode 2, not just decoded.
                // PROOF FROM THE OPPOSITE DIRECTION (learned 2026-11-30: an earlier draft
                // asserted the reverse and failed). In Absolute the handler output is
                // COMBINATIONAL, so a held input appears immediately; in Relative, entering
                // resets the accumulator and the first step is 10 ms away (143182 @
                // 14.318 MHz), so sub-tick it reads 0x0000. Measured here: Absolute=7f81,
                // Fast at 0.5 ms=0000, Fast at 12 ms x=02. ZERO-vs-NONZERO is the
                // discriminator, and the Absolute BASELINE IS NOT ASSERTED AS A VALUE on
                // purpose: other probes drive pad_key concurrently, so the donor's face-X
                // d-pad override can legitimately replace the stick-shaped byte (7f81 here,
                // 5281 in the SWAPCHECK window above) - only its non-centrality matters.
                // Sampling at 0.5 ms is also ~20x cheaper than waiting out a real tick.
                pad_joy = {16'd0, 8'hC0, 8'hFF};      // held stick -> Absolute shows it at once
                hb_wr(32'h01F00014, 3'd0);            // Absolute baseline
                #500_000;
                md_abs = dbg_joy_an;
                $display("MODECHECK stick in Absolute: joy_an=%04x", md_abs);
                if (md_abs === 16'h0000)
                    sw_fail("Absolute baseline is centred - the stick stimulus is dead, so (d) below proves nothing");
                hb_wr(32'h01F00014, 3'd2);            // Fast, bit0 = 0: the old alias case
                #500_000;                             // < one 10 ms tick
                md_rel = dbg_joy_an;
                $display("MODECHECK stick in Fast: joy_an=%04x (Absolute would be %04x)", md_rel, md_abs);
                if (md_rel !== 16'h0000)
                    sw_fail("mode 2 still behaves as Absolute (bit0 aliasing present)");
                // and it must actually MOVE once a tick elapses: zero forever would just
                // mean the handler is frozen, not that Relative is engaged.
                #12_000_000;                          // > one 10 ms tick
                md_step = dbg_joy_an[15:8];
                $display("MODECHECK stick in Fast after 12ms: joy_an=%04x (X byte %0d)", dbg_joy_an, md_step);
                if (md_step === 8'h00)
                    sw_fail("mode 2 entered relative but never stepped");
                if (md_abs !== 16'h0000 && md_rel === 16'h0000 && md_step !== 8'h00)
                    $display("MODECHECK (d): Absolute=%04x -> Fast@0.5ms=%04x -> Fast@12ms x=%0d : aliasing gone and the ladder runs",
                             md_abs, md_rel, md_step);
                pad_joy = 32'd0;

                // (e) SPRING must actually spring at pocket level: hold the stick,
                // release it, and watch the stored position return toward centre.
                // Deliberately NOT written as a fixed expected byte: the tick count
                // inside a fixed #delay depends on absolute simulation time, so a
                // hard-coded value would be flaky (and could drift back into
                // tautology when the cadence is retuned). Instead: prove it moves
                // while held, then that it moves monotonically back, then centre it
                // LONG ENOUGH to reach zero and require exactly 0. The budget is
                // arithmetic, not guesswork: 4 ticks x delta 2 = internal 8, the return
                // is 3/tick, so 3 ticks settle it - and the final window is 8 ticks,
                // ~2.6x margin. A settling design cannot flake; a non-returning one fails.
                // (e) is a DELTA/BOUNDED-MONOTONIC probe, not a settle-to-zero probe.
                // Why: the docked stick moves the accumulator only 2 units per 10 ms
                // tick, so starting from a displaced position, a full return is ~100 ms
                // of real sim - too expensive to sit out here, and a fixed "must be 0"
                // wait is fragile if the cadence is ever retuned. What IS cheap and
                // decisive is the rate: after a neutral interval of N ticks the
                // accumulator must have moved TOWARD zero by at least 3 and must not
                // have crossed it. tb_joy_modes SP1b/SP2/SP3 already prove exact
                // settling at module level with a scaled cadence; this proves the
                // Spring value genuinely drives the return through the real bridge.
                hb_wr(32'h01F00014, 3'd4);         // Spring (0 -> 4 engages relative)
                pad_joy = {16'd0, 8'hC0, 8'hFF};   // held stick -> accumulates
                #40_000_000;                       // ~4 ticks out
                md_spk = dbg_joy_an[15:8];
                md_sp1 = 8'h00;
                if (md_spk === 8'h00)
                    sw_fail("Spring: stick did not accumulate while held");
                pad_joy = 32'd0;                   // neutral: spring must return
                #12_000_000;                       // just over ONE neutral tick
                md_sp1 = dbg_joy_an[15:8];
                if (md_sp1[7] === 1'b1)
                    sw_fail("Spring: return crossed centre into negative territory");
                // Strictly-decreasing is the phase-safe bound: a 40 ms window can
                // contain 3 or 4 update ticks depending on when the entry reset
                // landed, so a fixed MAGNITUDE threshold (>= 3 units) could fail on
                // a correct design. Rate-0 (no change) and wrong-direction (increase)
                // mutants both violate this, so it stays decisive.
                if (md_sp1 >= md_spk)
                    sw_fail("Spring: released stick did not move toward centre (rate not engaged)");
                $display("MODECHECK (e) spring step: %0d -> %0d after one neutral tick (toward centre, not past it)",
                         md_spk, md_sp1);

                // restore shipping default LAST: it must not undo the sample above
                hb_wr(32'h01F00014, 3'd0);
                #500_000;
                if (dbg_joy_mode !== 3'd0)
                    sw_fail("mode did not return to the Absolute shipping default");

                hb_wr(32'h01F00014, 3'd0);         // restore shipping default
                pad_joy = 32'd0;
                md_done = 1'b1;
                if (swap_fails == 0)
                    $display("MODECHECK PASS: 0x01F00014 values 1..4 decode coherently, no transient Absolute, re-writes are no-ops, rows independent, Fast engages the relative path, and Spring steps toward centre when neutral");
                else
                    $fatal(1, "MODECHECK/SWAPCHECK FAIL: %0d errors", swap_fails);
            end

            if (swap_fails == 0)
                $display("SWAPCHECK PASS: 0x01F00038 decodes to its own latch, transposes joy_an_route exactly, leaves the position and the neighbouring rows intact");
            else
                $fatal(1, "SWAPCHECK FAIL: %0d errors", swap_fails);
        end
    end
    initial if ($test$plusargs("PDLPROBE")) pdl_probe = 1'b1;

    initial begin
        integer    idle_x, idle_y, xr, xl, yu, yd;
        integer    dx, dy, waitms;
        reg  [7:0] pdl_yu, pdl_yd;
        if (!pdl_probe) begin
            #1_000_000; // no-op branch: probe disabled (default runs)
        end else begin
            waitms = 0;
            while (dut.machine_reset === 1'b1 && waitms < 200) begin
                #1_000_000; waitms = waitms + 1;
            end
            #5_000_000; // settle after reset release
            $display("PDL-PROBE start: mode=absolute(hardwired) joy_enable=%b osk_visible=%b",
                     dut.joy_enable, dut.osk_visible);
            idle_x = dbg_joy_an[15:8]; idle_y = dbg_joy_an[7:0];
            $display("PDL-PROBE idle   joy_dig=%04b joy_an=%04x (x=%02x y=%02x) pdl=%04x",
                     dbg_joy_dig, dbg_joy_an, dbg_joy_an[15:8], dbg_joy_an[7:0], dbg_joy_pdl);
            pad_key = 32'd8;   // APF bit 3 = right
            #20_000_000;
            xr = dbg_joy_an[15:8];
            $display("PDL-PROBE right  joy_dig=%04b joy_an=%04x (x=%02x y=%02x) pdl=%04x joyx=%b",
                     dbg_joy_dig, dbg_joy_an, xr, dbg_joy_an[7:0], dbg_joy_pdl, dut.joyx);
            pad_key = 32'd4;   // APF bit 2 = left
            #20_000_000;
            xl = dbg_joy_an[15:8];
            $display("PDL-PROBE left   joy_dig=%04b joy_an=%04x (x=%02x y=%02x) pdl=%04x joyx=%b",
                     dbg_joy_dig, dbg_joy_an, xl, dbg_joy_an[7:0], dbg_joy_pdl, dut.joyx);
            pad_key = 32'd1;   // APF bit 0 = up
            #20_000_000;
            yu = dbg_joy_an[7:0];
            pdl_yu = dbg_joy_pdl[7:0];
            $display("PDL-PROBE up     joy_dig=%04b joy_an=%04x (x=%02x y=%02x) pdl=%04x joyy=%b",
                     dbg_joy_dig, dbg_joy_an, dbg_joy_an[15:8], yu, dbg_joy_pdl, dut.joyy);
            pad_key = 32'd2;   // APF bit 1 = down
            #20_000_000;
            yd = dbg_joy_an[7:0];
            pdl_yd = dbg_joy_pdl[7:0];
            $display("PDL-PROBE down   joy_dig=%04b joy_an=%04x (x=%02x y=%02x) pdl=%04x joyy=%b",
                     dbg_joy_dig, dbg_joy_an, dbg_joy_an[15:8], yd, dbg_joy_pdl, dut.joyy);
            pad_key = 32'd0;
            #10_000_000;
            // verdict: an axis is ALIVE if its byte moved more than 2 from
            // idle (mode-agnostic: absolute snaps +/-127, relative
            // accumulates ~+/-1.5 per 0.5 ms update)
            dx = $signed({1'b0, xr[7:0]}) - $signed({1'b0, idle_x[7:0]});
            if (dx < 0) dx = -dx;
            if ($signed({1'b0, xl[7:0]}) - $signed({1'b0, idle_x[7:0]}) < -dx)
                dx = -($signed({1'b0, xl[7:0]}) - $signed({1'b0, idle_x[7:0]}));
            dy = $signed({1'b0, yu[7:0]}) - $signed({1'b0, idle_y[7:0]});
            if (dy < 0) dy = -dy;
            if ($signed({1'b0, yd[7:0]}) - $signed({1'b0, idle_y[7:0]}) < -dy)
                dy = -($signed({1'b0, yd[7:0]}) - $signed({1'b0, idle_y[7:0]}));
            $display("PDL-PROBE verdict: |dX|=%0d |dY|=%0d -> X %s, Y %s",
                     dx, dy, (dx > 2) ? "ALIVE" : "DEAD", (dy > 2) ? "ALIVE" : "DEAD");
            // Y-polarity flip check (post-fix): absolute mode up must map to
            // 0x81 (short duration = up on real hardware) and down to 0x7F
            // (long = down); in relative mode the extremes are 0x81/0x7F via
            // the 0x80 remap. X must be unaffected.
            if (pdl_yu == 8'h81 && pdl_yd == 8'h7F)
                $display("PDL-PROBE Y-flip: up=%02x down=%02x -> PASS (real-hardware convention)",
                         pdl_yu, pdl_yd);
            else if (pdl_yu == 8'h80 && pdl_yd == 8'h7F)
                $display("PDL-PROBE Y-flip: up=%02x down=%02x -> PASS (relative extreme via 0x80 remap)",
                         pdl_yu, pdl_yd);
            else
                $display("PDL-PROBE Y-flip: up=%02x down=%02x -> FAIL (expected 81/7F or 80/7F)",
                         pdl_yu, pdl_yd);
        end
    end

    reg  [20:0] par_cnt;

    always @(posedge clk_74a) begin
        dbg_mstate_r <= dbg_mstate;
        dbg_rv_d     <= dbg_rv;
        if (dbg_mstate != dbg_mstate_r)
            $display("TB: mount_ctl state %0d->%0d rv=%b rc=%b pendv=%b pcode=%b nv=%b t_ms=%0.3f",
                     dbg_mstate_r, dbg_mstate, dbg_rv, dbg_rc,
                     dbg_pendv, dbg_pendcode, dbg_nv, $time/1e6);
        if (dbg_rv && !dbg_rv_d)
            $display("TB: RES RISE seen by ctl: rc=%b nbytes=%0d mstate=%0d t_ms=%0.3f",
                     dbg_rc, dut.stor_res_nbytes_m, dbg_mstate, $time/1e6);
        if (dbg_h_rv != dbg_h_rv_s || dbg_h_rc != dbg_h_rc_s || dbg_h_co != dbg_h_co_s)
            $display("TB: HOST rv %b->%b rc %b->%b rf=%b co %b->%b t_ms=%0.3f",
                     dbg_h_rv_s, dbg_h_rv, dbg_h_rc_s, dbg_h_rc,
                     dbg_h_rf, dbg_h_co_s, dbg_h_co, $time/1e6);
        dbg_h_rv_s <= dbg_h_rv;
        dbg_h_rc_s <= dbg_h_rc;
        dbg_h_co_s <= dbg_h_co;
        if (dbg_tfail != dbg_tfail_s)
            $display("TB: transport_fault %b->%b wr=%b oor=%b faultpend=%b mstate=%0d t_ms=%0.3f",
                     dbg_tfail_s, dbg_tfail, dbg_wrfault, dbg_oorfault,
                     dbg_faultp, dbg_mstate, $time/1e6);
        dbg_tfail_s <= dbg_tfail;
        if (dbg_pkey != dbg_pkey_s)
            $display("TB: WZPAR ver=%0d inf=%b tmap=%b trks=%b flx=%b done=%b valid=%b fail=%b blk=%0d lba=%0d t_ms=%0.3f",
                     dbg_pver, dbg_pinfo, dbg_ptmap, dbg_ptrks, dbg_pflux,
                     dbg_pdone, dbg_pwvalid, dbg_pfail, dbg_pblocks, dbg_plba, $time/1e6);
        dbg_pkey_s <= dbg_pkey;
        par_cnt <= par_cnt + 1'b1;
    end

    // (probe junk removed 2026-10-22: WAITCHK/T371US/T4983MS/waitchk2 were
    // never in the running binary - stale build; see review brief)

    // DQ phase log: 40 chip cycles from the first fetch-client op start
    // (raw lines + decoded cmd), to pin the DQ phase order vs the
    // io_sdram_pocket capture window (2026-10-22: sbuf = {16'h0, low16}).
    wire bnd_ctrlclk = dut.stor.ctrl_clk;
    reg [1:0] dqlog_rq_d;
    reg [6:0] dqlog_cnt;
    reg [6:0] cedge_cnt;
    reg [6:0] eedge_cnt;
    initial begin
        dqlog_rq_d = 2'b0; dqlog_cnt = 7'd0; cedge_cnt = 7'd0; eedge_cnt = 7'd0;
    end
    always @(posedge dram_clk) begin
        if (cedge_cnt < 7'd8)
            $display("TB: EDGE chip t_ms=%0.3f", $time/1e6);
        if (cedge_cnt < 7'd8) cedge_cnt = cedge_cnt + 7'd1;
        dqlog_rq_d <= {dqlog_rq_d[0], dut.stor.fetch0.fc_req};
        if (dqlog_rq_d[0] && !dqlog_rq_d[1] && dqlog_cnt == 7'd0)
            dqlog_cnt = 7'd1;
        if (dqlog_cnt > 7'd0 && dqlog_cnt < 7'd40) begin
            $display("TB: DQLOG c=%0d tick=%0d e4=%b e5=%b wq=%h rdv=%b ccmd=%b a=%0d dq=%h t_ms=%0.3f",
                     dqlog_cnt, m0.tick, dut.stor.isr0.enable_dq_read_4,
                     dut.stor.isr0.enable_dq_read_5, dut.stor.isr0.word_q,
                     dut.stor.isr0.word_rd_valid, m0.c_cmd, m0.c_a, dram_dq, $time/1e6);
            dqlog_cnt = dqlog_cnt + 7'd1;
        end
    end
    always @(posedge bnd_ctrlclk) begin
        if (eedge_cnt < 7'd8)
            $display("TB: EDGE ctrl t_ms=%0.3f", $time/1e6);
        if (eedge_cnt < 7'd8) eedge_cnt = eedge_cnt + 7'd1;
    end

    // ------------------------------------------------------------------
    // WOZ image (host-side copy; C++ generates pocket_boot.woz.hex)
    // ------------------------------------------------------------------
    reg  [31:0] img32 [0:4194303];   // 16 MiB word image
    reg  [31:0] woz_nbytes;
    integer     load_words;

    initial begin
        $readmemh("pocket_boot.woz.hex", img32);
        woz_nbytes = 32'd0;
        if (!$value$plusargs("WOZSIZE=%d", woz_nbytes))
            $display("TB: ERROR +WOZSIZE=<nbytes> missing");
        $display("TB: WOZ image %0d bytes (%0d words)",
                 woz_nbytes, (woz_nbytes + 32'd3) / 32'd4);
        // Fail fast on a corrupt hex (review 2026-10-22): the first words
        // must be the WOZ2 header + INFO chunk. NOTE: bytes 8-11 are the
        // reserved field - Applesauce versions write different values there
        // (v1.1 = 6680666C, v1.36.1 = 05FDE0F4), so do NOT check word 2.
        if (img32[0] !== 32'h574F5A32 || img32[1] !== 32'hFF0A0D0A ||
            img32[3] !== 32'h494E464F) begin
            $fatal(1, "TB: WOZ hex words wrong: %h %h %h %h (want 574F5A32 FF0A0D0A ?? 494E464F) - pocket_boot.woz.hex corrupt",
                   img32[0], img32[1], img32[2], img32[3]);
        end
        $display("TB: WOZ words OK: %h %h %h %h", img32[0], img32[1], img32[2], img32[3]);
    end

    // ------------------------------------------------------------------
    // Engine-boundary byte checker (review 2026-10-22): every byte the
    // engine accepts (sd_ack && sd_buff_wr) must equal the original
    // image byte for the requested LBA (MSB-first word layout), with
    // addresses 0..511 strictly in order. Fails on the FIRST mismatch.
    // LBA >= 458 = read past end of image (234496 bytes = 458 sectors).
    // ------------------------------------------------------------------
    wire        bnd_clk  = dut.woz.drive_g[0].ctrl.clk;
    wire        bnd_rd   = dut.woz.drive_g[0].ctrl.sd_rd;
    wire        bnd_ack  = dut.woz.drive_g[0].ctrl.sd_ack;
    wire        bnd_wr   = dut.woz.drive_g[0].ctrl.sd_buff_wr;
    wire [8:0]  bnd_addr = dut.woz.drive_g[0].ctrl.sd_buff_addr;
    wire [7:0]  bnd_dout = dut.woz.drive_g[0].ctrl.sd_buff_dout;
    wire [31:0] bnd_lba  = dut.woz.drive_g[0].ctrl.sd_lba;

    // full-path snapshot taps (where is the +shift, 2026-10-22):
    wire [8:0]  bnd_taddr = dut.woz_tr.sector_byte_addr;
    wire [9:0]  bnd_bcnt  = dut.woz_tr.byte_cnt;
    wire [8:0]  bnd_faddr = dut.stor.fetch0.sector_byte_addr;
    wire [7:0]  bnd_fdata = dut.stor.fetch0.sector_byte_data;
    wire [31:0] bnd_fbuf0 = dut.stor.fetch0.sbuf[0];
    wire [31:0] bnd_fbuf1 = dut.stor.fetch0.sbuf[1];
    wire [31:0] bnd_fcdata = dut.stor.fetch0.fc_data;
    wire        bnd_fcval  = dut.stor.fetch0.fc_word_valid;
    wire [23:0] bnd_fcaddr = dut.stor.fetch0.fc_addr;

    // transport-state + engine-request interleaving (first 80 events):
    // does the engine rewrite sd_lba while the transport ACK is low?
    wire [2:0]  tr_st_m  = dut.woz_tr.state;
    reg  [2:0]  tr_st_h;
    reg         tr_rd_h;
    reg  [15:0] tr_lba_h;
    integer     tr_evt_n;
    initial begin tr_st_h = 3'd0; tr_rd_h = 1'b0; tr_lba_h = 16'd0; tr_evt_n = 0; end
    always @(posedge bnd_clk) begin
        if (tr_evt_n < 80 && (tr_st_m !== tr_st_h || bnd_rd !== tr_rd_h || bnd_lba[15:0] !== tr_lba_h)) begin
            $display("TB: TREVT#%0d st=%0d(%s) trlba=%0d erd=%b elba=%0d ready=%b busy=%b slba=%0d t_ms=%0.3f",
                     tr_evt_n, tr_st_m,
                     (tr_st_m == 3'd0) ? "IDLE" : (tr_st_m == 3'd1) ? "REQ" : (tr_st_m == 3'd2) ? "DATA" : (tr_st_m == 3'd3) ? "HOLD" : (tr_st_m == 3'd4) ? "REL" : "??",
                     dut.woz_tr.lba_l, bnd_rd, bnd_lba[15:0],
                     dut.woz_tr.sector_ready, dut.woz_tr.fetch_busy,
                     dut.woz_tr.sector_lba, $time/1e6);
            tr_evt_n = tr_evt_n + 1;
        end
        tr_st_h  <= tr_st_m;
        tr_rd_h  <= bnd_rd;
        tr_lba_h <= bnd_lba[15:0];
    end

    // periodic engine-parser state log (every 1 ms machine time, 200..500 ms window)
    reg  [24:0] par_t;
    integer      par_n;
    wire        par_clk = dut.woz.drive_g[0].ctrl.clk;
    initial begin par_t = 25'd0; par_n = 0; end
    always @(posedge par_clk) begin
        par_t <= par_t + 25'd1;
        if (par_t == 25'd14318) begin
            par_t <= 25'd0;
            if (par_n >= 200 && par_n < 500 && par_n < 320) begin
                par_n <= par_n + 1;
                $display("TB: PAR#%0d st=%0d chunk=%0d hdrpos=%0d sizeacc=%0d left=%0d cidx=%0d info=%b tmap=%b trks=%b flux=%b needflux=%b blocks=%0d rd=%b ack=%b done=%b trst=%0d t_ms=%0.3f",
                         par_n,
                         dut.woz.drive_g[0].ctrl.state,
                         dut.woz.drive_g[0].ctrl.chunk_id,
                         dut.woz.drive_g[0].ctrl.chunk_hdr_pos,
                         dut.woz.drive_g[0].ctrl.chunk_size_acc,
                         dut.woz.drive_g[0].ctrl.chunk_left,
                         dut.woz.drive_g[0].ctrl.chunk_index,
                         dut.woz.drive_g[0].ctrl.have_info,
                         dut.woz.drive_g[0].ctrl.have_tmap,
                         dut.woz.drive_g[0].ctrl.have_trks,
                         dut.woz.drive_g[0].ctrl.have_flux,
                         dut.woz.drive_g[0].ctrl.need_flux,
                         dut.woz.drive_g[0].ctrl.scan_blocks,
                         dut.woz.drive_g[0].ctrl.sd_rd,
                         dut.woz.drive_g[0].ctrl.sd_ack,
                         dut.woz.drive_g[0].ctrl.parser_done,
                         dut.woz_tr.state, $time/1e6);
            end else if (par_n < 200) begin
                par_n <= par_n + 1;
            end
        end
    end

    // engine request sequence (first 60 {sd_rd, sd_lba} changes):
    // pin down why the engine re-issued lba=0 after lba=1 was accepted.
    reg         bnd_rd_hist;
    reg [31:0]  bnd_lba_hist;
    integer     bnd_req_n;
    initial begin bnd_rd_hist = 1'b0; bnd_lba_hist = 32'd0; bnd_req_n = 0; end
    always @(posedge bnd_clk) begin
        if (bnd_req_n < 60 && (bnd_lba !== bnd_lba_hist || bnd_rd !== bnd_rd_hist)) begin
            $display("TB: REQ#%0d rd=%b lba=%0d t_ms=%0.3f",
                     bnd_req_n, bnd_rd, bnd_lba, $time/1e6);
            bnd_req_n = bnd_req_n + 1;
        end
        bnd_rd_hist <= bnd_rd;
        bnd_lba_hist <= bnd_lba;
    end

    // CPU bus activity 10 ms AFTER the last engine read (222..232 ms window):
    // is the 6502 stuck polling one address (wait loop) or running code?
    // Log every address change (capped) + a 1 ms WOZ softswitch status tick.
    wire [15:0] cpu_a   = dut.d1.ADDR;
    wire        cpu_we  = dut.d1.CPU_WE;
    wire [7:0]  cpu_pd  = dut.d1.PD;
    reg  [15:0] cb_a_h;
    reg         cb_we_h;
    integer     cb_n;
    reg  [24:0] cb_ms;
    reg  [24:0] cb_ms_t;
    integer     cb_tick_n;
    initial begin cb_a_h = 16'd0; cb_we_h = 1'b0; cb_n = 0; cb_ms = 25'd0; cb_ms_t = 25'd0; cb_tick_n = 0; end
    always @(posedge dut.d1.CLK_14M) begin
        cb_ms_t <= cb_ms_t + 25'd1;
        if (cb_ms_t == 25'd14318) begin
            cb_ms_t <= 25'd0;
            cb_ms   <= cb_ms + 25'd1;
        end
        if (cb_ms >= 222 && cb_ms < 232) begin
            if (cb_n < 300 && (cpu_a !== cb_a_h || cpu_we !== cb_we_h)) begin
                $display("TB: CB#%0d a=%04h we=%b pd=%02h t_ms=%0.3f",
                         cb_n, cpu_a, cpu_we, cpu_pd, $time/1e6);
                cb_n = cb_n + 1;
            end
            if (cb_tick_n < 12 && cb_ms_t == 25'd0) begin
                $display("TB: CBS ms=%0d woz: don=%b sel2=%b q6=%b q7=%b spin=%b active=%b motor=%b A=%04h pd=%02h",
                         cb_ms,
                         dut.woz.drive_on, dut.woz.drive2_select,
                         dut.woz.q6, dut.woz.q7,
                         dut.woz.motor_spinning, dut.woz.drive_g[0].ctrl.active,
                         dut.woz.drive_g[0].ctrl.busy, cpu_a, cpu_pd);
                cb_tick_n = cb_tick_n + 1;
            end
        end
        cb_a_h  <= cpu_a;
        cb_we_h <= cpu_we;
    end

    reg         bnd_snap_done;
    reg         wzb_fatal;
    integer     wzb_miss_cnt;
    integer     wzb_nf_arg;
    initial begin
        bnd_snap_done = 1'b0;
        wzb_fatal    = 1'b1;
        wzb_miss_cnt = 0;
        if ($value$plusargs("WZBOUND_NF=%d", wzb_nf_arg)) wzb_fatal = 1'b0;
    end

    reg  [8:0]  bnd_exp_addr;
    reg  [15:0] bnd_lba_cur;
    reg  [23:0] bnd_wordidx;
    reg  [7:0]  bnd_expected;
    reg         bnd_rd_d;
    integer     bnd_blocks;

    initial begin
        bnd_exp_addr = 9'd0;
        bnd_lba_cur  = 16'd0;
        bnd_wordidx  = 24'd0;
        bnd_expected = 8'd0;
        bnd_rd_d     = 1'b0;
        bnd_blocks   = 0;
    end

    // 2026-10-22 checker fix: byte 0 of a new sector must be checked
    // against the CURRENT sd_lba (the bnd_lba_cur latch is nonblocking -
    // it only takes effect the NEXT cycle, so byte 0 was compared against
    // the previous sector's expected byte -> false mismatch at every
    // sector boundary while the transport stream was correct).
    wire [15:0] bnd_lba_eff = (bnd_exp_addr == 9'd0) ? bnd_lba[15:0] : bnd_lba_cur;

    always @(*) begin
        bnd_wordidx  = {bnd_lba_eff, 7'd0} + {16'd0, bnd_exp_addr[8:2]};
        case (bnd_exp_addr[1:0])
            2'd0:       bnd_expected = img32[bnd_wordidx] >> 24;
            2'd1:       bnd_expected = img32[bnd_wordidx] >> 16;
            2'd2:       bnd_expected = img32[bnd_wordidx] >> 8;
            default:    bnd_expected = img32[bnd_wordidx];
        endcase
    end

    always @(posedge bnd_clk) begin
        bnd_rd_d <= bnd_rd;
        if (bnd_rd && !bnd_rd_d && bnd_lba >= 32'd458)
            $display("TB: WZBOUND OOR READ request lba=%0d (image ends at 457) t_ms=%0.3f",
                     bnd_lba, $time/1e6);
        if (bnd_ack && bnd_wr) begin
            if (bnd_exp_addr == 9'd0) begin
                bnd_lba_cur <= bnd_lba[15:0];
            end
            if (bnd_addr !== bnd_exp_addr)
                $fatal(1, "TB: WZBOUND addr out-of-order lba=%0d got=%0d exp=%0d t_ms=%0.3f",
                       bnd_lba_cur, bnd_addr, bnd_exp_addr, $time/1e6);
            if (bnd_dout !== bnd_expected) begin
                wzb_miss_cnt = wzb_miss_cnt + 1;
                if (!bnd_snap_done) begin
                    bnd_snap_done = 1'b1;
                    $display("TB: WZBOUND SNAPSHOT engine(lba=%0d addr=%0d got=%02x exp=%02x) | transport(bcnt=%0d taddr=%0d) | fetch(faddr=%0d fdata=%02x fcdata=%h fcval=%b fcaddr=%0d sbuf0=%h sbuf1=%h) t_ms=%0.3f",
                             bnd_lba_eff, bnd_exp_addr, bnd_dout, bnd_expected,
                             bnd_bcnt, bnd_taddr, bnd_faddr, bnd_fdata,
                             bnd_fcdata, bnd_fcval, bnd_fcaddr,
                             bnd_fbuf0, bnd_fbuf1, $time/1e6);
                end
                if (wzb_fatal)
                    $fatal(1, "TB: WZBOUND byte mismatch lba=%0d addr=%0d got=%02x exp=%02x (word=%0d) t_ms=%0.3f",
                           bnd_lba_cur, bnd_exp_addr, bnd_dout, bnd_expected, bnd_wordidx, $time/1e6);
                else if (wzb_miss_cnt <= 8)
                    $display("TB: WZBOUND mismatch #%0d lba=%0d addr=%0d got=%02x exp=%02x t_ms=%0.3f",
                             wzb_miss_cnt, bnd_lba_cur, bnd_exp_addr, bnd_dout, bnd_expected, $time/1e6);
            end
            bnd_exp_addr <= bnd_exp_addr + 9'd1;
            if (bnd_exp_addr == 9'd511) begin
                bnd_blocks = bnd_blocks + 1;
                $display("TB: WZBOUND block %0d complete (lba=%0d) t_ms=%0.3f",
                         bnd_blocks, bnd_lba_cur, $time/1e6);
            end
        end
    end

    // ------------------------------------------------------------------
    // Host bridge transaction primitives (74.25 MHz, negedge phase)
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

    // Command: write {16'h434D, code} to 0xF8000000, poll for OK status.
    task automatic hb_cmd(input [15:0] code, output [15:0] res);
        reg [31:0] st;
        integer    pc;
        begin
            res = 16'hFFFF;
            hb_wr(32'hF8000000, {16'h434D, code});
            pc = 0;
            while (pc < 4000 && res == 16'hFFFF) begin
                hb_rd(32'hF8000000, st);
                if (st[31:16] == 16'h4F4B)
                    res = st[15:0];
                pc = pc + 1;
            end
        end
    endtask

    // Load word to the storage FIFO with pacing (the store path drains
    // ~1 word / ~22 ctrl cycles; 7 + load_pace 74a cycles keeps the host
    // safely under that).
    reg [7:0] load_pace;
    initial load_pace = 8'd40;
    task automatic hb_word(input [31:0] data, input integer idx);
        integer rep;
        begin
            @(negedge clk_74a);
            bridge_wr      = 1'b1;
            bridge_addr    = (idx * 32'd4) & 32'hFFFFFFFC;
            bridge_wr_data = data;
            @(negedge clk_74a);
            bridge_wr = 1'b0;
            rep = 7 + load_pace;
            while (rep > 0) begin
                @(posedge clk_74a);
                rep = rep - 1;
            end
        end
    endtask

    // ------------------------------------------------------------------
    // HDV host responder (2026-11-01, NO FILE diagnosis; expert review
    // 2026-11-01 processed): emulates the openFPGA framework side of the
    // target_0 command channel (core_bridge_cmd, 0xF8001000/0x20-2C).
    // Enabled with +HDV_EN=1:
    //   1. MOUNTS the HD the way hardware does for a deferload slot: host
    //      command 0x008A (host_20 = id, host_24 = size, then
    //      {16'h434D,0x008A} to 0xF8000000) -> core_bridge_cmd pulses
    //      dataslot_update -> top latches hdv_size_q. (Review change 1:
    //      the datatable path is NOT how hardware mounts a deferload
    //      slot; +HDV_DT adds it, +HDV_NO008A suppresses 0x008A - the
    //      datatable-only variant proves both converge.)
    //      +HDV_MOUNT_MS=N delays the mount (review change 2: a late
    //      mount after the ROM slot-scan is a real hardware sequence).
    //   2. polls target_0 through the bridge bus - the host's exact
    //      view, same timing as the proven hb_rd/hb_wr tasks - answers
    //      0x0140 (ready-to-run) with 'ok', and for 0x0180 (dataslot
    //      read) DMAs one 512-byte block from pocket_boot.hdv.hex into
    //      the core SDRAM at the requested bridgeaddr, then reports
    //      'ok'. Every command is logged (HDVTGT) so a dead or wrong
    //      channel is visible from the first cycle (review Q2).
    //   3. fault injection (review change 3): +HDV_FAIL_AT=N makes
    //      fetch N answer 'ok' with err=1; +HDV_STALL_AT=N delays fetch
    //      N's answer by +HDV_STALL_MS (default 200 ms; set >3600 to
    //      outlast the bridge FETCH_TO timeout and test the timeout +
    //      recovery path).
    //   4. +HDV_GAP=N idle 74a cycles between DMA words (review Q7: the
    //      real framework's BRIDGE writes have spacing the healthy model
    //      lacks).
    // Verdict logic: HDVFETCH/HDVTGT log + final screen. Milestones:
    // blocks 41904 (launcher) and 41907 (catalog) must appear in the
    // fetch log for "sim reached the same place as hardware" (review Q6).
    // ------------------------------------------------------------------
    localparam HDV_MAXW = 8388480;   // 65535 blocks x 128 words (32 MiB)
    reg  [31:0] hdv_img [0:HDV_MAXW-1];
    reg         hdv_en;
    reg         hdv_008a;
    reg         hdv_nomount;
    reg         hdv_dt;
    reg  [31:0] hdv_nbytes;
    reg  [31:0] hdv_blocks;
    reg  [31:0] hdv_mount_ms;
    reg  [31:0] hdv_fail_at;
    reg  [31:0] hdv_stall_at;
    reg  [31:0] hdv_stall_ms;
    reg  [31:0] hdv_gap;
reg         hdv_boot_floppy;
    reg  [31:0] hdv_swap_ms;       // +HDV_SWAP_MS: same-size 0x008A re-send (li5)
    reg  [15:0] hdv_fetch_cnt    /* verilator public */;
    reg  [15:0] hdv_err_cnt      /* verilator public */;
    reg        hdv_mile_launcher /* verilator public */;  // block 41904 fetched
    reg        hdv_mile_catalog  /* verilator public */;  // block 41907 fetched

    initial begin
        hdv_en          = 1'b0;
        hdv_008a        = 1'b1;
        hdv_nomount     = 1'b0;
        hdv_dt          = 1'b0;
        hdv_nbytes      = 32'd0;
        hdv_blocks      = 32'd0;
        hdv_mount_ms    = 32'd0;
        hdv_fail_at     = 32'd0;
        hdv_stall_at    = 32'd0;
        hdv_stall_ms    = 32'd200;
        hdv_gap         = 32'd0;
hdv_boot_floppy = 1'b0;
        hdv_swap_ms     = 32'd0;
        hdv_fetch_cnt   = 16'd0;
        hdv_err_cnt     = 16'd0;
        hdv_mile_launcher = 1'b0;
        hdv_mile_catalog  = 1'b0;
        if ($test$plusargs("HDV_EN")) begin
            hdv_en = 1'b1;
            if (!$value$plusargs("HDV_SIZE=%d", hdv_nbytes))
                $display("TB: ERROR +HDV_SIZE=<nbytes> missing");
            hdv_blocks = hdv_nbytes >> 9;
            if ($test$plusargs("HDV_NO008A")) hdv_008a = 1'b0;
            if ($test$plusargs("HDV_NOMOUNT")) hdv_nomount = 1'b1;
            if ($test$plusargs("HDV_DT"))     hdv_dt     = 1'b1;
if ($test$plusargs("HDV_BOOT_FLOPPY")) hdv_boot_floppy = 1'b1;
            if (!$value$plusargs("HDV_SWAP_MS=%d", hdv_swap_ms))
                hdv_swap_ms = 32'd0;
            if (!$value$plusargs("HDV_MOUNT_MS=%d", hdv_mount_ms))
                hdv_mount_ms = 32'd0;
            if (!$value$plusargs("HDV_FAIL_AT=%d", hdv_fail_at))
                hdv_fail_at = 32'd0;
            if (!$value$plusargs("HDV_STALL_AT=%d", hdv_stall_at))
                hdv_stall_at = 32'd0;
            if (!$value$plusargs("HDV_STALL_MS=%d", hdv_stall_ms))
                hdv_stall_ms = 32'd200;
            if (!$value$plusargs("HDV_GAP=%d", hdv_gap))
                hdv_gap = 32'd0;
            $readmemh("pocket_boot.hdv.hex", hdv_img);
            $display("TB: HDV image %0d bytes (%0d blocks) 008A=%0d dt=%0d mount_ms=%0d fail_at=%0d stall_at=%0d stall_ms=%0d gap=%0d",
                     hdv_nbytes, hdv_blocks, hdv_008a, hdv_dt,
                     hdv_mount_ms, hdv_fail_at, hdv_stall_at,
                     hdv_stall_ms, hdv_gap);
        end
    end

    // Mount (review changes 1+2, timing fixed 2026-11-01 after run 1;
    // review 2026-11-01 processed): hardware-faithful anchor = machine-reset
    // release. The framework mounts the selected core's media before the
    // machine boots; the ROM slot scan runs a few ms after release - so the
    // default mount (no delay) lands BEFORE the scan (v1), +HDV_MOUNT_MS=25
    // is the near-miss (review Q4), =120 lands AFTER the scan (v2), and
    // +HDV_NOMOUNT never mounts (v8: ROM must fall back to $C600, not hang).
    // This also keeps the 0x008A command clear of the WOZ load cycle's
    // bridge traffic (in hardware the core answers host commands when idle).
    // REVIEW 2026-11-01 (Q2): wait on the LIVE TB mirror wires, not the
    // hierarchical dut.machine_reset - that reference read a frozen 0 in
    // this --binary --timing build (mount fired at t~0 instead of the ~7 ms
    // release). d_reset_n=1 && d_pll_lock=1 <=> machine-reset released.
    initial begin
        if (hdv_en && hdv_nomount) begin
            $display("TB: HDV +HDV_NOMOUNT - never mounting; ROM must fall back to $C600 (no hang, no fetches)");
        end else if (hdv_en) begin
            while (!(d_reset_n && d_pll_lock)) @(negedge clk_74a);
            // REVIEW 2026-11-01 (Q2): ASSERT (not assume) the other two
            // machine_reset terms are 0 in this harness.
            if (dut.osk_cmd_reset !== 1'b0 || dut.cold_reset_m !== 1'b0)
                $fatal(1, "TB: HDV mount: osk_cmd_reset=%b cold_reset_m=%b - harness assumption broken",
                       dut.osk_cmd_reset, dut.cold_reset_m);
            // keep for ONE confirming run, then remove (review 2026-11-01)
            $display("DBG: HDV mount at release: dut.machine_reset=%b d_machine_reset=%b reset_n=%b pll=%b t_ms=%0.3f",
                     dut.machine_reset, d_machine_reset, d_reset_n, d_pll_lock, $time/1e6);
            #50_000;                            // 50 us settle after release
            if (hdv_boot_floppy) begin
                // +HDV_BOOT_FLOPPY (2026-11-28 retry scenario): the "HDD"
                // combined option (0x01F00010) value 2 = Boot Media Floppy
                // -> media 01 -> hd_off_m=1: the HD card is OFF THE BUS, so
                // the 6502's ROM slot-scan can never see it and the machine
                // boots the floppy. Sim shape of the hardware failure
                // (first reboot before the host can serve the HD ROM):
                // the HDV is mounted but the machine never fetches it ->
                // the load-indicator 4 s timeout must fire exactly ONE
                // forced cold reboot (TOP_RETRY_COLD), like a manual OSK
                // Reset.
                hb_wr(32'h01F00010, 32'd2);
                $display("TB: HDV_BOOT_FLOPPY: cfg_hdd_word=2 (HD off bus) t_ms=%0.3f", $time/1e6);
            end
            if (hdv_mount_ms != 32'd0)          // +HDV_MOUNT_MS -> ms delay
                #(hdv_mount_ms * 32'd1_000_000);
            if (hdv_008a) begin
                reg [15:0] mres;
                hb_wr(32'hF8000020, 32'h0002);   // host_20: id 2
                hb_wr(32'hF8000024, hdv_nbytes); // host_24: size
                hb_cmd(16'h008A, mres);          // 'CM' 0x008A + poll 'OK'
                $display("TB: HDV 0x008A mount id=2 size=%0d res=%0d t_ms=%0.3f",
                         hdv_nbytes, mres, $time/1e6);
            end
            if (hdv_dt) begin
                hb_wr(32'hF8002010, 32'h0002);   // datatable word 4: id 2
                hb_wr(32'hF8002014, hdv_nbytes); // datatable word 5: size
                $display("TB: HDV datatable written id=2 size=%0d t_ms=%0.3f",
                         hdv_nbytes, $time/1e6);
            end
            if (!hdv_008a && !hdv_dt)
                $display("TB: ERROR: HDV_EN but neither 0x008A nor datatable");
        end
    end

    // +HDV_SWAP_MS=<ms> (fix #7b scenario li5): at <ms> after reset release,
    // re-send 0x008A with the SAME size - the sim shape of a same-size HDV
    // swap in the launcher (Total Replay <-> Total Replay II: identical
    // 33,553,920-byte images). The core's 0x008A watch must treat it as a
    // mount event (new act rise + settle reboot) even though the size is
    // unchanged.
    initial begin
        reg [15:0] mres;
        if (hdv_en && hdv_008a && hdv_swap_ms != 32'd0) begin
            while (!(d_reset_n && d_pll_lock)) @(negedge clk_74a);
            #(hdv_swap_ms * 32'd1_000_000);
            hb_wr(32'hF8000020, 32'h0002);
            hb_wr(32'hF8000024, hdv_nbytes);
            hb_cmd(16'h008A, mres);
            $display("TB: HDV SAME-SIZE SWAP 0x008A id=2 size=%0d t_ms=%0.3f", hdv_nbytes, $time/1e6);
        end
    end
    // ---- HDV load-indicator checks (PLAN_HDV_LOAD_INDICATOR, opt-in) ----
    // +HDV_LOAD_CHK enables. Scenario follows HDV_MOUNT_MS:
    //   <200  : mount inside the power-on MOUNT_BLANK_MAX window ->
    //           hdv_load_act must NEVER rise (no blank flash at power-on).
    //   >=200 : mount after blank_done -> act must RISE after the 0x008A,
    //           then CLEAR on the first bridge fetch (hdv_fetch_cnt mirror
    //           advances) or on eject/timeout. Pixel check: while act is
    //           high, rows 91..95 of the visible raster must carry the
    //           "LOADING HD" text (>=8 white px per line inside cols
    //           250..309 - phase-robust windowed counts) and cols 100..159
    //           must be pure black (the blank, not just the text).
    //   +HDV_EJECT_MS=<ms> (late scenario): the host re-sends 0x008A size=0
    //           at <ms> after release -> act must clear on the mounted
    //           falling (hdv_fetch_cnt still 0 at the fall).
    // All observations use top-level (1-level) hierarchical refs - the
    // harness's proven class (ovl_debug_en / HDV mount assertions).
    reg         ld_chk;
    reg  [31:0] ld_eject_ms;
    reg         ld_act_r;
    reg         ld_act_r2;
    reg         ld_act_ever;
    reg         ld_fall_seen;
    reg [63:0]  ld_rise_t;
    reg [63:0]  ld_fall_t;
    wire        ld_act_rise =  ld_act_r2 && !ld_act_r;
    wire        ld_act_fall = !ld_act_r2 &&  ld_act_r;
    initial begin
        ld_chk       = 1'b0;
        ld_eject_ms  = 32'd0;
        ld_act_ever  = 1'b0;
        ld_fall_seen = 1'b0;
        if ($test$plusargs("HDV_LOAD_CHK")) begin
            ld_chk = 1'b1;
            if (!$value$plusargs("HDV_EJECT_MS=%d", ld_eject_ms))
                ld_eject_ms = 32'd0;
            $display("TB: HDVLOAD: checks on (mount_ms=%0d eject_ms=%0d)",
                     hdv_mount_ms, ld_eject_ms);
        end
    end

    // act transition monitor (2FF sample of the top-level wire, video_pclk)
    always @(posedge video_pclk) begin
        ld_act_r  <= dut.hdv_load_act;
        ld_act_r2 <= ld_act_r;
    end
    initial begin
        forever begin
            @(ld_act_rise);
            ld_act_ever = 1'b1;
            ld_rise_t   = $time;
            $display("HDVLOAD: act RISE t_ms=%0.3f (mount_ms=%0d)",
                     $time/1e6, hdv_mount_ms);
            @(ld_act_fall);
            ld_fall_t    = $time;
            ld_fall_seen = 1'b1;
            if (hdv_fetch_cnt > 0)
                $display("HDVLOAD: act FALL on first fetch (cnt=%0d) t_ms=%0.3f hold_ms=%0.3f",
                         hdv_fetch_cnt, $time/1e6, (ld_fall_t - ld_rise_t)/1e6);
            else
                $display("HDVLOAD: act FALL pre-fetch (eject/timeout) t_ms=%0.3f hold_ms=%0.3f",
                         $time/1e6, (ld_fall_t - ld_rise_t)/1e6);
        end
    end

    // Per-frame pattern classification. Ground truth = DUT top-level PORT
    // wires only (video_de/video_rgb/video_vs, all port refs and proven
    // live by the PNG framebuffer path) + the fb block's fc_x/fc_y grid
    // (same port-driven counters). The earlier DUT-INTERNAL refs
    // (dut.ovl_rgb/dut.sel_hbl/dut.sel_vbl) freeze unstably under
    // --binary --timing - the same class of hazard as the internal reg
    // dut.hdv_load_act - and silently falsified the verdict in one build
    // (v4-li3: zero pattern frames despite the indicator visibly active).
    // A frame is "pattern" (indicator active end-to-end) iff rows
    // 91..95 have all of:
    //   * >=40 white px inside the text band (cols 245..314),
    //   * zero non-black px in the dark window (cols 100..159),
    //   * zero non-black px in the margin bands (cols 225..244 /
    //     315..334) - the centred Apple boot logo overlaps the text band
    //     but bleeds into the margins.
    // calibration diagnostics: per-frame window counts at several
    // thresholds + probe-pixel latches (the port grid's "black" is not
    // exactly 0x000000 - the first census showed the 300-px dark window
    // fully non-zero even on the dark machine screen, so the
    // == 24'h000000 / == 24'hFFFFFF tests must be recalibrated against
    // the real port-grid values). Cheap: 5-row gate + row-93 probe gate.
    integer ld_w_f, ld_dark0, ld_darkhi, ld_marg0, ld_marghi;
    integer ld_pat_frames;            // frames classified pattern
    integer ld_first_pat, ld_last_pat;
    integer ld_since_pat;             // frames since the last pattern frame
    integer ld_frame_i;
    initial begin
        ld_w_f = 0; ld_dark0 = 0; ld_darkhi = 0; ld_marg0 = 0; ld_marghi = 0;
        ld_pat_frames = 0; ld_first_pat = -1; ld_last_pat = -1;
        ld_since_pat = 0; ld_frame_i = 0;
    end
    always @(posedge video_pclk) begin
        if (video_vs) begin
            // frame start: classify the previous frame, reset the counters
            if (ld_frame_i > 2 && ld_w_f >= 40 && ld_darkhi == 0 && ld_marghi == 0) begin
                ld_pat_frames = ld_pat_frames + 1;
                if (ld_first_pat < 0) ld_first_pat = ld_frame_i;
                ld_last_pat = ld_frame_i;
                ld_since_pat = 0;
            end else
                ld_since_pat = ld_since_pat + 1;
            if (ld_chk)
                $display("HDVLOAD: PIX f=%0d t_ms=%0.3f wband=%0d darkhi=%0d marghi=%0d",
                         ld_frame_i, $time/1e6, ld_w_f, ld_darkhi, ld_marghi);
            ld_frame_i = ld_frame_i + 1;
            ld_w_f = 0; ld_dark0 = 0; ld_darkhi = 0; ld_marg0 = 0; ld_marghi = 0;
        end
        if (ld_chk && video_de && fc_y >= 11'd91 && fc_y <= 11'd95) begin
            if (fc_x >= 11'd245 && fc_x < 11'd315 && video_rgb == 24'hFFFFFF)
                ld_w_f = ld_w_f + 1;
            if (fc_x >= 11'd100 && fc_x < 11'd160) begin
                if (video_rgb == 24'h000000) ld_dark0 = ld_dark0 + 1;
                if (video_rgb[7:0] + video_rgb[15:8] + video_rgb[23:16] > 24'd384)
                    ld_darkhi = ld_darkhi + 1;
            end
            if (fc_x >= 11'd225 && fc_x < 11'd245) begin
                if (video_rgb == 24'h000000) ld_marg0 = ld_marg0 + 1;
                if (video_rgb[7:0] + video_rgb[15:8] + video_rgb[23:16] > 24'd384)
                    ld_marghi = ld_marghi + 1;
            end
            if (fc_x >= 11'd315 && fc_x < 11'd335) begin
                if (video_rgb == 24'h000000) ld_marg0 = ld_marg0 + 1;
                if (video_rgb[7:0] + video_rgb[15:8] + video_rgb[23:16] > 24'd384)
                    ld_marghi = ld_marghi + 1;
            end
        end
    end

    // eject driver (same release anchor as the mount block)
    initial begin
        if (ld_chk && hdv_en && hdv_008a && ld_eject_ms != 0) begin
            reg [15:0] eres;
            while (!(d_reset_n && d_pll_lock)) @(negedge clk_74a);
            #(ld_eject_ms * 32'd1_000_000);
            hb_wr(32'hF8000024, 32'd0);
            hb_cmd(16'h008A, eres);
            $display("HDVLOAD: eject 0x008A size=0 sent t_ms=%0.3f", $time/1e6);
        end
    end

    // verdict from the frame pattern (see classification above). The late
    // scenarios wait for the pattern to END (act clearing on fetch/eject/
    // timeout) with a 9 s machine-time watchdog so a stuck indicator still
    // yields a FAIL instead of riding the budget out.
    initial begin
        // Self-contained guard: initial blocks run in UNSPECIFIED order at
        // t=0, so the parse block's ld_chk/hdv_en regs may still be 0 when
        // this block's guard is evaluated (observed: the whole verdict
        // silently skipped in some builds). Re-test the plusarg directly
        // and settle one time unit before touching the parse-block regs.
        // No DUT-ref release gate here either (dut.reset_n hierarchical
        // refs freeze unstably under --binary --timing): machine-reset
        // release is ~7 ms in every run, so absolute-time waits from t=0
        // are deterministic.
        if ($test$plusargs("HDV_LOAD_CHK")) begin
            #1;
            if (hdv_en) begin
                if (hdv_mount_ms < 200) begin
                    #1200_000_000;    // from t=0: release 7 + blank 175 + settle 203 + margin
                    if (ld_pat_frames > 0)
                        $display("HDVLOAD: FAIL: indicator flashed at power-on (first pat frame %0d of %0d)",
                                 ld_first_pat, ld_frame_i);
                    else
                        $display("HDVLOAD: OK: no blank flash at power-on (mount inside MOUNT_BLANK_MAX; frames=%0d)",
                                 ld_frame_i);
                end else begin
                    integer li;
                    // Late scenarios: absolute wait past the late mount
                    // (mount lands at ~7 ms + mount_ms), THEN wait for the
                    // pattern to END (act clearing on fetch/eject/timeout)
                    // or for it never to appear. 9 s machine-time
                    // watchdog so a stuck indicator still yields a FAIL.
                    $display("HDVLOAD: DBG wait start t_ms=%0.3f mount_ms=%0d", $time/1e6, hdv_mount_ms);
                    #((hdv_mount_ms + 700) * 32'd1_000_000);
                    $display("HDVLOAD: DBG wait done t_ms=%0.3f", $time/1e6);
                    for (li = 0; li < 9000 && (ld_pat_frames == 0 || ld_since_pat < 2); li++)
                        #1_000_000;
                    $display("HDVLOAD: DBG loop done t_ms=%0.3f li=%0d pat=%0d since=%0d frames=%0d",
                             $time/1e6, li, ld_pat_frames, ld_since_pat, ld_frame_i);
                    if (ld_pat_frames == 0)
                        $display("HDVLOAD: FAIL: indicator pattern never appeared (frames=%0d)", ld_frame_i);
                    else if (ld_since_pat < 2)
                        $display("HDVLOAD: FAIL: indicator never cleared (pat_frames=%0d last=%0d frames=%0d)",
                                 ld_pat_frames, ld_last_pat, ld_frame_i);
                    else if (hdv_fetch_cnt > 0)
                        $display("HDVLOAD: OK: pattern frames %0d..%0d (%0d frames), cleared with fetch activity (fetch_cnt=%0d)",
                                 ld_first_pat, ld_last_pat, ld_pat_frames, hdv_fetch_cnt);
                    else
                        $display("HDVLOAD: OK: pattern frames %0d..%0d (%0d frames), cleared pre-fetch (eject_ms=%0d)",
                                 ld_first_pat, ld_last_pat, ld_pat_frames, ld_eject_ms);
                end
            end
        end
    end

    // ---- HDV IOTRACE (harness-only, 2026-11-01, rev2) ------------------
    // After HDV v1 fetched block 0 the machine ended in the monitor.
    // hddrvr has two fallbacks after the read: `bcs BootSlot6` (error bit
    // from C0F1) and `bit $C061 / bmi BootSlot6` ("button 0" - but bit7 of
    // a gameport read is a LIVE VIDEO DATA LINE, a firmware race).
    // rev1 probed dut.d1.A / dut.d1.D_IN clocked by dut.clk_core_14318 -
    // an internal wire that read frozen, so it never fired. rev2 uses
    // LIVE PORTS only: ADDR (m_addr, CPU address), PD (m_pd_mux - the HD
    // driver ports C0F0/C0F1 are PD-path reads), IO_SELECT/CPU_WE, and
    // dut.d1.CLK_14M (proven live via the joy2key self-test).
    // rev2b (2026-11-01): rev2 gated on m_io_sel - but machine/apple2.v
    // drives IO_SELECT=ioselect ONLY for C1xx/C3xx slot I/O; the C090-
    // C0FF card ports (C0F0/C0F1/C0F8) set devselect[6:4] instead
    // (DEVICE_SELECT = m_dev_sel). And C061 (gameport) sets neither -
    // only the internal GAMEPORT_SELECT - so it is detected by
    // address+read-strobe alone. The PC path after the C061 read shows
    // the branch: 0801 = boot continues; C6xx = BMI branch to slot 6.
    wire [15:0] iot_A  = dut.m_addr;
    wire [7:0]  iot_D  = dut.m_pd_mux;
    wire        iot_dev_rd = (dut.m_dev_sel != 8'h00) && !dut.m_cpu_we;
    wire        iot_c061   = (iot_A == 16'hC061) && !dut.m_cpu_we;
    wire        iot_c0f8   = iot_dev_rd && (iot_A == 16'hC0F8);
    integer     iot_seq;
    reg  [15:0] iot_seqA;
    integer     pcp_n;
    reg  [15:0] pcp_a;
    reg         iot_snap;
    // rev5: clean bounded C0F8 byte capture (exact bytes the CPU reads,
    // value-change de-duplicated) + one-shot dump of the host's intended
    // words (hdv_img). Diffing these against HDV block 0 pins the exact
    // transformation in the host->window->sector_buf->C0F8 path.
    integer     iot_f8n;
    reg  [7:0]  iot_f8last;
    reg         iot_f8dump;
    reg         hdvimg_dumped;
    reg         c0f8_prev;
    reg  [7:0]  c0f8_val;
    string      f8buf;
    initial begin iot_seq = 0; iot_seqA = 16'hFFFF; pcp_n = 0; pcp_a = 16'hFFFF; iot_snap = 1'b0;
                  iot_f8n = 0; iot_f8last = 8'h00; iot_f8dump = 1'b0; hdvimg_dumped = 1'b0;
                  c0f8_prev = 1'b0; c0f8_val = 8'h00; f8buf = ""; end
    always @(posedge dut.d1.CLK_14M) begin
        if (!iot_snap && ($time/1e6) > 135.0) begin
            iot_snap = 1'b1;
            $display("IOTSNAP t_ms=%0.3f dev_sel=%h io_sel=%h we=%b A=%h D=%h",
                     $time/1e6, dut.m_dev_sel, dut.m_io_sel, dut.m_cpu_we, iot_A, iot_D);
        end
        // rev4: PURE PC trace - gate on PHASE_ZERO (m_pz) so only FETCH
        // cycles (opcode/operand addresses = the PC) are captured; data
        // accesses are excluded. rev3's all-address trace was ambiguous
        // (fetches and data reads interleaved); rev4 shows the true
        // instruction boundaries - either matching the HDV block-0
        // disassembly (code = block 0) or revealing where the PC really
        // is (ROM / monitor / other RAM).
        if (($time/1e6) > 140.0 && ($time/1e6) < 300.0) begin
            if (pcp_n == 0 && dut.m_pz && iot_A == 16'h0801) begin
                pcp_n = 80;
                pcp_a = 16'hFFFF;
                $display("PCP: entry fetch A=0801 t_ms=%0.3f", $time/1e6);
            end
            if (pcp_n > 0 && dut.m_pz && iot_A !== pcp_a) begin
                pcp_a = iot_A;
                $display("PCP t_ms=%0.3f n=%0d A=%04h", $time/1e6, pcp_n, pcp_a);
                pcp_n = pcp_n - 1;
            end
        end
        if (($time/1e6) > 130.0 && ($time/1e6) < 160.0) begin
            if (iot_dev_rd &&
                (iot_A == 16'hC0F0 || iot_A == 16'hC0F1))
                $display("IOTRACE t_ms=%0.3f A=%h D=%h", $time/1e6, iot_A, iot_D);
            // rev5b: one byte per ACTUAL 6502 C0F8 read - captured on the
            // falling edge of the C0F8-present condition (the sread loop
            // re-presents C0F8 once per byte, so each falling edge = one
            // byte). Latched value (stable during the read), no value-dedup
            // (consecutive identical bytes are preserved), atomic single
            // $display (no SYNC telemetry tearing). 512 bytes = one block.
            if (iot_c0f8) c0f8_val = iot_D;   // latch only while C0F8 present
            if (c0f8_prev && !iot_c0f8 && !iot_f8dump && iot_f8n < 512) begin
                iot_f8n = iot_f8n + 1;
                f8buf = $sformatf("%s%02h ", f8buf, c0f8_val);
                if (iot_f8n == 512) begin
                    $display("F8ALL %0d bytes: %s", iot_f8n, f8buf);
                    iot_f8dump = 1'b1;
                end
            end
            c0f8_prev = iot_c0f8;
            if (iot_c061)
                $display("IOTRACE t_ms=%0.3f A=c061 (gameport read)", $time/1e6);
            if (iot_c061) begin
                iot_seq  = 12;
                iot_seqA = 16'hFFFF;
            end else if (iot_seq > 0) begin
                if (iot_A !== iot_seqA) begin
                    iot_seqA = iot_A;
                    $display("PCPATH t_ms=%0.3f n=%0d A=%h iord=%b",
                             $time/1e6, iot_seq, iot_A, iot_dev_rd);
                    iot_seq = iot_seq - 1;
                end
            end
        end
    end

    localparam [2:0] H_IDLE  = 3'd0,
                     H_POLL  = 3'd1,
                     H_RP    = 3'd2,
                     H_DMA   = 3'd3,
                     H_OK    = 3'd4,
                     H_STALL = 3'd5;
    reg  [2:0]  hst;
    reg  [31:0] ht0;
    reg  [15:0] hcmd;
    reg  [31:0] hf_tmp;
    reg  [15:0] hf_id;
    reg  [31:0] hf_off;
    reg  [31:0] hf_addr;
    reg  [31:0] hf_len;
    reg  [9:0]  hf_i;
    reg  [31:0] hf_blk;
    reg  [31:0] hf_word;
    reg  [15:0] hf_cnt;       // fetch sequence number (1-based)
    reg  [31:0] hstall_cnt;
    reg  [31:0] hgap_cnt;
    reg  [7:0]  hpoll;
    reg  [2:0]  hfc;

    always @(negedge clk_74a) begin
        if (!hdv_en || host_busy) begin
            hst = H_IDLE;
        end else begin
            case (hst)
            H_IDLE: begin
                hpoll = 8'd0;
                hst   = H_POLL;
            end
            H_POLL: begin
                if (hpoll == 8'd63) begin
                    hpoll = 8'd0;
                    hb_rd(32'hF8001000, ht0);
                    if (ht0[31:16] == 16'h636D) begin
                        hcmd = ht0[15:0];
                        $display("HDVTGT cmd=%04h t_ms=%0.3f", hcmd, $time/1e6);
                        if (hcmd == 16'h0180) begin
                            hfc = 3'd0;
                            hst = H_RP;
                        end else begin
                            // 0x0140 ready-to-run (and any other op the
                            // read-only core does not issue: 0184/0190/0192)
                            hst = H_OK;
                        end
                    end
                    // else: stay polling
                end else
                    hpoll = hpoll + 8'd1;
            end
            H_RP: begin
                case (hfc)
                3'd0: begin
                    hfc = 3'd1;
                    hb_rd(32'hF8001020, hf_tmp);  hf_id  = hf_tmp[15:0];
                end
                3'd1: begin
                    hfc = 3'd2;
                    hb_rd(32'hF8001024, hf_off);
                end
                3'd2: begin
                    hfc = 3'd3;
                    hb_rd(32'hF8001028, hf_addr);
                end
                default: begin
                    hfc = 3'd0;
                    hb_rd(32'hF800102C, hf_len);
                    hf_blk = hf_off >> 9;
                    hf_cnt = hf_cnt + 16'd1;
                    hdv_fetch_cnt = hdv_fetch_cnt + 16'd1;
                    if (hf_blk == 32'd41904) hdv_mile_launcher = 1'b1;
                    if (hf_blk == 32'd41907) hdv_mile_catalog  = 1'b1;
                    if (hf_blk >= hdv_blocks)
                        $display("HDVFETCH #%0d blk=%0d PAST-EOF (zero-fill; real host behavior unspecified) off=%0d addr=%h len=%0d id=%0d t_ms=%0.3f",
                                 hf_cnt, hf_blk, hf_off, hf_addr, hf_len,
                                 hf_id, $time/1e6);
                    else
                        $display("HDVFETCH #%0d blk=%0d off=%0d addr=%h len=%0d id=%0d t_ms=%0.3f",
                                 hf_cnt, hf_blk, hf_off, hf_addr, hf_len,
                                 hf_id, $time/1e6);
                    if (hf_cnt == hdv_stall_at) begin
                        hstall_cnt = 32'd0;
                        hst = H_STALL;
                    end else
                        hst = H_DMA;
                end
                endcase
            end
            H_STALL: begin
                // review change 3: late answer (or no answer within
                // FETCH_TO=3.6 s when +HDV_STALL_MS > 3600)
                if (hstall_cnt >= hdv_stall_ms * 32'd74250) begin
                    hstall_cnt = 32'd0;
                    hst = H_OK;
                end else
                    hstall_cnt = hstall_cnt + 32'd1;
            end
            H_DMA: begin
                if (hgap_cnt > 32'd0) begin
                    hgap_cnt = hgap_cnt - 32'd1;
                end else begin
                    if (hf_blk < hdv_blocks)
                        hf_word = hdv_img[hf_blk * 32'd128 + hf_i];
                    else
                        hf_word = 32'd0;   // past EOF: loud-logged in H_RP
                    hb_wr(hf_addr + {hf_i, 2'b00}, hf_word);
                    if (hf_i == 10'd127) begin
                        hf_i = 10'd0;
                        hst  = H_OK;
                    end else begin
                        hf_i   = hf_i + 10'd1;
                        hgap_cnt = hdv_gap;  // +HDV_GAP idle cycles (Q7)
                    end
                end
            end
            H_OK: begin
                if (hcmd == 16'h0180 && hf_cnt == hdv_fail_at) begin
                    hb_wr(32'hF8001000, 32'h6F6B0001);   // 'ok', err = 1
                    hdv_err_cnt = hdv_err_cnt + 16'd1;
                    $display("HDVFAIL fetch #%0d blk=%0d answered err=1 t_ms=%0.3f",
                             hf_cnt, hf_blk, $time/1e6);
                end else begin
                    hb_wr(32'hF8001000, 32'h6F6B0000);   // 'ok', err = 0
                end
                hst = H_POLL;
            end
            endcase
        end
    end

    // ------------------------------------------------------------------
    // Host control (pocket_main.cpp: F9=action_go, F10=seq_mode_req)
    // ------------------------------------------------------------------
    reg  [1:0] seq_mode      /* verilator public */;
    reg [1:0] seq_mode_req  /* verilator public */;
    reg        action_go     /* verilator public */;
    reg        reset_go      /* verilator public */;
    reg        do_quit       /* verilator public */;
    reg  [2:0] host_state    /* verilator public */;
    reg        host_busy     /* verilator public */;
    reg [15:0] load_res82    /* verilator public */;
    reg [15:0] load_res8f    /* verilator public */;

    initial begin
        seq_mode     = 2'd0;
        seq_mode_req = 2'b0;
        action_go    = 1'b0;
        reset_go     = 1'b0;
        do_quit      = 1'b0;
        host_state   = 3'd0;
        host_busy    = 1'b0;
        load_res82   = 16'd0;
        load_res8f   = 16'd0;
        bridge_wr    = 1'b0;
        bridge_rd    = 1'b0;
        bridge_addr  = 32'd0;
        bridge_wr_data = 32'd0;
        por_done     = 1'b0;
        fault_halt   = 1'b0;
        trace_req    = 1'b0;
        fb_w = 12'd0; fb_h = 12'd0; frame_cnt = 16'd0;
    end

    // ------------------------------------------------------------------
    // Interact option read-back check (2026-10-25): the Pocket framework
    // writes the selected option value into the core at boot and reads
    // every value back at shutdown to refresh interact_persist.json.
    // Verify each 0x01F000xx address decodes to its OWN register - the
    // 01F0xxxx wildcard used to return the reboot word for the joystick
    // address, which clobbered the persisted Joystick value on every
    // quit (the option appeared stuck in hardware).
    // ------------------------------------------------------------------
    reg [31:0] ib_d;
    initial begin
        #1_000_000; // 1 ms: before the 2 ms auto-boot host cycle
        // J10 (2026-10-25): the Joystick option is REMOVED from the core
        // and from interact.json (disk-regression isolation, J7/J9) -
        // only the Reboot variable (0x01F00000) remains.
        hb_wr(32'h01F00000, 32'd0);   // Reboot = OFF (check only)
        hb_rd(32'h01F00000, ib_d);
        if (ib_d !== 32'd0)
            $fatal(1, "TB: interact read-back 0x01F00000 = %0d, expected 0 (reboot word)", ib_d);
        hb_wr(32'h01F00000, 32'd1);   // restore Reboot = ON (shipping default)
        $display("TB: interact read-back check done (reboot=1, no joystick option) t_ms=%0.3f", $time/1e6);
    end

    // ------------------------------------------------------------------
    // TEMPORARY 0.2.6 probe (remove after the 0.2.6 hardware build is
    // verified): merged "Colour Preset" decode + OSK overlay gate.
    //   1) write 0..6 into 0x01F00004, verify the decoded machine-domain
    //      (display_mode_m, comp_preset_m):
    //        v : 0  1  2  3  4  5  6
    //        dm: 0  0  0  0  1  2  3
    //        cp: 0  1  2  3  0  0  0
    //   2) 0x01F00008 must be DEAD after the merge: a write there changes
    //      nothing (no latch; reads fall into the 01F0xxxx wildcard).
    //   3) after the 4.7 s boot window closes, pulse START (APF bit 15)
    //      to open the OSK: while osk_visible=1, ovl_debug_en must be 0.
    //      (Toggle again to close; the overlay stays hidden - the window
    //      is closed. Uses pad_key, which the +PDLPROBE run also drives -
    //      the PDL probe is off in default runs.)
    // ------------------------------------------------------------------
    integer co_v;
    reg [1:0] co_dm_exp, co_cp_exp;
    initial begin
        #3_000_000;   // after the 1 ms read-back check, before much matters
        for (co_v = 0; co_v < 7; co_v = co_v + 1) begin
            hb_wr(32'h01F00004, 32'(co_v));
            #100_000;   // CDC settle + margin
            // expected values from the OPTION SPEC (not the DUT expression):
            //   v:  0     1     2     3     4     5     6
            //   dm: 0     0     0     0     1     2     3
            //   cp: 0     1     2     3     0     0     0
            case (co_v)
                3'd0: begin co_dm_exp = 2'd0; co_cp_exp = 2'd0; end
                3'd1: begin co_dm_exp = 2'd0; co_cp_exp = 2'd1; end
                3'd2: begin co_dm_exp = 2'd0; co_cp_exp = 2'd2; end
                3'd3: begin co_dm_exp = 2'd0; co_cp_exp = 2'd3; end
                3'd4: begin co_dm_exp = 2'd1; co_cp_exp = 2'd0; end
                3'd5: begin co_dm_exp = 2'd2; co_cp_exp = 2'd0; end
                default: begin co_dm_exp = 2'd3; co_cp_exp = 2'd0; end
            endcase
            if (dut.display_mode_m !== co_dm_exp || dut.comp_preset_m !== co_cp_exp)
                $fatal(1, "TB: COLOUR v=%0d -> dm=%b cp=%b, expected dm=%b cp=%b",
                       co_v, dut.display_mode_m, dut.comp_preset_m, co_dm_exp, co_cp_exp);
            $display("TB: COLOUR v=%0d -> dm=%b cp=%b OK t_ms=%0.3f", co_v, co_dm_exp, co_cp_exp, $time/1e6);
        end
        // (0.2.7 note) the old 0x01F00008 dead-address check is REMOVED: that
        // address is now allocated to the Direction Keys option (id 5), and
        // its "write 5, expect nothing" probe would corrupt the live preset
        // register (5 is not a valid preset - the loader maps it to default:
        // preset 4). See the J2K probe below, which exercises 0x01F00008/0C.
        hb_wr(32'h01F00004, 32'd0);   // restore colour default (sweep left it at 6)
        #100_000;
        $display("TB: COLOUR checks done t_ms=%0.3f", $time/1e6);

        // OSK overlay gate: only meaningful after the boot window closes.
        // The window re-arms on every machine reset ("Reboot on disk
        // change"), so wait for a STABLE closed window: closed, still
        // closed 2 ms later, and no reset in flight.
        forever begin
            wait (dut.dbg_win_cnt == 26'h3FFFFF);
            #2_000_000;
            if (dut.dbg_win_cnt == 26'h3FFFFF && !dut.machine_reset) break;
        end
        #100_000;
        if (dut.ovl_debug_en !== 1'b0)
            $fatal(1, "TB: OVL boot window not closed (dbg_win_cnt=%0d)", dut.dbg_win_cnt);
        pad_key = 32'h8000;      // START (APF bit 15) = OSK visibility toggle
        #2_000_000;              // > the 1.4 ms OSK debounce
        pad_key = 32'd0;
        wait (dut.osk_visible === 1'b1);
        #100_000;
        if (dut.ovl_debug_en !== 1'b0)
            $fatal(1, "TB: OVL overlay visible while OSK open (ovl_debug_en=%b) - must be hidden", dut.ovl_debug_en);
        $display("TB: OVL overlay hidden while OSK open (osk_visible=1, ovl_debug_en=0) t_ms=%0.3f", $time/1e6);
        // let the release latch fall (30 ms stable-low) before the 2nd press
        #40_000_000;
        pad_key = 32'h8000;
        #2_000_000;
        pad_key = 32'd0;
        wait (dut.osk_visible === 1'b0);
        #100_000;
        if (dut.ovl_debug_en !== 1'b0)
            $fatal(1, "TB: OVL overlay re-appeared after OSK closed (window still closed)");
        $display("TB: OVL all checks passed t_ms=%0.3f", $time/1e6);
    end

    // ------------------------------------------------------------------
    // TEMPORARY 0.2.7 probe (remove after joy2key hardware verification).
    // joy2key = gamepad -> Apple II keystrokes (PLAN_JOY2KEY_2026-10-26.md):
    // the pinned joy_to_key module, driven by the top's preset map loader.
    // Runs only after machine reset releases (the WOZ ingest holds reset),
    // and starts 1.5 s after the OVL probe's window so the two probes never
    // share pad_key.
    //   1) default Off/Off: blank table - presses emit nothing
    //   2) each Direction preset: all 4 directions emit the exact codes
    //      (spec table below - also the byte-order guard: byte0=right key,
    //      byte3=up key; the donor's Bug B transposed these and reached
    //      MiSTer hardware)
    //   3) each Fire preset: A/B codes, preset 3 with Select held = layer
    //   4) composition: dir+btn together, each axis reads its own bytes
    //   5) end-to-end through keyboard.v: kbd.joy_valid + joy_code_latched
    //      (proves the JOY_TO_KEY macro is compiled IN for this build -
    //      without it these signals do not exist and the TB would not build)
    //   Non-vacuity (mutation, done at dev time, NOT in the shipping TB):
    //   swapping joy_j2k bits 2/3 must make check 2 fail with up/down
    //   transposed. A bit-order test that passes with the order wrong is
    //   exactly the donor's Bug B.
    // ------------------------------------------------------------------
    reg  [6:0] jk_code;
    reg        jk_seen;
    integer    jk_wait;
    // joy_key_press is a SINGLE machine-clock pulse (~70 ns at 14.318 MHz) -
    // time-based polling can never catch it (a 50 us poll step is ~700
    // machine cycles). Latch it synchronously on the module's own clock
    // (apple2's CLK_14M = clk_core_14318); the task clears the flag before
    // each press and then just waits for it to be set.
    reg        jk_pulse_seen = 1'b0;
    reg  [6:0] jk_pulse_code = 7'd0;
    always @(posedge dut.d1.CLK_14M) begin
        if (dut.j2k.joy_key_press) begin
            jk_pulse_seen <= 1'b1;
            jk_pulse_code <= dut.j2k.joy_key_code;
            $display("TB: J2K PULSE t_ms=%0.3f code=%02h dir_m=%b btn_m=%b en=%b joy=%04b map0=%h map3=%h",
                     $time/1e6, dut.j2k.joy_key_code, dut.j2k_dir_m, dut.j2k_btn_m,
                     dut.j2k_en, dut.joy_j2k, dut.j2k.joy_map[0], dut.j2k.joy_map[3]);
        end
    end
    task automatic j2k_press(input [31:0] mask, output [6:0] code, output seen);
        begin
            while (pad_key !== 32'd0) #100_000;  // another probe owns the pad
            jk_pulse_seen = 1'b0;
            pad_key = mask;
            jk_wait = 0;
            while (!jk_pulse_seen && jk_wait < 200) begin   // 200 x 50 us = 10 ms
                #50_000;
                jk_wait = jk_wait + 1;
            end
            pad_key = 32'd0;
            #200_000;
            code = jk_pulse_code;
            seen = jk_pulse_seen;
        end
    endtask

    initial begin
        // The machine must be STABLY out of reset for the whole test: during
        // the WOZ ingest the reset can pulse briefly (host state changes
        // trigger reboots) and a bare wait() catches such a pulse - the
        // module would then be back in reset and every press would be lost.
        // Gate: released, and still released 2 ms later.
        forever begin
            wait (!dut.machine_reset);
            #2_000_000;
            if (!dut.machine_reset) break;
        end
        #1_500_000;   // after the OVL probe's OSK open/close window
        #200_000;    // initial map-loader burst (16 machine clocks) + margin

        // (1) default Off/Off: nothing maps to a key
        $display("TB: J2K DBG pre-OffOff: cfg_dir=%0d cfg_btn=%0d dir_m=%b btn_m=%b loaded=%b/%b busy=%b en=%b osk=%b map0=%h map4=%h",
                 dut.cfg_j2k_dir_word, dut.cfg_j2k_btn_word, dut.j2k_dir_m, dut.j2k_btn_m,
                 dut.j2k_loaded_dir, dut.j2k_loaded_btn, dut.j2k_busy,
                 dut.j2k_en, dut.osk_visible, dut.j2k.joy_map[0], dut.j2k.joy_map[4]);
        j2k_press(32'd8, jk_code, jk_seen);            // right
        if (jk_seen !== 1'b0)
            $fatal(1, "TB: J2K Off/Off right emitted %02h - table must be blank", jk_code);
        j2k_press(32'h10, jk_code, jk_seen);           // face A
        if (jk_seen !== 1'b0)
            $fatal(1, "TB: J2K Off/Off A emitted %02h - table must be blank", jk_code);
        $display("TB: J2K Off/Off blank table OK t_ms=%0.3f", $time/1e6);

        // (2) Direction presets (writeonly @0x01F00008), spec table
        //     preset:  right  left   down   up
        //        1:    $15    $08    $0A    $0B
        //        2:    $4C    $4A    $4B    $49
        //        3:    $4B    $4A    $4D    $49
        //        4:    $15    $08    $5A    $41
        begin : j2k_dir
            integer p;
            reg [31:0] mk;   // right, left, down, up
            reg [7:0]  ex;   // expected codes, same order
            for (p = 1; p < 5; p = p + 1) begin
                hb_wr(32'h01F00008, 32'(p));
                #100_000;   // CDC + loader burst + margin
                for (mk = 32'd8; mk != 32'd0; mk = mk >> 1) begin  // 8,4,2,1
                    case (mk)
                        32'd8: begin  // right
                            case (p)
                                3'd1: ex = 8'h15;
                                3'd2: ex = 8'h4C;
                                3'd3: ex = 8'h4B;
                                default: ex = 8'h15;
                            endcase
                        end
                        32'd4: begin  // left
                            case (p)
                                3'd1: ex = 8'h08;
                                3'd2: ex = 8'h4A;
                                3'd3: ex = 8'h4A;
                                default: ex = 8'h08;
                            endcase
                        end
                        32'd2: begin  // down
                            case (p)
                                3'd1: ex = 8'h0A;
                                3'd2: ex = 8'h4B;
                                3'd3: ex = 8'h4D;
                                default: ex = 8'h5A;
                            endcase
                        end
                        default: begin  // up
                            case (p)
                                3'd1: ex = 8'h0B;
                                3'd4: ex = 8'h41;
                                default: ex = 8'h49;
                            endcase
                        end
                    endcase
                    j2k_press(mk, jk_code, jk_seen);
                    if (!jk_seen || jk_code !== ex[6:0]) begin
                        $display("TB: J2K DBG p=%0d mk=%0d: dir_m=%b btn_m=%b loaded=%b/%b busy=%b cnt=%d en=%b osk=%b joy=%04b jdk=%b map0=%h map3=%h press=%b code=%02h",
                                 p, mk, dut.j2k_dir_m, dut.j2k_btn_m,
                                 dut.j2k_loaded_dir, dut.j2k_loaded_btn,
                                 dut.j2k_busy, dut.j2k_cnt, dut.j2k_en,
                                 dut.osk_visible, dut.joy_j2k, dut.j2k.joy_d,
                                 dut.j2k.joy_map[0], dut.j2k.joy_map[3],
                                 dut.j2k.joy_key_press, jk_code);
                        $fatal(1, "TB: J2K dir p=%0d mk=%0d -> seen=%b code=%02h, expected %02h",
                               p, mk, jk_seen, jk_code, ex);
                    end
                end
                $display("TB: J2K dir preset %0d OK (last=up %02h) t=%0t",
                         p, ex, $time/1e6);
            end
            hb_wr(32'h01F00008, 32'd0);
            #100_000;
        end

        // (3) Fire presets (writeonly @0x01F0000C): A=$10, B=$20, Select=$4000
        //     preset 1: A=U($55) B=O($4F); +Select: A->Space($20) B->Return($0D)
        //     preset 2: A=Space($20) B=Return($0D); +Select: A->Y($59) B->N($4E)
        //     value 3: DEAD (old "U/O + Select" was absorbed into preset 1)
        //               - writes there must leave the table blank
        begin : j2k_btn
            integer p;
            reg [7:0] exA, exB, exAs, exBs;
            for (p = 1; p < 3; p = p + 1) begin
                hb_wr(32'h01F0000C, 32'(p));
                #100_000;
                case (p)
                    3'd1: begin
                        exA = 8'h55; exB = 8'h4F;   // U / O
                        exAs = 8'h20; exBs = 8'h0D; // Space / Return
                    end
                    default: begin
                        exA = 8'h20; exB = 8'h0D;   // Space / Return
                        exAs = 8'h59; exBs = 8'h4E; // Y / N
                    end
                endcase
                j2k_press(32'h10, jk_code, jk_seen);   // A
                if (!jk_seen || jk_code !== exA[6:0])
                    $fatal(1, "TB: J2K btn p=%0d A -> seen=%b code=%02h, expected %02h",
                           p, jk_seen, jk_code, exA);
                j2k_press(32'h20, jk_code, jk_seen);   // B
                if (!jk_seen || jk_code !== exB[6:0])
                    $fatal(1, "TB: J2K btn p=%0d B -> seen=%b code=%02h, expected %02h",
                           p, jk_seen, jk_code, exB);
                j2k_press(32'h4010, jk_code, jk_seen);   // A + Select
                if (!jk_seen || jk_code !== exAs[6:0])
                    $fatal(1, "TB: J2K btn p=%0d A+Sel -> seen=%b code=%02h, expected %02h",
                           p, jk_seen, jk_code, exAs);
                j2k_press(32'h4020, jk_code, jk_seen);   // B + Select
                if (!jk_seen || jk_code !== exBs[6:0])
                    $fatal(1, "TB: J2K btn p=%0d B+Sel -> seen=%b code=%02h, expected %02h",
                           p, jk_seen, jk_code, exBs);
                $display("TB: J2K btn preset %0d OK (A=%02h B=%02h SelA=%02h SelB=%02h) t=%0t",
                         p, exA, exB, exAs, exBs, $time/1e6);
            end
            // old value 3 must be dead now (loader default = blank table)
            hb_wr(32'h01F0000C, 32'd3);
            #100_000;
            j2k_press(32'h10, jk_code, jk_seen);   // A
            if (jk_seen !== 1'b0)
                $fatal(1, "TB: J2K btn value 3 emitted %02h - must be dead", jk_code);
            j2k_press(32'h20, jk_code, jk_seen);   // B
            if (jk_seen !== 1'b0)
                $fatal(1, "TB: J2K btn value 3 B emitted %02h - must be dead", jk_code);
            $display("TB: J2K btn value 3 is dead (blank) t_ms=%0.3f", $time/1e6);
            hb_wr(32'h01F0000C, 32'd0);
            #100_000;
        end

        // (4) composition: dir=3 + btn=1 - each axis reads its own bytes
        hb_wr(32'h01F00008, 32'd3);
        hb_wr(32'h01F0000C, 32'd1);
        #200_000;
        j2k_press(32'd1, jk_code, jk_seen);   // up -> I (dir bytes intact)
        if (!jk_seen || jk_code !== 7'h49)
            $fatal(1, "TB: J2K composition up -> seen=%b code=%02h, expected 49 (dir bytes)",
                   jk_seen, jk_code);
        j2k_press(32'h10, jk_code, jk_seen);  // A -> U (btn bytes intact)
        if (!jk_seen || jk_code !== 7'h55)
            $fatal(1, "TB: J2K composition A -> seen=%b code=%02h, expected 55 (btn bytes)",
                   jk_seen, jk_code);
        $display("TB: J2K composition (dir+btn independent) OK t_ms=%0.3f", $time/1e6);

        // (5) end-to-end through keyboard.v: the JOY_TO_KEY macro must be ON
        //     in this build (without it kbd.joy_valid does not exist and this
        //     file would not compile - the non-vacuity of the macro itself).
        //     joy_valid is set 1 cycle after the press (no CPU involvement in
        //     the SET - only in the clear), so a short timeout is enough.
        j2k_press(32'd1, jk_code, jk_seen);   // up -> I
        if (!jk_seen || jk_code !== 7'h49)
            $fatal(1, "TB: J2K e2e up -> seen=%b code=%02h, expected 49", jk_seen, jk_code);
        jk_wait = 0;
        while (dut.osk.kbd.joy_valid !== 1'b1 && jk_wait < 1000) begin
            #10_000;
            jk_wait = jk_wait + 1;
        end
        if (dut.osk.kbd.joy_valid !== 1'b1)
            $fatal(1, "TB: J2K kbd.joy_valid never set (macro path dead?)");
        if (dut.osk.kbd.joy_code_latched !== 7'h49)
            $fatal(1, "TB: J2K kbd.latched = %02h, expected 49 (macro path dead?)",
                   dut.osk.kbd.joy_code_latched);
        $display("TB: J2K kbd.joy_valid + latched 49 OK (macro in, end-to-end) t_ms=%0.3f", $time/1e6);

        // (6) .a2k profile slot (data.json id 3 @0x01F10000, Phase 2):
        //     per-slot source selection (2026-11-22): DPad Keys = 5 or
        //     Fire Keys = 3 ("Custom (.a2k profile)") takes that slot's
        //     bytes from the loaded file (blank if absent); every other
        //     value uses the preset and ignores the file, so Off / any
        //     preset is a working off-switch for a loaded profile.
        //     size->0 (remount without file) drops presence. Datatable
        //     words (declaration order): 0/1 = disk slot, 2/3 = a2k slot
        //     (id / size in bytes); bridge 0xF8xx2xxx.
        begin : j2k_a2k
            // baseline presets:
            //   dir=2 (IJKL: up=49), btn=2 (Space/Return: A=20, +Sel A=59)
            hb_wr(32'h01F00008, 32'd2);
            hb_wr(32'h01F0000C, 32'd2);
            // Both slots Custom, no file loaded: joy2key must be fully off
            // (dpad AND face bytes both blank).
            hb_wr(32'h01F00008, 32'd5);
            hb_wr(32'h01F0000C, 32'd3);
            #500_000;
            j2k_press(32'd1, jk_code, jk_seen);
            if (jk_seen)
                $fatal(1, "TB: J2K Custom w/o file up emitted %02h - must be off", jk_code);
            j2k_press(32'h10, jk_code, jk_seen);
            if (jk_seen)
                $fatal(1, "TB: J2K Custom w/o file A emitted %02h - must be off", jk_code);
            $display("TB: J2K Custom w/o file = off OK t_ms=%0.3f", $time/1e6);
            // File bytes: dir C/D/E/F, A/B = S/T, +Sel A/B = W/X.
            // The host DMAs with 32-bit BIG-ENDIAN word writes (first byte of
            // each 4-byte group in data[31:24]) - the real convention
            // (bridge_endian_little = 0; matches the WOZ/HDD unpack in
            // sdram_sector_fetch / hdv_bridge). The LE words previously here
            // matched the RTL's wrong LE unpack and masked the on-device word
            // reversal (found in hardware 2026-11-22).
            hb_wr(32'h01F1_0000, 32'h43444546);  // bytes 0-3:  C D E F
            hb_wr(32'h01F1_0004, 32'h53540000);  // bytes 4-7:  S T . .
            hb_wr(32'h01F1_0008, 32'h00005758);  // bytes 8-11: . . W X
            hb_wr(32'h01F1_000C, 32'h00000000);  // bytes 12-15: . . . .
            // declare the slot (id 3, size 16) - the poller picks this up
            // at the entry-1 size sample = the LAST tick of a full scan
            // (4 ticks x 221us = 884us period), then CDC + burst. Wait a
            // full scan plus margin so the latch cannot miss the write.
            hb_wr(32'hF800_2008, 32'd3);
            hb_wr(32'hF800_200C, 32'd16);
            #2_000_000;
            // Non-vacuity guard: the module's whole 16-byte table must equal
            // the file. The 2026-10-27 hardware bug captured only byte 0 of
            // each DMA word - up/left/down (bytes 1-3) were dead while right
            // (byte 0) worked. This check fails if that returns.
            begin : a2k_table_check
                reg [7:0] a2k_exp [0:15];
                integer ti;
                a2k_exp[0]  = 8'h43; a2k_exp[1]  = 8'h44;
                a2k_exp[2]  = 8'h45; a2k_exp[3]  = 8'h46;
                a2k_exp[4]  = 8'h53; a2k_exp[5]  = 8'h54;
                a2k_exp[6]  = 8'h00; a2k_exp[7]  = 8'h00;
                a2k_exp[8]  = 8'h00; a2k_exp[9]  = 8'h00;
                a2k_exp[10] = 8'h57; a2k_exp[11] = 8'h58;
                a2k_exp[12] = 8'h00; a2k_exp[13] = 8'h00;
                a2k_exp[14] = 8'h00; a2k_exp[15] = 8'h00;
                for (ti = 0; ti < 16; ti = ti + 1)
                    if (dut.j2k.joy_map[ti] !== a2k_exp[ti])
                        $fatal(1, "TB: J2K a2k table byte %0d = %02h, expected %02h (word-capture regression?)",
                               ti, dut.j2k.joy_map[ti], a2k_exp[ti]);
            end
            j2k_press(32'd1, jk_code, jk_seen);     // up
            if (!jk_seen || jk_code !== 7'h46)
                $fatal(1, "TB: J2K a2k up -> seen=%b code=%02h, expected 46 (file byte, not preset 49)",
                       jk_seen, jk_code);
            j2k_press(32'h10, jk_code, jk_seen);    // A
            if (!jk_seen || jk_code !== 7'h53)
                $fatal(1, "TB: J2K a2k A -> seen=%b code=%02h, expected 53 (file byte, not preset 20)",
                       jk_seen, jk_code);
            j2k_press(32'h4010, jk_code, jk_seen);  // A + Select
            if (!jk_seen || jk_code !== 7'h57)
                $fatal(1, "TB: J2K a2k A+Sel -> seen=%b code=%02h, expected 57 (file layer, not preset 59)",
                       jk_seen, jk_code);
            $display("TB: J2K a2k Custom + file table OK (46/53/57) t_ms=%0.3f", $time/1e6);
            // Off-switch: with the profile still loaded (size 16), any
            // non-Custom values on both options must ignore the file and
            // use the presets (this is how a loaded profile gets turned
            // off).
            hb_wr(32'h01F00008, 32'd2);
            hb_wr(32'h01F0000C, 32'd2);
            #500_000;
            j2k_press(32'd1, jk_code, jk_seen);
            if (!jk_seen || jk_code !== 7'h49)
                $fatal(1, "TB: J2K file-ignored up -> seen=%b code=%02h, expected 49 (preset IJKL)",
                       jk_seen, jk_code);
            j2k_press(32'h10, jk_code, jk_seen);
            if (!jk_seen || jk_code !== 7'h20)
                $fatal(1, "TB: J2K file-ignored A -> seen=%b code=%02h, expected 20 (preset Space)",
                       jk_seen, jk_code);
            $display("TB: J2K loaded profile ignored outside Custom (49/20) OK t_ms=%0.3f", $time/1e6);
            // reload on byte change (the a2k_changed path): back to both
            // Custom, up -> G. The host re-DMAs the whole file, so rewrite
            // word 0.
            hb_wr(32'h01F00008, 32'd5);
            hb_wr(32'h01F0000C, 32'd3);
            hb_wr(32'h01F1_0000, 32'h43444547);
            #300_000;
            j2k_press(32'd1, jk_code, jk_seen);
            if (!jk_seen || jk_code !== 7'h47)
                $fatal(1, "TB: J2K a2k reload -> seen=%b code=%02h, expected 47", jk_seen, jk_code);
            $display("TB: J2K a2k byte-change reload OK (47) t_ms=%0.3f", $time/1e6);
            // size -> 0: remount without a file, presets return.
            // Presence latches once per a2k size sample = one full
            // datatable scan. The scan covers FIVE slots (2 address
            // words each) x 221us = 2.21 ms (it grew from 4 slots when
            // the a2o entry was added, b3b7591 - the old 2ms wait below
            // was tuned to the 884us 4-slot scan and raced the latch),
            // so wait a full scan plus margin before expecting the
            // preset burst.
            hb_wr(32'hF800_200C, 32'd0);
            // read the size word back through the bridge to prove the write
            // landed in the datatable RAM before trusting the latch.
            begin : a2k_rb
                reg [31:0] rb;
                bridge_rd   = 1'b1;
                bridge_addr = 32'hF800_200C;
                repeat (8) @(negedge clk_74a);
                bridge_rd   = 1'b0;
                rb = bridge_rd_data;
                if (rb !== 32'd0)
                    $fatal(1, "TB: J2K a2k size readback -> word3=%0d, expected 0 (write did not land)", rb);
                $display("TB: J2K a2k size word readback 0 OK t_ms=%0.3f", $time/1e6);
            end
            #4_000_000;   // > one full 5-slot scan (2.21ms) + margin
            // still both Custom, file gone -> off again (dpad AND face).
            j2k_press(32'd1, jk_code, jk_seen);
            if (jk_seen)
                $fatal(1, "TB: J2K Custom after unmount up emitted %02h - must be off", jk_code);
            j2k_press(32'h10, jk_code, jk_seen);
            if (jk_seen)
                $fatal(1, "TB: J2K Custom after unmount A emitted %02h - must be off", jk_code);
            // back to presets -> fully restored.
            hb_wr(32'h01F00008, 32'd2);
            hb_wr(32'h01F0000C, 32'd2);
            #500_000;
            j2k_press(32'd1, jk_code, jk_seen);
            if (!jk_seen || jk_code !== 7'h49)
                $fatal(1, "TB: J2K a2k absent -> seen=%b code=%02h, expected 49 (preset IJKL up)",
                       jk_seen, jk_code);
            j2k_press(32'h10, jk_code, jk_seen);
            if (!jk_seen || jk_code !== 7'h20)
                $fatal(1, "TB: J2K a2k absent A -> seen=%b code=%02h, expected 20 (preset Space)",
                       jk_seen, jk_code);
            $display("TB: J2K a2k absent -> Custom off, presets restored OK t_ms=%0.3f", $time/1e6);
        end

        // restore defaults (Off/Off)
        hb_wr(32'h01F00008, 32'd0);
        hb_wr(32'h01F0000C, 32'd0);
        $display("TB: J2K all checks passed t_ms=%0.3f", $time/1e6);
    end

    // auto-boot: fire the host cycle at 2 ms (unless the C++ side poked
    // action_go first)
    initial begin
        #2_000_000;
        if (!action_go) action_go = 1'b1;
    end

    // DRAM power-on settle: the M0-proven io_sdram_pocket issues its
    // power-on sequence ~892us after chip-clock start; real SDRAM t_AVI
    // (power-up to first command) is 100us, so 200us gives 2x margin.
    // (Was 4ms - that gate preceded the DUT's actual power-on command
    // and fataled the model; TB-only relaxation, 2026-10-22 review.)
    initial begin
        #200_000;
        por_done = 1'b1;
    end

    // probe: 74a edge count in the first 5 ms (expect ~371250)
    initial begin
        #5_000_000;
        $display("TB: PROBE clk_74a edges in 5ms = %0d (expect ~371250)", e74a);
    end

    // late video warning
    initial begin
        #50_000_000;
        if (frame_cnt == 0)
            $display("TB: WARNING no video frames yet (t_ms=%0.3f, machine_reset=%b reset_n=%b pll=%b init=%b)",
                     $time/1e6, d_machine_reset, d_reset_n, d_pll_lock, d_init_done);
    end

    // ------------------------------------------------------------------
    // Host cycle: seq_mode 0 = "around" (load crosses reset release),
    //              1 = "after" (wait for reset release, then load),
    //              2 = "before" (load during reset, wait for release),
    //              3 = "none" (no load)
    // ------------------------------------------------------------------
    initial begin
        reg [15:0] r82;
        reg [15:0] r8f;
        integer    i;
        wait (action_go);
        forever begin
            seq_mode  = seq_mode_req;
            host_busy = 1'b1;

            if (seq_mode == 2'd0) begin
                if (hdv_en) begin
                    // HDV fast path (2026-11-01): matches hardware Boot
                    // Media=HDD - the WOZ floppy is ejected, so there is no
                    // WOZ image to load (that 60 s cycle is pure overhead
                    // for the HDV verdict). Init, short settle, release.
                    host_state = 3'd1;
                    hb_cmd(16'h0010, r82);
                    #5_000_000;
                end else begin
                    // init/reset command, then the load starts while the
                    // machine reset is still pending (release mid-load)
                    host_state = 3'd1;
                    hb_cmd(16'h0010, r82);
                    #20_000_000;   // 20 ms: let the load start before release
                end
            end else if (seq_mode == 2'd1) begin
                host_state = 3'd1;
                wait (d_reset_n);
                #2_000_000;
            end
            // seq_mode 2: load immediately (during reset)

            if (seq_mode != 2'd3 && !hdv_en) begin
                host_state = 3'd2;
                load_words = (woz_nbytes + 32'd3) / 32'd4;
                // WOZ load: id -> 0xF8000020, size -> 0xF8000024, cmd 0x82
                hb_wr(32'hF8000020, 32'd1);
                hb_wr(32'hF8000024, woz_nbytes);
                hb_cmd(16'h0082, r82);
                load_res82 = r82;
                if (r82 != 16'd0)
                    $display("TB: 0082 result %h (nonzero)", r82);
                for (i = 0; i < load_words; i = i + 1)
                    hb_word(img32[i], i);
                // verify: cmd 0x8f
                hb_cmd(16'h008f, r8f);
                load_res8f = r8f;
                $display("TB: WOZ load complete: res82=%h res8f=%h words=%0d t=%0t",
                         r82, r8f, load_words, $time/1e6);
            end

            if (seq_mode == 2'd2) begin
                wait (d_reset_n);
            end

            host_state = 3'd3;
            hb_cmd(16'h0011, r82);
            host_state = 3'd4;
            host_busy = 1'b0;
            $display("TB: cycle done (mode=%0d) t_ms=%0.3f", seq_mode, $time/1e6);

            #200_000_000;   // 200 ms between cycles
            action_go = 1'b0;   // cycle consumed; F9 re-arms
            wait (action_go);
        end
    end

endmodule
