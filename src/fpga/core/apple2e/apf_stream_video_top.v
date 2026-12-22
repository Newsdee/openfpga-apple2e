//
// apf_stream_video_top.v - Phase 2 streaming-video core (EXPERIMENTAL)
//
// A separately-selectable variant of core_top (apple2e_core_top.v) that
// replaces the apf_video frame-buffer path with the apf_stream_video
// streaming adapter. Feeds the real machine video + full-color OSK
// (24-bit RGB, with transparency) directly to the APF DDR pad on the
// 14.318 MHz machine clock. No M10K, no PSRAM, no clock-domain crossing.
//
// Compiled by apf_apple2.qsf (top entity apf_top_apple2).
//
`default_nettype none

module stream_video_core_top (

//
// physical connections
//

///////////////////////////////////////////////////
// clock inputs 74.25mhz. not phase aligned, so treat these domains as asynchronous

input   wire            clk_74a, // mainclk1
input   wire            clk_74b, // mainclk1 

///////////////////////////////////////////////////
// cartridge interface
// switches between 3.3v and 5v mechanically
// output enable for multibit translators controlled by pic32

// GBA AD[15:8]
inout   wire    [7:0]   cart_tran_bank2,
output  wire            cart_tran_bank2_dir,

// GBA AD[7:0]
inout   wire    [7:0]   cart_tran_bank3,
output  wire            cart_tran_bank3_dir,

// GBA A[23:16]
inout   wire    [7:0]   cart_tran_bank1,
output  wire            cart_tran_bank1_dir,

// GBA [7] PHI#
// GBA [6] WR#
// GBA [5] RD#
// GBA [4] CS1#/CS#
//     [3:0] unwired
inout   wire    [7:4]   cart_tran_bank0,
output  wire            cart_tran_bank0_dir,

// GBA CS2#/RES#
inout   wire            cart_tran_pin30,
output  wire            cart_tran_pin30_dir,
// when GBC cart is inserted, this signal when low or weak will pull GBC /RES low with a special circuit
// the goal is that when unconfigured, the FPGA weak pullups won't interfere.
// thus, if GBC cart is inserted, FPGA must drive this high in order to let the level translators
// and general IO drive this pin.
output  wire            cart_pin30_pwroff_reset,

// GBA IRQ/DRQ
inout   wire            cart_tran_pin31,
output  wire            cart_tran_pin31_dir,

// infrared
input   wire            port_ir_rx,
output  wire            port_ir_tx,
output  wire            port_ir_rx_disable, 

// GBA link port
inout   wire            port_tran_si,
output  wire            port_tran_si_dir,
inout   wire            port_tran_so,
output  wire            port_tran_so_dir,
inout   wire            port_tran_sck,
output  wire            port_tran_sck_dir,
inout   wire            port_tran_sd,
output  wire            port_tran_sd_dir,
 
///////////////////////////////////////////////////
// cellular psram 0 and 1, two chips (64mbit x2 dual die per chip)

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
// sdram, 512mbit 16bit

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
// sram, 1mbit 16bit

output  wire    [16:0]  sram_a,
inout   wire    [15:0]  sram_dq,
output  wire            sram_oe_n,
output  wire            sram_we_n,
output  wire            sram_ub_n,
output  wire            sram_lb_n,

///////////////////////////////////////////////////
// vblank driven by dock for sync in a certain mode

input   wire            vblank,

///////////////////////////////////////////////////
// i/o to 6515D breakout usb uart

output  wire            dbg_tx,
input   wire            dbg_rx,

///////////////////////////////////////////////////
// i/o pads near jtag connector user can solder to

output  wire            user1,
input   wire            user2,

///////////////////////////////////////////////////
// RFU internal i2c bus 

inout   wire            aux_sda,
output  wire            aux_scl,

///////////////////////////////////////////////////
// RFU, do not use
output  wire            vpll_feed,


//
// logical connections
//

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
// bridge bus connection
// synchronous to clk_74a
output  wire            bridge_endian_little,
input   wire    [31:0]  bridge_addr,
input   wire            bridge_rd,
output  reg     [31:0]  bridge_rd_data,
input   wire            bridge_wr,
input   wire    [31:0]  bridge_wr_data,

///////////////////////////////////////////////////
// controller data
// 
// key bitmap:
//   [0]    dpad_up
//   [1]    dpad_down
//   [2]    dpad_left
//   [3]    dpad_right
//   [4]    face_a
//   [5]    face_b
//   [6]    face_x
//   [7]    face_y
//   [8]    trig_l1
//   [9]    trig_r1
//   [10]   trig_l2
//   [11]   trig_r2
//   [12]   trig_l3
//   [13]   trig_r3
//   [14]   face_select
//   [15]   face_start
//   [31:28] type
// joy values - unsigned
//   [ 7: 0] lstick_x
//   [15: 8] lstick_y
//   [23:16] rstick_x
//   [31:24] rstick_y
// trigger values - unsigned
//   [ 7: 0] ltrig
//   [15: 8] rtrig
//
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

// not using the IR port, so turn off both the LED, and
// disable the receive circuit to save power
assign port_ir_tx = 0;
assign port_ir_rx_disable = 1;

// bridge endianness
assign bridge_endian_little = 0;

// ---- "Reboot on disk change" option word (interact.json variable) ----
// The Pocket framework writes the selected value here at boot (before
// Reset Exit) and reads it back at shutdown (after Reset Enter) - the
// register must therefore survive machine_reset (it is bridge-domain,
// clocked only by clk_74a). 0x01F00000 sits outside the data-slot FIFO
// window (0x00xxxxxx) and the F8/F9 command/diagnostic spaces.
reg [31:0] cfg_reboot_word = 32'd1;   // default ON (fresh users reboot)
always @(posedge clk_74a)
    if (bridge_wr && bridge_addr == 32'h01F00000)
        cfg_reboot_word <= bridge_wr_data;

// ---- "Joystick" option word: REMOVED (2026-10-25, J10) ----
// The option + its 0x01F00004 bridge latch were removed after the disk-
// regression bisection (J7/J9): builds carrying the option-word delta
// (read-back mux arm + cfg_joy_word) failed to load disks on silicon
// (11:02, 14:42) while option-free logic booted (09:26, 12:49, 15:24).
// Joystick mode is now hardwired to Absolute at the instance below.
// The 01F0xxxx read-back wildcard stays in its proven 09:26 form.

// ---- Colour Preset (MERGED) option word (2026-10-26, 0.2.6) ----
// The former two knobs ("Display Mode" @0x01F00004 + "Colour Preset" @
// 0x01F00008) are merged into ONE writeonly list (interact.json id 4,
// 7 options) - saves one of the APF's 16 interact entries:
//   0 = NTSC //e   (colour, preset 0)     4 = Monochrome
//   1 = Old TV     (colour, preset 1)     5 = Green
//   2 = AppleWin   (colour, preset 2)     6 = Amber
//   3 = Muted      (colour, preset 3)
// Still writeonly: the host never reads it back, so the 01F0xxxx read-back
// wildcard stays byte-identical to its proven 09:26 form (the J7/J9
// constraint). 0x01F00008 is now dead - no latch, reads fall through to
// the wildcard exactly as before.
// Bridge-domain (clk_74a) register, so like cfg_reboot_word it must survive
// machine_reset - it holds a host preference, not machine state.
// Default 0 = (colour, preset 0) = the previously hardwired picture
// (SCREEN_MODE 2'b00, comp_preset 2'd0), so behaviour is unchanged until
// the user moves the option.
// Decode (machine domain, after CDC): [2] clear -> colour, comp_preset =
// [1:0], SCREEN_MODE = 0; [2] set -> SCREEN_MODE = [1:0] + 1 (1..3 = the
// mono variants: 4=Monochrome, 5=Green, 6=Amber), comp_preset = 0
// (irrelevant off the colour path).
reg [31:0] cfg_colour_word = 32'd0;    // [2:0] = option value
always @(posedge clk_74a)
    if (bridge_wr && bridge_addr == 32'h01F00004)
        cfg_colour_word <= bridge_wr_data;

// bridge(74.25) -> machine(14.318) CDC, same synch_3 pattern as the reboot
// option above. Per-bit synchronization means the 3-bit value can
// transiently present a mixed code while it settles (e.g. 3 -> 4 may pass
// through 5 or 6). For this knob that is at most one frame of a different
// picture mode while the user is actively changing the option, which is
// cosmetically harmless; it is not acceptable for a multi-bit datapath
// value, and would need a handshake or gray coding if these ever became one.
wire [2:0] colour_opt_m;
synch_3 #(.WIDTH(3)) u_colour_opt_sync (
    .i(cfg_colour_word[2:0]), .o(colour_opt_m),
    .clk(clk_core_14318), .rise(), .fall()
);
wire        colour_on_m    = ~colour_opt_m[2];
// Verilog-2001 safe (no SV size casts - Quartus 17 rejects `N'(expr)` in
// .v files, Error 10170): the add is 2-bit self-determined, so
// [1:0]+1 gives 4->1, 5->2, 6->3.
wire [1:0] mono_mode_sel  = colour_opt_m[1:0] + 2'd1;
wire [1:0] display_mode_m  = colour_on_m ? 2'b00 : mono_mode_sel;
wire [1:0] comp_preset_m   = colour_on_m ? colour_opt_m[1:0] : 2'b00;

// dev key (cart slot) debug channel, 2026-11-15: the dev-key dongle maps
// LED=cart_tran_bank0[5], UART TX=cart_tran_bank0[6], UART RX=pin31,
// button=bank3[0] (inverted). debug_key.v drives the pads; devkey_uart.v
// (74a) provides the 115200 tracer + savestate event lines. Bits [4]/[7]
// of bank0 are constant outputs (tied high per the plan doc). See
// DEVKEY_UART_INTEGRATION_2026-11-14.md.
wire dk_uart_tx, dk_uart_rx, dk_led_s, dk_button;
assign cart_tran_bank0[4] = 1'b1;
assign cart_tran_bank0[7] = 1'b1;
debug_key u_debug_key (
    .clk                ( clk_74a ),
    .cart_tran_bank0    ( cart_tran_bank0 ),
    .cart_tran_bank0_dir( cart_tran_bank0_dir ),
    .cart_tran_bank3    ( cart_tran_bank3 ),
    .cart_tran_bank3_dir( cart_tran_bank3_dir ),
    .cart_tran_pin31    ( cart_tran_pin31 ),
    .cart_tran_pin31_dir( cart_tran_pin31_dir ),
    .led                ( dk_led_s ),
    .button             ( dk_button ),
    .uart_tx            ( dk_uart_tx ),
    .uart_rx            ( dk_uart_rx )
);
assign cart_tran_bank2 = 8'hzz;
assign cart_tran_bank2_dir = 1'b0;
assign cart_tran_bank1 = 8'hzz;
assign cart_tran_bank1_dir = 1'b0;
assign cart_tran_pin30 = 1'b0;      // reset or cs2, we let the hw control it by itself
assign cart_tran_pin30_dir = 1'bz;
assign cart_pin30_pwroff_reset = 1'b0;  // hardware can control this

// link port is unused, set to input only to be safe
// each bit may be bidirectional in some applications
assign port_tran_so = 1'bz;
assign port_tran_so_dir = 1'b0;     // SO is output only
assign port_tran_si = 1'bz;
assign port_tran_si_dir = 1'b0;     // SI is input only
assign port_tran_sck = 1'bz;
assign port_tran_sck_dir = 1'b0;    // clock direction can change
assign port_tran_sd = 1'bz;
assign port_tran_sd_dir = 1'b0;     // SD is input and not used

