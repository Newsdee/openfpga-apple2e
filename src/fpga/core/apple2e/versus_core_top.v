//
// versus_core_top.v - VERSUS dual-machine Apple IIe core top (Stage 4C, Track 3)
//
// Expert verdict 2026-12-15 (D3 + Q1-Q5 + findings 4-6): a NEW dedicated core,
// selected at elaboration time at the APF wrapper boundary, DROP-IN compatible
// with stream_video_core_top (SAME module port map + SAME parameters, so the
// `ic` instance in apf_top_apple2 binds unchanged under a compile-time variant).
// It does NOT modify the shipping single-machine architecture.
//
// Architecture (first diagnostic = native monochrome 560x192, NTSC REMOVED):
//   two `apple2` machines (A/B, same internal ROM) share ONE external 256 KiB
//   SRAM through sram_scheduler #(FIFO_DEPTH=4); versus_startup is the direct
//   SRAM pin-master for the cold-start clear + pattern test, then hands the
//   pins to the scheduler via sram_owner_wrapper (ONE physical tri-state).
//   Video: each machine's VIDEO/HBL/VBL bundle -> A's bundle delayed by DELTA
//   (=4) to align to B (Q1) -> A/B mux by displayed_player (Q2) -> mono_rgb ->
//   apf_stream_video (DEC2X=0). NO video_pipeline_q17 / HSHIFT / VBL_ALIGN /
//   composite (Q5). Peripherals disabled: WOZ, HDV, OSK, mouse, Mockingboard,
//   savestate, NTSC compositor.
//
// Findings embodied:
//   (4) APF readiness: PLL rst = pll_rst_pulse (power-on counter), NOT ~reset_n
//       (reset_n is driven by core_bridge_cmd host commands and stays 0 until
//       Reset-Exit, which is gated by status_boot_done=pll_locked - circular
//       otherwise). status_setup_done replaces the removed stor_init_done with
//       startup clear-done, synchronized to clk_74a.
//   (5) reset taxonomy: versus_startup cold_reset = a dedicated power-on
//       counter (cold_por_cnt, clk_74a domain; re-runs on FPGA reconfig via
//       GSR) -- NOT ~rst_sync[1]: rst_sync follows icb's reset_n, which stays
//       0 until Reset-Exit, and Reset-Exit is gated by status_setup_done
//       (= clear_done), so tying startup to rst_sync deadlocks boot
//       ("Error in Framework, Core not ready to run", hardware 2026-12-16).
//       A warm CPU reset never re-enters the sequence (no warm input by
//       design). machine_ce
//       (ce_a/ce_b) starts each machine's timing generator; cpu_hold/reset holds
//       the CPUs during the clear. [Phase-C: confirm reset does not hold the
//       timing generator, else the delta=4 stagger would not develop.]
//   (6) failure observability: fail/clear_done are exported on a bridge-readable
//       Versus status word (0x01F02xxx) so a startup failure is visible to the
//       host even when both machine CEs stay low and the raster never starts.
//
`timescale 1ns/1ps
module versus_core_top #(
    // Drop-in compatibility: apf_top_apple2 passes these to `ic`. Versus has no
    // overlay/WOZ/devkey diagnostics; accepted and unused.
    parameter OVL_SS_DIAG = 1'b0,
    parameter OVL_SS_ONLY = 1'b0,
    parameter DEVKEY_DIAG = 1'b0,
    // Game-port tie (expert review 2026-12-17): GAMEPORT lines are ACTIVE-HIGH.
    // The previous 8'hFF permanently asserted Open Apple + Closed Apple, so the
    // Apple IIe ROM's $C062 read at $C2BB saw bit7 set, branched past $C2C0 to
    // $C600, and the diagnostic's STA ($02),Y RAM-fill (addition table at $C7B4:
    // 53 43 2B 29 07 ...) ran instead of normal firmware - both machines
    // identical, text page garbage, dense-noise screen (the "garble").
    // Production tie = 8'h00, matching the 4B.1 harness. 8'h06 is RETAINED as
    // the deliberate self-test negative control; A=00/B=06 (or the reverse) is
    // the proposed hardware independence diagnostic: two divergent real
    // firmware workloads without custom ROMs.
    // Build-time diagnostics (expert verdict 2026-12-18): Versus-only macros
    // select the asymmetric GAMEPORT self-test diagnostic builds (A=00/B=06,
    // then reverse for the control). Defaults are the production ties. Eventual
    // runtime selection belongs to Pocket APF, not MiSTer CONF_STR; fullscreen
    // A and B remain available (side-by-side is additive, not replacing).
`ifdef VERSUS_DIAG_A06
    parameter GAMEPORT_A = 8'h06,
`else
    parameter GAMEPORT_A = 8'h00,
`endif
`ifdef VERSUS_DIAG_B06
    parameter GAMEPORT_B = 8'h06,
`else
    parameter GAMEPORT_B = 8'h00,