// tie off the rest of the pins we are not using
assign cram0_a = 'h0;
assign cram0_dq = {16{1'bZ}};
assign cram0_clk = 0;
assign cram0_adv_n = 1;
assign cram0_cre = 0;
assign cram0_ce0_n = 1;
assign cram0_ce1_n = 1;
assign cram0_oe_n = 1;
assign cram0_we_n = 1;
assign cram0_ub_n = 1;
assign cram0_lb_n = 1;

assign cram1_a = 'h0;
assign cram1_dq = {16{1'bZ}};
assign cram1_clk = 0;
assign cram1_adv_n = 1;
assign cram1_cre = 0;
assign cram1_ce0_n = 1;
assign cram1_ce1_n = 1;
assign cram1_oe_n = 1;
assign cram1_we_n = 1;
assign cram1_ub_n = 1;
assign cram1_lb_n = 1;

// dram_* pads: driven by the io_sdram instance (M0 image storage; see below).

assign sram_a = 'h0;
assign sram_dq = {16{1'bZ}};
assign sram_oe_n  = 1;
assign sram_we_n  = 1;
assign sram_ub_n  = 1;
assign sram_lb_n  = 1;

assign dbg_tx = 1'bZ;
assign user1 = 1'bZ;
assign aux_scl = 1'bZ;
assign vpll_feed = 1'bZ;


// for bridge write data, we just broadcast it to all bus devices
// for bridge read data, we have to mux it
// add your own devices here
always @(*) begin
    casex(bridge_addr)
    default: begin
        bridge_rd_data <= 0;
    end
    32'h10xxxxxx: begin
        // example
        // bridge_rd_data <= example_device_data;
        bridge_rd_data <= 0;
    end
    32'hF8xxxxxx: begin
        bridge_rd_data <= cmd_bridge_rd_data;
    end
    32'hF9xxxxxx: begin
        // M0 SDRAM storage diagnostics (see sdram_storage.v)
        bridge_rd_data <= stor_diag_rd;
    end
    32'h01F01xxx: begin
        // HDV sector buffer (deferload slot 2): the 0x0184 DMA reads it
        // here; written by host 0x0180 DMA + the machine-domain walker.
        // Window 0x01F01000-0x01F01FFF (HDV uses the first 512 B).
        bridge_rd_data <= hdv_ram_word;
    end
    32'h01F00xxx: begin
        // Reboot-on-disk-change persist word. Written ONLY at
        // 0x01F00000 (above); the host reads it back at the same address.
        // DISK-BISECT history (2026-10-25): this arm was the 0x01F0xxxx
        // wildcard ("proven 09:26 form"). When the HDV window took
        // 0x01F01xxx it overlapped that wildcard (Quartus warning 10935);
        // the arms are now a disjoint partition - 01F00xxx keeps every
        // address the host ever touches (0x01F00000, and 0x01F00004,
        // the retired Joystick persist entry) on the proven cfg_reboot_word
        // path, while 0x01F02xxx-0x01F0Fxxx fall to default: 0.
        bridge_rd_data <= cfg_reboot_word;
    end
    32'h40xxxxxx: begin
        // W1 savestate blob window (0x40000000-0x40ffffff): the registered
        // response from savestate_bridge (word-0 preloaded after each save -
        // fixes the APF bridge's 1-word read-buffer first-burst loss).
        bridge_rd_data <= br_rd_data;
    end
    // WORK ITEM 0 transport probe RETIRED (2026-11-10): the openFPGA savestate
    // transport is proven (base 0x40000000, size in bytes, big-endian, plain host
    // BRIDGE read; word-0 loss is the APF's own 1-word read buffer - see
    // docs/EXPERT_BRIEF_SAVESTATE_PROBE_2026-11-09.md). The 0x40xxxxxx ramp and the
    // 0x41xxxxxx diagnostics are gone; savestate_supported is 0 below so the host
    // does not offer Memories until the real savestate_manager lands and re-enables
    // it with a registered blob (sacrificial-leading-word layout).
    endcase
end


//
// host/target command handler
//
    wire            reset_n;                // driven by host commands, can be used as core-wide reset
    wire    [31:0]  cmd_bridge_rd_data;
    
// bridge host commands
// synchronous to clk_74a
    wire            status_boot_done = pll_core_locked_s; 
    // Host loads data slots only after SDRAM init (expert review: bounded,
    // no-deadlock gate): machine PLL lock AND io_sdram boot complete.
    wire            status_setup_done = pll_core_locked_s & stor_init_done;
    wire            status_running = reset_n; // we are running as soon as reset_n goes high

    wire            dataslot_requestread;
    wire    [15:0]  dataslot_requestread_id;
    wire            dataslot_requestread_ack = 1;
    wire            dataslot_requestread_ok = 1;

    wire            dataslot_requestwrite;
    wire    [15:0]  dataslot_requestwrite_id;
    wire    [31:0]  dataslot_requestwrite_size;
    wire            dataslot_requestwrite_ack = 1;
    wire            dataslot_requestwrite_ok = 1;

    wire            dataslot_update;
    wire    [15:0]  dataslot_update_id;
    wire    [31:0]  dataslot_update_size;
    
    wire            dataslot_allcomplete;

    wire     [31:0] rtc_epoch_seconds;
    wire     [31:0] rtc_date_bcd;
    wire     [31:0] rtc_time_bcd;
    wire            rtc_valid;

    wire            savestate_supported;
    wire    [31:0]  savestate_addr;
    wire    [31:0]  savestate_size;
    wire    [31:0]  savestate_maxloadsize;

    wire            savestate_start;
    wire            savestate_start_ack;
    wire            savestate_start_busy;
    wire            savestate_start_ok;
    wire            savestate_start_err;

    wire            savestate_load;
    wire            savestate_load_ack;
    wire            savestate_load_busy;
    wire            savestate_load_ok;
    wire            savestate_load_err;

    // (Work item 0 probe diagnostic retired 2026-11-10 - see the 0x40xxxxxx note
    // in the bridge_rd_data mux above; the transport is proven and the real
    // savestate_manager will present its blob from a registered source.)

    // ---- WORK ITEM 0 (transport probe, THROWAWAY) --------------------------
    // The savestate query nets above were declared but never driven, so the
    // host read savestate_supported=0 and never offered Memories. Drive them
    // now and answer the start/load handshakes with an immediate ack+ok (no
    // real capture yet). The "blob" is backed by a pure address-derived ramp
    // in the bridge_rd_data mux (the 0x40xxxxxx arm below) - NO SDRAM, NO
    // manager. Triggering Memories + hexdumping Saves/ proves the base
    // address, the size units and the byte order in one shot before we build
    // the SDRAM blob + the real savestate_manager.
    // INTERNAL-ONLY probe (not a shipping feature): revert this block and the
    // 0x40xxxxxx arm when the real manager lands.
    // W1 (2026-11-12): real savestate_manager (PLAN_SAVESTATES_2026-11-09
    // phase 3; EXPERT_BRIEF_SAVESTATE_MANAGER_2026-11-11). The host's
    // 0x00A0/0x00A4 handshake is implemented by savestate_slot (the same
    // sticky-ok contract the probe proved, now driven by the real manager);
    // the blob lives in SDRAM word 0x400000 behind savestate_bridge's
    // registered response (word-0 preload fixes the APF bridge's 1-word
    // read-buffer first-burst loss).
    wire        ss_stall, ss_machine_ce;
    wire [9:0]  ss_ss_addr;
    wire [63:0] ss_wdata, ss_rdata;
    wire        ss_wren;
    wire        ss_ram_bank;
    wire [15:0] ss_ram_addr;
    wire        ss_ram_rd, ss_ram_wr;
    wire [7:0]  ss_ram_wdata;
    wire        ss_ssrd_req;  wire [23:0] ss_ssrd_addr; wire ss_ssrd_done; wire [31:0] ss_ssrd_data;
    wire        ss_sswr_req;  wire [23:0] ss_sswr_addr; wire [31:0] ss_sswr_data;
    wire        ss_sswr_done, ss_sswr_busy;
    wire        ss_port_wr_idle;
    wire        ss_preload_req; wire ss_preload_done_74a;
    wire [31:0] br_rd_data;   wire br_wr_drained_74a;
    wire        br_rd_overflow_74a, br_wr_overflow_74a;
    wire        ss_hr_req;    wire [23:0] ss_hr_addr; wire ss_hr_done; wire [31:0] ss_hr_data;
    wire        br_hwr_req;   wire [23:0] br_hwr_addr; wire [31:0] br_hwr_data;
    wire        br_hwr_done, br_hwr_busy;
    wire        cpu_frozen;

    // ---- savestate diagnostics (2026-11-14) -> host-readable 0x4C ----
    wire        ss_dbg_stall;
    wire [3:0]  ss_dbg_retry;
    wire [15:0] ss_dbg_word;
    wire [8:0]  br_dbg_rd_hw;
    wire        ss_busy_any = savestate_start_busy || savestate_load_busy;
    wire        ss_done_any = savestate_start_ok   || savestate_load_ok;

    // ---- 2026-11-16 savestate SSD/SSX serial debug (REVERT for shipping) ----
    // The sswr/ssrd handshake lives in the sdram_ctrl_clk domain (slot FSMs
    // on clk_ctrl; owner/port on ctrl_clk). A 1-cycle ctrl pulse is 7.5 ns
    // vs a 13.5 ns 74a cycle, so the top cannot sample these in 74a and
    // per-bit 2FF syncs would tear. Counters + edge detectors below are
    // ctrl-domain; a frozen snapshot crosses to 74a once per ~10 Hz tick
    // via a toggle handshake (EXPERT_BRIEF_SAVESTATE_SERIAL_DEBUG_
    // PROPOSAL_2026-11-16 §B, review corrections applied).
    wire [15:0] ss_dbg_slot_state;      // slot: mgr/st/retry/stall/inflight
    wire [63:0] ss_dbg_hdr0;            // 2026-11-17 SS HD (REVERT for shipping)
    wire [63:0] ss_dbg_hdr1;            // 2026-11-17 SS HD (REVERT for shipping)
    wire [1:0]  ss_dbg_errcode;         // 2026-11-17 SS HD (REVERT for shipping)
    wire [15:0] ss_dbg_storage_state;   // storage: port/owner state word
    wire [7:0]  so_state_c;             // 2026-11-19 SO: word-owner client levels (ctrl domain, REVERT)

    // Per-op progress counters (ctrl domain). Signal semantics (verified in
    // RTL, do not assume symmetry):
    //  sswr_req  = 1-cycle attempt pulse; retry re-pulses inflate it, so req
    //              may exceed the accepted-op count by design (visible
    //              retry pressure at the save tail)
    //  sswr_done = 1-cycle pulse per completed op (owner word_done & SS_WR)
    //  ssrd_req  = state level; falls/re-rises between a slot word's two
    //              halves -> count RISING edges only (one per half-word op)
    //  ssrd_done = 1-FF level held while ssrd_req (clears in the GAP) ->
    //              count RISING edges only (one per half-word completion)
    // Expected totals (128 KB RAM): save = (16 hdr + 11 reg + 16384 ram)
    // x 2 = 32822 = 0x8036 SDRAM words; load = (2 hdr + 11 + 16384) x 2
    // = 32794 = 0x801A. The blob ALLOCATION is 32832 = 0x8040 (5 reserved
    // slot words the manager never writes).
    reg [19:0] ssd_wr_req_c, ssd_wr_done_c, ssd_rd_req_c, ssd_rd_done_c;
    reg        ssd_rd_req_d, ssd_rd_done_d;
    reg        ss_busy_c0, ss_busy_c1, ss_busy_c2;   // busy sync (mach->ctrl)
    reg [7:0]  ssd_cmd_c0, ssd_cmd_c1;               // cmd ctr sync (74a->ctrl)

    // sticky: host command arriving while an op is already busy (the
    // save-#4-during-#3-hang case). 74a domain: command pulses are 74a;
    // busy is a slow level synced from the machine domain.
    reg        savestate_start_d, savestate_load_d;
    reg        ss_busy_74a_c0, ss_busy_74a_c1;
    reg [7:0]  ssd_cmd_busy_c;
    always @(posedge clk_74a) begin
        savestate_start_d <= savestate_start;
        savestate_load_d  <= savestate_load;
        ss_busy_74a_c1 <= ss_busy_74a_c0;
        ss_busy_74a_c0 <= ss_busy_any;
        if (((savestate_start && !savestate_start_d) ||
             (savestate_load  && !savestate_load_d)) && ss_busy_74a_c1)
            ssd_cmd_busy_c <= (ssd_cmd_busy_c == 8'hFF) ? ssd_cmd_busy_c
                                                        : ssd_cmd_busy_c + 8'd1;
    end

    always @(posedge sdram_ctrl_clk) begin
        if (sdram_path_rst) begin
            ssd_wr_req_c <= 20'd0; ssd_wr_done_c <= 20'd0;
            ssd_rd_req_c <= 20'd0; ssd_rd_done_c <= 20'd0;
            ssd_rd_req_d <= 1'b0; ssd_rd_done_d <= 1'b0;
            ss_busy_c0 <= 1'b0; ss_busy_c1 <= 1'b0; ss_busy_c2 <= 1'b0;
            ssd_cmd_c0 <= 8'd0;  ssd_cmd_c1 <= 8'd0;
        end else begin
            // counters reset on manager ACCEPT (busy rising edge, synced),
            // NOT on the host command pulse - a command arriving while busy
            // must not zero the hanging op's evidence
            ss_busy_c2 <= ss_busy_c1;
            ss_busy_c1 <= ss_busy_c0;
            ss_busy_c0 <= ss_busy_any;
            if (ss_busy_c1 && !ss_busy_c2) begin
                ssd_wr_req_c <= 20'd0; ssd_wr_done_c <= 20'd0;
                ssd_rd_req_c <= 20'd0; ssd_rd_done_c <= 20'd0;
            end else begin
                if (ss_sswr_req)
                    ssd_wr_req_c <= (ssd_wr_req_c == 20'hFFFFF) ? ssd_wr_req_c
                                                               : ssd_wr_req_c + 20'd1;
                if (ss_sswr_done)
                    ssd_wr_done_c <= (ssd_wr_done_c == 20'hFFFFF) ? ssd_wr_done_c
                                                                 : ssd_wr_done_c + 20'd1;
                if (ss_ssrd_req && !ssd_rd_req_d)
                    ssd_rd_req_c <= (ssd_rd_req_c == 20'hFFFFF) ? ssd_rd_req_c
                                                               : ssd_rd_req_c + 20'd1;
                if (ss_ssrd_done && !ssd_rd_done_d)
                    ssd_rd_done_c <= (ssd_rd_done_c == 20'hFFFFF) ? ssd_rd_done_c
                                                                 : ssd_rd_done_c + 20'd1;
            end
            ssd_rd_req_d  <= ss_ssrd_req;
            ssd_rd_done_d <= ss_ssrd_done;
            ssd_cmd_c1 <= ssd_cmd_c0;
            ssd_cmd_c0 <= ssd_cmd_busy_c;   // rare changes; a torn increment
                                            // cycle costs one snapshot only
        end
    end

    // 2026-11-28 DSK serial diagnostic (REVERT for shipping): raw-load
    // pipeline snapshot from sdram_storage, consumed by devkey_uart below
    // (74a domain). Declared here (before the generate) because the UART
    // instance precedes the stor instance in file order. 2026-11-29:
    // widened to 96 bits - [63:0] is the storage module's per-generation
    // words, [95:64] is assembled here from machine-domain mount events
    // (dsk_snap_w, in the DEVKEY_DIAG scope).
    wire [95:0] stor_dbg_dsk;

    // 2026-11-18: DEVKEY_DIAG-gated (shipping = gone). The ~10 Hz ssd_snap
    // CDC path and the devkey_uart console form ONE unit (the console is
    // the only consumer of the snapshot) and live in ONE generate scope -
    // Quartus 17 does not resolve identifiers across sibling generate
    // scopes (Error 10162 on the split-scope version).
    generate if (DEVKEY_DIAG) begin : g_devkey_diag
    // Frozen snapshot + toggle handshake (ctrl domain). Captured on a ~10 Hz
    // ctrl tick, toggled on the same edge (payload valid from the next cycle;
    // the 3FF below sees it settled), held frozen until the next tick.
    wire [127:0] ssd_snap_src = {
        so_state_c,              // [127:120] 2026-11-19 SO: word-owner client levels
                                 //            (fc_req/word_busy/fetch_busy/sector_ready/
                                 //             ssrd/sswr/hr/hwr) - crossed in this same
                                 //            snapshot, no extra CDC
        ssd_cmd_c1,              // [119:112] cmd-while-busy
        ssd_wr_req_c,            // [111:92]  save req attempts
        ssd_wr_done_c,           // [91:72]   save done
        ssd_rd_req_c,            // [71:52]   load req (rising edges)
        ssd_rd_done_c,           // [51:32]   load done (rising edges)
        ss_dbg_storage_state,    // [31:16]   port/owner state word
        ss_dbg_slot_state         // [15:0]    mgr/slot state word
    };
    // 2026-11-19 SSH: HDV transport tap snapshot. All sources are 74a
    // (the bridge runs on clk_74a), so no CDC - devkey_uart observes this
    // wire directly. Complements SSY (machine side of WOZ): a frozen
    // fetch_cnt with state stuck in ST_FETCH and fault/bridge_err set
    // names an HDV load stalled core-side; state IDLE with no fault means
    // the host never sent the next 0x0180.
    wire [31:0] ssh_snap_src = {
        5'd0,                    // [4:0]   spare
        hdd_protect,             // [5]     HDV read-only
        hdv_mounted_74,          // [6]     HDV slot size != 0
        hdv_wrcnt_74,            // [14:7]  host 0x0184 read words of last write (want 128)
        hdv_fetch_cnt,           // [22:15] completed 0x0180 fetches
        target_dataslot_err,     // [25:23]
        target_dataslot_done,    // [26]
        bridge_err_74,           // [27]
        hdv_fault,               // [28]    host command timeout (sticky)
        hdv_state                // [31:29] 0 idle .. 5 write
    };
    reg [127:0] ssd_snap_r;
    reg         ssd_snap_tog_c;
    reg [16:0]  ssd_tick_c;
    wire        ssd_tick = (ssd_tick_c == 17'd13182);  // ~10.1 Hz at 133.12 MHz
    always @(posedge sdram_ctrl_clk) begin
        if (sdram_path_rst) begin
            ssd_snap_r <= 128'd0; ssd_snap_tog_c <= 1'b0; ssd_tick_c <= 17'd0;
        end else begin
            if (ssd_tick) begin
                ssd_tick_c <= 17'd0;
                ssd_snap_r     <= ssd_snap_src;
                ssd_snap_tog_c <= ~ssd_snap_tog_c;
            end else begin
                ssd_tick_c <= ssd_tick_c + 17'd1;
            end
        end
    end

    // 74a side of the crossing: 3FF on the toggle, latch the payload on the
    // sampled rising edge (frozen >= 3 ctrl cycles, stable ~100 ms).
    reg        ssd_tog_s0, ssd_tog_s1, ssd_tog_s2, ssd_tog_s2_d;
    reg [127:0] ssd_snap_74;
    always @(posedge clk_74a) begin
        ssd_tog_s2 <= ssd_tog_s1;
        ssd_tog_s1 <= ssd_tog_s0;
        ssd_tog_s0 <= ssd_snap_tog_c;
        ssd_tog_s2_d <= ssd_tog_s2;
        if (ssd_tog_s2 && !ssd_tog_s2_d)
            ssd_snap_74 <= ssd_snap_r;
    end

    // 2026-11-29 DSK word 2 (expert review #3, REVERT for shipping): the
    // zero-size EJECT rise (mount_ctl ST_EJ2) and the nonzero MOUNT rise
    // BOTH fire mc_mount_rise -> mount_rise_any -> reboot, so "the machine
    // rebooted" is NOT proof the converted image mounted. Record the two
    // edges separately, plus the first LBA-0 fetch (the engine actually
    // reading the mounted image). Machine domain; quasi-static latches
    // crossed to ctrl with a 2FF (they change once per mount event). No
    // reboot-policy change here - record first, decide later.
    wire dsk_rise_zero    = mc_mount_rise && (mc_img_size == 64'd0);
    wire dsk_rise_nonzero = mc_mount_rise && (mc_img_size != 64'd0);
    wire dsk_lba0_fetch   = stor_fetch_req && (stor_fetch_lba == 16'd0);
    reg         dsk_ej_seen, dsk_mnt_seen, dsk_lba0_seen, dsk_lba0_mounted;
    reg  [2:0]  dsk_ej_cnt, dsk_mnt_cnt, dsk_lba0_cnt;   // saturate at 7
    reg  [1:0]  dsk_last_cls;      // 00 none, 01 zero-size, 10 nonzero
    reg  [6:0]  dsk_last_size;     // last nonzero-rise size[22:16]
    always @(posedge clk_core_14318) begin
        if (sdram_path_rst) begin
            dsk_ej_seen <= 1'b0; dsk_mnt_seen <= 1'b0;
            dsk_lba0_seen <= 1'b0; dsk_lba0_mounted <= 1'b0;
            dsk_ej_cnt <= 3'd0; dsk_mnt_cnt <= 3'd0; dsk_lba0_cnt <= 3'd0;
            dsk_last_cls <= 2'd0; dsk_last_size <= 7'd0;
        end else begin
            if (dsk_rise_zero) begin
                dsk_ej_seen <= 1'b1;
                dsk_ej_cnt  <= (dsk_ej_cnt == 3'd7) ? 3'd7 : dsk_ej_cnt + 3'd1;
                dsk_last_cls <= 2'd1;
            end
            if (dsk_rise_nonzero) begin
                dsk_mnt_seen <= 1'b1;
                dsk_mnt_cnt  <= (dsk_mnt_cnt == 3'd7) ? 3'd7 : dsk_mnt_cnt + 3'd1;
                dsk_last_cls <= 2'd2;
                dsk_last_size <= mc_img_size[22:16];
            end
            if (dsk_lba0_fetch) begin
                dsk_lba0_seen <= 1'b1;
                dsk_lba0_cnt  <= (dsk_lba0_cnt == 3'd7) ? 3'd7 : dsk_lba0_cnt + 3'd1;
                if (mc_img_mounted && mc_img_size != 64'd0)
                    dsk_lba0_mounted <= 1'b1;
            end
        end
    end
    // machine -> ctrl (2FF): quasi-static, one settle per mount event
    wire [25:0] dsk_evt_src = { dsk_last_size, dsk_last_cls, dsk_lba0_cnt,
                                dsk_mnt_cnt, dsk_ej_cnt, dsk_lba0_mounted,
                                dsk_lba0_seen, dsk_mnt_seen, dsk_ej_seen, mc_state };
    reg  [25:0] dsk_evt_s1, dsk_evt_c;
    always @(posedge sdram_ctrl_clk) begin
        dsk_evt_s1 <= dsk_evt_src;
        dsk_evt_c  <= dsk_evt_s1;
    end
    // The 96-bit DSK line snapshot: w2 (machine events) + w0/w1 (storage).
    wire [95:0] dsk_snap_w = { 6'd0, dsk_evt_c, stor_dbg_dsk[63:0] };

    // 2026-11-19 SSY: WOZ floppy feed taps (EXPERT_BRIEF_WOZ_FLOPPY_HW_
    // REGRESSION_2026-11-19.md, action C). Every source is machine-domain
    // (engine/transport/mount-ctl all run on clk_core_14318), so the word
    // is assembled here and crossed ONCE to 74a - same toggle handshake as
    // ssd_snap. devkey_uart prints one SSY line per 20 Hz tick while idle:
    //   SSY s<mstate> m<mounted> a<D1_ACTIVE> q<woz_sd_rd> k<sd_ack>
    //       f<tfault> b<sd_buff_wr> d<reads[15:0]>
    // A frozen d with q/k/b activity localizes the dead feed (request never
    // fires / ack never returns / bytes never move / fault latched).
    wire [31:0] ssy_snap_src = {
        mc_state[2:0],           // [31:29] 0=unm 1=mnted 2-4=eject
        mc_img_mounted,          // [28]
        woz_sd_ack,              // [27]
        woz_transport_fault,     // [26]
        woz_sd_buff_wr,          // [25]
        woz_sd_rd,               // [24]
        drv_motor,               // [23] D1_MOTOR_ON
        drv_active,              // [22] D1_ACTIVE
        drv_reads[15:0],         // [21:6] cumulative read bytes (upper 16)
        6'd0                      // [5:0] spare
    };
    reg [31:0] ssy_snap_r;
    reg        ssy_tog_m;
    reg [16:0] ssy_tick_c;
    wire       ssy_tick = (ssy_tick_c == 17'd14318);   // ~10.0 Hz @ 14.318 MHz
    always @(posedge clk_core_14318) begin
        if (machine_reset) begin
            ssy_snap_r <= 32'd0; ssy_tog_m <= 1'b0; ssy_tick_c <= 17'd0;
        end else if (ssy_tick) begin
            ssy_tick_c <= 17'd0;
            ssy_snap_r <= ssy_snap_src;
            ssy_tog_m  <= ~ssy_tog_m;
        end else begin
            ssy_tick_c <= ssy_tick_c + 17'd1;
        end
    end
    // 74a side: 3FF on the toggle, latch the payload on the sampled rise.
    reg        ssy_tog_s0, ssy_tog_s1, ssy_tog_s2, ssy_tog_s2_d;
    reg [31:0] ssy_snap_74;
    always @(posedge clk_74a) begin
        ssy_tog_s2 <= ssy_tog_s1;
        ssy_tog_s1 <= ssy_tog_s0;
        ssy_tog_s0 <= ssy_tog_m;
        ssy_tog_s2_d <= ssy_tog_s2;
        if (ssy_tog_s2 && !ssy_tog_s2_d)
            ssy_snap_74 <= ssy_snap_r;
    end

    // dev-key UART tracer (74a): observes live savestate save/load phases
    // on hardware (the host side only sees busy/timeout). See
    // DEVKEY_UART_INTEGRATION_2026-11-14.md and devkey_uart.v.
    // DISCOVERY diagnostics (31 Hz /RD blink, A0-edge flash, /CS2 drive)
    // ran once in the 23:07 discovery build and were REVERTED 2026-11-15
    // after the finger fingerprint came up negative — see
    // builds/2026-11-15_2307_discovery/NOTE.md. Re-enable
    // #(.DISCOVERY(1)) only for a future board with correct UART routing.
    // 2026-11-16: LED_TX=1 diagnostic — mirrors the uart_tx stream on the
    // LED finger (/RD, bank0[5]) in addition to /WR. The discovery build
    // proved A0 floats/storms and the old combinational LED re-radiated it
    // (the 5.76 kHz "wall"); with the registered/debounced LED the /RD pad
    // is clean, and if this dongle's CP210x RXD is on the /RD net the probe
    // will finally decode the ID wall. REVERT (LED_TX=0) for shipping.
    devkey_uart #(
        .LED_TX   ( 1 )
    ) u_devkey_uart (
        .clk        ( clk_74a ),
        .rst        ( ~reset_n ),
        .ss_start   ( savestate_start ),
        .ss_load    ( savestate_load ),
        .ss_busy    ( ss_busy_any ),
        .ss_ok      ( ss_done_any ),
        .ss_err     ( savestate_start_err || savestate_load_err ),
        .ss_status  ( savestate_status ),
        .button     ( dk_button ),
        .uart_rx    ( dk_uart_rx ),
        .uart_tx    ( dk_uart_tx ),
        .led        ( dk_led_s ),
        .ssd_snap   ( ssd_snap_74 ),         // 2026-11-16 SSD/SSX (REVERT)
        .ssy_snap   ( ssy_snap_74 ),         // 2026-11-19 SSY WOZ taps (REVERT)
        .ssh_snap   ( ssh_snap_src ),        // 2026-11-19 SSH HDV transport taps (REVERT)
        .dsk_snap   ( dsk_snap_w ),         // 2026-11-28 DSK taps (REVERT; 96b: w2+w0+w1)
        .ss_hd0     ( ss_dbg_hdr0 ),         // 2026-11-17 SS HD (REVERT)
        .ss_hd1     ( ss_dbg_hdr1 ),         // 2026-11-17 SS HD (REVERT)
        .ss_hd_err  ( ss_dbg_errcode )       // 2026-11-17 SS HD (REVERT)
    );
    end
    else begin : g_no_devkey
        // Shipping: no console. UART TX pad held at mark (1), LED off;
        // dk_button/dk_uart_rx from debug_key stay unconnected (elided).
        assign dk_uart_tx = 1'b1;
        assign dk_led_s   = 1'b0;
    end
    endgenerate
    // Layout (see core_bridge_cmd host_4C comment):
    //   [15:0] word  [16] done  [17] busy  [18] stall
    //   [19] rd_ovf  [20] wr_ovf  [24:21] retry  [28:25] rd_hw  [31:29] 0
    wire [31:0] savestate_status = {
        3'd0,
        br_dbg_rd_hw[3:0],
        ss_dbg_retry,
        br_wr_overflow_74a,
        br_rd_overflow_74a,
        ss_dbg_stall,
        ss_busy_any,
        ss_done_any,
        ss_dbg_word
    };

    savestate_slot ss_slot (
        .clk_74a              ( clk_74a ),
        .rst_74a              ( sdram_path_rst ),
        .savestate_start      ( savestate_start ),
        .savestate_load       ( savestate_load ),
        .blob_wr_drained_74a  ( br_wr_drained_74a ),
        .savestate_start_ack  ( savestate_start_ack ),
        .savestate_start_busy ( savestate_start_busy ),
        .savestate_start_ok   ( savestate_start_ok ),
        .savestate_start_err  ( savestate_start_err ),
        .savestate_load_ack   ( savestate_load_ack ),
        .savestate_load_busy  ( savestate_load_busy ),
        .savestate_load_ok    ( savestate_load_ok ),
        .savestate_load_err   ( savestate_load_err ),
        .preload_req          ( ss_preload_req ),
        .clk_mach             ( clk_core_14318 ),
        .rst_mach             ( ~machine_reset ),
        .cpu_type             ( 1'b1 ),          // 65C02 (machine .cpu)
        .cpu_frozen           ( cpu_frozen ),
        .stall                ( ss_stall ),
        .machine_ce           ( ss_machine_ce ),
        .ss_addr              ( ss_ss_addr ),
        .ss_wdata             ( ss_wdata ),
        .ss_wren              ( ss_wren ),
        .ss_rdata             ( ss_rdata ),
        .ram_bank             ( ss_ram_bank ),
        .ram_addr             ( ss_ram_addr ),
        .ram_rd               ( ss_ram_rd ),
        .ram_wr               ( ss_ram_wr ),
        .ram_wdata            ( ss_ram_wdata ),
        .ram_rdata            ( mgr_ram_rdata ),
        .clk_ctrl             ( sdram_ctrl_clk ),
        .rst_ctrl             ( ~sdram_path_rst ),
        .ssrd_req             ( ss_ssrd_req ),
        .ssrd_addr            ( ss_ssrd_addr ),
        .ssrd_done            ( ss_ssrd_done ),
        .ssrd_data            ( ss_ssrd_data ),
        .sswr_req             ( ss_sswr_req ),
        .sswr_addr            ( ss_sswr_addr ),
        .sswr_data            ( ss_sswr_data ),
        .sswr_done            ( ss_sswr_done ),
        .sswr_busy            ( ss_sswr_busy ),
        .port_wr_idle         ( ss_port_wr_idle ),
        .dbg_sswr_stall       ( ss_dbg_stall ),
        .dbg_sswr_retry       ( ss_dbg_retry ),
        .dbg_word_idx         ( ss_dbg_word ),
        .dbg_ss_state         ( ss_dbg_slot_state ),   // 2026-11-16 SSD/SSX (REVERT)
        .dbg_hdr0             ( ss_dbg_hdr0 ),         // 2026-11-17 SS HD (REVERT)
        .dbg_hdr1             ( ss_dbg_hdr1 ),         // 2026-11-17 SS HD (REVERT)
        .dbg_errcode          ( ss_dbg_errcode )       // 2026-11-17 SS HD (REVERT)
    );

    savestate_bridge ss_bridge (
        .clk_74a              ( clk_74a ),
        .rst_74a              ( sdram_path_rst ),
        .bridge_rd            ( bridge_rd ),
        .bridge_wr            ( bridge_wr ),
        .bridge_addr          ( bridge_addr ),
        .bridge_wr_data       ( bridge_wr_data ),
        .preload_req          ( ss_preload_req ),
        .rd_data              ( br_rd_data ),
        .preload_done_74a     ( ss_preload_done_74a ),
        .wr_drained_74a       ( br_wr_drained_74a ),
        .rd_overflow_74a      ( br_rd_overflow_74a ),
        .wr_overflow_74a      ( br_wr_overflow_74a ),
        .dbg_rd_hw            ( br_dbg_rd_hw ),
        .clk_ctrl             ( sdram_ctrl_clk ),
        .rst_ctrl             ( ~sdram_path_rst ),
        .hr_req               ( ss_hr_req ),
        .hr_addr              ( ss_hr_addr ),
        .hr_done              ( ss_hr_done ),
        .hr_data              ( ss_hr_data ),
        .hwr_req              ( br_hwr_req ),
        .hwr_addr             ( br_hwr_addr ),
        .hwr_data             ( br_hwr_data ),
        .hwr_done             ( br_hwr_done ),
        .hwr_busy             ( br_hwr_busy ),
        .port_wr_idle         ( ss_port_wr_idle )
    );

    // Blob: 131,328 bytes (32,832 SDRAM words) at SDRAM word 0x400000
    // (16 MB); BRIDGE base 0x40000000. maxloadsize = blob + the host's
    // extra leading word + header margin (host reads w1+4 bytes).
    assign savestate_supported    = 1'b1;
    assign savestate_addr         = 32'h4000_0000;
    assign savestate_size         = 32'd131328;
    assign savestate_maxloadsize  = 32'd135424;

    wire            osnotify_inmenu;

// bridge target commands
// synchronous to clk_74a
//
// The request/param nets are WIRES: hdv_bridge drives them as module
// OUTPUTS (H2, PLAN_HDV_READONLY). Quartus Error 10663 rejects a module
// output port connected to a `reg`-declared identifier ("must be
// connected to a structural net expression"); Verilator tolerates it,
// which is why the template's `reg` declarations survived the sim-only
// bring-up. core_bridge_cmd takes them as inputs; single driver =
// hdv_bridge.

    wire            target_dataslot_read;
    wire            target_dataslot_write;
    reg             target_dataslot_getfile;    // require additional param/resp structs to be mapped
    reg             target_dataslot_openfile;   // require additional param/resp structs to be mapped

    wire            target_dataslot_ack;
    wire            target_dataslot_done;
    wire    [2:0]   target_dataslot_err;

    wire    [15:0]  target_dataslot_id;
    wire    [31:0]  target_dataslot_slotoffset;
    wire    [31:0]  target_dataslot_bridgeaddr;
    wire    [31:0]  target_dataslot_length;
    
    wire    [31:0]  target_buffer_param_struct; // to be mapped/implemented when using some Target commands
    wire    [31:0]  target_buffer_resp_struct;  // to be mapped/implemented when using some Target commands
    
// bridge data slot access
// synchronous to clk_74a

    wire    [9:0]   datatable_addr;   // driven by the .a2k poller (74a domain)
    wire    [31:0]  datatable_q;

core_bridge_cmd icb (

    .clk                ( clk_74a ),
    .reset_n            ( reset_n ),

    .bridge_endian_little   ( bridge_endian_little ),
    .bridge_addr            ( bridge_addr ),
    .bridge_rd              ( bridge_rd ),
    .bridge_rd_data         ( cmd_bridge_rd_data ),
    .bridge_wr              ( bridge_wr ),
    .bridge_wr_data         ( bridge_wr_data ),
    
    .status_boot_done       ( status_boot_done ),
    .status_setup_done      ( status_setup_done ),
    .status_running         ( status_running ),

    .dataslot_requestread       ( dataslot_requestread ),
    .dataslot_requestread_id    ( dataslot_requestread_id ),
    .dataslot_requestread_ack   ( dataslot_requestread_ack ),
    .dataslot_requestread_ok    ( dataslot_requestread_ok ),

    .dataslot_requestwrite      ( dataslot_requestwrite ),
    .dataslot_requestwrite_id   ( dataslot_requestwrite_id ),
    .dataslot_requestwrite_size ( dataslot_requestwrite_size ),
    .dataslot_requestwrite_ack  ( dataslot_requestwrite_ack ),
    .dataslot_requestwrite_ok   ( dataslot_requestwrite_ok ),

    .dataslot_update            ( dataslot_update ),
    .dataslot_update_id         ( dataslot_update_id ),
    .dataslot_update_size       ( dataslot_update_size ),
    
    .dataslot_allcomplete   ( dataslot_allcomplete ),

    .rtc_epoch_seconds      ( rtc_epoch_seconds ),
    .rtc_date_bcd           ( rtc_date_bcd ),
    .rtc_time_bcd           ( rtc_time_bcd ),
    .rtc_valid              ( rtc_valid ),
    
    .savestate_supported    ( savestate_supported ),
    .savestate_addr         ( savestate_addr ),
    .savestate_size         ( savestate_size ),
    .savestate_maxloadsize  ( savestate_maxloadsize ),
    .savestate_status       ( savestate_status ),

    .savestate_start        ( savestate_start ),
    .savestate_start_ack    ( savestate_start_ack ),
    .savestate_start_busy   ( savestate_start_busy ),
    .savestate_start_ok     ( savestate_start_ok ),
    .savestate_start_err    ( savestate_start_err ),

    .savestate_load         ( savestate_load ),
    .savestate_load_ack     ( savestate_load_ack ),
    .savestate_load_busy    ( savestate_load_busy ),
    .savestate_load_ok      ( savestate_load_ok ),
    .savestate_load_err     ( savestate_load_err ),

    .osnotify_inmenu        ( osnotify_inmenu ),
    
    .target_dataslot_read       ( target_dataslot_read ),
    .target_dataslot_write      ( target_dataslot_write ),
    .target_dataslot_getfile    ( target_dataslot_getfile ),
    .target_dataslot_openfile   ( target_dataslot_openfile ),
    
    .target_dataslot_ack        ( target_dataslot_ack ),
    .target_dataslot_done       ( target_dataslot_done ),
    .target_dataslot_err        ( target_dataslot_err ),

    .target_dataslot_id         ( target_dataslot_id ),
    .target_dataslot_slotoffset ( target_dataslot_slotoffset ),
    .target_dataslot_bridgeaddr ( target_dataslot_bridgeaddr ),
    .target_dataslot_length     ( target_dataslot_length ),

    .target_buffer_param_struct ( target_buffer_param_struct ),
    .target_buffer_resp_struct  ( target_buffer_resp_struct ),
    
    .datatable_addr         ( datatable_addr ),
    .datatable_wren         ( 1'b0 ),   // port A is read-only for us
    .datatable_data         ( 32'd0 ),
    .datatable_q            ( datatable_q )

);



////////////////////////////////////////////////////////////////////////////////////////



// video generation
// ~12,288,000 hz pixel clock
//
// P2a: Apple IIe machine core (14.318 MHz domain) + APF video adapter.
// The unmodified machine core (apple2.v, machine/ folder = byte-identical
// copy of Apple-II_MiSTer/rtl) generates native 1-bit video; apf_video
// converts it to the APF 400x512 @ 12.288 MHz bus (same grid as the P1
// test pattern). 64K main + 64K aux RAM are inferred block RAM. No
// slots/drives/HDD/NSC/ramcard in this bring-up build: the machine core's
// peripheral ports are tied off exactly as in the level-1 test harness.
//
assign video_rgb_clock = clk_core_14318;      // native Apple II pixel clock
assign video_rgb_clock_90 = clk_core_14318_90; // 90-degree phase copy (DDR)
// video_rgb/de/skip/vs/hs are driven by the apf_video adapter (below).

// ---- machine reset: host reset_n (74a domain) -> 14.318 domain, 2FF ----
reg [1:0] rst_sync;
always @(posedge clk_core_14318 or negedge reset_n) begin
    if (!reset_n) rst_sync <= 2'b00;
    else          rst_sync <= {rst_sync[0], 1'b1};
end

// PLL lock, synchronized into the 143.18 MHz domain: the machine must not
// leave reset until clk_core_14318 is valid (locked = 1).
reg [1:0] lock_sync;
always @(posedge clk_core_14318) begin
    lock_sync <= {lock_sync[0], pll_core_locked};
end
wire machine_reset_base = ~rst_sync[1] | ~lock_sync[1] | osk_cmd_reset;
// "Reboot on disk change" option: the cold-reboot FSM (reboot_ctl, below
// the mount logic) ORs its reset contribution in; it is async-reset by
// machine_reset_base ONLY, never by machine_reset, so a cold pulse can
// not re-trigger itself.
wire        cold_reset_m;
wire machine_reset = machine_reset_base | cold_reset_m;
wire osk_reset    = ~rst_sync[1] | ~lock_sync[1];   // host/POC only - the OSK must survive its own command reset (review #2)

// Power-on PLL release pulse (clk_74a domain): hold the PLL in reset for
// ~441 us after power-on (32767 x 13.47 ns), then release it to lock.
//
// DO NOT tie the PLL rst to ~reset_n: the framework polls Request-Status
// (0x0000) BEFORE sending Reset-Exit (0x0011), and status_boot_done =
// pll_locked. With rst = ~reset_n (which stays 0 until Reset-Exit) the PLL
// would be held in reset forever, status would stay "booting" forever, and
// the framework times out with "Error in Framework: RS: Host commands
// ignored". A host Reset (0x0010) still resets the machine via reset_n;
// the PLL keeps running (and locked) through host resets.
// (Un-reset counter: power-on value is bounded 0..32767, so the release
// is at most ~441 us after power-on in all cases.)
reg  [16:0] pll_por_cnt;
wire       pll_rst_pulse;
always @(posedge clk_74a) begin
    if (pll_por_cnt != 17'd32767)
        pll_por_cnt <= pll_por_cnt + 17'd1;
end
assign pll_rst_pulse = (pll_por_cnt < 17'd32767);

// ---- slow blink for the machine (FLASH_CLK, ~1.7 Hz) ----
reg [22:0] blink_div;
always @(posedge clk_core_14318 or posedge machine_reset) begin
    if (machine_reset) blink_div <= 23'b0;
    else               blink_div <= blink_div + 1'b1;
end

// ---- 64K main + 64K aux RAM (inferred M10K) ----
// ram_clear (reboot_ctl, "Reboot on disk change" option): sequential
// WRITE-SWEEP clear. Cyclone V M10Ks have no runtime content-clear pin
// (only output/address clear - expert review 2026-10-24, verified against
// the installed cyclonev_ram_block model), and Quartus 17.0.2 will not
// infer a single-port M10K whose write ADDRESS is conditional (if/else
// two-write form OR muxed address: Error 276003 + 276007 "uninferred due
// to asynchronous read logic" -> ~500K logic registers per bank -> Fitter
// 170011 / multi-hour TDS grind). The inference matrix
// (tools/ram_repro_matrix, 2026-10-24) isolated the poison precisely:
// muxed write DATA or write ENABLE is fine; only the conditional write
// ADDRESS breaks inference.
//
// So the RAM block below stays byte-identical to the proven M1 shape
// (plain single-port, per-bank enable, write-first bypass) and the sweep
// walks the BUS instead: ram_sweep_ctl drives we/addr/aux through a
// combinational overlay on the _f nets (one 65,536-address pass per
// bank = 131,072 cycles, ~0.92 ms at 143.18 MHz, data hardwired to 0).
// The machine (CPU + Disk II) is in cold reset for the whole sweep
// (reboot_ctl holds cold_reset until done + HOLD), so hijacking the RAM
// write port is safe: apple2 and disk_ii_woz are reset-gated. The
// initial block is the power-on state only (file zero-fill).
wire [15:0] m_addr;
wire [17:0] m_ram_addr;
wire [7:0]  m_ram_di;
wire        m_ram_aux;
wire        m_ram_we;
wire        ram_clear_m;
wire [15:0] m_ram_do;
wire [7:0]  mgr_ram_rdata;
wire        swp_done;
// W1 (2026-11-12): the RAM banks + sweep overlay + manager access moved
// into apple2e_ram_bank.v (logic moved byte-faithfully, including the
// inference-history comment above) so the savestate round-trip TB
// (verilog/tb/tb_savestate_roundtrip.sv) instantiates the SHIPPING glue,
// not a copy. The machine bus nets, swp_done (reboot_ctl .clr_done) and
// m_ram_do (machine .ram_do) are unchanged.
apple2e_ram_bank u_ram_bank (
    .clk          ( clk_core_14318 ),
    .m_ram_we     ( m_ram_we ),
    .m_ram_addr   ( m_ram_addr ),
    .m_ram_di     ( m_ram_di ),
    .m_ram_aux    ( m_ram_aux ),
    .m_ram_do     ( m_ram_do ),
    .sweep_start  ( ram_clear_m ),
    .sweep_done   ( swp_done ),
    .ss_ram_bank  ( ss_ram_bank ),
    .ss_ram_addr  ( ss_ram_addr ),
    .ss_ram_rd    ( ss_ram_rd ),
    .ss_ram_wr    ( ss_ram_wr ),
    .ss_ram_wdata ( ss_ram_wdata ),
    .mgr_ram_rdata( mgr_ram_rdata )
);

// ---- machine core (wiring mirrors the level-1 test harness) ----
wire        m_clk2m;
wire        m_pz, m_pzr, m_pzf;
wire        m_video, m_hbl, m_vbl;
wire        m_text_mode, m_hgr_mode, m_early_video, m_run_fill_ok;
wire        m_col_line, m_hgr80_mode, m_gr2, m_col80, m_dhires;
wire        m_read_key, m_spk;
wire [7:0]  m_K;
wire        m_akd;
wire [7:0]  m_io_sel, m_dev_sel;
wire        m_io_str, m_pdl, m_stb;
wire [3:0]  m_an;

// ---- NTSC color path (PLAN_NTSC_PORT_2026-10-24, N2) ----
// NTSC_EN=1 inserts the pinned donor video_pipeline between the machine and the
// OSK; NTSC_EN=0 restores the original monochrome path. The fallback is not a
// separate code path: mono_rgb below is the SAME expression apple2e_osk used to
// compute internally (video_in ? FFFFFF : 000000), and the OSK is now always
// instantiated with RGB_IN=1, so with NTSC_EN=0 the pixels reaching the overlay
// and APF are unchanged by construction. Verify that in simulation, do not
// assume it.
//
// The shipping build compiles the generated *_q17 modules (Quartus 17.0.2
// rejects the donor's 15 `N'(expr)` size casts with Error 10170). Those are
// proven cycle-exact against the pinned donor by verilog/verilate_ntsc_parity.sh
// over 3.8M cycles x all 4 presets x all 4 screen modes, 0 mismatches. The
// canonical donor files stay in machine/video/ as the reference only.
parameter NTSC_EN = 1'b1;

wire [23:0] ntsc_rgb;
wire        ntsc_hbl, ntsc_vbl, ntsc_hs, ntsc_vs;
wire        ntsc_ioctl_wait;   // must never assert (downloads are tied off)

// Fixed configuration per plan section 4 (owner decisions 2026-10-24),
// updated 2026-10-26 (0.2.6): the two user-facing knobs (SCREEN_MODE,
// comp_preset) are MERGED into the single "Colour Preset" option word
// (cfg_colour_word) - see its comment. Everything else is hardwired and
// must NOT be exposed:
//   use_composite=1 (always composite, no RGB-monitor mode)
//   NTSC_VERTICAL_COMB=1 (comb always on)
//   LO_RES_TEXT=1, comp_hue_adj=0, bright/sat/contrast offsets 0
//   COLOR_PALETTE=constant (dead: it only reaches vga_controller, which is
//   unobserved at use_composite=1 and must fold away in synthesis)
video_pipeline_q17 ntsc_pipe (
    .CLK_14M            (clk_core_14318),
    .VIDEO              (m_video),
    .HBL                (m_hbl),
    .VBL                (m_vbl),
    .COLOR_LINE         (m_col_line),
    .TEXT_MODE          (m_text_mode),
    .LO_RES_TEXT        (1'b1),
    .SCREEN_MODE        (display_mode_m),  // "Colour Preset" merged option (writeonly)
    .COLOR_PALETTE      (2'd0),
    .RUN_FILL_OK        (m_run_fill_ok),
    .NTSC_VERTICAL_COMB (1'b1),
    .EARLY_VIDEO        (m_early_video),
    .HGR_MODE           (m_hgr_mode),
    .HGR80_MODE         (m_hgr80_mode),
    .GR2                (m_gr2),
    .COL80              (m_col80),
    .DHIRES_MODE        (m_dhires),
    .ioctl_addr         (25'd0),
    .ioctl_data         (8'd0),
    .ioctl_index        (8'd0),
    .ioctl_download     (1'b0),
    .ioctl_wr           (1'b0),
    .ioctl_wait         (ntsc_ioctl_wait),
    // machine_reset now includes cold_reset_m (the disk-change cold reboot),
    // so the encoder/decoder is reset on EVERY disk change, not just at
    // power-on. Plan section 4a calls this the most important new interaction:
    // colour must re-acquire within the 2-frame bound after a disk swap.
    .reset              (machine_reset),
    .machine_ce         (1'b1),
    .use_composite      (1'b1),
    .comp_preset        (comp_preset_m),   // "Colour Preset" merged option (writeonly)
    .comp_hue_adj       (5'd0),
    .comp_bright_st     (2'd0),
    .comp_sat_st        (2'd0),
    .comp_contrast_st   (2'd0),
    .R                  (ntsc_rgb[23:16]),
    .G                  (ntsc_rgb[15:8]),
    .B                  (ntsc_rgb[7:0]),
    .HS                 (ntsc_hs),      // NOT driven onto APF: the adapter
    .VS                 (ntsc_vs),      // regenerates its own 1-clock pulses
    .HBL_O              (ntsc_hbl),
    .VBL_O              (ntsc_vbl)
);

// ---- VBL/HBL alignment for the APF adapter (measured, not assumed) ----
// apf_stream_video.v:81 generates its frame pulse as
//     vs_pulse = (vbl_r & ~vbl) & hbl
// so VBL's FALLING edge must be seen while HBL is high. The donor pipeline
// breaks that contract because it delays the two flags by DIFFERENT amounts:
//     HBL_O = hb_c_s   (hb_c_out piped through the variable hshift_idx tap)
//     VBL_O = vb_c_out (not piped)
// Measured in verilog/tb/tb_ntsc_parity.sv over 16 frames:
//     raw machine VBL falls = 15, of which HBL high = 15   (contract holds)
//     pipeline  VBL_O falls = 15, of which HBL_O high =  0 (contract broken)
// Raw VBL falls at the line start, so sampling HBL hshift_idx cycles earlier
// lands in the PREVIOUS line's active video - hence 0/15, hence video_vs never
// pulses and the boot harness counts frames=0.
//
// Fix in Pocket glue (the donor files are byte-pinned, so they must not change):
// delay VBL_O by a fixed VBL_ALIGN so its falling edge lands inside the same
// line's HBL_O window. Safe for any hshift_idx <= VBL_ALIGN because machine HBL
// is high for 352 clocks from the line start (132 pre-sync + 220 post-sync,
// per composite_decoder.sv:118-119), and hshift_idx is bounded by
// HSHIFT_COMP + HSHIFT_SMOOTH = 21 (video_pipeline.sv:271-272). A 32-clock
// shift is far inside the 54-line vertical blanking interval, so frame
// boundaries move by a negligible amount.
localparam VBL_ALIGN = 32;
reg [VBL_ALIGN:0] vbl_align_pipe;
always @(posedge clk_core_14318) begin
    if (machine_reset) vbl_align_pipe <= {(VBL_ALIGN+1){1'b1}};
    else               vbl_align_pipe <= {vbl_align_pipe[VBL_ALIGN-1:0], ntsc_vbl};
end
wire ntsc_vbl_aligned = vbl_align_pipe[VBL_ALIGN];

// ---- HBL window alignment for decoded content (2026-11-25, edge probe) ----
// Measured with verilog/edge_probe (PLAN_VIDEO_40COL_ENCODER_EDGE): the
// donor hshift_idx tap (HSHIFT_COMP-8, video_pipeline_q17.sv:284) is MiSTer
// vga_controller calibration; with the Pocket adapter's level-window DE
// (!hbl && !vbl) the decoded picture lands 6 samples RIGHT of the DE window
// in every mode and preset: 6-sample black strip left, right edge cropped.
// Fix in Pocket glue only (donor/q17 stay byte-pinned): delay the pipeline
// HBL by HBL_ALIGN so the window starts where the decoded content starts.
// Same pattern as VBL_ALIGN above. Post-fix expectation: marker windows at
// DE samples 0/266/280/546 (40-col), 0/364/532 (HGR); one contiguous
// 560-sample DE run; HS/VS structure unchanged (6 ticks later).
//
// Exemption keyed on EARLY_VIDEO, not HGR80_MODE (round 3, 2026-11-26).
// Round 2 bypassed the delay for m_hgr80_mode only, and hardware confirmed
// that improved the DHGR quirk state - but 16-colour DHGR
// (HIRES + DHIRES + COL80 ON) reads HGR80_MODE=0 / COL80=1 (measured,
// verilog/edge_probe/run_dhgr16.out), so it kept the +6 and stayed shifted
// left. The donor assigns the early/720 grid to EARLY_VIDEO =
// COL80 | (HIRES_MODE & DHIRES_MODE & ~TEXT_MODE) (machine/apple2.v:451), which covers
// DHGR-16, the quirk state, and 80-col text. (The ~TEXT_MODE gate, 2026-12-03: a guest that
// leaves HIRES + DHIRES set while in 40-col text - e.g. the NCST demo - must not arm the early
// grid, or the window skips this delay and the text shifts right.) Using it here also gives the
// donor's exported EARLY_VIDEO flag a Pocket consumer: on MiSTer its only
// user is vga_controller ("shifts its window 7 samples left when set"),
// which is dead code at use_composite=1.
// TEXT80 is also EARLY_VIDEO=1 and returns to its round-1 window, which
// hardware round 1 confirmed good.
// Caveat: the sim DHGR-16 fixture did not reproduce the 7-tick interleaved
// fetch (serializer ran plain-HGR 14-tick pitch), so DHGR-16's exact
// residual offset is NOT sim-measured - hardware A/B decides this mode.
// Mode switches take effect within a line; a one-line transient during a
// soft-switch change is acceptable (any mode change repaints anyway).
localparam HBL_ALIGN = 6;
reg [HBL_ALIGN-1:0] hbl_align_pipe;
always @(posedge clk_core_14318) begin
    if (machine_reset) hbl_align_pipe <= {HBL_ALIGN{1'b1}};
    else               hbl_align_pipe <= {hbl_align_pipe[HBL_ALIGN-2:0], ntsc_hbl};
end
wire ntsc_hbl_aligned = m_early_video ? ntsc_hbl : hbl_align_pipe[HBL_ALIGN-1];

// ---- selected video: RGB and its OWN blanking always travel together ----
// Plan section 4: do not combine delayed decoded RGB with raw machine blanking.
wire [23:0] mono_rgb = m_video ? 24'hFFFFFF : 24'h000000;
wire [23:0] sel_rgb  = NTSC_EN ? ntsc_rgb : mono_rgb;
wire        sel_hbl  = NTSC_EN ? ntsc_hbl_aligned : m_hbl;
wire        sel_vbl  = NTSC_EN ? ntsc_vbl_aligned : m_vbl;

// ---- OSK (buttons -> keystrokes; overlay over the native video) ----
wire        osk_video;
wire [23:0] osk_rgb24;
wire        osk_cmd_reset;
wire        osk_open_apple, osk_closed_apple;
// Merged 2026-10-25: main's joystick/J11 work adds osk_visible (overlay
// visibility + paddle gating); the NTSC work adds RGB_IN so the OSK composites
// over decoded colour instead of expanding 1-bit video internally. Both wanted.
wire        osk_visible;
apple2e_osk #(.RGB_IN(1'b1)) osk (
    .clk(clk_core_14318),
    .reset(osk_reset),
    .cont1_key(cont1_key),
    // Docked USB HID keyboard (PLAN_USB_KEYBOARD_2026-11-02): type-4 reports
    // arrive on the Player-3 pad slot; apple2e_osk syncs + converts to PS/2.
    .cont3_key(cont3_key),
    .cont3_joy(cont3_joy),
    .cont3_trig(cont3_trig),
    .video_in(m_video),
    .hblank(sel_hbl),
    .vblank(sel_vbl),
    .rgb_in(sel_rgb),
    .video_out(osk_video),
    .video_rgb24(osk_rgb24),
    .K(m_K),
    .reads(m_read_key),
    .akd(m_akd),
    .open_apple(osk_open_apple),
    .closed_apple(osk_closed_apple),
    .command_reset(osk_cmd_reset),
    .osk_visible(osk_visible),
    .joy_key_code(j2k_key_code),
    .joy_key_press(j2k_key_press),
    .a2o_valid(a2o_valid_m),
    .a2o_page_count(a2o_pages_m),
    .a2o_byte_busy(a2o_byte_busy),
    .a2o_pub_toggle(a2o_pub_toggle),
    .a2o_pg_start(a2o_pg_start),
    .a2o_pg_idx_r(a2o_pg_idx_r),
    .a2o_byte_q(a2o_byte_q),
    .a2o_byte_addr(a2o_byte_addr),
    .a2o_page_idx(a2o_page_idx)
);

// ---- Joystick/paddle input (2026-10-25, PLAN_JOYSTICK_INPUT; J10) ----
// The byte-pinned donor joystick_input (NOTICE.md) runs in the machine
// domain on a gated slice of clk_core_14318 (143.18 MHz).
// J10 (2026-10-25): the "Joystick" mode option is REMOVED (disk-regression
// isolation, J7/J9) - the mode is hardwired to Absolute: the analog stick
// snaps combinationally (the gate is irrelevant in Absolute and sits at
// 100%) and d-pad/face inputs snap to the axis extremes.
//   * while the OSK is visible the gate closes: the state FREEZES (not
//     zeroed) and the face buttons belong to the OSK.
// face-X (joy[6]) overrides both paddles to centre (joy_an 0x0000 =
// signed 0 = the 2800-tick one-shot centre) - calibration-style games.
wire [31:0] cont1_key_m;
synch_3 #(.WIDTH(32)) s_joy_key (
    .i(cont1_key), .o(cont1_key_m), .clk(clk_core_14318)
);
// Step 0 stick-liveness probe (BRIEF_JOY_RELATIVE_MODE): sync the analog-stick
// word into the machine domain. cont1_joy layout: [7:0]=lstick_x [15:8]=lstick_y
// [23:16]=rstick_x [31:24]=rstick_y. The 3-FF sync of a multi-bit bus is
// formally skew-unsafe, but a mixed sample is one frame of paddle jitter in the
// worst case and both stick bytes update together on the pad side (brief §3).
wire [31:0] cont1_joy_m;
synch_3 #(.WIDTH(32)) s_joy_analog (
    .i(cont1_joy), .o(cont1_joy_m), .clk(clk_core_14318)
);
// Probe "stick ever moved" OR-tree: latches 1 the first time the left stick
// (x or y) leaves centre; stays 1 (no clear) for the rest of the session.
reg joy_ever_m = 1'b0;
always @(posedge clk_core_14318)
    if (cont1_joy_m[15:0] != 16'd0) joy_ever_m <= 1'b1;
wire        joy_enable = ~osk_visible;
wire        joy_clk    = clk_core_14318 & joy_enable;   // Absolute: full clock, OSK-gated
// APF d-pad/face bits -> donor digital convention
// ([0]=right [1]=left [2]=up [3]=down; [4]=A [5]=B [6]=X [7]=Y)
wire [15:0] joy_dig = {8'b0,
                       cont1_key_m[7],   // face Y  -> PB2 (bit 7)
                       cont1_key_m[6],   // face X  -> centre (bit 6)
                       cont1_key_m[5],   // face B  -> PB1 (bit 5)
                       cont1_key_m[4],   // face A  -> PB0 (bit 4)
                       cont1_key_m[1],   // dpad_down -> [3]
                       cont1_key_m[0],   // dpad_up   -> [2]
                       cont1_key_m[2],   // dpad_left -> [1]
                       cont1_key_m[3]};  // dpad_right -> [0]
wire [15:0] joy_an;
wire [7:0]  joy;
// RELATIVE_UPDATE_CYCLES: the period between relative-mode accumulator steps.
// UNITS CORRECTED 2026-11-30: this clock is the 14.318 MHz MACHINE clock, so
// 143182 cycles = 10.0 ms and 71591 = 5.0 ms - the original note below called
// them 1 ms / 0.5 ms, which is 10x high (1 ms would be 14318 cycles).  The
// NUMBER shipped is unchanged (the donor default 143182 = the proven 10 ms
// cadence); only the label was wrong.  It matters here because the step
// thresholds in PLAN_JOYSTICK_RELATIVE_MODES_2026-11-30.md (Ramp at steps
// 20 / 50) are counted in THESE ticks: at 10 ms/step, 1-20 = 0.2 s, 21-50 =
// 0.2-0.5 s, 51+ = beyond 0.5 s.  Tuning against the mislabelled ms would
// shift the feel by a decade.
// 143182 is the donor default. 71591 (5 ms, 2x faster) felt "floaty" on
// hardware (the paddle overshoots before you release, reading as inertia), so
// keep the donor 10 ms period - half the step rate, snappier stop.
// Re-tune upward (fewer ms) if it's now too sluggish.
// BRIEF_JOYSTICK_ABSOLUTE_OFFCENTER (2026-11-09): the Pocket pad reports the
// analog axes UNSIGNED, centred on 0x80; the byte-pinned joystick_input port
// expects SIGNED, centred on 0. Flip the MSB of each left-stick axis byte so
// rest (0x80) maps to 0 (centre). GUARD: an all-zero cont1_joy means a
// digital-only pad / no analog data and must stay CENTRE (0) - without the
// guard, 0x00 ^ 0x80 = 0x80 = -128 = pegged, which would break every digital
// pad. (Pattern: openfpga-PCXT core_top.sv:1088-1092.) Only the left stick is
// fed to the module; the right-stick bytes [31:16] pass through unchanged.
// (Assuming the 0x80 rest value per the owner's go-ahead to test this build; the
// brief's Step-1 hardware measurement is still the confirmation path.)
wire [31:0] cont1_joy_c = (cont1_joy_m == 32'd0) ? 32'd0
                    : {cont1_joy_m[31:16],
                       cont1_joy_m[15:8] ^ 8'h80,
                       cont1_joy_m[7:0]  ^ 8'h80};
// Paddle X Center: 3-bit X-axis rest trim, synced into the machine domain
// (the config word + synch_3 are declared below; this wire is forward-referenced
// by the u_joy instantiation).
wire [2:0] joy_xcenter_m;
// Swap paddle X/Y, machine domain (declared here, driven by s_joy_swap below - the
// same forward-reference style joy_xcenter_m uses).
wire       joy_swap_m;
// Joystick Mode (steps 2-4 of PLAN_JOYSTICK_RELATIVE_MODES_2026-11-30.md): the
// WHOLE 3-bit menu value, synced as one word by s_joy_mode below. The previous
// sync carried only bit 0, which silently aliased mode 2 (Fast) and mode 4
// (Spring) back to Absolute, because both have bit0 = 0.
wire [2:0] joy_mode_m;
// Mouse-mode delta outputs (PLAN_MOUSE step 4): one clk-wide pulse + signed
// per-tick deltas from the joy handler in MODE_MOUSE; consumed by the
// apple_mouse_in converter in the machine-domain mouse block below.
wire        joy_mouse_tick;
wire signed [8:0] joy_mouse_dx, joy_mouse_dy;
// The handler is the Pocket-local derivative; the byte-pinned donor
// (joystick_input.sv) is deliberately NOT instantiated here - it stays in the
// tree as the tb_joystick_input / tb_joy_modes oracle. One handler only, per
// the plan's constraint.
joystick_input_ext #(.RELATIVE_UPDATE_CYCLES(143182)) u_joy (
    .clk(joy_clk),
    .reset(machine_reset),
    .joystick_digital(joy_dig),
    // BRIEF_JOY_RELATIVE_MODE: feed the live left-stick bytes (donor convention
    // analog[15:8]=X, analog[7:0]=Y; cont1_joy [7:0]=X [15:8]=Y) and the
    // Relative-mode enable. NOTE: in Absolute the analog stick IS the primary
    // paddle source (the D-pad only OVERRIDES it); the old "inert by default"
    // comment was false and is why the off-centre bug survived review.
    .joystick_analog({cont1_joy_c[7:0], cont1_joy_c[15:8]}),
    .paddle(8'h0),
    .swap_axes(1'b0),
    .paddle_as_x(1'b0),
    .paddle_as_y(1'b0),
    .x_center(joy_xcenter_m),
    // 0=Absolute 1=Relative 2=Relative Fast 3=Relative Ramp 4=Relative Spring
    // (5+ reserved: the derivative decodes them as plain Relative so a stray
    // write is never undefined). See joystick_input_ext.sv for the response.
// Spring (step 4) now exists, so the list offers 0..4. The 3-bit sync was already
// wide enough: adding a mode value needs NO plumbing change here - which is the
// payoff of transferring a coherent word instead of per-bit chains. Values 5..7
// stay undefined by the handler (decoded as plain Relative).
    .mode(joy_mode_m),
    .joy_an(joy_an),
    .joy(joy),
    .mouse_tick(joy_mouse_tick),
    .mouse_dx(joy_mouse_dx),
    .mouse_dy(joy_mouse_dy)
);
// centre override + the one-shot interval timer (donor P1 block)
// 2026-12-03 (Space Quest 2 report): while the OSK is visible (joy_enable=0)
// the machine's PDL/direction must read CENTRE, not the frozen state - with
// the old freeze behaviour a held d-pad kept steering the game while typing
// (the d-pad reaches the machine ONLY through this PDL path; the discrete
// fire bits are already joy_enable-masked in the GAMEPORT list below).
// The OSK itself consumes the live pad directly (cont1_key), so typing is
// unaffected.
wire [15:0] joy_an_eff = (!joy_enable || joy[6]) ? 16'h0000 : joy_an;
// ---- Y-axis PDL polarity fix (2026-10-25, found in hardware: "down goes up") ----
// Real Apple II 555 PDL time convention: left/up = SHORT duration, right/down
// = LONG duration. The donor joy_an Y (up=+127 / down=-127 in absolute mode)
// is correct for X but inverted for Y (up -> 5594 ticks, down -> 6). The
// donor module is byte-pinned, so flip it here in the glue: two's-complement
// negation of the Y byte, with the relative-mode saturation extreme 0x80
// (-128, held-down) remapped to +127 (its negation wraps to itself in
// 8-bit two's complement and would stay "short" = wrong direction).
// Centre 0x00 and the face-X centre override (0x0000) are invariant.
wire [7:0] joy_y_pdl = (joy_an_eff[7:0] == 8'h80) ? 8'h7F :
                       (~joy_an_eff[7:0] + 8'h01);
wire [15:0] joy_an_pdl = {joy_an_eff[15:8], joy_y_pdl};
// ---- Swap paddle X/Y (step 1): TRANSPOSE, not rotation ----
// Exchange the two final paddle bytes immediately before pdl_timer, i.e. AFTER the
// centre override and the Y polarity/end-stop fix, so the calibrated value travels
// with its physical axis (swap changes routing, not stored position).  joy_an_pdl
// [15:8] is the PDL0 one-shot input and [7:0] is PDL1 (pdl_timer cx/cy, merged at
// the apple2 instance GAMEPORT below), so transposing the halves transposes the
// guest channels.  joy_an_pdl stays PRE-swap: pdl_timer is its only consumer
// (checked 2026-11-30) and tb_pocket_boot's PDLPROBE taps it, so that probe keeps
// its meaning.  The donor joystick_input .swap_axes pin stays tied 1'b0 above - it
// rearranges analog data and Y sign handling but does not transpose the handheld
// d-pad.  With joy_swap_m = 0 this mux is byte-identical to the previous routing.
wire [15:0] joy_an_route = joy_swap_m ? {joy_an_pdl[7:0], joy_an_pdl[15:8]} : joy_an_pdl;
wire        joyx, joyy;
pdl_timer u_pdl (
    .clk(clk_core_14318),
    .tick(m_clk2m),
    .pdl_strobe(m_pdl),
    .joy_an(joy_an_route),
    .joyx(joyx),
    .joyy(joyy)
);

// ---- joy2key (2026-10-26, PLAN_JOY2KEY_2026-10-26.md) ----
// Gamepad -> Apple II keystrokes via the byte-pinned donor joy_to_key
// (machine/osk/joy_to_key.v; the JOY_TO_KEY macro is defined in the QSF and
// the Verilator build, so the joy-injection path in the pinned keyboard.v is
// active - without it the feature would look wired and do nothing).
//
// Two writeonly list options (interact.json ids 5/6), both default Off (0):
//   DPad Keys (0x01F00008): 0=Off 1=Cursor keys 2=IJKL 3=IJMK 4=A/Z/left/right
//   Fire Keys (0x01F0000C): 0=Off 1=U/O 2=Space/Return (each with a
//     Select-hold layer: U/O->Space/Return, Space/Return->Y/N)
// Off is deliberately the default and doubles as the enable: the D-pad
// already drives the paddles (J10), so enabling a preset makes the same
// control do both jobs at once ("double duty" - the option help says to
// enable these only for software that ignores the joystick). Off also makes
// the illegal state (enabled, no map) unrepresentable.
// Values cross bridge->machine with the standard synch_3 (same reasoning as
// the video options: a transient mixed code is at worst one key press while
// the user is actively changing the option).
reg  [31:0] cfg_j2k_dir_word = 32'd0;
reg  [31:0] cfg_j2k_btn_word = 32'd0;
reg  [31:0] cfg_hdd_word     = 32'd0;   // "HDD" combined (0x01F00010): media + write-protect
reg  [31:0] cfg_joy_mode_word = 32'd0;  // "Joystick Mode" (0x01F00014)
reg  [31:0] cfg_joy_xcenter_word = 32'd0;  // "Paddle X Center" (0x01F0001C)
// ---- Swap paddle X/Y (PLAN_JOYSTICK_RELATIVE_MODES_2026-11-30.md, step 1) ----
// "Swap paddle X/Y" check (interact.json id 17) @0x01F00038 - a FRESH write-only
// address.  Allocation survey on this base (main @ e0da984): the RTL latches
// 0x01F00000,04,08,0C,10,14,1C,20,24,28,2C,30; 0x01F00018 is the retired HD Write
// Protect (dead) and 0x01F00024 is the retired "Floppy Sound" row (id 12) whose
// latch IS still live, so neither may be reused.  The in-flight phasor branch takes
// 0x01F00034 / id 16 ("Slot 4 Card"), so this uses the next free slot.  write-only
// (no read-back arm - the 01F00xxx wildcard stays in its proven form).  Default 0 =
// transposition OFF = the current shipping routing.
reg  [31:0] cfg_joy_swap_word = 32'd0;
reg  [31:0] cfg_mouse_word = 32'd0;   // "Mouse Slot" (0x01F00040): 0=Off 1=slot4 2=slot5
// ---- Sound Mix preset (0.4.9, 2026-12-01) ----
// "Sound Mix" list (interact.json id 18) @0x01F0003C - a FRESH write-only
// slot (map: 30=retired HDV check, 34=phasor-branch reservation, 38 joy
// swap, 3C free). ONE 8-value preset replaces the four per-source sound
// options (retired: slider 0x01F00020 MB / 0x01F00028 floppy vol / 0x01F0002C
// beeper vol, checks 0x01F00024 floppy on-off [id 12] / 0x01F00030 HDV [id 15];
// slider 0=off subsumed the id-12 check). The 3-bit value decodes below into
// the four knobs the audio CDCs already consume, so every per-source ladder
// is UNCHANGED:
//   value  name              MB   Flp  Bee  HDD
//   0      Default            3    3    2    1
//   1      Louder Beeper      3    3    3    1
//   2      Beeper only        0    0    3    0
//   3      Quieter Floppy     3    1    2    1
//   4      No Floppy Sound    3    0    2    0
//   5      No HDD sound       3    3    2    0
//   6      No Mockingboard    0    3    2    1
//   7      Mute               0    0    0    0
// MB 0 = card OFF ($C4x0 empty-slot 0x00, no IRQ/NMI, mixer term gated);
// MB 1/2/3 = x24/x32/x48 (gains in speaker_i2s). Flp 0 = off via the enable
// gate (donor state resets -> zero-idle rule); 1/2/3 = x2/x4/x8. Bee 0=off,
// 1=1/4x, 2=1/2x, 3=1x (0.3.6 baseline). HDD 1 = HDV seek voice on.
reg  [31:0] cfg_sndmix_word = 32'd0;   // default 0 = "Default" preset
// Per-source knob words - NOW DRIVEN BY THE PRESET DECODE (the old bridge
// arms 0x01F00020/24/28/2C/30 are gone; nothing external writes them).
// Reset values keep pre-boot audio sane; the decode overwrites them on
// the first clk_74a edge. Ladders as before (see the CDC comments below).
reg  [31:0] cfg_mb_word      = 32'd0;  // [1:0] MB volume: 0 off, 1 x24, 2 x32, 3 x48
reg  [31:0] cfg_fs_word      = 32'd1;  // [0] floppy sound on/off
reg  [31:0] cfg_hdv_snd_word = 32'd0;  // [0] HDV seek sound on/off
reg  [31:0] cfg_fsgain_word  = 32'd1;  // [1:0] floppy gain: 0 off, 1 2x, 2 4x, 3 8x
reg  [31:0] cfg_spkgain_word = 32'd1;  // [1:0] beeper gain: 0 off, 1 1/4x, 2 1/2x, 3 1x
// Sound Mix decode (74a domain) - table above; constants per preset, so
// the synch_3 CDCs on the knob latches see a stable change once per edit.
wire [2:0] sm_val = cfg_sndmix_word[2:0];
wire [1:0] sm_mb  = (sm_val == 3'd2 || sm_val == 3'd6 || sm_val == 3'd7) ? 2'd0 : 2'd3;
wire [1:0] sm_flp = (sm_val == 3'd2 || sm_val == 3'd4 || sm_val == 3'd7) ? 2'd0
           : (sm_val == 3'd3) ? 2'd1 : 2'd3;
wire [1:0] sm_bee = (sm_val == 3'd1 || sm_val == 3'd2) ? 2'd3
           : (sm_val == 3'd7) ? 2'd0 : 2'd2;
wire        sm_hdd = (sm_val == 3'd0 || sm_val == 3'd1 || sm_val == 3'd3
                      || sm_val == 3'd6);
// Combined "HDD" option (0x01F00010, 0.3.5): merges "Boot Media" (0/1/2) and
// the retired "HD Write Protect" (0x01F00018) into one 5-value word - "Floppy"
// takes the HD off the bus, so write-protect is moot there:
//   0=Both,read-only (default) 1=Both,write 2=Floppy(no HD)
//   3=HDD,read-only 4=HDD,write
// Default 0 = the safe state (Both + read-only). Write-only (host writes at
// boot, never reads back) - the 01F00xxx read-back wildcard stays in its
// proven form (2026-10-25 disk-bisect: read-back mux arms broke disk loading).
always @(posedge clk_74a) begin
    if (bridge_wr && bridge_addr == 32'h01F00008)
        cfg_j2k_dir_word <= bridge_wr_data;
    if (bridge_wr && bridge_addr == 32'h01F0000C)
        cfg_j2k_btn_word <= bridge_wr_data;
    // Combined HDD (media + write-protect), value 0..4 (see above).
    if (bridge_wr && bridge_addr == 32'h01F00010)
        cfg_hdd_word <= bridge_wr_data;
    // Joystick Mode (BRIEF_JOY_RELATIVE_MODE): 0=Absolute (default) 1=Relative.
    // write-only (same safe pattern as cfg_hdd_word - the 01F00xxx read-back
    // wildcard stays in its proven form; a new bridge_rd arm broke disk loading
    // on silicon in the 2026-10-25 bisect).
    if (bridge_wr && bridge_addr == 32'h01F00014)
        cfg_joy_mode_word <= bridge_wr_data;
    // Paddle X Center (MiSTer donor parity): 3-bit X-axis rest trim, values 0..7
    // -> offsets 0/-16/-32/-48/-64/-72/+32/+48 (see joystick_input.sv). write-only
    // (same safe pattern - no read-back arm; the 01F00xxx wildcard stays proven).
    if (bridge_wr && bridge_addr == 32'h01F0001C)
        cfg_joy_xcenter_word <= bridge_wr_data;
    // Sound Mix preset (0.4.9): the single 8-value option (id 18) drives
    // all four audio knobs via the sm_* decode (table in the declaration
    // comments). write-only (same safe pattern as every 01F00xxx row - no
    // read-back arm). The retired 0x01F00020/24/28/2C/30 slots now fall
    // through to the wildcard (absorbed).
    if (bridge_wr && bridge_addr == 32'h01F0003C)
        cfg_sndmix_word <= bridge_wr_data;
    // Swap paddle X/Y (step 1 of PLAN_JOYSTICK_RELATIVE_MODES_2026-11-30.md).
    // write-only (same safe pattern as every 01F00xxx row above).
    if (bridge_wr && bridge_addr == 32'h01F00038)
        cfg_joy_swap_word <= bridge_wr_data;
    // Mouse Slot (PLAN_MOUSE_2026-12-05): 0=Off (default) 1=slot 4 (bit 4,
    // displaces the Mockingboard) 2=slot 5 (bit 5). write-only (same safe
    // pattern as every 01F00xxx row above - no read-back arm).
    if (bridge_wr && bridge_addr == 32'h01F00040)
        cfg_mouse_word <= bridge_wr_data;
    // Sound Mix -> per-source knob latches: flushed every clk_74a cycle
    // from the decode (replaces the five retired bridge arms above).
    cfg_mb_word      <= {30'd0, sm_mb};
    cfg_fs_word      <= {31'd0, sm_flp != 2'd0};
    cfg_fsgain_word  <= {30'd0, sm_flp};
    cfg_spkgain_word <= {30'd0, sm_bee};
    cfg_hdv_snd_word <= {31'd0, sm_hdd};
end
// ---- Combined HDD decode (74a domain) ----
// media (2 bits, feeds the existing media_m sync): 0/1->00, 2->01, 3/4->10,
// so the pre-existing hd_off_m/eject consumers see 00=Both 01=Floppy 10=HDD.
// protect (1 bit, 1=protected): writable for value 1 (Both) or 4 (HDD).
wire [2:0] hdd_val       = cfg_hdd_word[2:0];
wire [1:0] hdd_media_dec = (hdd_val == 3'd2) ? 2'b01
                         : (hdd_val == 3'd3 || hdd_val == 3'd4) ? 2'b10
                         : 2'b00;
wire       hdd_protect   = ~((hdd_val == 3'd1) | (hdd_val == 3'd4));

// Joystick Mode (BRIEF_JOY_RELATIVE_MODE + PLAN_JOYSTICK_RELATIVE_MODES): the
// whole 3-bit menu value, synced from the 74a-domain cfg_joy_mode_word into the
// machine domain (the handler runs on clk_core_14318).
// WIDTH(3), not bit 0 alone and not three independent chains: the mode is one
// small integer, so a partial sample decodes as a DIFFERENT mode. Bit0-only
// aliased Fast (2) and Spring (4) to Absolute; per-bit chains can present a
// transient 0 or 5-7 mid-transition. One chain samples every bit on the same
// clock edge, so the handler only ever sees whole, legal values and can never
// show a transient Absolute between two Relative variants (plan step 3).
// Unconfigured = 0 = Absolute, exactly as before.
synch_3 #(.WIDTH(3)) s_joy_mode (
    .i(cfg_joy_mode_word[2:0]), .o(joy_mode_m), .clk(clk_core_14318)
);

// Paddle X Center (MiSTer donor parity): 3-bit X-axis rest trim, synced into the
// machine domain (joystick_input runs on clk_core_14318). Multi-bit sync (WIDTH 3)
// so all 3 bits change together (no skew). Values 0..7 -> offsets
// 0/-16/-32/-48/-64/-72/+32/+48 (donor joystick_input.sv).
synch_3 #(.WIDTH(3)) s_joy_xcenter (
    .i(cfg_joy_xcenter_word[2:0]), .o(joy_xcenter_m), .clk(clk_core_14318)
);

// Swap paddle X/Y: one bit -> plain 3-FF sync (no multi-bit skew concern), the same
// pattern as s_joy_mode above.  The bit only selects between two whole paddle byte
// pairs, so a mid-update sample costs at most one frame of un-swapped paddles.
synch_3 #(.WIDTH(1)) s_joy_swap (
    .i(cfg_joy_swap_word[0]), .o(joy_swap_m), .clk(clk_core_14318)
);

// ---- .a2k profile slot (2026-10-27, joy2key Phase 2) ----
// data.json id 3: parameters 4 = bit2 (nonvolatile filename cloned from
// slot 0 - the disk slot - with this slot's extension). Slot 0 has a FIXED
// filename "disk", so at boot the host loads disk.woz and looks for
// disk.a2k; if the user re-picks the disk by name through the interact
// browser (slot 0 is user-reloadable), the clone follows the picked base
// name (JungleHunt.woz -> JungleHunt.a2k). bit1 (core-specific) is CLEARED,
// so the file lives in the platform-common Assets folder next to the disk.
// APF DMAs the 16-byte file to 0x01F10000 on mount - OUTSIDE the
// 0x01F0xxxx read wildcard. required false: a missing file is silently
// skipped (no writes, datatable size 0) and the presets stay in force.
// The slot is a plain volatile read: never written back (not nonvolatile),
// so no read-only bit is needed.
//
// Presence comes from the APF datatable, not from the writes: 2 words per
// slot in data.json DECLARATION order (word 2k = id, 2k+1 = size in bytes;
// layout verified against PCXT's disk_tds.c). The mf_datatable port-A read
// is registered (1-cycle latency), so the poller samples q one cycle after
// each address. The scan must cover EVERY slot data.json declares:
// it wraps at a2k_k == 3'd4 because data.json declares FIVE slots
// (declaration order: woz id1, dsk id5, hdv id2, a2k id3, a2o id4)
// and the id-match latches only fire for entries actually scanned.
// Stopping the scan at entry 3 left the a2o entry (declaration index
// 4) unread, so a2o_size_q never latched and the loader stayed
// disabled on hardware (regression found 2026-11-30).
// tools/python/check_datatable_scan.py fails if data.json ever declares
// more slots than the scan covers.
//
// A present file (size exactly 16) REPLACES the whole 16-byte table,
// overriding the preset options (donor whole-byte semantics). The map has
// no reset: like the donor's ioctl-loaded table it survives a machine
// reset; presence drops (and the presets return) when the host clears the
// size - e.g. remounting a disk that has no profile.

// Byte capture (clk_74a), alongside the cfg latches.
reg [7:0] a2k_map [0:15];
// The host DMAs the slot with 32-bit LITTLE-ENDIAN word writes: file byte i
// sits in word[i/4] at data[8*(i%4)+7 : 8*(i%4)]. All four bytes of every
// word must be latched - a low-byte-only capture silently drops bytes
// 1-3/5-7/9-11/13-15 (hardware bug 2026-10-27: only the right-dpad byte
// of the IJKL profile survived, so only DPad-right typed a key).
wire [4:0] a2k_wi = {1'b0, bridge_addr[3:0]};   // 0, 4, 8 or 12 for word writes
always @(posedge clk_74a) begin
    if (bridge_wr && bridge_addr[31:4] == 28'h01F1000) begin  // 0x01F10000..0C
        // Host DMA words are BIG-ENDIAN: the first file byte arrives in
        // [31:24] (bridge_endian_little = 0; same convention as the WOZ/HDD
        // file DMA that sdram_sector_fetch and hdv_bridge unpack). The
        // original little-endian unpack here stored every 4-byte group
        // byte-reversed on the real device (found 2026-11-22 via a label-test
        // .a2k profile: every press hit a byte-reversed slot; the sim masked
        // it because the TB host model wrote LE words matching the unpack).
        a2k_map[a2k_wi + 5'd0] <= bridge_wr_data[31:24];
        a2k_map[a2k_wi + 5'd1] <= bridge_wr_data[23:16];
        a2k_map[a2k_wi + 5'd2] <= bridge_wr_data[15:8];
        a2k_map[a2k_wi + 5'd3] <= bridge_wr_data[7:0];
    end
end

// Datatable poller (clk_74a): the first driver of the port-A wires of
// core_bridge_cmd (they were undriven before).
reg  [13:0] a2k_timer = 14'd0;
reg  [2:0]  a2k_ps = 3'd0;        // 0 idle, 1 id word valid, 2 size word valid
reg  [2:0]  a2k_k = 3'd0;      // slot entry index (entries 0..3)
reg  [31:0] a2k_id_q = 32'd0;
reg  [31:0] a2k_size_q = 32'd0;
reg  [31:0] hdv_size_q = 32'd0;  // HDV slot (id 2) size; 0 = not mounted
reg  [31:0] a2o_size_q = 32'd0;  // .a2o slot (id 4) size; 0 = absent
reg  [9:0]  datatable_addr_r = 10'd0;
always @(posedge clk_74a) begin
    if (a2k_timer == 14'h3FFF) begin
        a2k_timer <= 14'd0;
        if (a2k_ps == 3'd0) begin
            datatable_addr_r <= 10'd0;    // word 0 = entry 0 id
            a2k_k            <= 3'd0;    // restart from the first entry
            a2k_ps           <= 3'd1;
        end else if (a2k_ps == 3'd1) begin
            a2k_id_q           <= datatable_q[15:0];
            datatable_addr_r   <= {6'd0, {a2k_k, 1'b0} + 4'd1};   // entry k size word = 2k+1
            a2k_ps             <= 3'd2;
        end else begin
            if (a2k_id_q == 16'd3)
                a2k_size_q <= datatable_q;
            // HDV (deferload slot, id 2): the datatable carries its size
            // even though it is not loaded into SDRAM
            if (a2k_id_q == 16'd2)
                hdv_size_q <= datatable_q;
            // .a2o command overlay (id 4): size feeds the loader's
            // completion/eject logic; 0 = no file
            if (a2k_id_q == 16'd4)
                a2o_size_q <= datatable_q;
            if (a2k_k == 3'd4)
                a2k_ps <= 3'd0;
            else begin
                a2k_k              <= a2k_k + 3'd1;
                datatable_addr_r   <= {5'd0, {a2k_k + 3'd1, 1'b0}};   // next id word = 2(k+1)
                a2k_ps             <= 3'd1;
            end
        end
    end else
        a2k_timer <= a2k_timer + 14'd1;

    // 0x008A "Data slot update" (deferload slots report (re)mounts this
    // way). MUST live in this same always block: hdv_size_q needs exactly
    // one driver (Quartus Error 10028 "multiple constant drivers" - Verilator
    // silently merges two always blocks, which is a sim/hardware divergence).
    // Placed last so an update pulse wins over a coincident poller latch;
    // the next poller scan re-reads the datatable within ~884us either way.
    if (dataslot_update && dataslot_update_id == 16'd2)
        hdv_size_q <= dataslot_update_size;
end
assign datatable_addr = datatable_addr_r;

// HDV mounted state: 74a -> machine (the hdd instance lives in the 14M domain)
wire        hdv_mounted_74 = (hdv_size_q != 32'd0);
wire        hdv_mounted_m;
synch_3 #(.WIDTH(1)) u_hdv_mounted_sync (
    .i(hdv_mounted_74), .o(hdv_mounted_m), .clk(clk_core_14318), .rise(), .fall()
);
// fix #7b (2026-11-29): 0x008A (re)mount watch. Same-size HDV swaps (the
// Total Replay family: identical 33,553,920-byte images) produce NO size
// change, so the stability gate (hdv_mount_evt_s) never fires and the
// machine keeps running the old HDV. The framework reports every (re)mount
// with an explicit 0x008A dataslot write - watch that and treat it as a
// mount event even when the size is unchanged. The flag HOLDS ~2 s (a
// 1-cycle 74a pulse could be missed by the 3FF sync); 0x008A writes within
// the hold merge into one event. Separate always block: own registers, no
// driver conflict with the poller block that owns hdv_size_q.
localparam [27:0] HDV_82_HOLD_74A = 28'd148500000;   // ~2.0 s @ 74.25 MHz
reg         hdv_82_seen_74;
reg  [27:0] hdv_82_hold_74;
always @(posedge clk_74a) begin
    if (dataslot_update && (dataslot_update_id == 16'd2)) begin
        hdv_82_seen_74 <= 1'b1;
        hdv_82_hold_74 <= 28'd0;
    end else if (hdv_82_seen_74) begin
        if (hdv_82_hold_74 == (HDV_82_HOLD_74A - 28'd1))
            hdv_82_seen_74 <= 1'b0;
        else
            hdv_82_hold_74 <= hdv_82_hold_74 + 28'd1;
    end
end

// Cross bridge->machine like the video options (a transient mixed value is
// harmless: worst case one extra 16-cycle idempotent reload).
wire [127:0] a2k_map_p = {a2k_map[15], a2k_map[14], a2k_map[13], a2k_map[12],
                          a2k_map[11], a2k_map[10], a2k_map[9],  a2k_map[8],
                          a2k_map[7],  a2k_map[6],  a2k_map[5],  a2k_map[4],
                          a2k_map[3],  a2k_map[2],  a2k_map[1],  a2k_map[0]};
wire [128:0] a2k_vec_74 = {a2k_size_q == 32'd16, a2k_map_p};
wire [128:0] a2k_m;   // synch_3 output: must be a net for Quartus (Error 10663)
synch_3 #(.WIDTH(129)) u_a2k_sync (
    .i(a2k_vec_74), .o(a2k_m),
    .clk(clk_core_14318), .rise(), .fall()
);

// 1-cycle settle gate in the machine domain (same pattern as the presets' d1
// pair): bursts and compares only use the stable snapshot.
reg  [128:0] a2k_d1 = 129'd0, a2k_d2 = 129'd0;
always @(posedge clk_core_14318) begin
    a2k_d1 <= a2k_m;
    a2k_d2 <= a2k_d1;
end
wire a2k_stable_m   = (a2k_d1 == a2k_d2);
wire a2k_present_m  = a2k_d1[128];

// ---- .a2o command overlay slot (id 4) ----
// Direct load <=512 bytes to 0x01F20000 (write-only window, outside the
// 0x01F0xxxx read wildcard and the .a2k 0x01F1xxxx window). The loader
// captures the host DMA (big-endian words), validates format v1 against
// the frozen length, and atomically publishes descriptors + file bytes
// in the machine domain. Invalid/absent file -> no profile; the OSK CMD
// key falls back to the System page. Format: tools/A2O_README.md.
wire        a2o_valid_m;
wire [3:0]  a2o_pages_m;
wire [2:0]  a2o_reject_m;
wire [10:0] a2o_pg_start;
wire [11:0] a2o_pg_len;
wire [2:0]  a2o_pg_count;
wire [2:0]  a2o_page_idx;   // selected game page (from the OSK controller)
wire [2:0]  a2o_pg_idx_r;   // loader's registered copy (one cycle behind)
wire [6:0]  a2o_cmd_key;
wire [11:0] a2o_cmd_off;
wire [4:0]  a2o_cmd_len;
wire [7:0]  a2o_byte_q;
wire        a2o_byte_busy;
wire        a2o_pub_toggle;
wire [10:0] a2o_byte_addr;
// pg_idx follows the controller's selected game page (from apple2e_osk):
// the text cache refetches on page change and consumes pg_start, so the
// descriptor index must track the selected page - the cache gates its walk
// on the loader's registered pg_idx_r (see a2o_text_cache S_WAIT). cmd_idx
// stays tied to 0: the production path dispatches from the text cache, not
// the loader's global command read.
    // ------------------------------------------------------------------
    // Built-in Numpad default profile (owner 2026-12-22): with no .a2o
    // file loaded the core should open on the numeric keypad. The RTL
    // cannot read the card file itself, so once after reset the shipped
    // Numpad.a2o (62 bytes, packed v3) is replayed through the loader's
    // bridge-capture path as if the host had streamed it. A real mount
    // before the replay starts cancels it; a real mount after simply
    // publishes over the built-in profile (other bank).
    // ------------------------------------------------------------------
    reg        nrp_run   = 1'b0;
    reg        nrp_done  = 1'b0;
    reg  [4:0] nrp_cnt   = 5'd0;
    reg [31:0] nrp_delay = 32'd0;
    reg [31:0] nrp_wr_data;
    wire       nrp_wr    = nrp_run;
    wire [31:0] nrp_addr = {21'h03E40, 5'b0, nrp_cnt[3:0], 2'b00};
    wire       nrp_arm   = !nrp_done;
    always @* begin
        case (nrp_cnt)
            5'd0:  nrp_wr_data = 32'h01033241;
            5'd1:  nrp_wr_data = 32'h6D754E06;
            5'd2:  nrp_wr_data = 32'h0C646170;
            5'd3:  nrp_wr_data = 32'h37013701;
            5'd4:  nrp_wr_data = 32'h38013801;
            5'd5:  nrp_wr_data = 32'h39013901;
            5'd6:  nrp_wr_data = 32'h34013401;
            5'd7:  nrp_wr_data = 32'h35013501;
            5'd8:  nrp_wr_data = 32'h36013601;
            5'd9:  nrp_wr_data = 32'h31013101;
            5'd10: nrp_wr_data = 32'h32013201;
            5'd11: nrp_wr_data = 32'h33013301;
            5'd12: nrp_wr_data = 32'h30013001;
            5'd13: nrp_wr_data = 32'h2E012E01;
            5'd14: nrp_wr_data = 32'h45030D01;
            5'd15: nrp_wr_data = 32'h0000544E;
            default: nrp_wr_data = 32'd0;
        endcase
    end
    always @(posedge clk_74a) begin
        if (bridge_wr && !nrp_done) nrp_done <= 1'b1;   // real mount wins
        if (!nrp_run && !nrp_done) begin
            if (nrp_delay == 32'd1000000) nrp_run <= 1'b1;
            else nrp_delay <= nrp_delay + 32'd1;
        end else if (nrp_run) begin
            if (nrp_cnt == 5'd15) begin
                nrp_run  <= 1'b0;
                nrp_done <= 1'b1;
            end else nrp_cnt <= nrp_cnt + 5'd1;
        end
    end

    a2o_loader u_a2o_loader (
    .clk_74a        ( clk_74a ),
    .bridge_wr      ( nrp_run ? nrp_wr : bridge_wr ),
    .bridge_addr    ( nrp_run ? nrp_addr : bridge_addr ),
    .bridge_wr_data ( nrp_run ? nrp_wr_data : bridge_wr_data ),
    .slot_size      ( nrp_arm ? 32'd62 : a2o_size_q ),
    .clk_m          ( clk_core_14318 ),
    .reset_m        ( machine_reset ),
    .profile_valid  ( a2o_valid_m ),
    .page_count     ( a2o_pages_m ),
    .reject_reason  ( a2o_reject_m ),
    .pg_idx         ( a2o_page_idx ),
    .pg_idx_r       ( a2o_pg_idx_r ),
    .pg_start       ( a2o_pg_start ),
    .pg_len         ( a2o_pg_len ),
    .pg_count       ( a2o_pg_count ),
    .cmd_idx        ( 7'd0 ),
    .cmd_key        ( a2o_cmd_key ),
    .cmd_off        ( a2o_cmd_off ),
    .cmd_len        ( a2o_cmd_len ),
    .byte_addr      ( a2o_byte_addr ),
    .byte_q         ( a2o_byte_q ),
    .byte_busy      ( a2o_byte_busy ),
    .pub_toggle     ( a2o_pub_toggle )
);

wire [2:0] j2k_dir_m, j2k_btn_m;
synch_3 #(.WIDTH(3)) u_j2k_dir_sync (
    .i(cfg_j2k_dir_word[2:0]), .o(j2k_dir_m),
    .clk(clk_core_14318), .rise(), .fall()
);
synch_3 #(.WIDTH(3)) u_j2k_btn_sync (
    .i(cfg_j2k_btn_word[2:0]), .o(j2k_btn_m),
    .clk(clk_core_14318), .rise(), .fall()
);

// Boot Media (machine domain): 00=Both 01=Floppy (HD off) 10=HDD (floppy eject).
// bit1 feeds woz_mount_ctl.eject_req (the HDD entry holds the WOZ drive
// unmounted); bit0 gates the HD card off the bus (the Floppy entry: the ROM
// slot-scan sees an empty slot 7 and falls through to the slot-6 floppy).
// Default (host never wrote) = 00 = Both = bit-identical to the pre-gate
// wiring (~0 selects everything, the eject level is 0).
wire [1:0] media_m;
synch_3 #(.WIDTH(2)) u_media_sync (
    .i(hdd_media_dec), .o(media_m),
    .clk(clk_core_14318), .rise(), .fall()
);
wire hd_off_m = media_m[0];

// joy_to_key's bus convention (post-fix MiSTer order). DO NOT feed joy_dig:
// its bits 2/3 are swapped and X/Y sit in the Start/Select slots - that is
// the exact bit-order bug that reached MiSTer hardware once (Bug B).
//   0=right 1=left 2=down 3=up 4=fire1(A) 5=fire2(B) 6=Start 7=Select
//   8..11 = L,R,X,Y (APF bits 8,9,6,7); 12..15 unused
wire [15:0] joy_j2k = {
    4'b0000,                          // [15:12] L3,R3,L2,R2
    cont1_key_m[7], cont1_key_m[6],   // [11:10] Y, X
    cont1_key_m[9], cont1_key_m[8],   // [9:8]   R, L
    cont1_key_m[14], cont1_key_m[15], // [7:6]   Select, Start
    cont1_key_m[5],  cont1_key_m[4],  // [5:4]   fire2(B), fire1(A)
    cont1_key_m[0],  cont1_key_m[1],  // [3:2]   up, down
    cont1_key_m[2],  cont1_key_m[3]   // [1:0]   left, right
};
wire j2k_shift = cont1_key_m[14];     // Select = the module's shift input

// Map loader: composes the 16-byte table from both preset values and drives
// the donor's ioctl arm (16 bytes, one per machine clock) - to the module it
// is indistinguishable from a host-streamed .a2k, so the donor's byte
// validation (data>127 -> store 0) and "table survives reset" semantics come
// for free. A future .a2k slot (plan Phase 2) is a second source for this
// same arm. Both values are latched at burst start so a CDC settling
// transition cannot compose one old and one new axis; the 1-cycle stability
// gate keeps a burst from starting mid-settle; loaded_* make a redundant
// reload impossible (idempotent - no spurious keystroke). A reset abandons
// the burst; the 3'd7 loaded_* sentinel forces the first load at reset
// release (defaults Off/Off = blank table, overwriting the donor's power-up
// IJKM/UO table - that is what "both presets Off" means).
reg  [4:0] j2k_cnt;
reg        j2k_busy;
reg  [2:0] j2k_ld_dir, j2k_ld_btn;
reg  [2:0] j2k_loaded_dir = 3'd7;
reg  [2:0] j2k_loaded_btn = 3'd7;
reg  [2:0] j2k_dir_d1 = 3'd0;
reg  [2:0] j2k_btn_d1 = 3'd0;
// .a2k source: a present file replaces the whole table (donor semantics),
// so the loaded-state tracking extends to the 128-bit map + presence bit.
reg         j2k_ld_a2k_present = 1'b0;
reg  [127:0] j2k_ld_a2k = 128'd0;
reg         j2k_loaded_a2k_present = 1'b0;
reg  [127:0] j2k_loaded_a2k = 128'd0;

wire j2k_stable  = (j2k_dir_m == j2k_dir_d1) && (j2k_btn_m == j2k_btn_d1);
wire j2k_a2k_changed = a2k_stable_m &&
    ((a2k_d1[128] != j2k_loaded_a2k_present) ||
     (a2k_d1[127:0] != j2k_loaded_a2k));
wire j2k_changed = (j2k_dir_d1 != j2k_loaded_dir) || (j2k_btn_d1 != j2k_loaded_btn) ||
                   j2k_a2k_changed;

always @(posedge clk_core_14318) begin
    if (machine_reset) begin
        j2k_busy                 <= 1'b0;
        j2k_cnt                  <= 5'd0;
        j2k_ld_dir               <= 3'd0;
        j2k_ld_btn               <= 3'd0;
        j2k_loaded_dir           <= 3'd7;
        j2k_loaded_btn           <= 3'd7;
        j2k_dir_d1               <= 3'd0;
        j2k_btn_d1               <= 3'd0;
        j2k_ld_a2k_present       <= 1'b0;
        j2k_ld_a2k               <= 128'd0;
        j2k_loaded_a2k_present   <= 1'b0;
        j2k_loaded_a2k           <= 128'd0;
    end else begin
        j2k_dir_d1 <= j2k_dir_m;
        j2k_btn_d1 <= j2k_btn_m;
        if (!j2k_busy) begin
            if (j2k_stable && j2k_changed) begin
                j2k_busy                 <= 1'b1;
                j2k_cnt                  <= 5'd0;
                j2k_ld_dir               <= j2k_dir_d1;
                j2k_ld_btn               <= j2k_btn_d1;
                j2k_loaded_dir           <= j2k_dir_d1;
                j2k_loaded_btn           <= j2k_btn_d1;
                j2k_ld_a2k_present       <= a2k_d1[128];
                j2k_ld_a2k               <= a2k_d1[127:0];
                j2k_loaded_a2k_present   <= a2k_d1[128];
                j2k_loaded_a2k           <= a2k_d1[127:0];
            end
        end else if (j2k_cnt == 5'd15) begin
            j2k_busy <= 1'b0;
        end else begin
            j2k_cnt <= j2k_cnt + 5'd1;
        end
    end
end

// Preset -> byte. Bytes 0-3 are right,left,down,up (that order IS the
// .a2k byte order - the TB's byte-order guard exists to keep it so); 4-9
// are A,B,L,R,X,Y unshifted; 10-15 the same with Select held.
function [7:0] j2k_table_byte;
    input [2:0] dir;
    input [2:0] btn;
    input [3:0] byt;
    begin
        if (byt < 4'd4) begin
            case (dir)
                3'd0:    j2k_table_byte = 8'h00;
                3'd1:    j2k_table_byte = (byt == 4'd0) ? 8'h15 :
                                       (byt == 4'd1) ? 8'h08 :
                                       (byt == 4'd2) ? 8'h0A : 8'h0B;
                3'd2:    j2k_table_byte = (byt == 4'd0) ? 8'h4C :
                                       (byt == 4'd1) ? 8'h4A :
                                       (byt == 4'd2) ? 8'h4B : 8'h49;
                3'd3:    j2k_table_byte = (byt == 4'd0) ? 8'h4B :
                                       (byt == 4'd1) ? 8'h4A :
                                       (byt == 4'd2) ? 8'h4D : 8'h49;
                3'd4:    j2k_table_byte = (byt == 4'd0) ? 8'h15 :
                                       (byt == 4'd1) ? 8'h08 :
                                       (byt == 4'd2) ? 8'h5A : 8'h41;
                default: j2k_table_byte = 8'h00;   // 5 = Custom (.a2k):
                                                   // preset path unused;
                                                   // 6-7 reserved, blank
            endcase
        end else begin
            // Both presets carry a Select layer (2026-10-27): holding
            // Select switches A/B to the secondary pair -
            //   preset 1: A/B = U/O,  +Select = Space/Return
            //   preset 2: A/B = Space/Return, +Select = Y/N
            // The old preset 3 ("U/O + Select") was absorbed into preset 1
            // and is gone from the option list; 3 is now "Custom (.a2k
            // profile)" (preset path unused for custom) and 4-7 stay blank.
            case (btn)
                3'd0:    j2k_table_byte = 8'h00;
                3'd1:    j2k_table_byte = (byt == 4'd4)  ? 8'h55 :
                                       (byt == 4'd5)  ? 8'h4F :
                                       (byt == 4'd10) ? 8'h20 :
                                       (byt == 4'd11) ? 8'h0D : 8'h00;
                3'd2:    j2k_table_byte = (byt == 4'd4)  ? 8'h20 :
                                       (byt == 4'd5)  ? 8'h0D :
                                       (byt == 4'd10) ? 8'h59 :
                                       (byt == 4'd11) ? 8'h4E : 8'h00;
                default: j2k_table_byte = 8'h00;
            endcase
        end
    end
endfunction

wire [7:0] j2k_preset_byte = j2k_table_byte(j2k_ld_dir, j2k_ld_btn, j2k_cnt[3:0]);

// .a2k source: the latched file bytes, selected by table index.
// Byte i sits at bits [7i:7i+7] of the packed vector (a2k_map_p packs
// map[0] in the LEAST-significant byte, map[15] in the most).
reg [7:0] j2k_a2k_byte;
always @(*) begin
    case (j2k_cnt[3:0])
        4'd0:  j2k_a2k_byte = j2k_ld_a2k[7:0];
        4'd1:  j2k_a2k_byte = j2k_ld_a2k[15:8];
        4'd2:  j2k_a2k_byte = j2k_ld_a2k[23:16];
        4'd3:  j2k_a2k_byte = j2k_ld_a2k[31:24];
        4'd4:  j2k_a2k_byte = j2k_ld_a2k[39:32];
        4'd5:  j2k_a2k_byte = j2k_ld_a2k[47:40];
        4'd6:  j2k_a2k_byte = j2k_ld_a2k[55:48];
        4'd7:  j2k_a2k_byte = j2k_ld_a2k[63:56];
        4'd8:  j2k_a2k_byte = j2k_ld_a2k[71:64];
        4'd9:  j2k_a2k_byte = j2k_ld_a2k[79:72];
        4'd10: j2k_a2k_byte = j2k_ld_a2k[87:80];
        4'd11: j2k_a2k_byte = j2k_ld_a2k[95:88];
        4'd12: j2k_a2k_byte = j2k_ld_a2k[103:96];
        4'd13: j2k_a2k_byte = j2k_ld_a2k[111:104];
        4'd14: j2k_a2k_byte = j2k_ld_a2k[119:112];
        default: j2k_a2k_byte = j2k_ld_a2k[127:120];
    endcase
end
// Source selection (2026-11-22): each option independently chooses where
// its table bytes come from. DPad Keys (bytes 0-3): value 5 =
// "Custom (.a2k profile)" -> the loaded file, blank if absent. Fire Keys
// (bytes 4-15): value 3 = "Custom (.a2k profile)" -> the loaded file,
// blank if absent. Any non-Custom value uses the preset table and ignores
// the file, so Off / any preset is a working off-switch for a loaded
// profile (and mixes freely: e.g. profile dpad + preset fire keys).
wire j2k_dir_custom = (j2k_ld_dir == 3'd5);
wire j2k_btn_custom = (j2k_ld_btn == 3'd3);
wire [7:0] j2k_file_byte = j2k_ld_a2k_present ? j2k_a2k_byte : 8'h00;
wire [7:0] j2k_byte = (j2k_cnt[3:0] < 4'd4) ?
    (j2k_dir_custom ? j2k_file_byte : j2k_preset_byte) :
    (j2k_btn_custom ? j2k_file_byte : j2k_preset_byte);

// Enable: off while the OSK is open (the face buttons are the OSK's then -
// the same ~osk_visible term the paddle path uses, so the two paths cannot
// disagree). A loaded .a2k file no longer forces the enable: it is only
// live in Custom mode (DPad=5 and/or Fire=3, both non-zero), so Off / any
// preset is a working switch for a loaded profile.
// 0.5.0 (2026-12-08): gamepad Mouse mode owns the pad - the d-pad is the
// mouse motion and face A/B are PB0/PB1, so the joy2key double-duty
// keystrokes must not fire off the same controls (A2DeskTop: pointer
// deltas + stray keys = selections away from the sprite). Docked USB
// mouse + joy2key is unaffected (gate is the gamepad mode, not the card).
wire j2k_en = ~osk_visible & ~(joy_mode_m == 3'd5) & ((j2k_dir_m != 3'd0) | (j2k_btn_m != 3'd0));

wire [6:0] j2k_key_code;
wire       j2k_key_press;
joy_to_key j2k (
    .clk(clk_core_14318),
    .reset(machine_reset),
    .enable(j2k_en),
    .joy(joy_j2k),
    .shift(j2k_shift),
    .ioctl_download(j2k_busy),
    .ioctl_wr(j2k_busy),
    .ioctl_addr({20'd0, j2k_cnt}),
    .ioctl_data(j2k_byte),
    .ioctl_index(8'h03),
    .joy_key_code(j2k_key_code),
    .joy_key_press(j2k_key_press)
);

apple2 d1 (
    .CLK_14M(clk_core_14318), .CLK_2M(m_clk2m),
    .PALMODE(1'b0), .ROMSWITCH(1'b1), // US video-ROM bank (donor default: MiSTer OSD "Video Rom,US" => ROMSWITCH 1; UK "LOCAL" bank is 1'b0)
    .CPU_WAIT(cpu_wait_hdd_m),
    .PHASE_ZERO(m_pz), .PHASE_ZERO_R(m_pzr), .PHASE_ZERO_F(m_pzf),
    .FLASH_CLK(blink_div[22]),
    .reset(machine_reset), .cpu(1'b1),
    .STALL(ss_stall),          // W1: savestate freeze (was 1'b0)
    .ADDR(m_addr), .ram_addr(m_ram_addr), .D(m_ram_di), .ram_do(m_ram_do),
    .aux(m_ram_aux), .PD(m_pd_mux), .CPU_WE(m_cpu_we),
    .IRQ_n(mb_irq_n & mouse_irq_live), .NMI_n(mb_nmi_n), .ram_we(m_ram_we),
    .VIDEO(m_video), .COLOR_LINE(m_col_line), .RUN_FILL_OK(m_run_fill_ok),
    .TEXT_MODE(m_text_mode), .EARLY_VIDEO(m_early_video), .HGR_MODE(m_hgr_mode),
    .HGR80_MODE(m_hgr80_mode), .GR2(m_gr2), .COL80(m_col80), .DHIRES_MODE(m_dhires),
    .HBL(m_hbl), .VBL(m_vbl),
    .K(m_K), .READ_KEY(m_read_key), .AKD(m_akd), .AN(m_an),
     .GAMEPORT({1'b0,1'b0,joyy,joyx,
                joy[7] & joy_enable,
                (joy[5] & joy_enable) | osk_closed_apple,
                (joy[4] & joy_enable) | osk_open_apple,
                1'b0}),
    .PDL_STROBE(m_pdl), .STB(m_stb),
    .IO_SELECT(m_io_sel), .DEVICE_SELECT(m_dev_sel), .IO_STROBE(m_io_str),
    .ioctl_addr(25'b0), .ioctl_data(8'b0), .ioctl_index(8'b0),
    .ioctl_download(1'b0), .ioctl_wr(1'b0), .saturn_5_inslot(1'b0),
    .speaker(m_spk),
    .DBG_T65_REGS(), .DBG_DI(), .DBG_ROM_ADDR(), .DBG_ROM_OUT(),
    .ss_addr(ss_ss_addr), .ss_wdata(ss_wdata), .ss_wren(ss_wren), .ss_rdata(ss_rdata),
    .machine_ce(ss_machine_ce), .cpu_frozen(cpu_frozen),   // W1: savestate manager
    .Z80_EN(1'b0), .Z80_A(16'b0), .Z80_DO(8'b0), .Z80_WE(1'b0), .CPU_DI()
);

// ---- WOZ drive status line (WOZ_DBG build; pure pass-through at 0) ----
wire [7:0]  woz_dbg_track, woz_dbg_cached;
wire [3:0]  woz_dbg_state;
wire [23:0] wovl_rgb;
// CPU reads of the Disk II data port: this core remaps the Disk II to
// devselect[6] (IIgs-style), where D_OUT presents data_reg_vis. Mirror the
// module's own data-register decode (data_write_sel: A[3:2]==2'b11 & A[0])
// so the counter counts exactly the cycles that read the data register.
wire woz_data_rd = m_dev_sel[6] & ~m_cpu_we & (m_addr[3:2] == 2'b11) & m_addr[0];
reg  [23:0] woz_rd_cnt;
always @(posedge clk_core_14318 or posedge machine_reset)
    if (machine_reset) woz_rd_cnt <= 24'd0;
    else if (woz_data_rd && woz_rd_cnt != 24'hFFFFFF) woz_rd_cnt <= woz_rd_cnt + 24'd1;
// A/B marker (2026-12-04): X0 shifted 4->44 so a fresh diagnostic build is
// unambiguously identifiable on hardware (line moves 40 px right). Revert
// to 4 when the font question is settled.
woz_status_overlay #(.WOZ_DBG(WOZ_DBG), .X0(44)) wovl (
    .clk(clk_core_14318), .reset(machine_reset),
    .rgb_in(ovl_rgb), .hbl(sel_hbl), .vbl(sel_vbl),
    .rgb_out(wovl_rgb),
    .trk_req(woz_dbg_track), .trk_cach(woz_dbg_cached),
    .ctrl_state(woz_dbg_state), .blk_cnt(woz_sd_blk_cnt0),
    .cpu_reads(woz_rd_cnt), .motor(drv_motor), .active(drv_active)
);

// ---- Phase 2 streaming video: real machine + full-color OSK ----
// Replaces apf_video (frame buffer). Streams the OSK's composited 24-bit
// RGB (machine video + full-color OSK, with transparency) + the machine's
// native HBL/VBL directly to the APF DDR pad on the 14.318 MHz clock.
wire [23:0] apf_rgb;
wire        apf_de, apf_vs, apf_hs, apf_skip;
// DEC2X=0 (shipping): the proven 560-px native stream. Aspect/stretch
// options are pure video.json presets (see the core package). DEC2X=1
// (280-px 2:1 decimation) is the separate experiment - see the expert
// brief (EXPERT_BRIEF_PHASE2_280_SHIFT) for its fix status.
apf_stream_video #(.DEC2X(0)) apfv (
    .clk(clk_core_14318), .reset(machine_reset),
    .rgb_in(wovl_rgb), .hbl(sel_hbl), .vbl(sel_vbl),
    .video_rgb(apf_rgb), .video_de(apf_de), .video_vs(apf_vs),
    .video_hs(apf_hs), .video_skip(apf_skip)
);
assign video_rgb  = apf_rgb;
assign video_de   = apf_de;
assign video_vs   = apf_vs;
assign video_hs   = apf_hs;
assign video_skip = apf_skip;





//
// 555 speaker audio (speaker_i2s.v, 2026-10-26): box-averaged duty sample
// from the machine's 1-bit speaker + local DC blocker + 16-bit I2S framing.
// Replaces the previous silence generator (mclk/sclk generation is kept).
//

assign audio_mclk = audgen_mclk;
assign audio_dac = spk_dac;
assign audio_lrck = spk_lrck;

// generate MCLK = 12.288mhz with fractional accumulator
    reg         [21:0]  audgen_accum;
    reg                 audgen_mclk;
    parameter   [20:0]  CYCLE_48KHZ = 21'd245760;  // 122880*2, written final (no 32->21 truncation warning)
always @(posedge clk_74a) begin
    audgen_accum <= audgen_accum + CYCLE_48KHZ;
    if(audgen_accum >= 21'd742500) begin
        audgen_mclk <= ~audgen_mclk;
        audgen_accum <= audgen_accum - 21'd742500 + CYCLE_48KHZ;
    end
end

// generate SCLK = 3.072mhz by dividing MCLK by 4
    reg [1:0]   aud_mclk_divider;
    wire        audgen_sclk = aud_mclk_divider[1] /* synthesis keep*/;
always @(posedge audgen_mclk) begin
    aud_mclk_divider <= aud_mclk_divider + 1'b1;
end

// 555 speaker -> I2S (module; m_spk is the machine-domain speaker bit)
    wire        spk_dac, spk_lrck;
    // Floppy drive sound (PLAN_FLOPPY_SOUND_PORT_2026-11-19.md): donor
    // src/fpga/core/sound/floppy_sound.sv (byte-identical, see its NOTICE.md)
    // synthesizes motor hum / step clunks / track-0 knock / IO activity
    // from the WOZ engine's existing event taps (machine domain, no CDC in
    // the donor). Motor tap = D1_MOTOR_ON (immediate command - NOT the
    // spin-down-holding D1_ACTIVE, per the NOTICE). Single drive: drive-2
    // inputs tied low (preserved, not deleted). pan = Drives (d1 -> L,
    // MiSTer parity), gain = 1x hardwired (core convention: no audio
    // knobs). Option "Floppy Sound" (default on) drives enable. The
    // zero-idle 10-bit amplitudes mix into the I2S output in speaker_i2s
    // (x8, saturating sum).
    wire [9:0] fs_sample_l, fs_sample_r;
    floppy_sound u_floppy_sound (
        .clk(clk_core_14318),
        .reset(machine_reset),
        .enable(fs_eff_en_m),
        .gain(fs_gain_donor),
        .pan(2'd3),
        .drive1_motor(drv_motor),
        .drive2_motor(1'b0),
        .drive1_io(drv_io),
        .drive2_io(1'b0),
        .drive1_step(drv_step),
        .drive2_step(1'b0),
        .drive1_track_zero_step(drv_trk0),
        .drive2_track_zero_step(1'b0),
        .sample(fs_sample_l),
        .sample_r(fs_sample_r)
    );
    // ---- HDV seek sound (PLAN_HDV_PROCEDURAL_SEEK_SOUND_2026-11-26) ----
    // Procedural voice (preset Q defaults): observes the ACCEPTED guest
    // command pulses hdd.v already emits (single 14M-domain cycles, writes
    // gated by protect inside hdd.v - rejected/protected commands never
    // pulse), distance >= 2 blocks sounds a seek. hdv_snd_m is the option
    // bit synced bridge(74a)->machine(14M); the voice silences itself and
    // outputs exact zeros when disabled/unmounted, so the mixer term stays
    // bit-identical to the pre-feature build (option default OFF).
    wire hdv_snd_m;
    synch_3 #(.WIDTH(1)) s_hdv_snd (
        .i(cfg_hdv_snd_word[0]), .o(hdv_snd_m), .clk(clk_core_14318)
    );
    wire signed [15:0] hdv_sample;
    hdv_seek_sound u_hdv_seek_sound (
        .clk        ( clk_core_14318 ),
        .reset      ( machine_reset ),
        .enable     ( hdv_snd_m ),
        .cmd_valid  ( hdd_read | hdd_write ),
        .cmd_sector ( hdd_sector ),
        .mounted    ( hdv_mounted_m ),
        .sample     ( hdv_sample ),
        .sample_tick( )
    );
    speaker_i2s u_spk_i2s (
        .clk_14m  ( clk_core_14318 ),
        .spk_bit  ( m_spk_g ),
        .mb_in_m  ( mb_inslot_m ),
        .mb_gain_m( mb_gain_m ),
        .spk_gain_m( spk_gain_m ),
        .fs_boost_m( fs_boost_m ),
        .mb_l     ( mb_l_g ),
        .mb_r     ( mb_r_g ),
        .fs_l     ( fs_sample_l ),
        .fs_r     ( fs_sample_r ),
        .hdv_s    ( hdv_sample ),
        .mclk     ( audgen_mclk ),
        .sclk     ( audgen_sclk ),
        .lrck     ( spk_lrck ),
        .dac      ( spk_dac )
    );


///////////////////////////////////////////////


    wire    clk_core_12288;
    wire    clk_core_12288_90deg;
    wire    clk_core_14318;
    wire    clk_core_14318_90;   // 90-degree phase copy (APF DDR clock pad)
    wire    clk_core_3072;

    wire    pll_core_locked;
    wire    pll_core_locked_s;
synch_3 s01(pll_core_locked, pll_core_locked_s, clk_74a);

// Phase 1 streaming-prototype PLL: 74.25 MHz -> 14.318 (0deg, APF pixel clock
// = native Apple II video clock) / 14.318 (90deg, APF DDR clock pad) /
// 3.072 (audio). The machine + OSK still run on clk_core_14318 in the
// background (harmless); the apf_stream_video drives the APF video directly.
apf_stream_proto_pll mp1 (
    .refclk         ( clk_74a ),
    .rst            ( pll_rst_pulse ),   // power-on pulse only; see above

    .outclk_0       ( clk_core_14318 ),
    .outclk_1       ( clk_core_14318_90 ),
    .outclk_2       ( clk_core_3072 ),

    .locked         ( pll_core_locked )
);

// ---- Floppy M0: external image storage (SDRAM) ---------------------------
// SDRAM image-storage path (M0 rework, Units 1-4) - see sdram_storage.v:
//   host (74.25) --bridge word write--> slot_fifo --(CDC)--> disk_store
//     --word port (133.12)--> io_sdram_pocket --> 64MiB DRAM
//   disk_verifier (machine domain) reads the image back through the same
//   word port (level handshakes; M0 protocol: load and verify phases never
//   overlap - M1 adds the machine fetcher under arbitration).
//   Machine reset does NOT reset this path: the resident image survives
//   host resets (only core power, sdram_path_rst, resets it).
wire        sdram_ctrl_clk;    // 133.12 MHz (io_sdram controller)
wire        sdram_chip_clk;    // 133.12 MHz (SDRAM chip, 180 deg phase)
wire        sdram_chip_clk_90; // 133.12 MHz (DDR capture, unused)
wire        sdram_pll_locked;

apple2e_sdram_pll mp2 (
    .refclk   ( clk_74a ),
    .rst      ( pll_rst_pulse ),
    .outclk_0 ( sdram_ctrl_clk ),
    .outclk_1 ( sdram_chip_clk ),
    .outclk_2 ( sdram_chip_clk_90 ),
    .locked   ( sdram_pll_locked )
);

// core-power reset for the storage path (74.25 domain; ~441 us at POR)
wire sdram_path_rst = pll_rst_pulse;

wire        stor_init_done, stor_load_drained, stor_busy, stor_timeout;
wire [23:0] stor_received, stor_committed;
wire        stor_ovf;
wire [6:0]  stor_hw;
wire [31:0] stor_diag_rd;
wire        stor_vdone, stor_vok, stor_vstuck;
wire [31:0] stor_crc, stor_first, stor_last, stor_nbytes_m;
wire [15:0] stor_vread;
wire        stor_timeout_m, stor_ovf_m;
// load/verify coordinator result (machine domain, for the overlay)
wire        stor_res_valid_m;
wire [1:0]  stor_res_code_m, stor_res_fail_m;
wire [31:0] stor_res_crc_m, stor_res_nbytes_m;
wire [127:0] stor_fp_first_m, stor_fp_last_m, stor_fp_w_m;   // image fingerprint (overlay)
wire        stor_new_load_m;   // proactive unmount pulse (0082 generation)
// debug counters to the overlay (machine domain)
wire [47:0] stor_dbg_rc_m;
synch_3 #(.WIDTH(48)) s_dbg_rc (.i({stor_received, stor_committed}),
                               .o(stor_dbg_rc_m), .clk(clk_core_14318));
// furthest storage stage (0..6) to the overlay marker (machine domain;
// sdram_storage syncs 74.25 -> machine internally, like res_*_m)
wire [2:0] stor_stage_m;
// M1 sector service (machine domain; Unit-3 transport <-> Unit-2 fetcher)
wire        stor_fetch_req, stor_fetch_busy, stor_sector_ready;
wire [15:0] stor_fetch_lba;
wire [15:0] stor_sector_lba;   // 2026-10-22: lba of the fetcher's published window
wire [8:0]  stor_sector_byte_addr;
wire [7:0]  stor_sector_byte_data;
wire        stor_sector_done, stor_fetch_fault;

// 0xF9xxxxxx diagnostics routing (config writes + debug reads)
wire f9_wr = bridge_wr && (bridge_addr[31:16] == 16'hF900);
wire f9_rd = bridge_rd && (bridge_addr[31:16] == 16'hF900);

// Image-fingerprint diagnostic (M1 hardware-load): default 0 = shipping
// build (no overlay lines, verifier fp logic trimmed). A debug build sets
// 1 to restore the always-on W0..W3/F/L overlay lines + verifier window
// CRCs (PC oracle: tools/python/woz_fingerprint.py).
parameter FP_DIAG = 1'b0;

// Full debug-overlay gate: 0 = shipping build (no MO/ACK/ST/HD=PC=DA= lines;
// the drive lamps remain - they are a shipping feature not gated here).
// 1 = hardware-debug build. Separate from FP_DIAG so a build can carry the
// verifier fp logic without drawing anything.
// 2026-11-02: set to 0 for the 0.3.0 shipping build - HDV bring-up is done
// (auto boot + lamps verified), so the post-reset diagnostics are off.
// 2026-11-03: set to 1 for the Step 0 stick-liveness probe (BRIEF_JOY_RELATIVE
// _MODE): the debug text (HD/PC/DA + the new JOY line) is visible so the owner
// can wiggle the stick and read the raw bytes. Revert to 1'b0 once the probe
// verdict is in (feature build) or for the shipping build.
parameter OVL_DEBUG = 1'b0;   // SHIPPING (0.3.5): debug text/lines off; drive lamps stay.
    // 2026-11-15: savestate-phase diagnostic build switch. Enables ONLY the
    // on-screen overlay text (OVL_DBG) - the savestate SS progress line plus the
    // other debug lines - WITHOUT touching hdv_bridge's OOB_ENCODE (that stays
    // on OVL_DEBUG). The top (apf_top_apple2) passes its own OVL_SS_DIAG through;
    // keep the shipping default 0 there and flip to 1 for a diagnostic build.
    parameter OVL_SS_DIAG = 1'b0;

    // 2026-11-17 diagnostic-build overlay trim (see sdram_status_overlay):
    // 1 = SS liveness line only. The top (apf_top_apple2) passes its own
    // copy through; shipping default 0.
    parameter OVL_SS_ONLY = 1'b0;

    // 2026-11-27: harness bring-up tap for the HDV load indicator (see
    // sdram_status_overlay.v SIM_TAP note). Shipping default 0.
    parameter SIM_TAP = 1'b0;
    // 2026-12-04: WOZ drive status line (woz_status_overlay.v) - one line
    // bottom-left: T=<track req> C=<cached> S=<ctrl state> B=<blk-1>
    // R=<CPU data-port reads> M=<motor> A=<active>. 1 = diagnostic build
    // (line always on, no boot window - targets mid-game failures such as
    // the Winnie WOZ boot failure); 0 = shipping (pure rgb pass-through).
    parameter WOZ_DBG = 1'b0;

    // 2026-11-18: shipping gate for the dev-key serial console. 1 =
    // instantiate devkey_uart (115200 tracer + SSD/SSX/SS HD savestate
    // event lines) plus the ~10 Hz ssd_snap CDC path; 0 = shipping: no
    // console (dk_uart_tx tied to UART mark, dk_led off). The devkey_uart
    // module and all DUT tap ports stay in the tree (TBs keep compiling);
    // only the instantiation is gated. The top (apf_top_apple2) passes its
    // own copy through.
    parameter DEVKEY_DIAG = 1'b0;   // 2026-11-19: shipping default (the effective switch is the apf_top_apple2 parameter of the same name, which is passed into this module and overrides this default)
                              // (2026-11-07 the HDV K/W readout diagnostic was on for the hardware
                              // re-test; reverted now that the RD_PRIME_STAGE fix is validated.)

// Debug-line visibility window in machine clocks (14.318 MHz). The debug
// lines (MT=/RD=, AC=/MO=, ST=/A=/F=, RQ=) are drawn only while this window
// is open after each machine reset. The previous hardwired 0x3FFFFF was
// ~0.29 s - far too short to photograph (the "4.7 s" comment was stale).
// Default 10 s: long enough to capture the boot/load diagnostics, then it
// clears (not "always on"). Widen for a diagnostic build, shorten for a
// tighter boot screen.
parameter [27:0] OVL_DBG_WIN_CYCLES = 28'd143_180_000;
// fix #7 (2026-11-29): time-scale for the pocket_boot harness ONLY - 100
// runs the whole HDV-indicator constant set 100x faster (the full-machine
// sim is ~2000x slower than realtime, so production-timed scenarios would
// take hours). Shipping/Quartus builds use the default 1 (production
// values: 500 ms stable / 2.03 s settle / 1 s no-act / 10 s session).
parameter integer HDV_TSCALE = 1;

sdram_storage #(.FP_EN(FP_DIAG)) stor (
    .clk_74a         ( clk_74a ),
    .sdram_path_rst  ( sdram_path_rst ),
    .bridge_wr       ( bridge_wr ),
    .bridge_addr     ( bridge_addr ),
    .bridge_wr_data  ( bridge_wr_data ),
    .init_done       ( stor_init_done ),
    .load_drained    ( stor_load_drained ),
    .store_busy      ( stor_busy ),
    .store_timeout   ( stor_timeout ),
    .words_received  ( stor_received ),
    .words_committed ( stor_committed ),
    .fifo_overflow   ( stor_ovf ),
    .fifo_high_water ( stor_hw ),
    .diag_addr       ( bridge_addr[15:0] ),
    .diag_rd         ( f9_rd ),
    .diag_rd_data    ( stor_diag_rd ),
    .diag_wr         ( f9_wr ),
    .diag_wr_sel     ( bridge_addr[7:4] ),
    .ds_requestwrite   ( dataslot_requestwrite ),
    .ds_requestwrite_id( dataslot_requestwrite_id ),
    .ds_requestwrite_size(dataslot_requestwrite_size),
    .ds_allcomplete    ( dataslot_allcomplete ),
    .timeout_override  ( 32'd0 ),          // fault-injection hook: disabled
    .clk_mach        ( clk_core_14318 ),
    .rst_n_mach      ( ~sdram_path_rst ),
    .ver_done        ( stor_vdone ),
    .ver_ok          ( stor_vok ),
    .ver_stuck       ( stor_vstuck ),
    .ver_crc32       ( stor_crc ),
    .ver_first_word  ( stor_first ),
    .ver_last_word   ( stor_last ),
    .ver_words_readout( stor_vread ),
    .n_bytes_m       ( stor_nbytes_m ),
    .store_timeout_m ( stor_timeout_m ),
    .fifo_overflow_m ( stor_ovf_m ),
    .res_valid_m     ( stor_res_valid_m ),
    .res_code_m      ( stor_res_code_m ),
    .res_fail_m      ( stor_res_fail_m ),
    .res_crc_m       ( stor_res_crc_m ),
    .res_nbytes_m    ( stor_res_nbytes_m ),
    .fp_first_m      ( stor_fp_first_m ),
    .fp_last_m       ( stor_fp_last_m ),
    .fp_w_m          ( stor_fp_w_m ),
    .new_load_m      ( stor_new_load_m ),
    .stage_m         ( stor_stage_m ),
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
    // W1 savestate: the slot (ssrd/sswr) and the host bridge (hr/hwr) reach
    // the SDRAM word port through the owner inside stor (2026-11-13 fix:
    // these were left dangling, so savestate save/load would hang on hardware).
    .ssrd_req        ( ss_ssrd_req ),
    .ssrd_addr       ( ss_ssrd_addr ),
    .ssrd_done       ( ss_ssrd_done ),
    .ssrd_data       ( ss_ssrd_data ),
    .sswr_req        ( ss_sswr_req ),
    .sswr_addr       ( ss_sswr_addr ),
    .sswr_data       ( ss_sswr_data ),
    .sswr_done       ( ss_sswr_done ),
    .sswr_busy       ( ss_sswr_busy ),
    .hr_req          ( ss_hr_req ),
    .hr_addr         ( ss_hr_addr ),
    .hr_done         ( ss_hr_done ),
    .hr_data         ( ss_hr_data ),
    .hwr_req         ( br_hwr_req ),
    .hwr_addr        ( br_hwr_addr ),
    .hwr_data        ( br_hwr_data ),
    .hwr_done        ( br_hwr_done ),
    .hwr_busy        ( br_hwr_busy ),
    .port_wr_idle    ( ss_port_wr_idle ),
    .dbg_ss_state    ( ss_dbg_storage_state ),   // 2026-11-16 SSD/SSX (REVERT)
    .dbg_so_state    ( so_state_c ),             // 2026-11-19 SO (REVERT for shipping)
    .dbg_dsk         ( stor_dbg_dsk )            // 2026-11-28 DSK (REVERT for shipping)
);

// ---- Floppy M1: WOZ floppy machine (engine + transport + mount ctl) ----
// The byte-identical MiSTer WOZ engine (src/fpga/core/woz/, 6 files) runs
// in the 14.318 MHz machine domain. Single drive: drive 0 is served by the
// M0 SDRAM image through the Unit-3 transport; drive 1 is inactive
// (IMG_MOUNTED1=0, SD_ACK1=0, D2_WP=1). Write protection is hardwired on
// (D1_WP=D2_WP=1: the parser ignores IMG_READONLY; WP reaches the flux
// drive's write gate - expert correction C3).
//
//   WOZ engine <--> sdram_woz_transport (Unit 3) <--> sdram_sector_fetch
//   (14.318 MHz, per-byte 512 B block)      (Unit-2 frozen window)
//   woz_mount_ctl (Unit 4) turns the M0 coordinator result into
//   IMG_MOUNTED/IMG_SIZE (mount = rising edge; eject = zero-size event).
wire        m_cpu_we;    // apple2 CPU_WE (was unconnected)

// ---- Mockingboard option CDC (74a -> 14.318, PLAN_MOCKINGBOARD_PORT) ----
// Option word [1:0] (Sound Mix preset, id 18 @0x01F0003C - was the
// slider_u32 @0x01F00020, NO mask -
// mask bits are LEFT UNTOUCHED, so a mask here would have blocked the
// slider's own bits; 2026-11-19 hardware found this):
//   00 = off, 01 = 1x, 10 = 2x, 11 = 3x (gains x24/x32/x48 in speaker_i2s).
// A transient while the user drags the slider is at worst a few ms of the
// card briefly on/off + a gain flip - harmless.
wire [1:0] mb_opt_m;
synch_3 #(.WIDTH(2)) u_mb_opt_sync (
    .i(cfg_mb_word[1:0]), .o(mb_opt_m), .clk(clk_core_14318)
);
wire mb_inslot_m = (mb_opt_m != 2'd0);   // card on (1x/2x/3x)
wire [1:0] mb_gain_m = mb_opt_m;          // raw option value for speaker_i2s

// ---- Apple Mouse II card (341-0269, PLAN_MOUSE_2026-12-05) ----
// "Mouse Slot" (0x01F00040): 0=Off (default) 1=slot 4 2=slot 5, where the
// number is the ioselect/devselect BIT INDEX (machine decode: bit 4 =
// $C4xx slot IO, bit 5 = $C5xx; devselect[4]/[5] = the IIgs-style remaps
// $C0A0-$C0AF / $C0B0-$C0BF, which carry the PIA). The card ROM presents
// on the slot IO window (donor: D_OUT = DEVICE_SELECT ? pia_dout : rom_dout,
// OE = IO_SELECT | DEVICE_SELECT), so everything rides the PD mux - no
// ROM-window or machine change. Slot 4 displaces the Mockingboard (owner
// rule: the sound card is off when the mouse takes its slot) - the donor
// forces IRQ inactive at I_ENA_H=0, and the IOSEL/PD gates below follow.
wire [1:0] mouse_opt_m;
synch_3 #(.WIDTH(2)) u_mouse_opt_sync (
    .i(cfg_mouse_word[1:0]), .o(mouse_opt_m), .clk(clk_core_14318)
);
wire mouse_s4_m = (mouse_opt_m == 2'd1);
wire mouse_s5_m = (mouse_opt_m == 2'd2);
wire mouse_on_m = (mouse_opt_m != 2'd0);
wire mb_active_m = mb_inslot_m & ~mouse_s4_m;

// Docked USB mouse: sync the APF controller-4 words, then slice for the
// converter (same synch_3 pattern as every other cont* path in this file).
wire [31:0] cont4_key_m, cont4_joy_m;
wire [15:0] cont4_trig_m;
synch_3 #(.WIDTH(32)) s_cont4_key  (
    .i(cont4_key), .o(cont4_key_m), .clk(clk_core_14318)
);
synch_3 #(.WIDTH(32)) s_cont4_joy  (
    .i(cont4_joy), .o(cont4_joy_m), .clk(clk_core_14318)
);
synch_3 #(.WIDTH(16)) s_cont4_trig (
    .i(cont4_trig), .o(cont4_trig_m), .clk(clk_core_14318)
);

wire        mouse_strobe, mouse_btn;
wire [8:0]  mouse_x, mouse_y;
apple_mouse_in u_mouse_in (
    .clk(clk_core_14318),
    .reset(machine_reset),
    .cont4_type(cont4_key_m[31:28]),
    .cont4_report(cont4_key_m[15:0]),
    .cont4_dx(cont4_joy_m[15:0]),
    .cont4_buttons(cont4_joy_m[31:16]),
    .cont4_dy(cont4_trig_m),
    .mouse_mode(joy_mode_m == 3'd5),
    .joy_enable(joy_enable),
    .mouse_tick(joy_mouse_tick),
    .mouse_dx(joy_mouse_dx),
    .mouse_dy(joy_mouse_dy),
    .fire_btn((joy[5] | joy[4]) & joy_enable),  // face B | face A = PB0/PB1 fire
    // (input.json: A=PB0 Fire, B=PB1 Fire; joy[7:6] are face Y/X, not fire)
    .strobe(mouse_strobe),
    .x(mouse_x),
    .y(mouse_y),
    .button(mouse_btn)
);

wire mouse_io_sel_m  = mouse_on_m ? (mouse_s4_m ? m_io_sel[4]  : m_io_sel[5])  : 1'b0;
wire mouse_dev_sel_m = mouse_on_m ? (mouse_s4_m ? m_dev_sel[4] : m_dev_sel[5]) : 1'b0;
wire [7:0] mouse_dout;
wire mouse_oe_m, mouse_irq_n;
applemouse u_mouse (
    .CLK_14M       ( clk_core_14318 ),
    .CLK_2M        ( m_clk2m ),
    .PHASE_ZERO    ( m_pz ),
    .IO_SELECT     ( mouse_io_sel_m ),
    .IO_STROBE     ( m_io_str ),
    .DEVICE_SELECT ( mouse_dev_sel_m ),
    .RESET         ( machine_reset ),
    .A             ( m_addr ),
    .D_IN          ( m_ram_di ),
    .D_OUT         ( mouse_dout ),
    .RNW           ( ~m_cpu_we ),
    .OE            ( mouse_oe_m ),
    .IRQ_N         ( mouse_irq_n ),
    .STROBE        ( mouse_strobe ),
    .X             ( mouse_x ),
    .Y             ( mouse_y ),
    .SCALE         ( 2'b00 ),
    .BUTTON        ( mouse_btn )
);
// Off => IRQ contribution forced inactive (the 6805 keeps running and its
// pb[6] can float; mask it out rather than trust the donor's idle level).
wire mouse_irq_live = mouse_on_m ? mouse_irq_n : 1'b1;
                                           // (00 off, 01 x24, 10 x32, 11 x48)
// Floppy Sound option CDC (74a -> 14.318): default ON (cfg_fs_word inits 1);
// enable=0 zeros the donor's outputs AND its internal state, so off is
// exactly "no drive sound" (zero-idle rule).
wire        fs_en_m;
synch_3 #(.WIDTH(1)) u_fs_en_sync (
    .i(cfg_fs_word[0]), .o(fs_en_m), .clk(clk_core_14318)
);
// Floppy volume (Sound Mix preset) CDC (74a -> 14.318): 0=off, 1=1x, 2=2x, 3=4x.
// The donor's scale_gain ladder is x1/x2/x4 for gain 0/1/2 and gain 3
// FALLS THROUGH to x1 (no mute), so slider 0 = OFF via the enable gate
// (donor enable=0 resets its state -> exact zero output, zero-idle rule)
// and 1/2/3 map to the donor's 2'd0/2'd1/2'd2.
wire [1:0] fs_gain_m;
synch_3 #(.WIDTH(2)) u_fs_gain_sync (
    .i(cfg_fsgain_word[1:0]), .o(fs_gain_m), .clk(clk_core_14318)
);
// Floppy volume (preset) -> donor gain (2 bits: 0=x1 1=x2 2=x4, and the
// donor's own 3 FALLS THROUGH to x1 - there is no mute; 0=off is done by
// the enable gate below). Slider mapping (2026-11-19 ladder raise):
//   0 -> off (en gated)   1 -> donor x2   2 -> donor x4
//   3 -> donor x4 + x2 boost stage (speaker_i2s fs_boost_m) = x8 total
wire [1:0] fs_gain_donor = (fs_gain_m == 2'd1) ? 2'd1
                            : (fs_gain_m == 2'd2) ? 2'd2
                            : (fs_gain_m == 2'd3) ? 2'd2
                            : 2'd0;
wire        fs_eff_en_m = fs_en_m & (fs_gain_m != 2'd0);
wire        fs_boost_m  = (fs_gain_m == 2'd3);   // x8 top stop
// Beeper volume (Sound Mix preset) CDC (74a -> 14.318): 0=off, 1=1/4x (default -
// soft), 2=1/2x, 3=1x (0.3.6 baseline) - gain stage in speaker_i2s.
wire [1:0] spk_gain_m;
synch_3 #(.WIDTH(2)) u_spk_gain_sync (
    .i(cfg_spkgain_word[1:0]), .o(spk_gain_m), .clk(clk_core_14318)
);
// Slot-4 Mockingboard (Model A clone: 2x 6522 + 2x AY-3-8910, 6 stereo
// channels). The donor is byte-identical (src/fpga/core/mockingboard/,
// see its NOTICE.md); the bus contract was verified signal-by-signal
// against the MiSTer apple2_top.v instantiation. IO space only
// ($C4x0 = IO_SELECT[4]); I_RW_L = 1:read 0:write = ~m_cpu_we. OE is
// NOT ENA-gated inside the donor, so the PD mux below selects on the
// slot+option bits, not on mb_oe (a disabled card never reaches PD).
wire [7:0]  mb_data;
wire        mb_oe;
wire        mb_irq_n, mb_nmi_n;      // forced inactive high when off (donor)
wire [9:0]  mb_audio_l, mb_audio_r;  // 10-bit sample sums -> speaker_i2s mix
MOCKINGBOARD mb_4 (
    .CLK_14M     ( clk_core_14318 ),
    .PHASE_ZERO  ( m_pz ),
    .PHASE_ZERO_R( m_pzr ),
    .PHASE_ZERO_F( m_pzf ),
    .I_RESET_L   ( ~machine_reset ),  // soft reset + cold reboot reset the card
    .I_ENA_H     ( mb_active_m ),
    .I_ADDR      ( m_addr[7:0] ),
    .I_DATA      ( m_ram_di ),
    .O_DATA      ( mb_data ),
    .OE          ( mb_oe ),
    .I_RW_L      ( ~m_cpu_we ),
    .I_IOSEL_L   ( ~m_io_sel[4] | ~mb_active_m ),
    .O_IRQ_L     ( mb_irq_n ),
    .O_NMI_L     ( mb_nmi_n ),
    .O_AUDIO_L   ( mb_audio_l ),
    .O_AUDIO_R   ( mb_audio_r )
);
wire [7:0]  woz_dout;    // engine D_OUT (ROM on IO_SELECT, data reg elsewhere)
wire        woz_sd_rd, woz_sd_wr;
wire [31:0] woz_sd_lba;
wire        woz_sd_ack;
// 14-bit: [13:9] = block index within a multi-block track read. The ported
// controller (PLAN_WOZ_GS_MULTIBLOCK step 2) drives all 14 bits; the 0.4.4
// single-block transport consumes [8:0] only, and [13:9] read as 0 keeps the
// engine's rd_blk_index = blocks_processed (byte-exact 0.4.4 behavior).
wire [13:0] woz_sd_buff_addr;
wire [5:0]  woz_sd_blk_cnt0, woz_sd_blk_cnt1;  // blocks-1 per drive (track reads)
wire [7:0]  woz_sd_buff_dout, woz_sd_buff_din;
wire        woz_sd_buff_wr;
// Drive 1 has no Pocket transport service (drive 0 only); its SD outputs are
// explicitly wired (plan step 2) so nothing dangles off the controller.
wire [31:0] woz_sd_lba1;
wire        woz_sd_rd1, woz_sd_wr1;
wire [7:0]  woz_sd_buff_din1;
wire        woz_wr_fault, woz_oor_fault, woz_transport_fault;
wire        mc_img_mounted;
wire [63:0] mc_img_size;
wire [2:0]  mc_state;
// transport fault clear: a fresh mount starts clean (engine re-parse)
reg         mc_mounted_d;
always @(posedge clk_core_14318)
    mc_mounted_d <= mc_img_mounted;
wire        mc_mount_rise = mc_img_mounted && !mc_mounted_d;

// ---- "Reboot on disk change" (interact.json option, persisted) ----
// bridge(74.25) -> machine sync of the option bit, then the cold-reboot
// FSM: every LATER disk mount (the power-on mount is suppressed) resets
// the machine and sweeps its RAM to zero (~465 us when the option is ON).
wire        reboot_opt_m;
synch_3 #(.WIDTH(1)) u_reboot_opt_sync (
    .i(cfg_reboot_word[0]), .o(reboot_opt_m), .clk(clk_core_14318)
);
// OSK Reset release -> a cold reboot (so an OSK Reset is a true cold boot that
// runs the ROM slot-scan and can load the HD). Synchronize osk_cmd_reset to the
// 14.318 MHz machine clock, then take its falling edge (release). Not gated by
// reboot_opt: an explicit OSK Reset always cold-boots.
reg [1:0] osk_reset_s;
always @(posedge clk_core_14318) osk_reset_s <= {osk_reset_s[0], osk_cmd_reset};
wire osk_cold_req = ~osk_reset_s[0] & osk_reset_s[1];   // synchronized falling edge

// ---- HDV mount -> cold reboot, DEFERRED until the host has finished ----
// (2026-11-02, restored) Selecting an HDV in the picker only updates the
// 0x008A dataslot (hdv_size_q -> hdv_mounted_m); it does NOT reset the 6502, so
// the ROM never re-scans and the HDV won't boot until a machine reset. OSK
// Reset does exactly that reset and reliably boots the HDV - so we reproduce it
// here on the HDV mount edge. The first attempt (1917) fired on the raw edge,
// MID-way through the host's select handshake, and left a black idle screen;
// the fix is to wait HDV_REBOOT_SETTLE after the edge so the host completes
// arming the HD first, then run the same cold reset OSK Reset uses.
reg  hdv_mounted_d;
always @(posedge clk_core_14318)
    hdv_mounted_d <= hdv_mounted_m;
wire hdv_mount_rise = hdv_mounted_m && !hdv_mounted_d;

// 2026-11-28 fix #4 replaced the 0->N-only key with any 32-bit size
// change to non-zero (first mount 0->N and swap N->M). Fix #7 (2026-11-29,
// expert review) replaced that RAW edge with a STABLE event: a size that
// flaps (host supersede / re-assert of the same slot, half-written slot,
// poller vs 0x008A disagreement) used to reset the reboot budget and
// re-arm the indicator on every hop - "the 4th/5th HDV never ends".
// A size now counts only once the NEW value has held unchanged for
// HDV_STABLE_CYCLES (~500 ms): a real mount confirms well under a second,
// a flapping size never confirms, so it can neither re-arm the indicator
// nor restart the settle nor reset the reboot budget. The event is
// guarded, not just the confirmation: confirming zero, or re-confirming
// the same size, must not pulse (an eject clears hdv_conf_size so a
// re-mount of the SAME .hdv still fires).
wire        [31:0] hdv_size_c;
synch_3 #(.WIDTH(32)) u_hdv_size_sync (
    .i(hdv_size_q), .o(hdv_size_c), .clk(clk_core_14318), .rise(), .fall()
);
reg         [31:0] hdv_stab_size;   // value currently being tracked
reg         [31:0] hdv_conf_size;   // last CONFIRMED non-zero size (0 after eject)
reg          [23:0] hdv_stab_cnt;
reg                   hdv_stab_conf; // tracked value has held HDV_STABLE_CYCLES
localparam [23:0] HDV_STABLE_CYCLES = 24'd7155953 / HDV_TSCALE;   // ~500 ms @ 14.312 MHz (TSCALE=1)
reg         hdv_mount_evt_s;        // 1-cycle: a NEW non-zero size just confirmed
always @(posedge clk_core_14318 or posedge machine_reset_base) begin
    if (machine_reset_base) begin
        hdv_stab_size <= 32'd0;
        hdv_stab_cnt  <= 24'd0;
        hdv_stab_conf <= 1'b0;
        hdv_conf_size <= 32'd0;
    end else begin
        hdv_mount_evt_s <= 1'b0;
        if (hdv_size_c != hdv_stab_size) begin      // value moved: restart
            hdv_stab_size <= hdv_size_c;
            hdv_stab_cnt  <= 24'd0;
            hdv_stab_conf <= 1'b0;
        end else if (!hdv_stab_conf) begin
            if (hdv_stab_cnt == (HDV_STABLE_CYCLES - 24'd1)) begin
                hdv_stab_conf <= 1'b1;
                if (hdv_stab_size == 32'd0)
                    hdv_conf_size <= 32'd0;  // stable eject: forget the HDV
                else if (hdv_stab_size != hdv_conf_size) begin
                    hdv_mount_evt_s <= 1'b1; // new HDV confirmed
                    hdv_conf_size <= hdv_stab_size;
                end
            end else
                hdv_stab_cnt <= hdv_stab_cnt + 24'd1;
        end
    end
end
// fix #7b: explicit 0x008A (re)mount -> mount event even for an UNCHANGED
// size (same-size swap). The !hdv_load_act gate: a framework 0x008A re-arm
// landing mid-session (e.g. after one of our own retry reboots) must NOT
// restart the session - that would loop the chain forever (reboot ->
// re-arm -> new session -> reboot). A user selection made DURING an active
// (stuck) session is ignored until it ends (worst case ~10.5 s); recovery
// is a re-select or OSK Reset.
wire        hdv_82_seen_m;
synch_3 #(.WIDTH(1)) u_hdv_82_sync (
    .i(hdv_82_seen_74), .o(hdv_82_seen_m), .clk(clk_core_14318), .rise(), .fall()
);
reg         hdv_82_seen_md;
always @(posedge clk_core_14318)
    hdv_82_seen_md <= hdv_82_seen_m;
wire        hdv_82_evt_c = hdv_82_seen_m && !hdv_82_seen_md;   // 1-cycle
// Combined mount event (consumed by the settle FSM, the indicator SET and
// the SIM taps): stable size change OR explicit 0x008A while mounted and
// no session is active.
wire        hdv_mount_evt = hdv_mount_evt_s ||
                           (hdv_82_evt_c && hdv_mounted_m && !hdv_load_act);

// Settle: latch the CONFIRMED mount event (hdv_mount_evt_s), count
// HDV_REBOOT_SETTLE, then emit one pulse. A new confirmed HDV (re)starts
// the settle; the pending settle is CANCELLED if the HDV is ejected or
// the bridge starts serving (a stale settle must not cold-reset a machine
// already booting the new HDV - expert review 2026-11-29).
// 25 bits: 29,000,000. CLOCK CORRECTION (expert review 2026-11-29, verified
// against apf_stream_proto_pll.v): clk_core_14318 = 14.311905 MHz, NOT
// 143.18 MHz - this is the ~2.03 s the old "~203 ms" comment claimed.
// The value is kept as-is: it is the empirically working settle (the host
// has 2 s to finish deferload prep; every build since 2026-11-02 booted
// with it).
localparam [24:0] HDV_REBOOT_SETTLE = 25'd29000000 / HDV_TSCALE;   // ~2.03 s @ 14.312 MHz (TSCALE=1)
reg  [24:0] hdv_settle_cnt;
reg         hdv_settle_pend;
always @(posedge clk_core_14318 or posedge machine_reset_base) begin
    if (machine_reset_base) begin
        hdv_settle_cnt  <= 25'd0;
        hdv_settle_pend <= 1'b0;
    end else if (hdv_mount_evt) begin
        // new HDV (size change OR 0x008A): (re)start the settle for it
        // (even if a stale one is pending - the old HDV's reboot is
        // cancelled)
        hdv_settle_pend <= 1'b1;
        hdv_settle_cnt  <= 25'd0;
    end else if (hdv_settle_pend) begin
        if (!hdv_mounted_m || hdv_state_act)
            hdv_settle_pend <= 1'b0;   // gone, or already serving
        else if (hdv_settle_cnt == (HDV_REBOOT_SETTLE - 25'd1))
            hdv_settle_pend <= 1'b0;   // -> next cycle hdv_reboot_req pulses
        else
            hdv_settle_cnt <= hdv_settle_cnt + 25'd1;
    end
end
wire hdv_reboot_req = hdv_settle_pend && (hdv_settle_cnt == (HDV_REBOOT_SETTLE - 25'd1));

// Power-on blanking: ignore every mount edge inside a short window after reset
// release (the framework's initial WOZ + HDV load), and pre-arm reboot_ctl's
// `ever` with a synthetic one-cycle rise at the window start (inert - reboot_ctl
// excludes first_rise from rebooting). So the FIRST REAL change after the window
// still reboots, but the power-on double-mount does not.
localparam [24:0] MOUNT_BLANK_MAX = 25'd25000000;    // ~175 ms @ 143.18 MHz
reg [24:0] blank_cnt;
reg        blank_done;
always @(posedge clk_core_14318 or posedge machine_reset_base) begin
    if (machine_reset_base) begin          // active-HIGH (see :621)
        blank_cnt  <= 25'd0;
        blank_done <= 1'b0;
    end else if (!blank_done) begin
        if (blank_cnt == (MOUNT_BLANK_MAX - 25'd1))
            blank_done <= 1'b1;
        else
            blank_cnt <= blank_cnt + 25'd1;
    end
end
wire        blank_arm     = !blank_done && (blank_cnt == 25'd0);
wire        mount_rise_any = blank_arm |
                             (((mc_mount_rise | hdv_reboot_req) & blank_done));

// ---- HDV load indicator (PLAN_HDV_LOAD_INDICATOR, 2026-11-26;
//      fix #7 rework 2026-11-29 per expert review) ----
// Between the host's HDV mount notice (0x008A -> hdv_mounted_m rise) and the
// first real HD bridge activity after the cold reboot (ROM slot-scan ->
// first 0x0180 fetch), the screen is a black raster with centred "LOADING
// HD" plus a small diagnostic line (age / reboots / fetches / size-moves,
// drawn in sdram_status_overlay).
//
// SET    hdv_mount_evt_s (a NEW non-zero size confirmed stable ~500 ms),
//        gated by hdv_b74_done_c (1 s 74a-domain power-on window).
// CLEAR  first of:
//   (a) hdv_mounted_m falling (eject/deselect -> size 0),
//   (b) HD bridge activity: hd_dbg_m[29:27] (the bridge command state)
//       non-idle, or a change of its fetch counter. FIX #7 CORRECTED THE
//       STATE SLICE: the old test read hd_dbg_m[21:19], which is the LOW
//       BITS OF THE OUT-OF-WINDOW COUNTER (hdv_oobcnt_74 [23:16]) - the
//       real packing of hd_dbg_74 (see below): [31] mounted, [30] fault,
//       [29:27] state, [26:24] slot-err, [23:16] oobcnt, [15:8] wrcnt,
//       [7:0] fetch-cnt. The fetch counter also saturates at 0xFF, so a
//       long session (255+ fetches) could make (b) silently dead - the
//       correct state slice is the primary test now,
//   (c) 1 s no-activity: a bounded cold-reboot retry (up to
//       HDV_REBOOT_BUDGET total automatic reboots per session, settle
//       included), then
//   (d) the 10 s SESSION deadline - a failed/aborted mount can never
//       strand a black screen, and no size movement (flap) can extend it.
// All machine-domain constants computed at the REAL clk_core_14318 rate of
// 14.311905 MHz (expert review correction - see the clock note above).
// The OS-side deferload file-prep phase (seconds, no bridge traffic) is not
// covered - the indicator starts at the first signal the core can see.
// fix #7: the old single "timeout" counter carried three jobs with
// one width; now split - a 1 s no-activity retry timer, a 10 s session
// deadline, and a total automatic-reboot budget (settle + retries).
localparam [23:0] HDV_NOACT_CYCLES  = 24'd14311905 / HDV_TSCALE;   // ~1.0 s @ 14.312 MHz (TSCALE=1)
localparam [27:0] HDV_SESSION_MAX   = 28'd143119050 / HDV_TSCALE;  // ~10 s @ 14.312 MHz (TSCALE=1)
localparam [23:0] HDV_SEC_TICK      = 24'd14311905 / HDV_TSCALE;   // diagnostic age tick
localparam [2:0]  HDV_REBOOT_BUDGET = 3'd5;           // per session, settle incl.
reg  [23:0] hdv_load_cnt;    // no-activity retry timer (1 s)
reg  [27:0] hdv_sess_cnt;    // session deadline timer (10 s)
reg         hdv_load_act;
reg  [7:0]  hdv_fcnt_d;
reg  [2:0]  hdv_reb_tot;     // automatic reboots issued this session (0..BUDGET)
reg  [3:0]  hdv_age_s;       // diagnostic: seconds since arm (saturates 15)
reg  [23:0] hdv_tick;        // diagnostic: seconds tick
reg  [3:0]  hdv_sz_moves;    // diagnostic: raw size-moves while armed (flap meter)
reg  [31:0] hdv_size_cd2;
always @(posedge clk_core_14318)
    hdv_size_cd2 <= hdv_size_c;
wire        hdv_sz_mv = (hdv_size_c != hdv_size_cd2);
// Bridge command state - FIX #7: correct slice [29:27] (was [21:19],
// the low bits of the out-of-window counter). ST_IDLE=0, ST_FETCH=1,
// ST_WALK_IN=2, ST_WALK_OUT=3, 4..5 = write (hdv_bridge.sv).
wire [2:0]  hdv_state_m = hd_dbg_m[29:27];
wire        hdv_state_act = (hdv_state_m != 3'd0);   // any non-idle = in flight
wire        hdv_fcnt_edge = (hd_dbg_m[7:0] != hdv_fcnt_d);   // belt-and-braces;
                                                  // saturates at 0xFF - the state
                                                  // test is the primary now
// Power-on blank window measured in the 74a HOST domain (2026-11-28 fix):
// the core-domain blank_done (175 ms from clk_core_14318 start) is the
// wrong clock - the core clock may be gated until PLL lock, so at a LATE
// user mount the core-domain window can still be counting (sim: mount at
// 307 ms with blank_done still 0 -> SET suppressed -> indicator dead).
// The 74a host clock runs from power-on, and the framework's power-on
// double-mount (initial 0x008A + post-reboot re-arm) all lands within the
// first second of host time, while a real user menu-select arrives
// seconds later (the launcher menu cannot be navigated inside 1 s).
// So: suppress indicator SET for the first ~1 s of 74a time.
// WIDTH FIX (expert review 2026-11-29): 74,250,000 does not fit in
// 26 bits (2^26 = 67,108,864) - the old 26-bit literal silently truncated
// to 7,141,136, so the power-on suppression window was ~96 ms, NOT the
// intended 1.0 s. Now 27 bits.
// (NOT TSCALE-scaled: the harness' default power-on mount lands ~7 ms into
// host time and the scenarios mount at 1500 ms - both must sit on the right
// side of the SAME 1 s boundary, so the window keeps its production width.)
localparam [26:0] HDV_BLANK_74A_MAX = 27'd74250000;   // ~1.0 s @ 74.25 MHz
reg  [26:0] hdv_b74_cnt;
reg         hdv_b74_done;
always @(posedge clk_74a) begin
    if (!hdv_b74_done) begin
        if (hdv_b74_cnt == (HDV_BLANK_74A_MAX - 27'd1))
            hdv_b74_done <= 1'b1;
        else
            hdv_b74_cnt <= hdv_b74_cnt + 27'd1;
    end
end
reg  [1:0] hdv_b74_sync;
always @(posedge clk_core_14318)
    hdv_b74_sync <= {hdv_b74_sync[0], hdv_b74_done};
wire        hdv_b74_done_c = hdv_b74_sync[1];

// (hdv_mount_evt_s / u_hdv_size_sync defined above the settle FSM: the
// settle reboot and the indicator SET key on the SAME stable mount event
// - see the stability-gate definition with its first consumer.)
always @(posedge clk_core_14318 or posedge machine_reset_base) begin
    if (machine_reset_base) begin
        hdv_load_act <= 1'b0;
        hdv_load_cnt <= 24'd0;
        hdv_sess_cnt <= 28'd0;
        hdv_fcnt_d   <= 8'd0;
        hdv_reb_tot  <= 3'd0;
        hdv_age_s    <= 4'd0;
        hdv_tick     <= 24'd0;
        hdv_sz_moves <= 4'd0;
    end else begin
        hdv_fcnt_d <= hd_dbg_m[7:0];
        if (hdv_load_act) begin
            // diagnostic ticks (same block = single driver for every
            // diagnostic register)
            if (hdv_tick == (HDV_SEC_TICK - 24'd1)) begin
                hdv_tick  <= 24'd0;
                hdv_age_s <= (hdv_age_s < 4'd15) ? (hdv_age_s + 4'd1) : hdv_age_s;
            end else
                hdv_tick <= hdv_tick + 24'd1;
            hdv_sz_moves <= (hdv_sz_moves < 4'd15 && hdv_sz_mv) ? (hdv_sz_moves + 4'd1) : hdv_sz_moves;
            if (hdv_state_act || hdv_fcnt_edge) begin
                // (b) first real bridge activity - the HDV is serving
                hdv_load_act <= 1'b0;
                hdv_reb_tot  <= 3'd0;
            end else if (!hdv_mounted_m) begin
                // (a) eject / deselect
                hdv_load_act <= 1'b0;
                hdv_reb_tot  <= 3'd0;
            end else if (hdv_reboot_req) begin
                // the settle pulse (this cycle) consumes one reboot of
                // the shared session budget (expert review: ONE budget
                // covering settle + retries, not two independent ones)
                hdv_reb_tot <= (hdv_reb_tot < HDV_REBOOT_BUDGET) ? (hdv_reb_tot + 3'd1) : hdv_reb_tot;
            end else if (hdv_sess_cnt == (HDV_SESSION_MAX - 28'd1)) begin
                // (d) session deadline: final clear, no further reboots
                hdv_load_act <= 1'b0;
            end else if (hdv_load_cnt == (HDV_NOACT_CYCLES - 24'd1) &&
                         (hdv_reb_tot < HDV_REBOOT_BUDGET)) begin
                // (c) 1 s no-activity: budget remains -> issue one more
                // forced cold reboot (hdv_retry_cold) and keep the
                // indicator up (the machine is being rebooted and
                // re-scanned). Budget exhausted here: fall through to (d).
                hdv_load_cnt <= 24'd0;
                hdv_reb_tot  <= hdv_reb_tot + 3'd1;
            end else begin
                hdv_load_cnt <= hdv_load_cnt + 24'd1;
                hdv_sess_cnt <= hdv_sess_cnt + 28'd1;
            end
        end else if (hdv_mount_evt) begin
            // New HDV (size change OR explicit 0x008A): start a fresh
            // session (deadline + budget both restart). SET itself waits
            // for the 74a power-on window (hdv_b74_done_c); the counters
            // arming early is harmless - they only run while hdv_load_act.
            if (hdv_b74_done_c)
                hdv_load_act <= 1'b1;
            hdv_load_cnt <= 24'd0;
            hdv_sess_cnt <= 28'd0;
            hdv_reb_tot  <= 3'd0;
            hdv_age_s    <= 4'd0;
            hdv_tick     <= 24'd0;
            hdv_sz_moves <= 4'd0;
        end
    end
end
// The settle pulse is the FIRST automatic reboot of a session - count it
// in the same single-driver block via the wire below (no second always
// block may write hdv_reb_tot: Quartus 10028, learned 2026-11-28).

// ---- HDV boot retry (2026-11-28 hardware fix #3) ----
// Hardware: selecting an HDV showed LOADING HD, then after the ~4 s
// no-activity timeout the machine sat on the ORIGINAL disk; a manual
// fix #7 timing (clock-corrected): the settle reboot lands ~2.53 s
// after the mount (500 ms confirm + 2.03 s settle); if no fetch follows,
// the 1 s no-activity timer issues further cold reboots every 1 s, up
// to HDV_REBOOT_BUDGET (5) automatic reboots per session INCLUDING the
// settle, then the indicator holds until the 10 s session deadline.
// Common case (host ready ~1 s): the settle reboot at ~2.5 s boots the
// HDV; broken/superseded HDV: hard stop at ~10.5 s - and a flapping
// size can no longer extend it (stability gate + session deadline).
wire hdv_retry_cold = hdv_load_act && !hdv_state_act && !hdv_fcnt_edge &&
                     (hdv_load_cnt == (HDV_NOACT_CYCLES - 24'd1)) &&
                     (hdv_reb_tot < HDV_REBOOT_BUDGET);   // 1-cycle pulse
// hdv_reb_tot is written only by the indicator FSM above: the (c) branch
// consumes one per retry, the hdv_reboot_req branch consumes one for the
// settle, the SET branch resets it - single driver (Quartus 10028 rule).

// ---- Beeper + Mockingboard muted while LOADING HD (2026-11-28) ----
// While hdv_load_act is high the previous machine may still be running
// (the ~203 ms settle before the cold reboot), and its beeper /
// Mockingboard music would otherwise play under the "LOADING HD"
// screen (owner request). Silence for the 10-bit sample sums is 0;
// spk_bit is the raw beeper bit. Gating is at the mixer inputs only
// (the machine itself is untouched). Floppy sound stays live (it only
// plays on actual floppy activity) and the HDV seek sound cannot
// coexist with the indicator (it clears on the first fetch).
wire        m_spk_g = hdv_load_act ? 1'b0 : m_spk;
wire [9:0]  mb_l_g  = hdv_load_act ? 10'd0 : mb_audio_l;
wire [9:0]  mb_r_g  = hdv_load_act ? 10'd0 : mb_audio_r;

// SIM_TAP top-level report (harness builds): heartbeat every ~200 ms +
// MOUNT_RISE / ACT edges. Complements the overlay tap (which sees only
// hdv_load_act): here we can also see hdv_mounted_m and blank_done, so a
// missing ACT_RISE can be attributed (mount never rose / blank_done not
// ready / FSM reset). ~8 HB lines per 1.5 s run.
reg  [25:0] st_top_hb;
reg         st_top_act_q;
initial begin
    st_top_hb = 26'd0;
    st_top_act_q = 1'b0;
end
always @(posedge clk_core_14318 or posedge machine_reset_base) begin
    if (machine_reset_base) begin
        st_top_act_q <= 1'b0;
        st_top_hb    <= 26'd0;
    end else if (SIM_TAP) begin
        st_top_hb <= st_top_hb + 26'd1;
        if (hdv_mount_rise)
            $display("[SIMTAP] t_ms=%0.3f TOP_MOUNT_RISE blankdone=%b", $time/1e6, blank_done);
        if (hdv_mount_evt_s)
            $display("[SIMTAP] t_ms=%0.3f TOP_SIZE_EVT size=%h b74=%b", $time/1e6, hdv_size_c, hdv_b74_done_c);
        if (hdv_82_evt_c)
            $display("[SIMTAP] t_ms=%0.3f TOP_008A size=%h mounted=%b act=%b", $time/1e6, hdv_size_c, hdv_mounted_m, hdv_load_act);
        if (hdv_reboot_req)
            $display("[SIMTAP] t_ms=%0.3f TOP_SETTLE", $time/1e6);
        if (hdv_retry_cold)
            $display("[SIMTAP] t_ms=%0.3f TOP_RETRY_COLD size=%h", $time/1e6, hdv_size_c);
        if (hdv_load_act && !st_top_act_q)
            $display("[SIMTAP] t_ms=%0.3f TOP_ACT_RISE", $time/1e6);
        if (!hdv_load_act && st_top_act_q)
            $display("[SIMTAP] t_ms=%0.3f TOP_ACT_FALL", $time/1e6);
        if (st_top_hb == 26'd29000000)   // ~2.03 s @ 14.312 MHz
            $display("[SIMTAP] t_ms=%0.3f TOP_HB act=%b mnt=%b size=%h b74=%b", $time/1e6, hdv_load_act, hdv_mounted_m, hdv_size_c, hdv_b74_done_c);
        st_top_act_q <= hdv_load_act;
    end else begin
        // shipping (SIM_TAP=0): complete assignment on every path -
        // no inferred latch (Quartus 10240).
        st_top_act_q <= 1'b0;
        st_top_hb    <= 26'd0;
    end
end

reboot_ctl woz_reboot (
    .clk         ( clk_core_14318 ),
    .rst         ( machine_reset_base ),
    .reboot_opt  ( reboot_opt_m ),
    .mount_rise  ( mount_rise_any ),   // WOZ immediate, HDV deferred, post-blanking
    .clr_done    ( swp_done ),
    .osk_cold_req( osk_cold_req ),
    .force_cold_req( hdv_retry_cold ),
    .cold_reset  ( cold_reset_m ),
    .ram_clear   ( ram_clear_m )
);
// slot-qualified PD mux (C9): the disk slot is $C0E0-$C0EF (device select)
// plus the Disk II ROM at $C600-$C6FF (IO select); D_OUT is already gated
// internally (rom vs data register) - the mux only selects the slot.
// The HDV (slot 7: $C700-$C7FF ROM + $C0F0-$C0FF registers, the AppleWin
// HDD interface layout used by MiSTer) takes priority - its address
// ranges never overlap the disk slot's, so the ordering is only for form.
// Slot 7 presence gate: the Boot Media option's Floppy entry takes the HD
// card off the bus entirely (C7xx reads return the empty-slot value 0x00,
// the hdd instance is deselected) so the ROM slot-scan signature check
// (C701=$20, C703=$00, C705=$03) never matches and falls through to the
// slot-6 WOZ floppy. For Both/HDD (hd_off_m=0) the wiring is bit-identical
// to the pre-gate form.
wire sel7_live = (m_dev_sel[7] | m_io_sel[7]) & ~hd_off_m;
// Slot 4 = Mockingboard (IO only, $C4x0). The windows never overlap, so
// the mux order is for form; HDD keeps top priority as before.
wire sel4_live = m_io_sel[4] & mb_active_m;
wire [7:0]  m_pd_mux = sel7_live ? hdd_dout :
                       mouse_oe_m ? mouse_dout :
                       sel4_live ? mb_data :
                       (m_dev_sel[6] | m_io_sel[6]) ? woz_dout : 8'h00;

disk_ii_woz woz (
    .CLK_14M         ( clk_core_14318 ),
    .RESET           ( machine_reset ),
    .DD_RESET        ( machine_reset ),
    .PHASE_ZERO      ( m_pz ),
    .IO_SELECT       ( m_io_sel[6] ),
    .DEVICE_SELECT   ( m_dev_sel[6] ),
    .WE              ( m_cpu_we ),
    .A               ( m_addr ),
    .D_IN            ( m_ram_di ),
    .D_OUT           ( woz_dout ),
    .D1_ACTIVE       ( drv_active ), .D2_ACTIVE ( ),
    .D1_MOTOR_ON     ( drv_motor ), .D2_MOTOR_ON ( ),
    .D1_STEP         ( drv_step ), .D2_STEP ( ),
    .D1_TRACK0       ( drv_trk0 ), .D2_TRACK0 ( ),
    .D1_IO           ( drv_io ), .D2_IO ( ),
    .DBG_TRACK_ID    ( woz_dbg_track ),
    .DBG_CACHED_TRACK( woz_dbg_cached ),
    .DBG_CTRL_STATE  ( woz_dbg_state ),
    .D1_WP           ( 1'b1 ), .D2_WP ( 1'b1 ),
    .SD_LBA0         ( woz_sd_lba ),
    .SD_RD0          ( woz_sd_rd ),
    .SD_WR0          ( woz_sd_wr ),
    .SD_ACK0         ( woz_sd_ack ),
    .SD_BUFF_DIN0    ( woz_sd_buff_din ),
    .SD_BLK_CNT0     ( woz_sd_blk_cnt0 ),
    .SD_LBA1         ( woz_sd_lba1 ),
    .SD_RD1          ( woz_sd_rd1 ),
    .SD_WR1          ( woz_sd_wr1 ),
    .SD_ACK1         ( 1'b0 ),
    .SD_BUFF_DIN1    ( woz_sd_buff_din1 ),
    .SD_BLK_CNT1     ( woz_sd_blk_cnt1 ),
    .SD_BUFF_ADDR    ( woz_sd_buff_addr ),
    .SD_BUFF_DOUT    ( woz_sd_buff_dout ),
    .SD_BUFF_WR      ( woz_sd_buff_wr ),
    .IMG_MOUNTED0    ( mc_img_mounted ),
    .IMG_MOUNTED1    ( 1'b0 ),
    .IMG_READONLY    ( 1'b1 ),
    .IMG_SIZE        ( mc_img_size )
);

// PLAN_WOZ_GS_MULTIBLOCK bisection build A (2026-11-24): ported controller
// + TMAP guard, but the 0.4.4 single-block transport - isolates whether the
// burst transport or the ported controller breaks the disk-load path on
// hardware. sd_buff_addr is 14-bit at the top; the single-block transport
// consumes [8:0] only and [13:9] are tied to block 0 (byte-exact 0.4.4
// transport behavior).
// Explicit tie-off: [13:9] is the controller's sd_buff_blk (BRAM block
// index, woz_floppy_controller rd_blk_index). The transport drives only
// [8:0], so without this assign the upper bits are undriven and merely
// resolve to 0 by sim/synthesis default (latent hazard, expert review
// 2026-12-03). Single-block transport: block 0.
assign woz_sd_buff_addr[13:9] = 5'd0;

sdram_woz_transport woz_tr (
    .clk            ( clk_core_14318 ),
    .rst_n          ( ~sdram_path_rst ),
    .sd_rd          ( woz_sd_rd ),
    .sd_lba         ( woz_sd_lba ),
    .sd_ack         ( woz_sd_ack ),
    .sd_wr          ( woz_sd_wr ),
    .sd_buff_addr   ( woz_sd_buff_addr[8:0] ),   // 0.4.4 single-block transport: byte address only
    .sd_buff_din    ( woz_sd_buff_din ),
    .sd_buff_wr     ( woz_sd_buff_wr ),
    .sd_buff_dout   ( woz_sd_buff_dout ),
    .fetch_req      ( stor_fetch_req ),
    .fetch_lba      ( stor_fetch_lba ),
    .fetch_busy     ( stor_fetch_busy ),
    .sector_ready   ( stor_sector_ready ),
    .sector_lba     ( stor_sector_lba ),
    .sector_byte_data( stor_sector_byte_data ),
    .fetch_fault    ( stor_fetch_fault ),
    .sector_byte_addr( stor_sector_byte_addr ),
    .sector_done    ( stor_sector_done ),
    .drive_active   ( mc_img_mounted ),
    .fault_clr      ( mc_mount_rise ),
    .wr_fault       ( woz_wr_fault ),
    .oor_fault      ( woz_oor_fault ),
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
    .eject_req       ( media_m[1] ),
    .img_mounted     ( mc_img_mounted ),
    .img_size        ( mc_img_size ),
    .img_readonly    ( ),
    .mount_state_m   ( mc_state )
);

// ----------------------------------------------------------------------
// HDV (read-only HD, PLAN_HDV_READONLY): hdd controller + bridge transfer
// ----------------------------------------------------------------------
// hdd (14M domain): the AppleWin ProDOS HDD interface, cycle-exact port of
// Apple-II_MiSTer rtl/hdd.vhd (differential proof: verilog/hdd_equivalence).
// Slot 7 per the machine decoder: $C0F0-$C0FF registers (devselect[7]) +
// $C700-$C7FF ROM (ioselect[7]) - the same layout MiSTer uses.
//
// hdv_bridge (74a + 14M domains): the hardwired sector mover (PLAN §4c).
// hdd pulses hdd_read/hdd_write on C0F0 execute; the bridge FSM arms
// 0x0180/0x0184 against the deferload HDV slot (id 2), stalls the 6502 via
// CPU_WAIT for the whole transfer, and walks the 512-byte sector buffer.
// Write-through (0.3.3, PLAN_HDV_WRITE_2026-11-04): the protect level
// comes from the combined "HDD" interact option (0x01F00010, cfg_hdd_word,
// PROTECTED BY DEFAULT via the 0..4 decode). One 74a-domain source, two
// consumers in different domains: hdv_bridge (74a) uses the raw decoded
// bit below (it already runs on clk_74a - no sync); hdd (14M) uses the
// synch_3 copy. The option is quasi-static (user toggles it from the
// OSD); a transient mixed state while toggling can at worst drop one
// hdd_write the hdd itself accepted - the bridge's drop branch consumes
// it cleanly, and no partial write is possible (0x0184 DMAs one atomic
// 512-byte sector). protect=1: hdd_write never fires (C0F0 WRITE
// returns 0x2B PROTECT) and the 0x0184 arm stays inert.
wire hdv_protect_m;
synch_3 #(.WIDTH(1)) u_hdv_protect_sync (
    .i(hdd_protect), .o(hdv_protect_m), .clk(clk_core_14318), .rise(), .fall()
);
wire        hdd_read, hdd_write;
wire [7:0]  hdd_dout;
wire [15:0] hdd_sector;
wire [8:0]  hdd_ram_addr;
wire [7:0]  hdd_ram_di, hdd_ram_do;
wire        hdd_ram_we;
wire        cpu_wait_hdd;
wire [31:0] hdv_ram_word;   // bridge readback window 0x01F01000-00F
wire [2:0]  hdv_state;
wire        hdv_fault;
wire [7:0]  hdv_fetch_cnt;
wire [7:0]  hdv_wrcnt_74;   // host read words of the last 0x0184 (want 128)
wire [7:0]  hdv_oobcnt_74;  // out-of-window reads of the last 0x0184 (= host start offset k, 2026-11-06 diagnostic)
wire        bridge_err_74;   // bridge drop/timeout fault pulse (74a)
wire        bridge_err_m;    // 2FF-synced to the machine domain for hdd
synch_3 #(.WIDTH(1)) u_bridge_err_sync (
    .i(bridge_err_74), .o(bridge_err_m), .clk(clk_core_14318), .rise(), .fall()
);

hdd u_hdd (
    .CLK_14M        ( clk_core_14318 ),
    // Boot Media = Floppy takes the whole card off the bus - including the
    // WRITE path (C0F0/C0F2/C0F3 writes must not arm a 0x0180 fetch while
    // the ROM believes slot 7 is empty; the read mux alone is not enough).
    .IO_SELECT      ( m_io_sel[7] & ~hd_off_m ),
    .DEVICE_SELECT  ( m_dev_sel[7] & ~hd_off_m ),
    .RESET          ( machine_reset ),
    .A              ( m_addr ),
    .RD             ( ~m_cpu_we ),
    .D_IN           ( m_ram_di ),
    .D_OUT          ( hdd_dout ),
    .sector         ( hdd_sector ),
    .hdd_read       ( hdd_read ),
    .hdd_write      ( hdd_write ),
    .hdd_mounted    ( hdv_mounted_m ),
    .hdd_protect    ( hdv_protect_m ),
    .bridge_fault   ( bridge_err_m ),
    .ram_addr       ( hdd_ram_addr ),
    .ram_di         ( hdd_ram_di ),
    .ram_do         ( hdd_ram_do ),
    .ram_we         ( hdd_ram_we )
);

// RD_PRIME_STAGE stage accounting (2026-11-20, post HW rolls 1-2): the
// M10K lane RAMs' registered read address provides the upstream 1-cycle
// stage, but it must NOT be the host-facing one: with RD_PRIME_STAGE=0
// (M10K output straight into this combinational bridge_rd_data mux)
// HDV writes corrupted on hardware - the Pocket host's sampling window
// (early in the 74a cycle, placement-dependent) does not see the M10K
// registered output as a stage, so the kept 128 landed 2 words early
// (roll 2: SmartportHD_test.HDV sector 2, file[x]=C[x+8]). SHIPPING =
// RD_PRIME_STAGE=1: the DUT's prime FF (a plain ALM register) is the
// host-facing stage - exactly the 0.3.5-0.4.1 silicon-proven form the
// framework's model-B prime+discard aligns to. (Pre-M10K combinational
// array: this same register WAS the +1 stage - 1 was its shipping value.)
// OOB_ENCODE follows OVL_DEBUG (0 in shipping).
hdv_bridge #(.OOB_ENCODE(OVL_DEBUG), .RD_PRIME_STAGE(1'b1)) u_hdv_bridge (
    .clk_74a        ( clk_74a ),
    .clk_14a        ( clk_core_14318 ),
    .reset_n        ( reset_n ),
    .bridge_wr      ( bridge_wr ),
    .bridge_addr    ( bridge_addr ),
    .bridge_wr_data ( bridge_wr_data ),
    .hdv_ram_word   ( hdv_ram_word ),
    .target_dataslot_read   ( target_dataslot_read ),
    .target_dataslot_write  ( target_dataslot_write ),
    .target_dataslot_done   ( target_dataslot_done ),
    .target_dataslot_err    ( target_dataslot_err ),
    .target_dataslot_id         ( target_dataslot_id ),
    .target_dataslot_slotoffset ( target_dataslot_slotoffset ),
    .target_dataslot_bridgeaddr ( target_dataslot_bridgeaddr ),
    .target_dataslot_length     ( target_dataslot_length ),
    .hdv_mounted    ( hdv_mounted_74 ),
    // 74a domain: the decoded protect bit (see the domain note above the hdd instance)
    .hdv_protect    ( hdd_protect ),
    .bridge_rd      ( bridge_rd ),
    .hdd_ram_addr   ( hdd_ram_addr ),
    .hdd_ram_di     ( hdd_ram_di ),
    .hdd_ram_do     ( hdd_ram_do ),
    .hdd_ram_we     ( hdd_ram_we ),
    .hdd_read       ( hdd_read ),
    .hdd_write      ( hdd_write ),
    .hdd_sector     ( hdd_sector ),
    .cpu_wait_hdd   ( cpu_wait_hdd ),
    .hdv_state      ( hdv_state ),
    .hdv_fault      ( hdv_fault ),
    .hdv_fetch_cnt  ( hdv_fetch_cnt ),
    .hdv_wrcnt      ( hdv_wrcnt_74 ),
    .hdv_oobcnt     ( hdv_oobcnt_74 ),
    .bridge_err     ( bridge_err_74 )
);

// CPU_WAIT (active-high = stall the 6502) for the whole HDV transfer
wire        cpu_wait_hdd_m;
synch_3 #(.WIDTH(1)) u_hdd_wait_sync (
    .i(cpu_wait_hdd), .o(cpu_wait_hdd_m), .clk(clk_core_14318), .rise(), .fall()
);

// HDV bridge diagnostics for the on-screen debug line (74a -> 14M):
// {cpu stalled now, fetch/write timeout fault, FSM state, last host err,
// out-of-window read count of last 0x0184 (2026-11-06: want 0 - equals the
// host's start offset k), host read words of last 0x0184 (want 128),
// completed-fetch count}. The 10 s window renders it as
// "HD=S F=F N=NN M=M W=NN K=NN" (see sdram_status_overlay.v). Bit[31] is the
// HDV MOUNTED state (hdv_size_q != 0) - the decisive 2026-11-02 hardware
// diagnostic: N=0+F=0+E=0+M=0 => every fetch dropped as not-mounted;
// N=0+M=1 => the driver never armed a 0x0180 at all.
wire [31:0] hd_dbg_74 = {hdv_mounted_74, hdv_fault, hdv_state,
                         target_dataslot_err, hdv_oobcnt_74, hdv_wrcnt_74, hdv_fetch_cnt};
wire [31:0] hd_dbg_m;
synch_3 #(.WIDTH(32)) u_hd_dbg_sync (
    .i(hd_dbg_74), .o(hd_dbg_m), .clk(clk_core_14318), .rise(), .fall()
);

// PC snapshot (2026-11-02 hardware slowness diagnostic): the 6502 crawls
// (~1 HD block / 30 s) and sits on the Apple logo. Capture the program
// counter on the fetch phase (PHASE_ZERO) so the overlay can show where the
// CPU is sitting. m_addr is the CPU address bus (PC on fetch, data address
// on access); gating on m_pz isolates the PC. Same machine clock as the
// overlay - no CDC needed.
reg  [15:0] pc_snap_m;
always @(posedge clk_core_14318) begin
    if (m_pz)
        pc_snap_m <= m_addr;
end

// DATA-address snapshot (2026-11-02): the PC flickers between two states = a
// tight two-address loop, i.e. a soft-switch polling loop. Capture m_addr on
// the ACCESS phase (!PHASE_ZERO) - that is the data address the 6502 is
// reading/writing. If the loop polls a soft switch, this sits steady on that
// C0xx address and identifies exactly which switch never changes on the FPGA.
reg  [15:0] da_snap_m;
always @(posedge clk_core_14318) begin
    if (!m_pz)
        da_snap_m <= m_addr;
end

// ---- drive-activity diagnostics (M1 no-boot: where is it stuck?) ----
wire        drv_active;            // engine D1_ACTIVE (selected-drive motor)
wire        drv_motor;             // engine D1_MOTOR_ON (controller command)
wire        drv_step;              // engine D1_STEP (single-cycle step event)
wire        drv_trk0;              // engine D1_TRACK0 (track-0 press pulse)
wire        drv_io;                // engine D1_IO (read-flux/write-cell activity)
reg  [23:0] drv_reads;             // cumulative sd_buff_wr bytes (saturating)
always @(posedge clk_core_14318 or posedge machine_reset) begin
    if (machine_reset)
        drv_reads <= 24'd0;
    else if (drv_reads != 24'hFFFFF)
        drv_reads <= woz_sd_buff_wr ? drv_reads + 24'd1 : drv_reads;
end

// ---- on-screen diagnostic (temporary, M0 only) ----
wire [23:0] ovl_rgb;
// J11 (2026-10-25): overlay visibility = a fixed window after each machine
// reset, re-arming on every reset including "Reboot on disk change" cold
// reboots. Window length is now the OVL_DBG_WIN_CYCLES parameter (default
// 10 s - the old hardwired 0x3FFFFF was ~0.29 s, too short to photograph;
// the "4.7 s" comment that preceded it was already stale). The owner can
// shorten it if the boot screen feels "always on".
// Machine-domain only - no bridge read-back (J7/J9 two-line mystery).
// 0.2.6: the OSK-visible escape hatch (J11: "keyboard open shows diagnostics
// at any time") is REMOVED per owner request - while the on-screen keyboard
// is open the screen belongs to the keyboard; the same diagnostics remain
// available in the 0xF9xxxxxx bridge debug reads.
reg  [27:0] dbg_win_cnt = 28'd0;
always @(posedge clk_core_14318)
    if (machine_reset) dbg_win_cnt <= 28'd0;
    else if (dbg_win_cnt != OVL_DBG_WIN_CYCLES) dbg_win_cnt <= dbg_win_cnt + 28'd1;
// ---- savestate progress -> on-screen SS line (2026-11-15 save-fail phase ID) ----
// savestate_status is assembled in the 74a domain (near the savestate wiring
// above); sync it to the machine domain for the overlay. While a savestate op
// is active (busy[17]) or has finished (done[16]) hold the overlay open so a
// stuck walk FREEZES on the SS row (B/S/W=NNNN names the stalled word) and a
// completed walk shows D=1 (bug is then in the host read phase). Debug builds
// only - the SS row and every debug line are behind OVL_DEBUG in the overlay.
wire [31:0] ss_status_m;
synch_3 #(.WIDTH(32)) u_ss_status_sync (
    .i(savestate_status), .o(ss_status_m), .clk(clk_core_14318), .rise(), .fall()
);
wire        ovl_ss_en = ss_status_m[17] || ss_status_m[16];   // busy | done
wire        ovl_debug_en = (dbg_win_cnt != OVL_DBG_WIN_CYCLES) || ovl_ss_en;   // SHIPPING (0.3.5):
                                   // post-reset visibility window (drive lamps) OR an active/
                                   // finished savestate op (2026-11-15). The 2026-11-07
                                   // always-on HDV diagnostic was reverted for the shipping build.

sdram_status_overlay #(.SHOW_FP(FP_DIAG), .OVL_DBG(OVL_DEBUG || OVL_SS_DIAG),
                       .OVL_SS_ONLY(OVL_SS_ONLY), .SIM_TAP(SIM_TAP)) ovl (
    .clk(clk_core_14318), .reset(machine_reset),
    // sel_* (NTSC): RGB and its own blanking travel together - the overlay must
    // be positioned by the same blanking that produced the pixels.
    // debug_en (main, J11): overlay visibility = OSK visible OR the OVL_DBG_WIN_CYCLES post-reset window.
    .rgb_in(osk_rgb24), .hbl(sel_hbl), .vbl(sel_vbl),
    .debug_en(ovl_debug_en),
    .rgb_out(ovl_rgb),
    .res_valid_m(stor_res_valid_m), .res_code_m(stor_res_code_m),
    .res_fail_m(stor_res_fail_m), .res_crc_m(stor_res_crc_m),
    .res_nbytes_m(stor_res_nbytes_m),
    // image fingerprint (lines 8-11, shown only when FP_DIAG=1; last latched verify pass)
    .fp_first(stor_fp_first_m), .fp_last(stor_fp_last_m),
    .fp_w(stor_fp_w_m),
    .dbg_rc_m(stor_dbg_rc_m),
    // bit2=S(verifier stuck), bit1=T(store timeout), bit0=O(FIFO overflow) -
    // the overlay's interpretation; an earlier revision had O and S swapped
    .dbg_fl_m({stor_vstuck, stor_timeout_m, stor_ovf_m}),
    .stage_m(stor_stage_m),
    .drv_mounted(mc_img_mounted),
    .drv_active(drv_active),
    .drv_motor(drv_motor),
    .drv_reads(drv_reads),
    .drv_mstate(mc_state),
    .drv_ack(woz_sd_ack),
    .drv_tfault(woz_transport_fault),
    .drv_rdreq(woz_sd_rd),
    .hd_dbg_m(hd_dbg_m),
    .hdv_load_act(hdv_load_act),
    // LOADING HD diagnostic line (fix #7): age / reboots / fetches / size-moves
    .hdv_age_s(hdv_age_s),
    .hdv_reb_tot(hdv_reb_tot),
    .hdv_fetch_d(hd_dbg_m[7:0]),
    .hdv_sz_moves(hdv_sz_moves),
    .pc_dbg(pc_snap_m),
    .da_dbg(da_snap_m),
    // Step 0 stick-liveness probe: raw synced left-stick bytes + ever-moved latch
    .joy_x_dbg(cont1_joy_m[7:0]),
    .joy_y_dbg(cont1_joy_m[15:8]),
    .joy_ever(joy_ever_m),
    // savestate progress (2026-11-15): machine-domain sync of savestate_status
    .ss_word(ss_status_m[15:0]),
    .ss_busy(ss_status_m[17]),
    .ss_done(ss_status_m[16]),
    .ss_stall(ss_status_m[18])
);


    
endmodule