`endif
    parameter WOZ_DBG     = 1'b0
) (

///////////////////////////////////////////////////
// clock inputs 74.25mhz (asynchronous domains)
input   wire            clk_74a,
input   wire            clk_74b,

///////////////////////////////////////////////////
// cartridge interface (UNUSED in Versus - tied off)
inout   wire    [7:0]   cart_tran_bank2,
output  wire            cart_tran_bank2_dir,
inout   wire    [7:0]   cart_tran_bank3,
output  wire            cart_tran_bank3_dir,
inout   wire    [7:0]   cart_tran_bank1,
output  wire            cart_tran_bank1_dir,
inout   wire    [7:4]   cart_tran_bank0,
output  wire            cart_tran_bank0_dir,
inout   wire            cart_tran_pin30,
output  wire            cart_tran_pin30_dir,
output  wire            cart_pin30_pwroff_reset,
inout   wire            cart_tran_pin31,
output  wire            cart_tran_pin31_dir,

// infrared (unused)
input   wire            port_ir_rx,
output  wire            port_ir_tx,
output  wire            port_ir_rx_disable,

// GBA link port (unused)
inout   wire            port_tran_si,
output  wire            port_tran_si_dir,
inout   wire            port_tran_so,
output  wire            port_tran_so_dir,
inout   wire            port_tran_sck,
output  wire            port_tran_sck_dir,
inout   wire            port_tran_sd,
output  wire            port_tran_sd_dir,

///////////////////////////////////////////////////
// cellular psram 0/1 (UNUSED in Versus - tied off)
output  wire    [21:16] cram0_a,
inout   wire    [15:0]  cram0_dq,
input   wire            cram0_wait,
output  wire            cram0_clk,
output  wire            cram0_adv_n,
output  wire            cram0_cre,
output  wire            cram0_ce0_n,
output  wire            cram0_ce1_n,
output  wire            cram0_oe_n,
output  wire            cram0_we_n,
output  wire            cram0_ub_n,
output  wire            cram0_lb_n,
output  wire    [21:16] cram1_a,
inout   wire    [15:0]  cram1_dq,
input   wire            cram1_wait,
output  wire            cram1_clk,
output  wire            cram1_adv_n,
output  wire            cram1_cre,
output  wire            cram1_ce0_n,
output  wire            cram1_ce1_n,
output  wire            cram1_oe_n,
output  wire            cram1_we_n,
output  wire            cram1_ub_n,
output  wire            cram1_lb_n,

///////////////////////////////////////////////////
// sdram (UNUSED in Versus first diagnostic - tied off; mp2 kept for SDC)
output  wire    [12:0]  dram_a,
output  wire    [1:0]   dram_ba,
inout   wire    [15:0]  dram_dq,
output  wire    [1:0]   dram_dqm,
output  wire            dram_clk,
output  wire            dram_cke,
output  wire            dram_ras_n,
output  wire            dram_cas_n,
output  wire            dram_we_n,

///////////////////////////////////////////////////
// sram - the shared 256 KiB x16 chip (AS6C2016-55BIN), Versus main memory
output  wire    [16:0]  sram_a,
inout   wire    [15:0]  sram_dq,
output  wire            sram_oe_n,
output  wire            sram_we_n,
output  wire            sram_ub_n,
output  wire            sram_lb_n,

///////////////////////////////////////////////////
// vblank driven by dock (NOT the Versus switch reference - machine HBL/VBL is)
input   wire            vblank,

///////////////////////////////////////////////////
// debug uart / user pads / i2c (unused - tied off)
output  wire            dbg_tx,
input   wire            dbg_rx,
output  wire            user1,
input   wire            user2,
inout   wire            aux_sda,
output  wire            aux_scl,
output  wire            vpll_feed,

///////////////////////////////////////////////////
// video, audio output to scaler
output  wire    [23:0]  video_rgb,
output  wire            video_rgb_clock,
output  wire            video_rgb_clock_90,
output  wire            video_de,
output  wire            video_skip,
output  wire            video_vs,
output  wire            video_hs,

output  wire            audio_mclk,
input   wire            audio_adc,
output  wire            audio_dac,
output  wire            audio_lrck,

///////////////////////////////////////////////////
// bridge bus (synchronous to clk_74a)
output  wire            bridge_endian_little,
input   wire    [31:0]  bridge_addr,
input   wire            bridge_rd,
output  reg     [31:0]  bridge_rd_data,
input   wire            bridge_wr,
input   wire    [31:0]  bridge_wr_data,

///////////////////////////////////////////////////
// controller data
input   wire    [31:0]  cont1_key,
input   wire    [31:0]  cont2_key,
input   wire    [31:0]  cont3_key,
input   wire    [31:0]  cont4_key,
input   wire    [31:0]  cont1_joy,
input   wire    [31:0]  cont2_joy,
input   wire    [31:0]  cont3_joy,
input   wire    [31:0]  cont4_joy,
input   wire    [15:0]  cont1_trig,
input   wire    [15:0]  cont2_trig,
input   wire    [15:0]  cont3_trig,
input   wire    [15:0]  cont4_trig
);

    // ==================================================================
    // simple constant tie-offs
    // ==================================================================
    assign bridge_endian_little = 0;
    assign port_ir_tx = 1'b0;
    assign port_ir_rx_disable = 1'b1;

    // ==================================================================
    // PLL (Q4): preserve the ic|mp1 / ic|mp2 hierarchy the SDC references.
    //   mp1 = apf_stream_proto_pll : outclk_0 = 14.311905 MHz (machine/pixel,
    //         0deg), outclk_1 = 14.311905 MHz (90deg, DDR pad), outclk_2 =
    //         3.072 MHz (audio base). SDC sram_clk = ic|mp1|...general[0].
    //   mp2 = apple2e_sdram_pll   : 133.12 MHz SDRAM clocks (SDRAM unused in
    //         Versus, but mp2 is kept so the SDC ic|mp2 dram refs resolve).
    // Finding 4: PLL rst = pll_rst_pulse (power-on counter), NOT ~reset_n.
    // ==================================================================
    reg  [16:0] pll_por_cnt;
    wire        pll_rst_pulse;
    always @(posedge clk_74a) begin
        if (pll_por_cnt != 17'd32767) pll_por_cnt <= pll_por_cnt + 17'd1;
    end
    assign pll_rst_pulse = (pll_por_cnt < 17'd32767);

    wire clk_core_14318;
    wire clk_core_14318_90;
    wire clk_core_3072;
    wire pll_core_locked;
    wire pll_core_locked_s;

    apf_stream_proto_pll mp1 (
        .refclk   ( clk_74a ),
        .rst      ( pll_rst_pulse ),
        .outclk_0 ( clk_core_14318 ),
        .outclk_1 ( clk_core_14318_90 ),
        .outclk_2 ( clk_core_3072 ),
        .locked   ( pll_core_locked )
    );

    wire sdram_ctrl_clk, sdram_chip_clk, sdram_chip_clk_90, sdram_pll_locked;
    apple2e_sdram_pll mp2 (
        .refclk   ( clk_74a ),
        .rst      ( pll_rst_pulse ),
        .outclk_0 ( sdram_ctrl_clk ),
        .outclk_1 ( sdram_chip_clk ),
        .outclk_2 ( sdram_chip_clk_90 ),
        .locked   ( sdram_pll_locked )
    );

    // pll_core_locked synchronized into the 74a domain (finding 4 readiness)
    synch_3 #(.WIDTH(1)) s01_pll_sync (.i(pll_core_locked), .o(pll_core_locked_s), .clk(clk_74a));

    // ==================================================================
    // reset taxonomy (finding 5)
    //   reset_n is driven by core_bridge_cmd (host Reset Exit/Enter), NOT a
    //   port. Host reset_n -> machine domain 2FF. PLL lock -> machine 2FF.
    //   versus_startup cold_reset = cold_por_cnt power-on hold (below), NOT
    //   ~rst_sync[1] (rst_sync follows icb reset_n = 0 until Reset-Exit, and
    //   Reset-Exit waits on clear_done -> circular). Warm reset never re-enters.
    // ==================================================================
    wire reset_n;                 // driven by core_bridge_cmd icb (below)
    reg  [1:0] rst_sync;
    always @(posedge clk_core_14318 or negedge reset_n) begin
        if (!reset_n) rst_sync <= 2'b00;
        else          rst_sync <= {rst_sync[0], 1'b1};
    end
    reg  [1:0] lock_sync;
    always @(posedge clk_core_14318) begin
        lock_sync <= {lock_sync[0], pll_core_locked};
    end

    // Platform cold reset for versus_startup (findings 4/5): saturating
    // power-on counter in the clk_74a domain (same style as pll_por_cnt;
    // GSR-initialized, re-runs on FPGA reconfiguration), ~27 us hold, then
    // synchronized into the machine domain. NOT derived from rst_sync (host
    // Reset Exit) -- that deadlocks the APF handshake (see header finding 5).
    reg  [15:0] cold_por_cnt;
    wire        cold_reset_74a;
    always @(posedge clk_74a) begin
        if (cold_por_cnt != 16'd65535) cold_por_cnt <= cold_por_cnt + 16'd1;
    end
    assign cold_reset_74a = (cold_por_cnt < 16'd2000);
    // 2026-12-16 (integrated-TB forensics): the power-on hold reaches
    // u_startup's ASYNC reset pin through this clk_74a-registered copy, NOT
    // through the former 2FF sync clocked by clk_core_14318. That sync was
    // broken twice over: (1) clk_core_14318 does not exist until the PLL rst
    // releases (~441 us, pll_por_cnt), long after the 27 us cold pulse ended,
    // so cold_sync never sampled a 1; (2) even a direct wire would not work,
    // because cold_reset_74a is high FROM t=0 (counter GSR-0) and an async
    // reset only fires on a 0->1 EDGE (Verilator 2-state has no X->1 either).
    // Result of the bug: startup ran from t=0 with GSR-zeroed registers --
    // su_we_n=0 held chip WE# LOW from power-on, the SRAM never saw a WE#
    // fall for the first write, its addr/lanes latch kept initial (masked)
    // values, and the word-0 pattern commit was silently dropped (sim: verify
    // fail at first read; hardware: same fail-closed path -> frozen raster =
    // garbled screen + dead L/R). Registering on clk_74a produces a real
    // edge ~13.5 ns after GSR release; deassertion follows the 27 us pulse
    // end -- ~414 us BEFORE the first 14.318 MHz clock edge, so there is no
    // recovery/removal risk. On hardware the same reg is GSR-initialized and
    // the async pin is level-sensitive, so behavior matches sim exactly.
    // Startup's FSM then starts cleanly at S_RESET when the clock begins.
    reg  cold_reset_d;
    initial cold_reset_d = 1'b0;   // sim power-up; hardware relies on GSR
    always @(posedge clk_74a) cold_reset_d <= cold_reset_74a;

    wire osk_cmd_reset = 1'b0;                 // OSK disabled in Versus
    wire machine_reset_base = ~rst_sync[1] | ~lock_sync[1] | osk_cmd_reset;

    // ---- versus_startup control ----
    wire        su_own, clear_done, vs_fail, cpu_hold, ce_a, ce_b;
    wire [16:0] su_a;
    wire        su_oe_n, su_we_n, su_ub_n, su_lb_n, su_dq_oe;
    wire [15:0] su_dq_out, su_dq_in, sch_dq_in;

    // machine reset: platform/PLL reset OR startup cpu_hold (holds CPUs during
    // the clear). machine_ce (ce_a/ce_b) separately starts each timing gen.
    wire machine_reset_a = machine_reset_base | cpu_hold;
    wire machine_reset_b = machine_reset_base | cpu_hold;

    // slow blink for FLASH_CLK (~2 Hz)
    reg  [22:0] blink_div;
    always @(posedge clk_core_14318 or posedge machine_reset_base) begin
        if (machine_reset_base) blink_div <= 23'b0;
        else                    blink_div <= blink_div + 1'b1;
    end

    // ==================================================================
    // controller synchronization to the machine domain (existing pattern)
    //   A/B select (Q2): cont1_key_m[8]=L -> A, cont1_key_m[9]=R -> B.
    // ==================================================================
    wire [31:0] cont1_key_m;
    synch_3 #(.WIDTH(32)) s_joy_key (.i(cont1_key), .o(cont1_key_m), .clk(clk_core_14318));
    // (cont2_key synchronizer REMOVED 2026-12-19: the per-player D-pad mode
    // was dropped - the Pocket handheld delivers one pad on cont1 only, so
    // cont2 never populates. The port stays for wrapper compatibility.)

    // ==================================================================
    // Input stage (PLAN_VERSUS_INPUT_2026-12-18, owner direction 2026-12-18):
    //  - one apple2e_osk keyboard handler PER MACHINE: isolated K buses (a
    //    shared read pointer would corrupt interleaved reads of one bus);
    //    both handlers see the same USB/OSK sources => keyboard maps to both
    //    machines at once by default; the kb_mode mux routes per option.
    //  - one joy_to_key per player (byte-pinned donor machine/osk/
    //    joy_to_key.v - instantiated, never edited). D-pad passes through
    //    the donor default table (IJKM cursor keys); face bits are MASKED
    //    out of the joy bus and injected by Versus glue instead: A -> ENTER,
    //    B -> SPACE (donor default UO is not the requested minimum set).
    //  - digital GAMEPORT buttons follow the ROUTED pad word (both mode
    //    lights BOTH machines; off mode zeroes them; follow mode lights
    //    only the displayed machine); diagnostic builds keep the pure
    //    self-test tie instead.
    //  - OSK overlay video, open/closed apple, command_reset and the a2o
    //    ports are unused in Versus (no on-screen keyboard in this variant).
    // ==================================================================
    // cont3 (docked USB HID) synced into the machine domain here (the osk
    // wrapper used to sync internally; Versus drives hid_to_ps2 directly).
    wire [31:0] cont3_key_m;
    wire [31:0] cont3_joy_m;
    wire [15:0] cont3_trig_m;
    synch_3 #(.WIDTH(32)) s_kbd3_key  (.i(cont3_key),  .o(cont3_key_m),  .clk(clk_core_14318));
    synch_3 #(.WIDTH(32)) s_kbd3_joy  (.i(cont3_joy),  .o(cont3_joy_m),  .clk(clk_core_14318));
    synch_3 #(.WIDTH(16)) s_kbd3_trig (.i(cont3_trig), .o(cont3_trig_m), .clk(clk_core_14318));

    // cont word -> joy bus: D-PAD ONLY (bits 3:0 = up,down,left,right per the
    // shipping glue pattern). Face bits are injected by Versus glue instead,
    // and L/R/Start/Select are deliberately NOT on the joy bus: flash #11
    // showed pad buttons reaching the keyboard path through the osk wrapper's
    // pad-driven OSK controls (transparency cycle / open-nav), which is what
    // made L/R emit keys and machine B's typing erratic. Versus wires
    // hid_to_ps2 + keyboard directly, so the pad can never touch the USB
    // keyboard path at all.
    wire [31:0] a_pad_word;   // assigned after the select logic (symmetric)
    wire [31:0] b_pad_word;   // assigned after the select logic (symmetric)
    // Declaration-order rule (phantom-wire lesson, 2026-12-18/19): the
    // routing arm logic below reads displayed_player and pad_mode_m
    // combinationally - every identifier it uses must be DECLARED above
    // it, or Verilator resolved a later-declared name to a phantom
    // implicit wire. Both are declared here; their drivers (the select
    // logic, the synch_3 output and the pad muxes) stay in place.
    reg  displayed_player;    // 0 = A, 1 = B (mux select / pad-follow)
    // D-pad routing (owner decision 2026-12-19, merged option set: field
    // reports hit "weird edge cases" - the old per-player mode routed
    // machine B to cont2, which the Pocket handheld NEVER populates (one
    // pad, cont1), so "per player" silently killed B). pad_mode (interact
    // 0x01F00028, OSD option renamed "D-pad"):
    //   0 = follows the displayed machine (default; power-on 0 is
    //       Quartus-safe)
    //   1 = drives BOTH machines from cont1
    //   2 = OFF: routed pad word is zeroed - no key injection AND no
    //       gameport face buttons (contrast Joy2Key OFF, which silences
    //       injection but keeps gameport alive)
    // Joy2Key (0x01F00024) stays a separate GLOBAL converter switch that
    // applies to whatever target this routing selects.
    reg  [1:0] pad_mode;   // power-on 0 = follows displayed (Quartus-safe)
    // (pad_mode write lives with the aligned-address config block below)
    wire [1:0] pad_mode_m;
    synch_3 #(.WIDTH(2)) s_pad_mode (.i(pad_mode), .o(pad_mode_m), .clk(clk_core_14318));
    // ---- release-to-re-arm after routing change (expert review 2026-12-19
    // §4; SECOND review §2 fixes three defects of the first attempt):
    // edge detectors sit AFTER routing, so a button held across a routing
    // change registers as a NEW press on the new machine (donor joy_d
    // down-edge + glue edge detectors).
    //   1. route_chg was REGISTERED -> one interval late: the pad muxes
    //      re-route combinationally from displayed_player, so a held button
    //      could phantom-press before the disarm took effect. Detection is
    //      now COMBINATIONAL (current vs registered history) and gates the
    //      arm outputs for the whole mismatch interval.
    //   2. the re-arm guard `arm_a &&` only ever assigned 1 when the arm
    //      was ALREADY 1 -> permanent lockout after the first routing
    //      change (sim and hardware alike). Guard removed; re-arm is
    //      purely neutral-word driven.
    //   3. the declaration initializer (arm = 1'b1) is simulation-only:
    //      Quartus powers registers up at 0 (§9 lesson). The arms now
    //      reset-load to 1 so hardware starts armed.
    // A display change only re-routes in FOLLOW mode (pad_mode_m==0):
    // BOTH and OFF routing ignore displayed_player, so those mode changes
    // must not interrupt either player (second review §2).
    reg  [1:0] padm_prev;
    reg        disp_prev;
    always @(posedge clk_core_14318 or negedge reset_n) begin
        if (!reset_n) begin
            padm_prev <= 2'd0;
            disp_prev <= 1'b0;
        end else begin
            padm_prev <= pad_mode_m;
            disp_prev <= displayed_player;
        end
    end
    wire route_chg_c = (pad_mode_m != padm_prev) ||
                       ((pad_mode_m == 2'd0) && (displayed_player != disp_prev));
    reg  arm_a, arm_b;
    always @(posedge clk_core_14318 or negedge reset_n) begin
        if (!reset_n) begin
            arm_a <= 1'b1;   // reset-load: Quartus powers up at 0
            arm_b <= 1'b1;
        end else if (route_chg_c) begin
            arm_a <= 1'b0;   // disarm until the routed word returns to neutral
            arm_b <= 1'b0;
        end else begin
            if (a_pad_word[5:0] == 6'd0) arm_a <= 1'b1;
            if (b_pad_word[5:0] == 6'd0) arm_b <= 1'b1;
        end
    end
    wire arm_a_eff = arm_a & ~route_chg_c;
    wire arm_b_eff = arm_b & ~route_chg_c;
    wire [3:0] dpad_a_m = arm_a_eff ? a_pad_word[3:0] : 4'd0;
    wire [3:0] dpad_b_m = arm_b_eff ? b_pad_word[3:0] : 4'd0;
    wire [15:0] joy_a = {12'b000000000000,
                         dpad_a_m[0], dpad_a_m[1],
                         dpad_a_m[2], dpad_a_m[3]};
    wire [15:0] joy_b = {12'b000000000000,
                         dpad_b_m[0], dpad_b_m[1],
                         dpad_b_m[2], dpad_b_m[3]};

    // face-button glue edges (A=cont[4] -> ENTER 7'h0D, B=cont[5] -> SPACE
    // 7'h20; letter codes are ASCII-equal per the donor table comment).
    reg  c1a_d, c1b_d, c2a_d, c2b_d;
    always @(posedge clk_core_14318) begin
        c1a_d <= a_pad_word[4];
        c1b_d <= a_pad_word[5];
        c2a_d <= b_pad_word[4];
        c2b_d <= b_pad_word[5];
    end
    wire c1a_e = arm_a_eff & a_pad_word[4] & ~c1a_d;
    wire c1b_e = arm_a_eff & a_pad_word[5] & ~c1b_d;
    wire c2a_e = arm_b_eff & b_pad_word[4] & ~c2a_d;
    wire c2b_e = arm_b_eff & b_pad_word[5] & ~c2b_d;

    wire [6:0] glue_code_a = c1a_e ? 7'h0D : 7'h20;
    wire [6:0] glue_code_b = c2a_e ? 7'h0D : 7'h20;
    wire [6:0] j2k_code_a, j2k_code_b;
    wire       j2k_press_a, j2k_press_b;
    // Joy2Key option gates ALL injection: donor D-pad codes AND the glue
    // face keys (field report #16: glue bypassed the enable, so "off" did
    // nothing).
    wire       inj_press_a = j2k_en_m & (j2k_press_a | ((c1a_e | c1b_e) & ~j2k_press_a));
    wire       inj_press_b = j2k_en_m & (j2k_press_b | ((c2a_e | c2b_e) & ~j2k_press_b));
    wire [6:0] inj_code_a  = j2k_press_a ? j2k_code_a : glue_code_a;
    wire [6:0] inj_code_b  = j2k_press_b ? j2k_code_b : glue_code_b;

    // interact options (Versus interact.json addresses; clk_74a write domain,
    // synced into the machine domain like every other menu value).
    // Expert review 2026-12-19: the APF bridge forces pmp_addr[1:0]=00
    // (io_bridge_peripheral.v:168), so option addresses must be 4-byte
    // aligned: 0x20 kb_mode, 0x24 j2k, 0x28 pad_mode (ids unchanged).
    // Config ownership (SECOND review §3): these are bridge-domain HOST
    // preferences, not machine state - captured exactly like the shipping
    // core's cfg_reboot_word (apf_stream_video_top.v): plain posedge clk_74a
    // capture with NO reset interaction. The host writes persisted values at
    // boot BEFORE Reset Exit (established for cfg_reboot_word), so writes
    // must land while reset_n is low. The old reset-branch capture +
    // default-load hack lost persisted OFF writes: j2k_wr_in_reset cleared
    // on the next reset clock, so the default-load re-fired on top of the
    // menu value.
    // Power-on defaults come from the Quartus power-up value 0 (§9 lesson -
    // `initial` blocks are simulation-only): kb_mode=0 both, pad_mode=0
    // follows-displayed, and j2k is stored INVERTED (j2k_disable): power-up
    // 0 = joy2key ENABLED = the interact defaultval (1=ON), no reset-load
    // needed under any host write ordering.
    reg  [1:0] kb_mode;      // 0=both, 1=A only, 2=B only (power-on 0 = both)
    reg        j2k_disable;  // menu ON(1) -> 0; power-on 0 = joy2key enabled
    always @(posedge clk_74a) begin
        if (bridge_wr && bridge_addr == 32'h01F00020)
            kb_mode <= bridge_wr_data[1:0];
        if (bridge_wr && bridge_addr == 32'h01F00024)
            j2k_disable <= ~bridge_wr_data[0];
        if (bridge_wr && bridge_addr == 32'h01F00028)
            pad_mode <= bridge_wr_data[1:0];
    end
    wire [1:0] kb_mode_m;
    wire       j2k_disable_m;
    wire       j2k_en_m;
    synch_3 #(.WIDTH(2)) s_kb_mode (.i(kb_mode), .o(kb_mode_m), .clk(clk_core_14318));
    synch_3 #(.WIDTH(1)) s_j2k_dis (.i(j2k_disable), .o(j2k_disable_m), .clk(clk_core_14318));
    assign j2k_en_m = ~j2k_disable_m;

    // ==================================================================
    // Quartus power-up lesson (2026-12-19 field report, flash #15): registers
    // power up at 0 and `initial` blocks are simulation-only, so the donor
    // joy_map default table came up BLANK on hardware (D-pad dead on both
    // machines) while every Verilator gate passed. Fix without touching the
    // pinned donor: boot-load bytes 0..5 (right/left/down/up -> K/J/M/I,
    // A/B -> U/O) into BOTH joy_to_key instances over their ioctl map port
    // once after reset release.
    // ==================================================================
    localparam [7:0] J2K_MAP_IDX = 8'h03;   // donor JOYMAP_INDEX
    reg  [3:0] jmap_idx;
    reg        jmap_load;
    reg        jmap_done;
    wire [7:0] jmap_data = (jmap_idx == 4'd0) ? 8'h4B :  // right -> K
                           (jmap_idx == 4'd1) ? 8'h4A :  // left  -> J
                           (jmap_idx == 4'd2) ? 8'h4D :  // down  -> M
                           (jmap_idx == 4'd3) ? 8'h49 :  // up    -> I
                           (jmap_idx == 4'd4) ? 8'h55 :  // A     -> U
                                               8'h4F;   // B     -> O
    always @(posedge clk_core_14318 or negedge reset_n) begin
        if (!reset_n) begin
            jmap_idx  <= 4'd0;
            jmap_load <= 1'b0;
            jmap_done <= 1'b0;
        end else if (!jmap_done) begin
            // Off-by-one fix (expert review 2026-12-19 §2): the first cycle
            // after reset only ASSERTS write-valid while index 0 is still
            // presented; the index advances only on cycles where the write
            // was already asserted, so the donor (which samples download+wr
            // together) sees idx 0..5 in order and byte 0 (right -> K) is no
            // longer skipped.
            // SECOND review §4: write-valid stayed asserted one cycle too
            // long, so the donor accepted a DUPLICATE final write (sequence
            // 0,1,2,3,4,5,5). Deassert jmap_load in the same cycle the last
            // entry is presented: exactly six accepted writes per run.
            if (jmap_load) begin
                if (jmap_idx == 4'd5) begin
                    jmap_load <= 1'b0;   // deassert with the final write
                    jmap_done  <= 1'b1;
                end else begin
                    jmap_idx <= jmap_idx + 4'd1;
                end
            end else begin
                jmap_load <= 1'b1;   // assert only; keep idx 0 for the write
            end
        end
    end
    joy_to_key j2k_a (
        .clk(clk_core_14318), .reset(machine_reset_a), .enable(j2k_en_m),
        .joy(joy_a), .shift(1'b0),
        .ioctl_download(jmap_load), .ioctl_wr(jmap_load),
        .ioctl_addr({21'd0, jmap_idx}), .ioctl_data(jmap_data),
        .ioctl_index(J2K_MAP_IDX),
        .joy_key_press(j2k_press_a), .joy_key_code(j2k_code_a));
    joy_to_key j2k_b (
        .clk(clk_core_14318), .reset(machine_reset_b), .enable(j2k_en_m),
        .joy(joy_b), .shift(1'b0),
        .ioctl_download(jmap_load), .ioctl_wr(jmap_load),
        .ioctl_addr({21'd0, jmap_idx}), .ioctl_data(jmap_data),
        .ioctl_index(J2K_MAP_IDX),
        .joy_key_press(j2k_press_b), .joy_key_code(j2k_code_b));

    // ==================================================================
    // Keyboard path per machine: hid_to_ps2 (USB HID type-4 -> PS/2) +
    // keyboard (PS/2 + joy inject -> Apple II K bus). The apple2e_osk
    // wrapper is deliberately NOT used in Versus: its pad-driven OSK
    // controls (transparency cycle on face-select, open/nav keys) let pad
    // buttons reach the keyboard path (flash #11 field report: L/R emitted
    // keys, machine-B typing erratic). Direct wiring isolates them.
    // ==================================================================
    wire [7:0] kbus_a_raw, kbus_b_raw;
    wire       reads_a, reads_b, akd_a_raw, akd_b_raw;
    wire [10:0] ps2_a, ps2_b;
    // keyboard.v drives soft_reset/video_toggle/palette_toggle (the osk
    // wrapper consumed them); Versus leaves them as unused wires.
    wire kb_sr_a, kb_vt_a, kb_pt_a;
    wire kb_sr_b, kb_vt_b, kb_pt_b;
    // Expert review 2026-12-19: kb_mode used to gate the FINAL K/AKD after
    // the USB+pad merge, which also blocked pad-injected keys. The USB
    // reports are now gated BEFORE conversion; the keyboard merge always
    // carries pad input regardless of kb_mode.
    wire [31:0] cont3_key_ag  = (kb_mode_m == 2'd0 || kb_mode_m == 2'd1) ? cont3_key_m : 32'h0;
    wire [31:0] cont3_joy_ag  = (kb_mode_m == 2'd0 || kb_mode_m == 2'd1) ? cont3_joy_m : 32'h0;
    wire [15:0] cont3_trig_ag = (kb_mode_m == 2'd0 || kb_mode_m == 2'd1) ? cont3_trig_m : 16'h0;
    wire [31:0] cont3_key_bg  = (kb_mode_m == 2'd0 || kb_mode_m == 2'd2) ? cont3_key_m : 32'h0;
    wire [31:0] cont3_joy_bg  = (kb_mode_m == 2'd0 || kb_mode_m == 2'd2) ? cont3_joy_m : 32'h0;
    wire [15:0] cont3_trig_bg = (kb_mode_m == 2'd0 || kb_mode_m == 2'd2) ? cont3_trig_m : 16'h0;
    hid_to_ps2 hid_a (
        .clk(clk_core_14318), .reset(machine_reset_a),
        .joy(cont3_joy_ag), .trig(cont3_trig_ag), .mods(cont3_key_ag[15:8]),
        .ps2_key(ps2_a));
    hid_to_ps2 hid_b (
        .clk(clk_core_14318), .reset(machine_reset_b),
        .joy(cont3_joy_bg), .trig(cont3_trig_bg), .mods(cont3_key_bg[15:8]),
        .ps2_key(ps2_b));
    keyboard kbd_a (
        .PS2_Key(ps2_a),
        .virtual_active(1'b0), .virtual_event(1'b0), .virtual_pressed(1'b0),
        .virtual_code(7'h0), .virtual_control(1'b0),
        .virtual_open_apple(1'b0), .virtual_closed_apple(1'b0),
        .CLK_14M(clk_core_14318), .reset(machine_reset_a),
        .reads(reads_a), .K(kbus_a_raw), .akd(akd_a_raw),
        .open_apple(), .closed_apple(),
        .soft_reset(kb_sr_a), .video_toggle(kb_vt_a), .palette_toggle(kb_pt_a),
        .joy_key_code(inj_code_a), .joy_key_press(inj_press_a));
    keyboard kbd_b (
        .PS2_Key(ps2_b),
        .virtual_active(1'b0), .virtual_event(1'b0), .virtual_pressed(1'b0),
        .virtual_code(7'h0), .virtual_control(1'b0),
        .virtual_open_apple(1'b0), .virtual_closed_apple(1'b0),
        .CLK_14M(clk_core_14318), .reset(machine_reset_b),
        .reads(reads_b), .K(kbus_b_raw), .akd(akd_b_raw),
        .open_apple(), .closed_apple(),
        .soft_reset(kb_sr_b), .video_toggle(kb_vt_b), .palette_toggle(kb_pt_b),
        .joy_key_code(inj_code_b), .joy_key_press(inj_press_b));

    // K/AKD pass straight through: the kb_mode gate now lives upstream at
    // the USB reports (see hid_to_ps2 gating), never after the merge.
    wire [7:0] kbus_a = kbus_a_raw;
    wire [7:0] kbus_b = kbus_b_raw;
    wire       akd_a  = akd_a_raw;
    wire       akd_b  = akd_b_raw;
`ifdef VERSUS_DIAG_A06
    wire [7:0] gameport_a = GAMEPORT_A;   // diagnostic build: pure self-test tie
`else
    wire [7:0] gameport_a = {2'b00, 1'b0, 1'b0, 1'b0,
                             a_pad_word[5], a_pad_word[4], 1'b0};
`endif
`ifdef VERSUS_DIAG_B06
    wire [7:0] gameport_b = GAMEPORT_B;
`else
    wire [7:0] gameport_b = {2'b00, 1'b0, 1'b0, 1'b0,
                             b_pad_word[5], b_pad_word[4], 1'b0};
`endif
    wire [31:0] cont1_joy_m;
    synch_3 #(.WIDTH(32)) s_joy_analog (.i(cont1_joy), .o(cont1_joy_m), .clk(clk_core_14318));

    // ==================================================================
    // A/B player select (Q2): requested_player from the shoulder buttons;
    // displayed_player latched only during shared native vertical+horizontal
    // blanking (aligned machine HBL/VBL - NOT the dock vblank). Neither/both
    // pressed -> retain. Power-on -> A.
    // ==================================================================
    // (displayed_player is declared at the top with the pad-routing block -
    //  the arm logic reads it combinationally; this block is its only writer)
    reg  [1:0] disp_mode = 2'd0; // 0=SBS, 1=Full A, 2=Full B (L/R cycle)
    wire sel_hbl, sel_vbl;       // driven by the video mux section below
    wire req_a = cont1_key_m[8]; // L
    wire req_b = cont1_key_m[9]; // R
    // (requested_player == req_b; the select logic below reads req_a/req_b directly)
    // Pending-selection register (expert verdict 2026-12-18): press EDGES are
    // captured at any time and applied at the next shared blanking. The old
    // level-sampled select lost short presses (TB +switchtest: a 5 us R press
    // never reached the blanking window and dp stayed 0). Neither/both
    // pending -> retain (Q2); power-on -> A.
    reg  pend_a, pend_b;
    reg  req_a_d, req_b_d;

    always @(posedge clk_core_14318 or negedge reset_n) begin
        if (!reset_n) begin
            displayed_player <= 1'b0;   // power-on -> A
            disp_mode    <= 2'd0;       // expert review 2026-12-19: explicit reset
            pend_a     <= 1'b0;
            pend_b     <= 1'b0;
            req_a_d    <= 1'b0;
            req_b_d    <= 1'b0;
        end else begin
            if (req_b && !req_b_d) pend_b <= 1'b1;   // R press edge
            if (req_a && !req_a_d) pend_a <= 1'b1;   // L press edge
            req_a_d <= req_a;
            req_b_d <= req_b;
            if (sel_vbl && sel_hbl) begin                   // shared blanking
                // L/R cycle the DISPLAY MODE (owner request 2026-12-19):
                //   R forward: SBS -> Full A -> Full B -> SBS
                //   L backward: SBS -> Full B -> Full A -> SBS
                // Fullscreen modes force displayed_player; SBS retains the
                // last machine so pad-follow routing keeps its meaning.
                reg [1:0] next_mode;
                next_mode = disp_mode;
                if (pend_b && !pend_a) begin
                    pend_b <= 1'b0;
                    next_mode = (disp_mode == 2'd0) ? 2'd1 :
                                (disp_mode == 2'd1) ? 2'd2 : 2'd0;
                end else if (pend_a && !pend_b) begin
                    pend_a <= 1'b0;
                    next_mode = (disp_mode == 2'd0) ? 2'd2 :
                                (disp_mode == 2'd1) ? 2'd0 : 2'd1;
                end else if (pend_a && pend_b) begin
                    // expert review 2026-12-19: simultaneous L+R recovery -
                    // clear both requests, no mode change (the old code left
                    // both set forever, permanently locking the select).
                    pend_a <= 1'b0;
                    pend_b <= 1'b0;
                end
                disp_mode <= next_mode;
                if (next_mode == 2'd1) displayed_player <= 1'b0;
                else if (next_mode == 2'd2) displayed_player <= 1'b1;
            end
        end
    end

    // D-pad routing muxes (need displayed_player declared above; owner
    // decision 2026-12-19 - see pad_mode declaration). SYMMETRIC per
    // expert review 2026-12-19: follow-mode routes cont1 to the DISPLAYED
    // machine only. OFF (2) zeroes BOTH words: no injection, no gameport.
    // (The old per-player mode read cont2 - dropped: one pad on cont1.)
    assign a_pad_word = (pad_mode_m == 2'd2) ? 32'h0 :               // off
                        (pad_mode_m == 2'd1) ? cont1_key_m :         // both
                        (displayed_player)   ? 32'h0 : cont1_key_m;  // follows
    assign b_pad_word = (pad_mode_m == 2'd2) ? 32'h0 :
                        (pad_mode_m == 2'd1) ? cont1_key_m :
                        (displayed_player)   ? cont1_key_m : 32'h0;


    // ==================================================================
    // SRAM pin-master mux: physical pins come from the wrapper (startup OR
    // scheduler). The scheduler's read-data input (dq_in) ties to the bus.
    // ==================================================================
    wire [15:0] sch_dq_out;
    wire        sch_dq_oe;
    wire [16:0] sch_a;
    wire        sch_oe_n, sch_we_n, sch_ub_n, sch_lb_n;

    sram_owner_wrapper u_owner (
        .sram_a     ( sram_a ),
        .sram_dq    ( sram_dq ),
        .sram_oe_n  ( sram_oe_n ),
        .sram_we_n  ( sram_we_n ),
        .sram_ub_n  ( sram_ub_n ),
        .sram_lb_n  ( sram_lb_n ),
        .su_own     ( su_own ),
        .su_a       ( su_a ),
        .su_oe_n    ( su_oe_n ),
        .su_we_n    ( su_we_n ),
        .su_ub_n    ( su_ub_n ),
        .su_lb_n    ( su_lb_n ),
        .su_dq_out  ( su_dq_out ),
        .su_dq_oe   ( su_dq_oe ),
        .su_dq_in   ( su_dq_in ),
        .sch_a      ( sch_a ),
        .sch_oe_n   ( sch_oe_n ),
        .sch_we_n   ( sch_we_n ),
        .sch_ub_n   ( sch_ub_n ),
        .sch_lb_n   ( sch_lb_n ),
        .sch_dq_out ( sch_dq_out ),
        .sch_dq_oe  ( sch_dq_oe ),
        .sch_dq_in  ( sch_dq_in )
    );

    // ==================================================================
    // versus_startup: direct SRAM pin-master for the cold-start clear +
    // pattern test. diag_pattern=1 (diagnostic build). cold_reset = platform
    // cold reset; locked = synchronized PLL lock.
    // ==================================================================
    wire [63:0] a_ss5, b_ss5;
    wire [15:0] sched_a_do, sched_b_do;
    wire        a_we, b_we, a_aux, b_aux;
    wire [17:0] a_addr, b_addr;
    wire [7:0]  a_di, b_di;

    // ------------------------------------------------------------------
    // Machine A peripheral bus (WOZ Disk II, VERSUS_WOZ). The ports were
    // open in the diagnostic build; they are connected unconditionally so
    // the default build stays behaviour-identical (unused wires trim away).
    // The PD mux below is the ONLY behavioural difference: with VERSUS_WOZ
    // off, a_pd_mux is the same 8'd0 the port had before.
    // ------------------------------------------------------------------
    wire [15:0] a_cpu_addr;
    wire        a_cpu_we;
    wire        a_pz;
    wire [7:0]  a_io_sel, a_dev_sel;
    wire [7:0]  a_pd_mux;
    // Machine B peripheral bus (Phase 1c dual-play). Same unconditional
    // connection pattern as machine A above: outside VERSUS_DUALPLAY these
    // wires are driven by machine_b's outputs and trim away, and b_pd_mux is
    // the same 8'd0 the PD port had before - the default build is untouched.
    wire [15:0] b_cpu_addr;
    wire        b_cpu_we;
    wire        b_pz;
    wire [7:0]  b_io_sel, b_dev_sel;
    wire [7:0]  b_pd_mux;
    wire        hold_a, hold_b;   // section 4.5 boot/release STALL (0 outside DUALPLAY)
    wire [15:0] dataslot_requestwrite_id;   // 0082 slot id -> sdram_storage
`ifdef VERSUS_WOZ
    // WOZ floppy stack wires (mirror apf_stream_video_top.v M0/M1 naming).
    wire             sdram_path_rst = pll_rst_pulse;  // core-power reset (shipping :2482)
    wire [7:0]  woz_dout;
    wire [31:0] woz_sd_lba;
    wire        woz_sd_rd, woz_sd_wr, woz_sd_ack;
    wire [7:0]  woz_sd_buff_din, woz_sd_buff_dout;
    wire        woz_sd_buff_wr;
    wire [13:0] woz_sd_buff_addr;   // [8:0] driven by the transport, [13:9] tied 0
    wire [5:0]  woz_sd_blk_cnt0;
    wire        woz_transport_fault;
    wire        mc_img_mounted;
    wire [63:0] mc_img_size;
    wire [2:0]  mc_state;
    reg         mc_mounted_d;
    wire        mc_mount_rise;
    // M0 storage: coordinator result (machine domain) + fetch service
    wire        stor_init_done;
    wire        stor_res_valid_m;
    wire [1:0]  stor_res_code_m;
    wire [1:0]  stor_res_fail_m;
    wire [31:0] stor_res_nbytes_m;
    wire        stor_new_load_m;
    wire        stor_fetch_req, stor_fetch_busy, stor_sector_ready;
    wire [15:0] stor_fetch_lba, stor_sector_lba;
    wire [8:0]  stor_sector_byte_addr;
    wire [7:0]  stor_sector_byte_data;
    wire        stor_sector_done, stor_fetch_fault;
    // Transport A fetch-side interface wires. Under VERSUS_DUALPLAY the
    // arbiter (end of this section) sits between them and the stor_fetch_*
    // service ports; otherwise the glue assigns below pass them straight
    // through (netlist-identical to the pre-Phase-1c direct wiring).
    wire        wtr_a_req, wtr_a_busy, wtr_a_ready, wtr_a_fault, wtr_a_done;
    wire [15:0] wtr_a_lba, wtr_a_slba;
    wire [8:0]  wtr_a_saddr;
    wire [7:0]  wtr_a_sdata;
    // Slot-6 PD mux: Disk II data/ROM reads only when the slot is selected
    // (mirrors apf_stream_video_top.v:3296-3302, single-priority version).
    assign a_pd_mux = (a_dev_sel[6] | a_io_sel[6]) ? woz_dout : 8'h00;
`ifdef VERSUS_DUALPLAY
    // Machine B slot-6 PD mux (mirror of A; VERSUS_DUALPLAY requires
    // VERSUS_WOZ). woz_dout_b is driven by the B engine in the dual-play
    // block at the end of this section.
    wire [7:0] woz_dout_b;
    assign b_pd_mux = (b_dev_sel[6] | b_io_sel[6]) ? woz_dout_b : 8'h00;
`else
    assign b_pd_mux = 8'd0;
`endif
`else
    assign a_pd_mux = 8'd0;
    assign b_pd_mux = 8'd0;
`endif

    // Section 4.5 boot/release hold drivers: the hold FSM (end of section)
    // drives hold_a/hold_b under VERSUS_WOZ && VERSUS_DUALPLAY only. Every
    // other configuration ties the STALL pins low here - including
    // DUALPLAY-without-WOZ, which would otherwise leave them undriven
    // (expert review 2026-12-21 Q5; the sim runner hard-rejects that
    // combination too). Phase 3 adds the game-over freeze qualifier
    // under VERSUS_DUALPLAY.
`ifdef VERSUS_WOZ
`ifdef VERSUS_DUALPLAY
    // hold FSM drives hold_a/hold_b (end of section) - no default here
`else
    assign hold_a = 1'b0;
    assign hold_b = 1'b0;
`endif
`else
    assign hold_a = 1'b0;
    assign hold_b = 1'b0;
`endif

    versus_startup #(
        .DELTA(4), .SETTLE_CYCLES(1024), .WD_LIMIT(2000000)
    ) u_startup (
        .clk(clk_core_14318),
        .cold_reset(cold_reset_d),
        .locked(lock_sync[1]),
        .diag_pattern(1'b1),
        .su_a(su_a), .su_oe_n(su_oe_n), .su_we_n(su_we_n),
        .su_ub_n(su_ub_n), .su_lb_n(su_lb_n),
        .su_dq_out(su_dq_out), .su_dq_oe(su_dq_oe), .su_dq_in(su_dq_in),
        .su_own(su_own), .clear_done(clear_done), .fail(vs_fail),
        .cpu_hold(cpu_hold), .ce_a(ce_a), .ce_b(ce_b)
    );

    // clear_done synchronized to clk_74a for the APF readiness (finding 4)
    wire clear_done_74a;
    synch_3 #(.WIDTH(1)) s_clear_sync (.i(clear_done), .o(clear_done_74a), .clk(clk_74a));
    wire vs_fail_74a;
    synch_3 #(.WIDTH(1)) s_fail_sync  (.i(vs_fail), .o(vs_fail_74a), .clk(clk_74a));
    // 2026-12-17 flash #5 diagnostic: free-running 74a counter -> ~2.2 Hz
    // full-screen white/black flash, muxed over the video while startup has
    // failed. A hardware fail-closed state (frozen raster -> adapter noise)
    // then becomes unmistakable on screen: FLASHING = startup failed
    // (verify/clear/watchdog); garble WITHOUT flashing = startup OK and the
    // corruption is in machine traffic. Diagnostic-only; success path is
    // bit-identical to before (vs_fail_74a=0 -> apf_rgb=mono_rgb).
    reg  [23:0] fail_flash_cnt;
    always @(posedge clk_74a) fail_flash_cnt <= fail_flash_cnt + 24'd1;

    // ==================================================================
    // sram_scheduler #(FIFO_DEPTH=4): dual-machine arbitration over the one
    // shared SRAM. Production stagger DELTA=4, stress_delay=0.
    // ==================================================================
    sram_scheduler #(
        .FIFO_DEPTH(4)
    ) u_sched (
        .clk(clk_core_14318),
        .ce_a(ce_a), .ce_b(ce_b),
        // machine A
        .a_we(a_we), .a_addr(a_addr), .a_di(a_di), .a_aux(a_aux),
        .a_ss5(a_ss5), .a_do(sched_a_do),
        // machine B
        .b_we(b_we), .b_addr(b_addr), .b_di(b_di), .b_aux(b_aux),
        .b_ss5(b_ss5), .b_do(sched_b_do),
        .stress_delay(8'd0),
        // shared chip pins -> owner wrapper (scheduler side)
        .sram_a(sch_a),
        .dq_in(sch_dq_in), .dq_out(sch_dq_out), .dq_oe(sch_dq_oe),
        .sram_oe_n(sch_oe_n), .sram_we_n(sch_we_n),
        .sram_ub_n(sch_ub_n), .sram_lb_n(sch_lb_n),
        // instrumentation (open in Versus top)
        .pred_cons_a(), .pred_cons_b(), .rd_grant_a(), .rd_grant_b(),
        .dq_drive_o(), .win_valid_o(), .win_owner_o(),
        .dbg_logical_a(), .dbg_logical_b(), .dbg_phys_a(), .dbg_phys_b(),
        .dbg_overflow(), .dbg_conflict()
    );

    // ==================================================================
    // Machine A (apple2) - full port map; peripherals tied off (first
    // diagnostic). RAM bus + ss-word5 -> scheduler; VIDEO/HBL/VBL -> video.
    // ==================================================================
    wire        a_video, a_hbl, a_vbl;
    wire        a_spk;

    apple2 machine_a (
        .CLK_14M(clk_core_14318), .CLK_2M(), .PALMODE(1'b0), .ROMSWITCH(1'b1),
        .CPU_WAIT(1'b0),
        .PHASE_ZERO(a_pz), .PHASE_ZERO_R(), .PHASE_ZERO_F(),
        .FLASH_CLK(blink_div[22]),
        .reset(machine_reset_a), .cpu(1'b1), .STALL(hold_a),
        .ADDR(a_cpu_addr), .ram_addr(a_addr), .D(a_di), .ram_do(sched_a_do), .aux(a_aux),
        .PD(a_pd_mux), .CPU_WE(a_cpu_we), .IRQ_n(1'b1), .NMI_n(1'b1), .ram_we(a_we),
        .VIDEO(a_video), .COLOR_LINE(), .RUN_FILL_OK(), .TEXT_MODE(),
        .EARLY_VIDEO(), .HGR_MODE(), .HGR80_MODE(), .GR2(), .COL80(),
        .DHIRES_MODE(), .HBL(a_hbl), .VBL(a_vbl),
        .K(kbus_a), .READ_KEY(reads_a), .AKD(akd_a), .AN(),
        .GAMEPORT(gameport_a), .PDL_STROBE(), .STB(),
        .IO_SELECT(a_io_sel), .DEVICE_SELECT(a_dev_sel), .IO_STROBE(),
        .ioctl_addr(25'd0), .ioctl_data(8'd0), .ioctl_index(8'd0),
        .ioctl_download(1'b0), .ioctl_wr(1'b0), .saturn_5_inslot(1'b0),
        .speaker(a_spk),
        .DBG_T65_REGS(), .DBG_DI(), .DBG_ROM_ADDR(), .DBG_ROM_OUT(),
        .ss_addr(10'd5), .ss_wdata(64'd0), .ss_wren(1'b0), .ss_rdata(a_ss5),
        .machine_ce(ce_a), .cpu_frozen(),
        .Z80_EN(1'b0), .Z80_A(16'd0), .Z80_DO(8'd0), .Z80_WE(1'b0), .CPU_DI()
    );

    // ==================================================================
    // Machine B (apple2) - identical, ce_b / machine_reset_b / b_* nets.
    // Phase 1c: the slot-6 disk bus (ADDR/PHASE_ZERO/IO_SELECT/
    // DEVICE_SELECT/CPU_WE/PD) is now connected like machine A's; the B
    // engine itself is instantiated under VERSUS_DUALPLAY at the end of the
    // WOZ section (hold_b drives STALL; 1'b0 outside DUALPLAY).
    // ==================================================================
    wire        b_video, b_hbl, b_vbl;
    wire        b_spk;

    apple2 machine_b (
        .CLK_14M(clk_core_14318), .CLK_2M(), .PALMODE(1'b0), .ROMSWITCH(1'b1),
        .CPU_WAIT(1'b0),
        .PHASE_ZERO(b_pz), .PHASE_ZERO_R(), .PHASE_ZERO_F(),
        .FLASH_CLK(blink_div[22]),
        .reset(machine_reset_b), .cpu(1'b1), .STALL(hold_b),
        .ADDR(b_cpu_addr), .ram_addr(b_addr), .D(b_di), .ram_do(sched_b_do), .aux(b_aux),
        .PD(b_pd_mux), .CPU_WE(b_cpu_we), .IRQ_n(1'b1), .NMI_n(1'b1), .ram_we(b_we),
        .VIDEO(b_video), .COLOR_LINE(), .RUN_FILL_OK(), .TEXT_MODE(),
        .EARLY_VIDEO(), .HGR_MODE(), .HGR80_MODE(), .GR2(), .COL80(),
        .DHIRES_MODE(), .HBL(b_hbl), .VBL(b_vbl),
        .K(kbus_b), .READ_KEY(reads_b), .AKD(akd_b), .AN(),
        .GAMEPORT(gameport_b), .PDL_STROBE(), .STB(),
        .IO_SELECT(b_io_sel), .DEVICE_SELECT(b_dev_sel), .IO_STROBE(),
        .ioctl_addr(25'd0), .ioctl_data(8'd0), .ioctl_index(8'd0),
        .ioctl_download(1'b0), .ioctl_wr(1'b0), .saturn_5_inslot(1'b0),
        .speaker(b_spk),
        .DBG_T65_REGS(), .DBG_DI(), .DBG_ROM_ADDR(), .DBG_ROM_OUT(),
        .ss_addr(10'd5), .ss_wdata(64'd0), .ss_wren(1'b0), .ss_rdata(b_ss5),
        .machine_ce(ce_b), .cpu_frozen(),
        .Z80_EN(1'b0), .Z80_A(16'd0), .Z80_DO(8'd0), .Z80_WE(1'b0), .CPU_DI()
    );

    // ==================================================================
    // Phase 2a score channel (VERSUS_SCORE; expert review
    // review_OWNO66L2ZEA7Z6PF2MB5LVTYBP APPROVED 2026-12-22, decisions
    // P2-1/P2-2/P2-3/P2-5/P2-7): config channel (74a -> machine domain,
    // toggle-strobe CDC) + one passive RAM-write tap per machine (plan §5).
    // Modules are unconditional in versus_score_tap.v (vs_sector_arbiter
    // pattern); only these instantiations are gated, so shipping builds
    // (define off) are untouched. Display consumption lands in 2b - the 2a
    // outputs stay open (trimmed). Bridge readback needs no change: the
    // default-0 casex arm covers 0x01F0002C/30 (finding F8).
    // ==================================================================
`ifdef VERSUS_SCORE
    wire        score_cfg_en_m;
    wire [15:0] score_cfg_addr_m;
    wire        score_cfg_aux_m;
    wire [1:0]  score_format_m;
    wire        score_mr_m;
    // Tap outputs (Phase 2b): consumed by the score display layer in the
    // SBS+SCORE build; named wires keep them peekable and trimmable when
    // the display is off (2a shipped them open).
    wire [31:0] score_digits_a_w, score_digits_b_w;
    wire [31:0] score_val_a_w,    score_val_b_w;
    wire        score_update_a_w, score_update_b_w;
    wire [15:0] tap_count_a_w,    tap_count_b_w;
    // Disk-swap clear: stor_new_load_m exists only inside VERSUS_WOZ; tie 0
    // outside it (the tap/capture needs no WOZ - P2-5).
`ifdef VERSUS_WOZ
    wire        score_new_load = stor_new_load_m;
`else
    wire        score_new_load = 1'b0;
`endif
    versus_score_cfg u_score_cfg (
        .clk_74a        (clk_74a),
        .clk_machine    (clk_core_14318),
        .bridge_wr      (bridge_wr),
        .bridge_addr    (bridge_addr),
        .bridge_wr_data (bridge_wr_data),
        .cfg_en_m       (score_cfg_en_m),
        .cfg_addr_m     (score_cfg_addr_m),
        .cfg_aux_m      (score_cfg_aux_m),
        .format_m       (score_format_m),
        .match_reset_m  (score_mr_m)
    );
    versus_score_tap u_score_tap_a (
        .clk          (clk_core_14318),
        .reset        (machine_reset_a),
        .we           (a_we),
        .addr         (a_addr[15:0]),
        .di           (a_di),
        .aux          (a_aux),
        .cfg_en       (score_cfg_en_m),
        .cfg_addr     (score_cfg_addr_m),
        .cfg_aux      (score_cfg_aux_m),
        .format       (score_format_m),
        .match_reset  (score_mr_m),
        .new_load     (score_new_load),
        .score_digits (score_digits_a_w),
        .score_val    (score_val_a_w),
        .score_update (score_update_a_w),
        .tap_count    (tap_count_a_w)
    );
    versus_score_tap u_score_tap_b (
        .clk          (clk_core_14318),
        .reset        (machine_reset_b),
        .we           (b_we),
        .addr         (b_addr[15:0]),
        .di           (b_di),
        .aux          (b_aux),
        .cfg_en       (score_cfg_en_m),
        .cfg_addr     (score_cfg_addr_m),
        .cfg_aux      (score_cfg_aux_m),
        .format       (score_format_m),
        .match_reset  (score_mr_m),
        .new_load     (score_new_load),
        .score_digits (score_digits_b_w),
        .score_val    (score_val_b_w),
        .score_update (score_update_b_w),
        .tap_count    (tap_count_b_w)
    );
`endif

    // ==================================================================
    // Video (Q5: NTSC REMOVED; Q1: delay A's bundle by DELTA=4; Q2: A/B mux
    // in shared native blanking). mono_rgb -> apf_stream_video DEC2X=0.
    // ==================================================================
    // DELTA=4 delay on machine A's VIDEO/HBL/VBL to align its raster to B
    // (A's CE rises first, so A's timing generator leads B by DELTA).
    reg  [4:0] a_dly_v, a_dly_h, a_dly_b;   // DELTA=4 align pipelines (Q1)
    always @(posedge clk_core_14318) begin
        // A video / hbl / vbl delayed by exactly DELTA=4 clocks to align to B
        a_dly_v <= {a_dly_v[3:0], a_video};
        a_dly_h <= {a_dly_h[3:0], a_hbl};
        a_dly_b <= {a_dly_b[3:0], a_vbl};
    end
    // Tap selection (expert verdict 2026-12-18): the [4:0] pipeline makes
    // tap[4] a FIVE-stage (5-clock) delay for the DELTA=4 CE stagger - an
    // off-by-one. TB measurement (DELTA mm, complete frames, primed): tap[3]
    // vs B HBL/VBL = 0/0 mismatches; tap[4] = 524/2 per frame. Tap[3] is the
    // aligned tap; zero mismatches after priming is the acceptance gate.
    wire a_video_al = a_dly_v[3];
    wire a_hbl_al   = a_dly_h[3];
    wire a_vbl_al   = a_dly_b[3];

    // A/B mux (displayed_player). Both bundles are aligned; selection only
    // changes displayed_player during blanking (above), so the mux never
    // switches mid-line/mid-frame.
    wire sel_video = displayed_player ? b_video : a_video_al;
    assign sel_hbl = displayed_player ? b_hbl   : a_hbl_al;
    assign sel_vbl = displayed_player ? b_vbl   : a_vbl_al;

    // mono RGB (Q5): native monochrome, no NTSC / composite / HSHIFT.
`ifdef VERSUS_SBS
    // ==================================================================
    // Option 3 side-by-side (PLAN_VERSUS_OPTION3_SIDEBYSIDE_2026-12-18):
    // ping-pong monochrome line buffers, two 280-px panes (A left, B right)
    // composed into the EXISTING 560x192 DE geometry at the existing
    // ~14.318 MHz output clock. No extra shared-SRAM traffic.
    // Measured facts (TB SBSMEAS/SBSRLE, 2026-12-18):
    //   - active window = 560 clocks at 14.318 MHz (HBL low = active,
    //     352 clocks = blanking); output video_de window == machine window.
    //   - logical pixel = 2 clocks (280 logical px/line; min video run in
    //     the 96-clock dump = 2 clocks = 1 logical px; char cell 7 logical).
    //   - ce_a/ce_b are constant high in-window: no pixel tick exists, so
    //     the write side writes BOTH clocks of a pair into the same logical
    //     index (widx>>1) - no phase assumption anywhere.
    // Swap at window fall; read side runs 1:1 per clock in the NEXT window
    // => one-line latency (~1/192 frame), irrelevant for gameplay.
    // Fullscreen A/B path below is untouched when the macro is off.
    // ==================================================================
    reg [279:0] lb_a_w0, lb_a_w1, lb_b_w0, lb_b_w1;
    reg  [9:0]  sbs_widx;
    reg         sbs_vde_d;
    reg         sbs_wr_bank;
    always @(posedge clk_core_14318) begin
        sbs_vde_d <= video_de;
        if (video_de) begin
            sbs_widx <= sbs_widx + 10'd1;
            if (sbs_wr_bank) begin
                lb_a_w1[sbs_widx[9:1]] <= a_video_al;
                lb_b_w1[sbs_widx[9:1]] <= b_video;
            end else begin
                lb_a_w0[sbs_widx[9:1]] <= a_video_al;
                lb_b_w0[sbs_widx[9:1]] <= b_video;
            end
        end else begin
            sbs_widx <= 10'd0;
            if (sbs_vde_d) sbs_wr_bank <= ~sbs_wr_bank;   // window fall: swap
        end
    end
    // READ side must use the bank the WRITE side is NOT writing this window
    // (the one completed at the previous window fall) - selecting the write
    // bank would compose a half-written line (first sim gate caught exactly
    // this: obs matched no prev-line index column).
    wire [279:0] sbs_rd_a = sbs_wr_bank ? lb_a_w0 : lb_a_w1;
    wire [279:0] sbs_rd_b = sbs_wr_bank ? lb_b_w0 : lb_b_w1;
    wire [9:0]   sbs_bidx = sbs_widx - 10'd280;
    wire         sbs_px   = (sbs_widx < 10'd280) ? sbs_rd_a[sbs_widx[8:0]]
                                         : sbs_rd_b[sbs_bidx[8:0]];
    // Runtime display mode: SBS composer, or one machine's aligned raster
    // fullscreen (same 560x192 geometry, natural 2-clock pixel doubling).
    // Hoisted shared geometry (F3 restructure 2026-12-22): dpl + base_px
    // were defined inside the DIAG_IN branch; the Phase 2b score layer
    // needs both, and mono_src must have exactly ONE driver across every
    // define combination.
    wire [8:0] dpl = (sbs_widx < 10'd280) ? sbs_widx[8:0] : sbs_bidx[8:0];
    wire       base_px = (disp_mode == 2'd0) ? sbs_px :
                         (disp_mode == 2'd1) ? a_video_al : b_video;
`ifdef VERSUS_SCORE
    // ---- Phase 2b score display layer (P2-4 standalone recipe) ----
    // Own vbl-anchored line counter (copy of the dline pattern - the diag
    // machinery is inside VERSUS_DIAG_IN which no build sets). Same domain
    // as everything downstream (clk_core_14318, F4): no CDC in the layer.
    reg  [8:0] sline;
    reg        svde_d, svbl_d;
    always @(posedge clk_core_14318) begin
        svde_d <= video_de;
        svbl_d <= sel_vbl;
        if (sel_vbl && !svbl_d)       sline <= 9'd0;
        else if (video_de && !svde_d) sline <= sline + 9'd1;
    end
    // Leader comparator: normalized MSB-first 32-bit word (formats 0/1/2
    // are already MSB-first - nibble 7 = bits[31:28]; format 3 reverses
    // the low half, display order cap0..cap3 = nibbles 0..3). Unsigned
    // 32-bit compare = lexicographic nibble compare. INTERIM live-leader
    // semantics (strictly higher score); Phase 3 supersedes with the
    // match-end winner latch.
    wire [31:0] s_norm_a = (score_format_m == 2'd3)
        ? {score_digits_a_w[3:0],  score_digits_a_w[7:4],
           score_digits_a_w[11:8], score_digits_a_w[15:12], 16'd0}
        : score_digits_a_w;
    wire [31:0] s_norm_b = (score_format_m == 2'd3)
        ? {score_digits_b_w[3:0],  score_digits_b_w[7:4],
           score_digits_b_w[11:8], score_digits_b_w[15:12], 16'd0}
        : score_digits_b_w;
    // Display gate: profile enabled AND SBS display mode. Fullscreen modes
    // (disp_mode 1/2) have no pane geometry for the overlay - the score
    // layer is SBS-only (P2-4); tap/capture stays WOZ-independent (P2-5).
    wire s_score_en = score_cfg_en_m && (disp_mode == 2'd0);
    wire s_leader_a = s_score_en && (s_norm_a > s_norm_b);
    wire s_leader_b = s_score_en && (s_norm_b > s_norm_a);
    // Pane-scanned enables: the output window scans A (clocks 0-279) then
    // B (280-559); each overlay draws only in its own pane.
    wire s_ov_en_a = s_score_en && (sbs_widx < 10'd280);
    wire s_ov_en_b = s_score_en && (sbs_widx >= 10'd280);
    wire        s_zone_a, s_px_a, s_zone_b, s_px_b;
    versus_score_overlay u_score_ov_a (
        .sline  (sline),
        .dpl    (dpl),
        .digits (score_digits_a_w),
        .format (score_format_m),
        .en     (s_ov_en_a),
        .leader (s_leader_a),
        .zone   (s_zone_a),
        .px     (s_px_a)
    );
    versus_score_overlay u_score_ov_b (
        .sline  (sline),
        .dpl    (dpl),
        .digits (score_digits_b_w),
        .format (score_format_m),
        .en     (s_ov_en_b),
        .leader (s_leader_b),
        .zone   (s_zone_b),
        .px     (s_px_b)
    );
    wire s_score_zone = s_zone_a | s_zone_b;
    wire s_score_px   = s_px_a   | s_px_b;
`else
    wire s_score_zone = 1'b0;
    wire s_score_px   = 1'b0;
`endif
`ifdef VERSUS_DIAG_IN
    // ==================================================================
    // Diagnostic overlay v2 (expert review 2026-12-19 §5 corrections;
    // SECOND review §5: the shared 12-bit stick timer was 3580 clocks =
    // 0.25 ms at 14.318 MHz - ~1000x too short to eyeball, and one timer
    // for all five events let continuous activity on A refresh B's
    // indicator): monochrome indicator SQUARES drawn in BOTH panes at
    // pane-local columns, visible in ALL display modes; INDEPENDENT
    // per-event frame counters hold each indicator 20 vertical blanks
    // (~333 ms at 60 Hz); line anchor reset at vertical-blank start;
    // both disp_mode bits shown; no raw/final K pair (redundant after the
    // keyboard-gating fix). Layout per pane (8-px squares):
    //   row 1 (line 1..8):   VIEW x3 (SBS/A/B) | SEL x2 (A/B) | J2K x2
    //   row 2 (line 10..17): PAD x3 (follow/both/off) | INJA | INJB |
    //                        KA | KB | ACKB
    // ==================================================================
    reg  [8:0] dline;
    reg        dvde_d, vbl_d;
    always @(posedge clk_core_14318) begin
        dvde_d <= video_de;
        vbl_d  <= sel_vbl;
        if (sel_vbl && !vbl_d) dline <= 9'd0;            // blank start = anchor
        else if (video_de && !dvde_d) dline <= dline + 9'd1;
    end
    localparam [4:0] STICK_FRAMES = 5'd20;   // hold window: 15-30 frames
    reg  [4:0] stk_ia_cnt, stk_ib_cnt, stk_ka_cnt, stk_kb_cnt, stk_ab_cnt;
    reg        stk_ia, stk_ib, stk_ka, stk_kb, stk_ab;
    wire       kvalid_a = kbus_a[7];
    wire       kvalid_b = kbus_b[7];
    wire       vbl_start = sel_vbl && !vbl_d;   // same anchor as dline
    always @(posedge clk_core_14318 or negedge reset_n) begin
        if (!reset_n) begin
            stk_ia <= 1'b0; stk_ib <= 1'b0; stk_ka <= 1'b0;
            stk_kb <= 1'b0; stk_ab <= 1'b0;
            stk_ia_cnt <= 5'd0; stk_ib_cnt <= 5'd0; stk_ka_cnt <= 5'd0;
            stk_kb_cnt <= 5'd0; stk_ab_cnt <= 5'd0;
        end else begin
            // independent per-event timers: reload on the event, decay one
            // frame per vertical-blank start, clear the flag at zero.
            if (inj_press_a) begin stk_ia <= 1'b1; stk_ia_cnt <= STICK_FRAMES; end
            if (inj_press_b) begin stk_ib <= 1'b1; stk_ib_cnt <= STICK_FRAMES; end
            if (kvalid_a)    begin stk_ka <= 1'b1; stk_ka_cnt <= STICK_FRAMES; end
            if (kvalid_b)    begin stk_kb <= 1'b1; stk_kb_cnt <= STICK_FRAMES; end
            if (reads_b && kvalid_b)
                             begin stk_ab <= 1'b1; stk_ab_cnt <= STICK_FRAMES; end
            if (vbl_start) begin
                if (stk_ia_cnt != 5'd0) begin
                    stk_ia_cnt <= stk_ia_cnt - 5'd1;
                    if (stk_ia_cnt == 5'd1) stk_ia <= 1'b0;
                end
                if (stk_ib_cnt != 5'd0) begin
                    stk_ib_cnt <= stk_ib_cnt - 5'd1;
                    if (stk_ib_cnt == 5'd1) stk_ib <= 1'b0;
                end
                if (stk_ka_cnt != 5'd0) begin
                    stk_ka_cnt <= stk_ka_cnt - 5'd1;
                    if (stk_ka_cnt == 5'd1) stk_ka <= 1'b0;
                end
                if (stk_kb_cnt != 5'd0) begin
                    stk_kb_cnt <= stk_kb_cnt - 5'd1;
                    if (stk_kb_cnt == 5'd1) stk_kb <= 1'b0;
                end
                if (stk_ab_cnt != 5'd0) begin
                    stk_ab_cnt <= stk_ab_cnt - 5'd1;
                    if (stk_ab_cnt == 5'd1) stk_ab <= 1'b0;
                end
            end
        end
    end
    // dpl is hoisted to the SBS scope above (shared with the score layer)
    wire       drow1 = (dline >= 9'd1) && (dline <= 9'd8);
    wire       drow2 = (dline >= 9'd10) && (dline <= 9'd17);
    wire c0 = (dpl >= 9'd4)  && (dpl < 9'd12);
    wire c1 = (dpl >= 9'd14) && (dpl < 9'd22);
    wire c2 = (dpl >= 9'd24) && (dpl < 9'd32);
    wire c3 = (dpl >= 9'd34) && (dpl < 9'd42);
    wire c4 = (dpl >= 9'd44) && (dpl < 9'd52);
    wire c5 = (dpl >= 9'd54) && (dpl < 9'd62);
    wire c6 = (dpl >= 9'd64) && (dpl < 9'd72);
    wire c7 = (dpl >= 9'd74) && (dpl < 9'd82);
    wire diag_sq =
        (drow1 && c0 && (disp_mode == 2'd0)) ||
        (drow1 && c1 && (disp_mode == 2'd1)) ||
        (drow1 && c2 && (disp_mode == 2'd2)) ||
        (drow1 && c4 && !displayed_player) ||
        (drow1 && c5 &&  displayed_player) ||
        (drow1 && c6 && !j2k_en_m) ||
        (drow1 && c7 &&  j2k_en_m) ||
        (drow2 && c0 && (pad_mode_m == 2'd0)) ||
        (drow2 && c1 && (pad_mode_m == 2'd1)) ||
        (drow2 && c2 && (pad_mode_m == 2'd2)) ||
        (drow2 && c3 && stk_ia) ||
        (drow2 && c4 && stk_ib) ||
        (drow2 && c5 && stk_ka) ||
        (drow2 && c6 && stk_kb) ||
        (drow2 && c7 && stk_ab);
    wire diag_zone   = (drow1 || drow2) && (dpl < 9'd84);
    wire diag_zone_w = diag_zone;
    wire diag_sq_w   = diag_sq;
`else
    wire diag_zone_w = 1'b0;
    wire diag_sq_w   = 1'b0;
`endif
    // F3: ONE mono_src driver for every define combination. Tied-off
    // layers are constants that fold away in synthesis (shipping
    // bit-identical); with SCORE+DIAG both off this reduces to base_px.
    wire mono_src = diag_zone_w ? diag_sq_w : (s_score_zone ? s_score_px : base_px);
    wire [23:0] mono_rgb = mono_src ? 24'hFFFFFF : 24'h000000;
`else
    wire [23:0] mono_rgb = sel_video ? 24'hFFFFFF : 24'h000000;
`endif
    wire [23:0] apf_rgb  = vs_fail_74a ? {24{fail_flash_cnt[23]}} : mono_rgb;

    apf_stream_video #(.DEC2X(0)) apfv (
        .clk(clk_core_14318), .reset(machine_reset_base),
        .rgb_in(apf_rgb), .hbl(sel_hbl), .vbl(sel_vbl),
        .video_rgb(video_rgb), .video_de(video_de), .video_vs(video_vs),
        .video_hs(video_hs), .video_skip(video_skip)
    );

    assign video_rgb_clock   = clk_core_14318;
    assign video_rgb_clock_90 = clk_core_14318_90;

    // ==================================================================
    // Audio: MCLK generator (12.288 MHz) kept; I2S speaker path is a
    // follow-up (machine speaker bits available). Idle-defined DAC/LRCK so
    // the ports are driven for the first diagnostic.
    // ==================================================================
    reg  [21:0] audgen_accum;
    reg         audgen_mclk;
    parameter [20:0] CYCLE_48KHZ = 21'd245760;
    always @(posedge clk_74a) begin
        audgen_accum <= audgen_accum + CYCLE_48KHZ;
        if (audgen_accum >= 21'd742500) begin
            audgen_mclk <= ~audgen_mclk;
            audgen_accum <= audgen_accum - 21'd742500 + CYCLE_48KHZ;
        end
    end
    assign audio_mclk = audgen_mclk;
    assign audio_dac  = 1'b1;   // I2S idle (speaker_i2s is a follow-up)
    assign audio_lrck = 1'b0;

    // ==================================================================
    // Platform tie-offs (unused in Versus first diagnostic)
    // ==================================================================
    assign cart_tran_bank2 = 8'hzz;  assign cart_tran_bank2_dir = 1'b0;
    assign cart_tran_bank3 = 8'hzz;  assign cart_tran_bank3_dir = 1'b0;
    assign cart_tran_bank1 = 8'hzz;  assign cart_tran_bank1_dir = 1'b0;
    assign cart_tran_bank0[4] = 1'b1; assign cart_tran_bank0[7] = 1'b1;
    assign cart_tran_bank0_dir = 1'b0;
    assign cart_tran_pin30 = 1'b0;   assign cart_tran_pin30_dir = 1'bz;
    assign cart_pin30_pwroff_reset = 1'b0;
    assign cart_tran_pin31 = 1'bz;   assign cart_tran_pin31_dir = 1'bz;
    assign port_tran_si = 1'bz; assign port_tran_si_dir = 1'bz;
    assign port_tran_so = 1'bz; assign port_tran_so_dir = 1'bz;
    assign port_tran_sck = 1'bz; assign port_tran_sck_dir = 1'bz;
    assign port_tran_sd = 1'bz; assign port_tran_sd_dir = 1'bz;

    assign cram0_a = 6'h0;  assign cram0_dq = 16'hzzzz; assign cram0_clk = 1'b0;
    assign cram0_adv_n = 1'b1; assign cram0_cre = 1'b0; assign cram0_ce0_n = 1'b1;
    assign cram0_ce1_n = 1'b1; assign cram0_oe_n = 1'b1; assign cram0_we_n = 1'b1;
    assign cram0_ub_n = 1'b1; assign cram0_lb_n = 1'b1;
    assign cram1_a = 6'h0;  assign cram1_dq = 16'hzzzz; assign cram1_clk = 1'b0;
    assign cram1_adv_n = 1'b1; assign cram1_cre = 1'b0; assign cram1_ce0_n = 1'b1;
    assign cram1_ce1_n = 1'b1; assign cram1_oe_n = 1'b1; assign cram1_we_n = 1'b1;
    assign cram1_ub_n = 1'b1; assign cram1_lb_n = 1'b1;

    // SDRAM unused in the first diagnostic (mp2 kept for SDC); pins idle.
    // VERSUS_WOZ: sdram_storage drives these pads through its dram_* ports -
    // the idle tie-offs compile out so there is exactly one driver.
`ifndef VERSUS_WOZ
    assign dram_a = 13'h0;  assign dram_ba = 2'b0;  assign dram_dq = 16'hzzzz;
    assign dram_dqm = 2'b11; assign dram_clk = sdram_chip_clk; assign dram_cke = 1'b0;
    assign dram_ras_n = 1'b1; assign dram_cas_n = 1'b1; assign dram_we_n = 1'b1;
`endif

    assign dbg_tx = 1'bZ;
    assign user1  = 1'bZ;
    assign aux_sda = 1'bz;
    assign aux_scl = 1'bZ;
    assign vpll_feed = 1'bZ;

    // ==================================================================
    // Bridge (core_bridge_cmd icb) - platform handshake + dataslot + the
    // Versus status word (finding 6). status_setup_done replaces the removed
    // stor_init_done with startup clear-done (finding 4). VERSUS_WOZ restores
    // the shipping handshake: storage init joins setup-done, so the firmware
    // does not stream disk.woz words before the storage path is initialized
    // (apf_stream_video_top.v:500 does the same).
    // ==================================================================
    wire status_boot_done  = pll_core_locked_s;
`ifdef VERSUS_WOZ
    wire status_setup_done = pll_core_locked_s & clear_done_74a & stor_init_done;
`else
    wire status_setup_done = pll_core_locked_s & clear_done_74a;   // finding 4
`endif
    wire status_running    = reset_n;

    wire [31:0] cmd_bridge_rd_data;
    wire        dataslot_requestread, dataslot_update;
    wire [15:0] dataslot_requestread_id, dataslot_update_id;
    wire [31:0] dataslot_requestwrite_size, dataslot_update_size;
    wire        dataslot_requestwrite;
    wire        dataslot_requestread_ack = 1'b1;   // always ack (no dataslot core)
    wire        dataslot_requestread_ok  = 1'b1;
    wire        dataslot_requestwrite_ack = 1'b1;
    wire        dataslot_requestwrite_ok  = 1'b1;
    wire        dataslot_allcomplete;
    wire [31:0] rtc_epoch_seconds, rtc_date_bcd, rtc_time_bcd;
    wire        rtc_valid, osnotify_inmenu, savestate_start;
    wire [9:0]  datatable_addr = 10'd0;
    wire [31:0] datatable_q;

    core_bridge_cmd icb (
        .clk(clk_74a), .reset_n(reset_n),
        .bridge_endian_little(bridge_endian_little),
        .bridge_addr(bridge_addr), .bridge_rd(bridge_rd),
        .bridge_rd_data(cmd_bridge_rd_data),
        .bridge_wr(bridge_wr), .bridge_wr_data(bridge_wr_data),
        .status_boot_done(status_boot_done),
        .status_setup_done(status_setup_done),
        .status_running(status_running),
        .dataslot_requestread(dataslot_requestread),
        .dataslot_requestread_id(dataslot_requestread_id),
        .dataslot_requestread_ack(dataslot_requestread_ack),
        .dataslot_requestread_ok(dataslot_requestread_ok),
        .dataslot_requestwrite(dataslot_requestwrite),
        .dataslot_requestwrite_id(dataslot_requestwrite_id),
        .dataslot_requestwrite_size(dataslot_requestwrite_size),
        .dataslot_requestwrite_ack(dataslot_requestwrite_ack),
        .dataslot_requestwrite_ok(dataslot_requestwrite_ok),
        .dataslot_update(dataslot_update),
        .dataslot_update_id(dataslot_update_id),
        .dataslot_update_size(dataslot_update_size),
        .dataslot_allcomplete(dataslot_allcomplete),
        .rtc_epoch_seconds(rtc_epoch_seconds),
        .rtc_date_bcd(rtc_date_bcd),
        .rtc_time_bcd(rtc_time_bcd),
        .rtc_valid(rtc_valid),
        .savestate_supported(1'b0),          // savestate disabled (verdict)
        .savestate_addr(32'd0), .savestate_size(32'd0),
        .savestate_maxloadsize(32'd0), .savestate_status(32'd0),
        .osnotify_inmenu(osnotify_inmenu),
        .savestate_start(savestate_start),
        .savestate_start_ack(1'b0), .savestate_start_busy(1'b0),
        .savestate_start_ok(1'b0), .savestate_start_err(1'b0),
        .savestate_load(), .savestate_load_ack(1'b0), .savestate_load_busy(1'b0),
        .savestate_load_ok(1'b0), .savestate_load_err(1'b0),
        .target_dataslot_read(1'b0), .target_dataslot_write(1'b0),
        .target_dataslot_getfile(1'b0), .target_dataslot_openfile(1'b0),
        .target_dataslot_ack(), .target_dataslot_done(), .target_dataslot_err(),
        .target_dataslot_id(16'd0), .target_dataslot_slotoffset(32'd0),
        .target_dataslot_bridgeaddr(32'd0), .target_dataslot_length(32'd0),
        .target_buffer_param_struct(32'd0), .target_buffer_resp_struct(32'd0),
        .datatable_addr(datatable_addr), .datatable_wren(1'b0),
        .datatable_data(32'd0), .datatable_q(datatable_q)
    );

    // bridge read mux: default 0, F8xxxxxx = cmd (bridge), 01F02xxx = Versus
    // status word (finding 6: fail/clear_done/ce observable without video).
    wire [31:0] versus_status_word = {30'd0, vs_fail_74a, clear_done_74a};
    always @(*) begin
        casex (bridge_addr)
            32'hF8xxxxxx: bridge_rd_data <= cmd_bridge_rd_data;
            32'h01F02xxx: bridge_rd_data <= versus_status_word;
            default:      bridge_rd_data <= 32'd0;
        endcase
    end

    // ==================================================================
    // WOZ floppy stack - VERSUS_WOZ build only. Mirrors the shipping
    // single-machine wiring (apf_stream_video_top.v:2583-3398) for machine
    // A: M0 SDRAM image storage (host bridge -> slot_fifo -> disk_store ->
    // SDRAM, CRC32 readback verify) + M1 engine (disk_ii_woz on machine A's
    // slot-6 bus, single-block sdram_woz_transport, woz_mount_ctl).
    //   - drive 1 inactive, write-protect hardwired ON, read-only service
    //   - eject_req tied 0 (Versus has no media option; a new load while
    //     mounted proactively ejects via stor_new_load_m)
    //   - floppy sound + status overlay: not in Versus (taps open)
    //   - savestate client ports tied off (Versus has no savestate)
    // Host load path: the Pocket firmware streams disk.woz (Assets/apple2e/
    // common/) as bridge word writes to the 64MiB window
    // (bridge_addr[31:26]==0) after the 0082 dataslot handshake - the same
    // protocol as the shipping build; data.json already declares the slot.
    // ==================================================================
`ifdef VERSUS_WOZ
    // transport fault clear: a fresh mount starts clean (engine re-parse)
    always @(posedge clk_core_14318)
        mc_mounted_d <= mc_img_mounted;
    assign mc_mount_rise = mc_img_mounted && !mc_mounted_d;

    sdram_storage #(.FP_EN(1'b0)) stor (
        .clk_74a         ( clk_74a ),
        .sdram_path_rst  ( sdram_path_rst ),
        .bridge_wr       ( bridge_wr ),
        .bridge_addr     ( bridge_addr ),
        .bridge_wr_data  ( bridge_wr_data ),
        .init_done       ( stor_init_done ),
        .load_drained    ( ),
        .store_busy      ( ),
        .store_timeout   ( ),
        .words_received  ( ),
        .words_committed ( ),
        .fifo_overflow   ( ),
        .fifo_high_water ( ),
        .diag_addr       ( 16'd0 ),
        .diag_rd         ( 1'b0 ),
        .diag_rd_data    ( ),
        .diag_wr         ( 1'b0 ),
        .diag_wr_sel     ( 4'd0 ),
        .ds_requestwrite     ( dataslot_requestwrite ),
        .ds_requestwrite_id  ( dataslot_requestwrite_id ),
        .ds_requestwrite_size(dataslot_requestwrite_size ),
        .ds_allcomplete      ( dataslot_allcomplete ),
        .timeout_override    ( 32'd0 ),
        .clk_mach        ( clk_core_14318 ),
        .rst_n_mach      ( ~sdram_path_rst ),
        .ver_done        ( ),
        .ver_ok          ( ),
        .ver_stuck       ( ),
        .ver_crc32       ( ),
        .ver_first_word  ( ),
        .ver_last_word   ( ),
        .ver_words_readout( ),
        .n_bytes_m       ( ),
        .store_timeout_m ( ),
        .fifo_overflow_m ( ),
        .res_valid_m     ( stor_res_valid_m ),
        .res_code_m      ( stor_res_code_m ),
        .res_fail_m      ( stor_res_fail_m ),
        .res_crc_m       ( ),
        .res_nbytes_m    ( stor_res_nbytes_m ),
        .fp_first_m      ( ),
        .fp_last_m       ( ),
        .fp_w_m          ( ),
        .new_load_m      ( stor_new_load_m ),
        .stage_m         ( ),
        .fetch_req       ( stor_fetch_req ),
        .fetch_lba       ( stor_fetch_lba ),
        .fetch_busy      ( stor_fetch_busy ),
        .sector_ready    ( stor_sector_ready ),
        .sector_lba      ( stor_sector_lba ),
        .sector_byte_addr( stor_sector_byte_addr ),
        .sector_byte_data( stor_sector_byte_data ),
        .sector_done     ( stor_sector_done ),
        .fetch_fault     ( stor_fetch_fault ),
        .ctrl_clk        ( sdram_ctrl_clk ),
        .chip_clk        ( sdram_chip_clk ),
        .clk_90          ( sdram_chip_clk_90 ),
        .dram_a          ( dram_a ),
        .dram_ba         ( dram_ba ),
        .dram_dq         ( dram_dq ),
        .dram_dqm        ( dram_dqm ),
        .dram_clk        ( dram_clk ),
        .dram_cke        ( dram_cke ),
        .dram_ras_n      ( dram_ras_n ),
        .dram_cas_n      ( dram_cas_n ),
        .dram_we_n       ( dram_we_n ),
        // savestate clients: Versus has none - tied off
        .ssrd_req        ( 1'b0 ),
        .ssrd_addr       ( 24'd0 ),
        .ssrd_done       ( ),
        .ssrd_data       ( ),
        .sswr_req        ( 1'b0 ),
        .sswr_addr       ( 24'd0 ),
        .sswr_data       ( 32'd0 ),
        .sswr_done       ( ),
        .sswr_busy       ( ),
        .hr_req          ( 1'b0 ),
        .hr_addr         ( 24'd0 ),
        .hr_done         ( ),
        .hr_data         ( ),
        .hwr_req         ( 1'b0 ),
        .hwr_addr        ( 24'd0 ),
        .hwr_data        ( 32'd0 ),
        .hwr_done        ( ),
        .hwr_busy        ( ),
        .port_wr_idle    ( ),
        .dbg_ss_state    ( ),
        .dbg_so_state    ( ),
        .dbg_dsk         ( )
    );

    disk_ii_woz woz (
        .CLK_14M         ( clk_core_14318 ),
        .RESET           ( machine_reset_a ),
        .DD_RESET        ( machine_reset_a ),
        .PHASE_ZERO      ( a_pz ),
        .IO_SELECT       ( a_io_sel[6] ),
        .DEVICE_SELECT   ( a_dev_sel[6] ),
        .WE              ( a_cpu_we ),
        .A               ( a_cpu_addr ),
        .D_IN            ( a_di ),
        .D_OUT           ( woz_dout ),
        .D1_ACTIVE       ( ), .D2_ACTIVE ( ),
        .D1_MOTOR_ON     ( ), .D2_MOTOR_ON ( ),
        .D1_STEP         ( ), .D2_STEP ( ),
        .D1_TRACK0       ( ), .D2_TRACK0 ( ),
        .D1_IO           ( ), .D2_IO ( ),
        .D1_WP           ( 1'b1 ), .D2_WP ( 1'b1 ),
        .SD_LBA0         ( woz_sd_lba ),
        .SD_RD0          ( woz_sd_rd ),
        .SD_WR0          ( woz_sd_wr ),
        .SD_ACK0         ( woz_sd_ack ),
        .SD_BUFF_DIN0    ( woz_sd_buff_din ),
        .SD_BLK_CNT0     ( woz_sd_blk_cnt0 ),
        .SD_LBA1         ( ), .SD_RD1 ( ), .SD_WR1 ( ),
        .SD_ACK1         ( 1'b0 ),
        .SD_BUFF_DIN1    ( ), .SD_BLK_CNT1 ( ),
        .SD_BUFF_ADDR    ( woz_sd_buff_addr ),
        .SD_BUFF_DOUT    ( woz_sd_buff_dout ),
        .SD_BUFF_WR      ( woz_sd_buff_wr ),
        .IMG_MOUNTED0    ( mc_img_mounted ),
        .IMG_MOUNTED1    ( 1'b0 ),
        .IMG_READONLY    ( 1'b1 ),
        .IMG_SIZE        ( mc_img_size ),
        .DBG_TRACK_ID    ( ),
        .DBG_CACHED_TRACK( ),
        .DBG_CTRL_STATE  ( )
    );
    // Single-block transport: [13:9] is the controller's block index; the
    // transport consumes [8:0] only, so tie the upper bits to 0 (byte-exact
    // 0.4.4 behavior - apf_stream_video_top.v:3356).
    assign woz_sd_buff_addr[13:9] = 5'd0;

    sdram_woz_transport woz_tr (
        .clk            ( clk_core_14318 ),
        .rst_n          ( ~sdram_path_rst ),
        .sd_rd          ( woz_sd_rd ),
        .sd_lba         ( woz_sd_lba ),
        .sd_ack         ( woz_sd_ack ),
        .sd_wr          ( woz_sd_wr ),
        .sd_buff_addr   ( woz_sd_buff_addr[8:0] ),
        .sd_buff_din    ( woz_sd_buff_din ),
        .sd_buff_wr     ( woz_sd_buff_wr ),
        .sd_buff_dout   ( woz_sd_buff_dout ),
        .fetch_req      ( wtr_a_req ),
        .fetch_lba      ( wtr_a_lba ),
        .fetch_busy     ( wtr_a_busy ),
        .sector_ready   ( wtr_a_ready ),
        .sector_lba     ( wtr_a_slba ),
        .sector_byte_data( wtr_a_sdata ),
        .fetch_fault    ( wtr_a_fault ),
        .sector_byte_addr( wtr_a_saddr ),
        .sector_done    ( wtr_a_done ),
        .drive_active   ( mc_img_mounted ),
        .fault_clr      ( mc_mount_rise ),
        .wr_fault       ( ),
        .oor_fault      ( ),
        .transport_fault( woz_transport_fault )
    );

    woz_mount_ctl woz_mc (
        .clk             ( clk_core_14318 ),
        .por_n           ( ~sdram_path_rst ),
        .res_valid_m     ( stor_res_valid_m ),
        .res_code_m      ( stor_res_code_m ),
        .res_nbytes_m    ( stor_res_nbytes_m ),
        .new_load_m      ( stor_new_load_m ),
        .transport_fault ( woz_transport_fault ),
        .eject_req       ( 1'b0 ),
        .img_mounted     ( mc_img_mounted ),
        .img_size        ( mc_img_size ),
        .img_readonly    ( ),
        .mount_state_m   ( mc_state )
    );

`ifdef VERSUS_DUALPLAY
    // ==================================================================
    // VERSUS_DUALPLAY (Phase 1c): machine-B WOZ engine + shared-fetch
    // arbitration + section 4.5 mount-gated boot/release hold. Requires
    // VERSUS_WOZ (this block lives inside that section). Resource note
    // (RESOURCE_UTILIZATION.md): a second disk_ii_woz is ~1,779 ALM /
    // 1,416 regs / 35 M10K -> ~11.0-11.5k ALM (~60-62%) total, +35 M10K;
    // check M10K placement/hold in the owner-run fit/STA reports.
    // ==================================================================
    // B engine-side bus (mirror of A's woz_sd_* wires)
    wire [31:0] woz_sd_lba_b;
    wire        woz_sd_rd_b, woz_sd_wr_b, woz_sd_ack_b;
    wire [7:0]  woz_sd_buff_din_b, woz_sd_buff_dout_b;
    wire        woz_sd_buff_wr_b;
    wire [13:0] woz_sd_buff_addr_b;   // [8:0] transport, [13:9] tied 0
    wire [5:0]  woz_sd_blk_cnt0_b;
    wire        woz_transport_fault_b;
    wire        mc_img_mounted_b;
    wire [63:0] mc_img_size_b;
    wire [2:0]  mc_state_b;
    reg         mc_mounted_b_d;
    wire        mc_mount_rise_b;
    // Transport B fetch-side interface wires
    wire        wtr_b_req, wtr_b_busy, wtr_b_ready, wtr_b_fault, wtr_b_done;
    wire [15:0] wtr_b_lba, wtr_b_slba;
    wire [8:0]  wtr_b_saddr;
    wire [7:0]  wtr_b_sdata;

    // transport B fault clear: a fresh mount starts clean (mirror of A)
    always @(posedge clk_core_14318)
        mc_mounted_b_d <= mc_img_mounted_b;
    assign mc_mount_rise_b = mc_img_mounted_b && !mc_mounted_b_d;

    disk_ii_woz woz_b (
        .CLK_14M         ( clk_core_14318 ),
        .RESET           ( machine_reset_b ),
        .DD_RESET        ( machine_reset_b ),
        .PHASE_ZERO      ( b_pz ),
        .IO_SELECT       ( b_io_sel[6] ),
        .DEVICE_SELECT   ( b_dev_sel[6] ),
        .WE              ( b_cpu_we ),
        .A               ( b_cpu_addr ),
        .D_IN            ( b_di ),
        .D_OUT           ( woz_dout_b ),
        .D1_ACTIVE       ( ), .D2_ACTIVE ( ),
        .D1_MOTOR_ON     ( ), .D2_MOTOR_ON ( ),
        .D1_STEP         ( ), .D2_STEP ( ),
        .D1_TRACK0       ( ), .D2_TRACK0 ( ),
        .D1_IO           ( ), .D2_IO ( ),
        .D1_WP           ( 1'b1 ), .D2_WP ( 1'b1 ),
        .SD_LBA0         ( woz_sd_lba_b ),
        .SD_RD0          ( woz_sd_rd_b ),
        .SD_WR0          ( woz_sd_wr_b ),
        .SD_ACK0         ( woz_sd_ack_b ),
        .SD_BUFF_DIN0    ( woz_sd_buff_din_b ),
        .SD_BLK_CNT0     ( woz_sd_blk_cnt0_b ),
        .SD_LBA1         ( ), .SD_RD1 ( ), .SD_WR1 ( ),
        .SD_ACK1         ( 1'b0 ),
        .SD_BUFF_DIN1    ( ), .SD_BLK_CNT1 ( ),
        .SD_BUFF_ADDR    ( woz_sd_buff_addr_b ),
        .SD_BUFF_DOUT    ( woz_sd_buff_dout_b ),
        .SD_BUFF_WR      ( woz_sd_buff_wr_b ),
        .IMG_MOUNTED0    ( mc_img_mounted_b ),
        .IMG_MOUNTED1    ( 1'b0 ),
        .IMG_READONLY    ( 1'b1 ),
        .IMG_SIZE        ( mc_img_size_b ),
        .DBG_TRACK_ID    ( ),
        .DBG_CACHED_TRACK( ),
        .DBG_CTRL_STATE  ( )
    );
    // Single-block transport: [13:9] is the controller's block index; the
    // transport consumes [8:0] only (mirror of A).
    assign woz_sd_buff_addr_b[13:9] = 5'd0;

    sdram_woz_transport woz_tr_b (
        .clk            ( clk_core_14318 ),
        .rst_n          ( ~sdram_path_rst ),
        .sd_rd          ( woz_sd_rd_b ),
        .sd_lba         ( woz_sd_lba_b ),
        .sd_ack         ( woz_sd_ack_b ),
        .sd_wr          ( woz_sd_wr_b ),
        .sd_buff_addr   ( woz_sd_buff_addr_b[8:0] ),
        .sd_buff_din    ( woz_sd_buff_din_b ),
        .sd_buff_wr     ( woz_sd_buff_wr_b ),
        .sd_buff_dout   ( woz_sd_buff_dout_b ),
        .fetch_req      ( wtr_b_req ),
        .fetch_lba      ( wtr_b_lba ),
        .fetch_busy     ( wtr_b_busy ),
        .sector_ready   ( wtr_b_ready ),
        .sector_lba     ( wtr_b_slba ),
        .sector_byte_data( wtr_b_sdata ),
        .fetch_fault    ( wtr_b_fault ),
        .sector_byte_addr( wtr_b_saddr ),
        .sector_done    ( wtr_b_done ),
        .drive_active   ( mc_img_mounted_b ),
        .fault_clr      ( mc_mount_rise_b ),
        .wr_fault       ( ),
        .oor_fault      ( ),
        .transport_fault( woz_transport_fault_b )
    );

    // Second mount controller: shared M0 result inputs, per-machine
    // transport fault (decision #2 - a fault unmounts only its own
    // machine; the shared image stays mounted for the other).
    woz_mount_ctl woz_mc_b (
        .clk             ( clk_core_14318 ),
        .por_n           ( ~sdram_path_rst ),
        .res_valid_m     ( stor_res_valid_m ),
        .res_code_m      ( stor_res_code_m ),
        .res_nbytes_m    ( stor_res_nbytes_m ),
        .new_load_m      ( stor_new_load_m ),
        .transport_fault ( woz_transport_fault_b ),
        .eject_req       ( 1'b0 ),
        .img_mounted     ( mc_img_mounted_b ),
        .img_size        ( mc_img_size_b ),
        .img_readonly    ( ),
        .mount_state_m   ( mc_state_b )
    );

    // Fetch arbitration (decision #1, Option A): one service, two
    // byte-identical transports. The arbiter module's header documents
    // the three transport-protocol facts it is built on (edge-based
    // acceptance + IDLE edge gap, grantee-only return routing, waiter
    // busy=0 level hold).
    vs_sector_arbiter u_fetch_arb (
        .clk        ( clk_core_14318 ),
        .rst_n      ( ~sdram_path_rst ),
        .req_a      ( wtr_a_req ),    .lba_a ( wtr_a_lba ),
        .sadr_a     ( wtr_a_saddr ),  .done_a( wtr_a_done ),
        .busy_a     ( wtr_a_busy ),   .ready_a( wtr_a_ready ),
        .slba_a     ( wtr_a_slba ),   .sdata_a( wtr_a_sdata ),
        .fault_a    ( wtr_a_fault ),
        .req_b      ( wtr_b_req ),    .lba_b ( wtr_b_lba ),
        .sadr_b     ( wtr_b_saddr ),  .done_b( wtr_b_done ),
        .busy_b     ( wtr_b_busy ),   .ready_b( wtr_b_ready ),
        .slba_b     ( wtr_b_slba ),   .sdata_b( wtr_b_sdata ),
        .fault_b    ( wtr_b_fault ),
        .stor_req   ( stor_fetch_req ),
        .stor_lba   ( stor_fetch_lba ),
        .stor_saddr ( stor_sector_byte_addr ),
        .stor_done  ( stor_sector_done ),
        .stor_busy  ( stor_fetch_busy ),
        .stor_ready ( stor_sector_ready ),
        .stor_slba  ( stor_sector_lba ),
        .stor_sdata ( stor_sector_byte_data ),
        .stor_fault ( stor_fetch_fault )
    );

    // ------------------------------------------------------------------
    // Section 4.5 boot/release hold - mount-gated dual release (rev 3).
    //
    // The plan doc's level gate has two spurious-release windows, so the
    // release event here is edge-qualified per machine with skew-tolerant
    // resolution flags:
    //   * the hot-reload eject dance briefly raises img_mounted at ZERO
    //     size (woz_mount_ctl ST_EJ2) on both machines - filtered by the
    //     size != 0 term;
    //   * res_valid_m lags the new 0082 by the synch_3 depth - a level
    //     escape could read the SUPERSEDED result; a rising edge can
    //     only be this generation's;
    //   * a strict same-cycle dual mount-rise would deadlock the
    //     asymmetric case (machine A remounting from ST_UNMOUNTED in one
    //     cycle vs B's ~4-cycle eject dance) - the per-machine flags
    //     release when BOTH have resolved, whenever that happens.
    // During the hold window no engine is active (unmounted or ejected),
    // so a transport fault cannot desynchronise the two mount FSMs.
    //
    // STALL entry is phase-qualified per hazard 1 (expert review
    // 2026-12-21 P0): the a_pz/b_pz (PHI0-high) term guarantees st_a_r
    // is set in a window where the CPU receives no ce advance (ce =
    // CPU_EN_RAW is the PHI0 falling-edge pulse, apple2.v:696-697), so
    // the next ce edge always samples the new STALL - a write can never
    // launch on the stale-STALL edge and freeze with we=1 (ram_we is not
    // STALL-gated, apple2.v:280, and would re-fire every PHI0-high
    // window). !cpu_we additionally excludes an in-flight write window;
    // the $C000-$CFFF exclusion (addr[15:12] != 4'hC, widened from
    // $C0xx) keeps soft-switch/slot-ROM sequences contiguous.
    // Deassertion is same-cycle for both machines. A runtime transport
    // fault does NOT re-freeze (holding is already 0) - decision #2
    // isolation. Phase 3 ORs the game-over freeze qualifier in here.
    // ------------------------------------------------------------------
    wire por_n_dp = ~sdram_path_rst;
    reg  mnt_a_d, mnt_b_d, resv_d;
    reg  res_ovr_a, res_ovr_b;
    reg  holding;
    reg  st_a_r, st_b_r;

    wire mnt_rise_ok_a = mc_img_mounted   && !mnt_a_d && (mc_img_size   != 64'd0);
    wire mnt_rise_ok_b = mc_img_mounted_b && !mnt_b_d && (mc_img_size_b != 64'd0);
    wire res_rise = stor_res_valid_m && !resv_d;
    wire esc_evt  = res_rise && (stor_res_code_m != 2'd0);
    wire safe_a = a_pz && !a_cpu_we && (a_cpu_addr[15:12] != 4'hC);
    wire safe_b = b_pz && !b_cpu_we && (b_cpu_addr[15:12] != 4'hC);

    always @(posedge clk_core_14318 or negedge por_n_dp) begin
        if (!por_n_dp) begin
            holding   <= 1'b1;
            st_a_r    <= 1'b0;
            st_b_r    <= 1'b0;
            res_ovr_a <= 1'b0;
            res_ovr_b <= 1'b0;
            mnt_a_d   <= 1'b0;
            mnt_b_d   <= 1'b0;
            resv_d    <= 1'b0;
        end else begin
            mnt_a_d <= mc_img_mounted;
            mnt_b_d <= mc_img_mounted_b;
            resv_d  <= stor_res_valid_m;
            if (stor_new_load_m) begin
                // re-arm for the new generation (priority over release)
                holding   <= 1'b1;
                res_ovr_a <= 1'b0;
                res_ovr_b <= 1'b0;
            end else begin
                if (!res_ovr_a && (mnt_rise_ok_a || esc_evt)) res_ovr_a <= 1'b1;
                if (!res_ovr_b && (mnt_rise_ok_b || esc_evt)) res_ovr_b <= 1'b1;
                if (holding && res_ovr_a && res_ovr_b) holding <= 1'b0;
            end
            if (!holding) begin
                st_a_r <= 1'b0;
                st_b_r <= 1'b0;
            end else begin
                if (safe_a) st_a_r <= 1'b1;
                if (safe_b) st_b_r <= 1'b1;
            end
        end
    end
    assign hold_a = st_a_r;
    assign hold_b = st_b_r;
`else
    // Single-engine pass-through: the transport's fetch side connects
    // straight to the service ports (netlist-identical to the pre-Phase-1c
    // direct wiring; the wtr_a_* wires are just renamed).
    // Direction audit 2026-12-21 (WOZ-regression root cause): the storage
    // sector-service ports are fetch_req/fetch_lba/sector_byte_addr/
    // sector_done INPUTS and fetch_busy/sector_ready/sector_lba/
    // sector_byte_data/fetch_fault OUTPUTS; the transport ports are the
    // mirror. The first cut of this bridge inverted the five return-path
    // assigns, leaving the transport's sector_ready/lba/data/fault inputs
    // undriven (0): it never saw sector_ready, never ACKed, and the
    // fetcher looped on its ST_HOLD self-release timeout forever
    // (WOZACT engine_bytes=0 while wcnt reached 128 and srdy pulsed).
    // Orientation below re-audited against sdram_storage.v:79-87 and
    // sdram_woz_transport.v:55-63; the DUALPLAY arbiter instance wiring
    // was checked in the same pass and is correct.
    assign stor_fetch_req        = wtr_a_req;         // transport OUT -> storage IN
    assign stor_fetch_lba        = wtr_a_lba;         // transport OUT -> storage IN
    assign wtr_a_busy            = stor_fetch_busy;   // storage OUT -> transport IN
    assign wtr_a_ready           = stor_sector_ready; // storage OUT -> transport IN
    assign wtr_a_slba            = stor_sector_lba;   // storage OUT -> transport IN
    assign stor_sector_byte_addr = wtr_a_saddr;       // transport OUT -> storage IN
    assign wtr_a_sdata           = stor_sector_byte_data; // storage OUT -> transport IN
    assign wtr_a_fault           = stor_fetch_fault;  // storage OUT -> transport IN
    assign stor_sector_done      = wtr_a_done;        // transport OUT -> storage IN
`endif
`endif

endmodule