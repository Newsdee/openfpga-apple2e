//
// apple2e_osk.v - on-screen keyboard for the Pocket Apple IIe core
//
// Self-contained OSK: APF buttons -> virtual_keyboard_controller ->
// virtual_keyboard_overlay (composited over the machine's 1-bit video in
// the 14.318 MHz domain) + keyboard.v (OSK/PS2 -> Apple II K/READ_KEY
// interface). All MiSTer OSK RTL is byte-identical (machine/ folder).
//
// Button map (cont1, per the APF key bitmap, remapped 2026-10-17):
//   D-pad [3:0]  cursor (with repeat + snap, in the controller)
//   face-A       press the selected key
//   start [15]   toggle OSK on/off            (controller: visibility)
//   face-X       space press
//   face-Y       enter (commands-page confirm)
//   face-select [14]  transparency cycle
//   trig-L1 [8]  overlay position (top/bottom)
//   (no physical PS/2 on the Pocket: ps2_key = 0; OSK is the only key path)
//
// Debug: while the OSK is open, a 16-pixel button-indicator strip is
// drawn in the panel's bottom margin (panel lines 92..93): one 2-px
// block per cont1 bit, lit while that button reads pressed. This is
// the on-hardware polarity/bit-map diagnostic (see PLAN_POCKET_CORE.md
// P2b).
//
// The overlay is full-color (cream panel, colored Apple badges); the
// Pocket P2a video is monochrome, so the composited result is collapsed
// back to 1 bit on the R-channel threshold (bit 17): panel/border ->
// white, key wells/lines -> black. Identical to the pre-OSK 1-bit video
// everywhere outside the panel.
//
`default_nettype none

module apple2e_osk #(
    // RGB_IN=1: composite the OSK over a supplied 24-bit RGB background instead
    // of expanding the 1-bit `video_in` internally. This is what the NTSC color
    // path needs (plan §5 N2 step 2: "make OSK RGB input compatible with every
    // caller"). Default 0 keeps every existing instantiation - apf_stream_proto_top,
    // apple2e_core_top, tb_apf_video, tb_p2b_shots, tb_phase2_shots and the
    // simulation runners - bit-for-bit unchanged; they simply omit the port and
    // the parameter, and `rgb_in` reads as unconnected/z without being used.
    // (Wording note: do not begin a comment line with the word "verilator" -
    // the tool parses `// verilator ...` as a lint pragma and errors out with
    // BADVLTPRAGMA. This comment was rewritten for exactly that reason.)
    parameter RGB_IN = 1'b0
) (
    input  wire        clk,          // 14.318 MHz (machine domain)
    input  wire        reset,        // machine reset
    input  wire [31:0] cont1_key,    // APF pad domain (74.25 MHz) - synced internally
    // Docked USB HID keyboard (framework PAD bus, Player-3 slot, type 4).
    // See the sync/gate block below (PLAN_USB_KEYBOARD_2026-11-02.md).
    input  wire [31:0] cont3_key,    //   [31:28] controller type (4 = HID kbd), [15:8] modifier byte
    input  wire [31:0] cont3_joy,    //   HID usage codes 1-4 (6-bit slots)
    input  wire [15:0] cont3_trig,   //   HID usage codes 5-6
    // machine video (1-bit, 14.318 domain)
    input  wire        video_in,     //   native 1-bit video
    input  wire        hblank,
    input  wire        vblank,
    // externally composited background (RGB_IN=1 only). Must be pixel-aligned
    // with hblank/vblank: RGB and its own blanking travel together, so the NTSC
    // path supplies the pipeline's HBL_O/VBL_O, not the raw machine flags.
    input  wire [23:0] rgb_in,
    output wire        video_out,    //   OSK-composited 1-bit video
    output wire [23:0] video_rgb24,  //   OSK-composited 24-bit RGB (Phase 2 streaming)
    // Apple II keyboard interface (to the machine core)
    output wire [7:0]  K,
    input  wire        reads,      // machine-driven read strobe (clears the key)
    output wire        akd,
    // Apple-button state -> machine GAMEPORT[1]/[2] (cold/warm/self-test)
    output wire        open_apple,
    output wire        closed_apple,
    // OSK command (warm/cold) reset - OR into the machine reset
    output wire        command_reset,
    // OSK visibility (Start toggle) - the top freezes (not zeroes) the
    // joystick/paddle path while the OSK is on screen
    output wire        osk_visible,
    // joy2key (2026-10-26, PLAN_JOY2KEY_2026-10-26.md): gamepad -> Apple II
    // keystrokes. The top's joy_to_key instance drives these; kbd injects
    // them independently of the OSK/virtual path (the JOY_TO_KEY macro is
    // defined in the QSF / Verilator build). The top gates the feature's
    // enable, so this is a straight pass-through.
    input  wire [6:0]  joy_key_code,
    input  wire        joy_key_press,
    // .a2o command-overlay interface (from a2o_loader, machine domain).
    // The game controller dispatches the key from the text cache (not the
    // loader's global descriptor read), so the pg_count/cmd_key/cmd_idx
    // descriptor ports are no longer needed here.
    input  wire        a2o_valid,
    input  wire [3:0]  a2o_page_count,
    // .a2o text-cache byte-port interface (loader <-> cache, machine domain)
    input  wire        a2o_byte_busy,
    input  wire        a2o_pub_toggle,
    input  wire [10:0] a2o_pg_start,
    // Registered copy of the loader's pg_idx (the descriptors settle one
    // machine cycle after pg_idx changes); the text cache gates its S_WAIT
    // on pg_idx_r == page_idx so a page change cannot walk the previous
    // page's start address. The top wires this from a2o_loader.pg_idx_r.
    input  wire [2:0]  a2o_pg_idx_r,
    input  wire [7:0]  a2o_byte_q,
    output wire [10:0] a2o_byte_addr,
    // Selected game page (controller-owned). The top feeds this to
    // a2o_loader.pg_idx so the loader's pg_start descriptor follows the
    // page the text cache requests (page N must not read page 0's start).
    output wire [2:0]  a2o_page_idx
);

    // ------------------------------------------------------------------
    // APF key CDC: 3-stage sync (pad domain -> 14.318), same pattern as
    // the myc64 reference core.
    // ------------------------------------------------------------------
    reg [31:0] cont1_key_s1;
    reg [31:0] cont1_key_s2;
    reg [31:0] cont1_key_s3;
    always @(posedge clk) begin
        cont1_key_s1 <= cont1_key;
        cont1_key_s2 <= cont1_key_s1;
        cont1_key_s3 <= cont1_key_s2;
    end

    // ------------------------------------------------------------------
    // Docked USB HID keyboard (cont3, type 4) -> PS/2 set-2.
    //
    // The PAD bus delivers a docked keyboard as a raw USB HID report split
    // across three words (openFPGA framework):
    //   cont3_key[31:28] = controller type (4 = USB HID keyboard)
    //   cont3_key[15:8]  = 8-bit modifier byte
    //   cont3_joy (slots 1-4) + cont3_trig (slots 5-6) = up to 6 usage codes
    // HID has NO break codes and NO auto-repeat: the report is a set-snapshot,
    // so hid_to_ps2 diffs consecutive reports for make/break, and typematic
    // comes from the oskc staged-repeat engine downstream.
    //
    // CDC: 2FF-sync each word (pad/74a -> 14.318). The same quasi-static
    // assumption justified for cont1_key's 3FF above applies (KB-009): the
    // pad posts a report atomically, then it is stable for the (multi-ms)
    // time until the next report, so a 2-stage sync suffices; the gate below
    // additionally guards a torn crossing.
    // ------------------------------------------------------------------
    reg [31:0] ck_s1, ck_s2;
    reg [31:0] cj_s1, cj_s2;
    reg [15:0] ct_s1, ct_s2;
    always @(posedge clk) begin
        ck_s1 <= cont3_key;  ck_s2 <= ck_s1;
        cj_s1 <= cont3_joy;  cj_s2 <= cj_s1;
        ct_s1 <= cont3_trig; ct_s2 <= ct_s1;
    end

    // Report stabilization: latch a snapshot only after all three synced words
    // have held unchanged for RPT_STABLE+1 (4) cycles. A torn multi-bit pad
    // crossing (the three words are not atomic relative to our clock) would
    // otherwise be latched mid-transition and - since hid_to_ps2 edge-detects
    // report changes - post a phantom make/break pair.
    localparam [1:0] RPT_STABLE = 2'd3;
    reg [31:0] ck_prev, ck_snap, cj_prev, cj_snap;
    reg [15:0] ct_prev, ct_snap;
    reg [1:0]  rpt_stable_cnt;
    always @(posedge clk or posedge reset) begin
        if (reset) begin
            ck_prev <= 32'd0;  cj_prev <= 32'd0;  ct_prev <= 16'd0;
            ck_snap <= 32'd0;  cj_snap <= 32'd0;  ct_snap <= 16'd0;
            rpt_stable_cnt <= 2'd0;
        end else begin
            if (ck_s2 != ck_prev || cj_s2 != cj_prev || ct_s2 != ct_prev) begin
                rpt_stable_cnt <= 2'd0;
                ck_prev <= ck_s2;
                cj_prev <= cj_s2;
                ct_prev <= ct_s2;
            end else if (rpt_stable_cnt != RPT_STABLE) begin
                rpt_stable_cnt <= rpt_stable_cnt + 2'd1;
            end
            if (rpt_stable_cnt == RPT_STABLE) begin
                ck_snap <= ck_s2;
                cj_snap <= cj_s2;
                ct_snap <= ct_s2;
            end
        end
    end

    // Type gate: only a type-4 report is a USB HID keyboard. Any other type
    // (including 0 = nothing plugged in) presents an all-zero idle report so
    // held keys break cleanly on hot-unplug - no stuck keys.
    wire        kbd_active = (ck_snap[31:28] == 4'h4);
    wire [31:0] hid_joy    = kbd_active ? cj_snap : 32'd0;
    wire [15:0] hid_trig   = kbd_active ? ct_snap : 16'd0;
    wire [7:0]  hid_mods   = kbd_active ? ck_snap[15:8] : 8'd0;

    wire [10:0] ps2_usb;
    hid_to_ps2 u_hid_to_ps2 (
        .clk(clk),
        .reset(reset),
        .joy(hid_joy),
        .trig(hid_trig),
        .mods(hid_mods),
        .ps2_key(ps2_usb)
    );

    // ------------------------------------------------------------------
    // APF buttons -> controller joystick[11:0]
    //   dpad NOTE: the controller's joystick[3:0] convention is
    //   [0]=right [1]=left [2]=down [3]=up (see its requested_direction),
    //   while APF cont1 bits are [0]=up [1]=down [2]=left [3]=right -
    //   the dpad nibble is therefore bit-reversed.
    //   [4] fire (face-A)
    //   [6] visibility = start [15]       [7] transparency = select [14]
    //   [8] move (top/bottom) = trig-L1 [8]   [9] enter (trig-R1)
    //   [10] space (face-X)                [5] back (face-Y)
     //   [11] shift hold (face-B) - level OR-ed into shift_active (2026-12-20)
    // ------------------------------------------------------------------
    wire [11:0] btn_raw = {
        cont1_key_s3[5],   // [11] shift hold     (face-B)
        cont1_key_s3[6],   // [10] space          (face-X)
        cont1_key_s3[9],   // [9]  enter          (trig-R1)
        cont1_key_s3[8],   // [8]  move           (trig-L1)
        cont1_key_s3[14],  // [7]  transparency   (face-select)
        cont1_key_s3[15],  // [6]  visibility     (start) - OSK on/off
        cont1_key_s3[7],   // [5]  back arrow     (face-Y)
        cont1_key_s3[4],   // [4]  fire           (face-A)
        cont1_key_s3[0],   // [3]  up (APF bit 0)
        cont1_key_s3[1],   // [2]  down (APF bit 1)
        cont1_key_s3[2],   // [1]  left (APF bit 2)
        cont1_key_s3[3]    // [0]  right (APF bit 3)
    };

    // ------------------------------------------------------------------
    // Button input cleanup, two stages:
    //  1) DEBOUNCE - accept a transition only after the bit has been
    //     stable for ~1.4 ms (filters fast contact bounce).
    //  2) PRESS LATCH + release confirmation - the signal the OSK
    //     controller actually sees. Each button RISES on the first
    //     stable press, STAYS latched while held (any dip shorter
    //     than BTN_RELEASE_CNT is ignored), and only FALLS once the
    //     button has been stably low for ~30 ms. The controller is
    //     edge-triggered and re-arms its key on every falling edge,
    //     so an oscillating delivered signal (slow bounce, host
    //     re-delivery, glitch) would otherwise type the same key
    //     many times (the on-hardware "one press, whole rows of the
    //     same key" report). The latch makes one physical press =
    //     exactly one 0->1 and one 1->0, however the raw signal
    //     wobbles in between.
    // ------------------------------------------------------------------
    localparam [15:0] BTN_DEBOUNCE_CNT = 16'h5000;    // ~1.4 ms
    reg  [11:0] btn_stable = 12'h0;
    reg  [15:0] btn_cnt [0:11];
    localparam [20:0] BTN_RELEASE_CNT = 21'd430_000;  // ~30 ms
    reg  [11:0] btn_latched = 12'h0;
    reg  [20:0] btn_rel [0:11];
    integer bi;
    always @(posedge clk) begin
        for (bi = 0; bi < 12; bi = bi + 1) begin
            if (btn_raw[bi] !== btn_stable[bi]) begin
                if (btn_cnt[bi] == BTN_DEBOUNCE_CNT - 16'd1)
                    btn_stable[bi] <= btn_raw[bi];
                else
                    btn_cnt[bi] <= btn_cnt[bi] + 16'd1;
            end else begin
                btn_cnt[bi] <= 16'h0;
            end
        end
    end
    always @(posedge clk) begin
        for (bi = 0; bi < 12; bi = bi + 1) begin
            if (btn_stable[bi]) begin
                btn_latched[bi] <= 1'b1;
                btn_rel[bi] <= 21'd0;
            end else if (btn_latched[bi]) begin
                if (btn_rel[bi] == BTN_RELEASE_CNT - 21'd1)
                    btn_latched[bi] <= 1'b0;
                else
                    btn_rel[bi] <= btn_rel[bi] + 21'd1;
            end
        end
    end
    wire [11:0] osk_joystick = btn_latched;

    // OSK enable: toggled by the controller's enabled_toggle pulse
    // (START press; the former face-B note was stale - face B is now the
     // shift-hold button at joystick[11]), cleared on machine reset.
    reg osk_en;
    wire osk_enabled_toggle;
    always @(posedge clk or posedge reset) begin
        if (reset) osk_en <= 1'b0;
        else if (osk_enabled_toggle) osk_en <= ~osk_en;
    end

    // Visibility to the top (joystick gate). osk_en is machine-domain,
    // so no synchronisation is needed.
    assign osk_visible = osk_en;

    // ------------------------------------------------------------------
    // controller (cursor state machine + virtual key events)
    // ------------------------------------------------------------------
    wire [10:0] kb_ps2;
    wire        kb_active;
    wire        kb_commands;
    wire [2:0]  kb_row;
    wire [3:0]  kb_col;
    wire        kb_shift, kb_ctrl, kb_caps;
    wire        kb_shift_a, kb_ctrl_a;
    wire        kb_open_apple, kb_closed_apple;
    wire        kb_v_event, kb_v_pressed;
    wire [6:0]  kb_v_code;
    // .a2o game-mode seam (canonical controller hook <-> a2o_game_ctrl)
    wire        game_active, game_on_cmd;
    wire        game_nav_left, game_nav_right, game_nav_up, game_nav_down;
    wire        game_confirm_pressed, game_confirm_released;
    wire [6:0]  game_key;
    wire        game_press, game_release;
    wire [2:0]  game_page_idx;
    wire [3:0]  game_cell;
    wire        game_seq_busy;  // dispatch in flight -> SELECT gate (v3 M1)

    // loader page-descriptor index (see a2o_page_idx port)
    assign a2o_page_idx = game_page_idx;

    virtual_keyboard_controller oskc (
        .clk(clk),
        .reset(reset),
        .ps2_key(ps2_usb),            // docked USB HID keyboard (cont3, type 4); idle 11'h0 when absent
        .joystick(osk_joystick),
        .joystick_analog(16'h0),
        .enabled(osk_en),
        .filtered_ps2_key(kb_ps2),
        .active(kb_active),
        .commands_page(kb_commands),
        .selected_row(kb_row),
        .selected_col(kb_col),
        .shift_latched(kb_shift),
        .control_latched(kb_ctrl),
        .caps_latched(kb_caps),
        .shift_active(kb_shift_a),
        .control_active(kb_ctrl_a),
        .enabled_toggle(osk_enabled_toggle),
        .open_apple(kb_open_apple),
        .closed_apple(kb_closed_apple),
        .transparency_cycle(kb_transp_cycle),
        .overlay_top(osk_ov_top_w),
        .virtual_event(kb_v_event),
        .virtual_pressed(kb_v_pressed),
        .virtual_code(kb_v_code),
        .command_reset(command_reset),
        .a2o_valid(a2o_valid),
        .a2o_key(game_key),
        .a2o_press(game_press),
        .a2o_release(game_release),
        .game_on_cmd(game_on_cmd),
        .game_seq_busy(game_seq_busy),
        .game_active(game_active),
        .game_nav_left(game_nav_left),
        .game_nav_right(game_nav_right),
        .game_nav_up(game_nav_up),
        .game_nav_down(game_nav_down),
        .game_confirm_pressed(game_confirm_pressed),
        .game_confirm_released(game_confirm_released)
    );

    // .a2o game-page focus graph + single-key dispatch (Pocket-local). The
    // canonical controller above stays the sole virtual_event owner.
    // .a2o game controller: dispatches the key from the SAME current-page
    // text cache that supplies the visible label (cache_valid / cmd_count /
    // cmd_key_b), so the highlighted label and the delivered key cannot
    // disagree after paging or replacing a profile.
    a2o_game_ctrl a2o_game (
        .clk(clk),
        .reset(reset),
        .game_active(game_active),
        .nav_left(game_nav_left),
        .nav_right(game_nav_right),
        .nav_up(game_nav_up),
        .nav_down(game_nav_down),
        .confirm_pressed(game_confirm_pressed),
        .confirm_released(game_confirm_released),
        .profile_valid(a2o_valid),
        .page_count(a2o_page_count),
        .cache_valid(a2o_cache_valid),
        .cmd_count(a2o_cmd_count),
        .cmd_key_b(a2o_cmd_key_b),
        .cmd_key2_b(a2o_cmd_key2_b),
        .cmd_klen_b(a2o_cmd_klen_b),
        .cmd_keyseq_b(a2o_cmd_keyseq_b),
        // M4c paced-dispatch handshake, straight from the keyboard instance:
        // K[7] = key_ready (the latched virtual key is pending), K[6:0] = its
        // code, reads = the machine read strobe that consumes it. Both are
        // machine-domain (this module runs on clk = 14.318 MHz), so no CDC.
        .kbd_key_ready(K[7]),
        .kbd_key_code(K[6:0]),
        .kbd_reads(reads),
        .a2o_key(game_key),
        .a2o_press(game_press),
        .a2o_release(game_release),
        .game_abort(a2o_game_abort),
        .page_idx(game_page_idx),
        .gcell(game_cell),
        .on_cmd(game_on_cmd),
        .seq_busy(game_seq_busy)
    );

    // ------------------------------------------------------------------
    // On-hardware diagnostic: key-press EVENT counter
    // Edge-detect kb_v_event (the controller toggles it once per press
    // and once per release) and count the press edges. Rendered in the
    // panel's bottom margin (see dbg_cnt_row below). ONE physical A-tap
    // must yield exactly 1 event:
    //   count == 1  -> button side is clean; the screen-flood comes
    //                  downstream (the machine re-reading one key)
    //   count > 5   -> the delivered button signal is oscillating;
    //                  the events are real (upstream: button/CDC)
    // ------------------------------------------------------------------
    reg  [7:0] key_press_cnt = 8'd0;
    reg        kb_v_event_d  = 1'b0;
    reg        kb_active_d   = 1'b0;
    wire       kb_v_event_edge = kb_v_event ^ kb_v_event_d;
    always @(posedge clk or posedge reset) begin
        if (reset) begin
            key_press_cnt <= 8'd0;
            kb_v_event_d  <= 1'b0;
            kb_active_d   <= 1'b0;
        end else begin
            kb_v_event_d <= kb_v_event;
            kb_active_d  <= kb_active;
            if (kb_active && !kb_active_d)
                key_press_cnt <= 8'd0;                // OSK just opened
            else if (kb_v_event_edge && kb_v_pressed)
                key_press_cnt <= key_press_cnt + 8'd1;
        end
    end
    wire key_press_many = (key_press_cnt > 8'd5);

    // ------------------------------------------------------------------
    // keyboard (OSK/PS2 -> Apple II K/READ_KEY/AKD)
    // ------------------------------------------------------------------
    wire kb_soft_reset;
    wire kb_video_toggle, kb_palette_toggle;
    keyboard kbd (
        .PS2_Key(kb_ps2),
        .virtual_active(kb_active),
        .virtual_event(kb_v_event),
        .virtual_pressed(kb_v_pressed),
        .virtual_code(kb_v_code),
        .virtual_control(kb_ctrl_a),
        .virtual_open_apple(kb_open_apple),
        .virtual_closed_apple(kb_closed_apple),
        .CLK_14M(clk),
        .reset(reset),
        .reads(reads),
        .K(K),
        .akd(akd),
        .open_apple(open_apple),
        .closed_apple(closed_apple),
        .soft_reset(kb_soft_reset),
        .video_toggle(kb_video_toggle),
        .palette_toggle(kb_palette_toggle),
        .joy_key_code(joy_key_code),
        .joy_key_press(joy_key_press)
    );

    // ------------------------------------------------------------------
    // video: 1-bit -> RGB -> OSK overlay -> 1-bit (R-channel threshold)
    // ------------------------------------------------------------------
    // transparency level: cycles 00 (opaque) -> 01 (25%) -> 10 (50%) ->
    // 11 (75%) on each controller transparency pulse (face-select) -
    // the same integration MiSTer does into its status[41:40]
    reg     [1:0] transp;
    wire          kb_transp_cycle;
    always @(posedge clk) begin
        if (kb_transp_cycle) transp <= transp + 1'b1;
    end

    // Background select. With RGB_IN=0 this is byte-for-byte the original
    // expression, so the monochrome fallback path is unchanged; with RGB_IN=1
    // the caller supplies the background (NTSC-decoded RGB, or the same mono
    // expansion computed one level up - see apf_stream_video_top.v).
    wire [23:0] m_rgb_mono = video_in ? 24'hFFFFFF : 24'h000000;
    wire [23:0] m_rgb = RGB_IN ? rgb_in : m_rgb_mono;
    wire [23:0] osk_rgb;
    wire        osk_font_alt, osk_font_lcase;
    wire [6:0]  osk_font_char;
    wire [2:0]  osk_font_row;
    wire [7:0]  osk_font_data;
    wire        osk_ov_top_w;

    // second font ROM instance for the OSK glyphs (the machine core has
    // its own inside video_generator.v; same ROM image, separate port)
    apple2_font_rom osk_fontrom (
        .CLK_14M(clk),
        .ROMSWITCH(1'b1),   // US font bank (donor default "Video Rom,US"; UK "LOCAL" bank is 1'b0)
        .alternate_character(osk_font_alt),
        .lowercase_character(osk_font_lcase),
        .character_code(osk_font_char),
        .glyph_row(osk_font_row),
        .ioctl_addr(25'b0),
        .ioctl_data(8'b0),
        .ioctl_wr(1'b0),
        .glyph_data(osk_font_data)
    );

    // .a2o Game-panel text cache: walks the published page into registers the
    // overlay reads combinationally (Pocket-local, outside machine/)
    wire        a2o_cache_valid;
    wire [4:0]  a2o_name_len;
    wire [127:0] a2o_name_b;      // 16 name bytes, byte i at [8i +: 8]
    wire [3:0]  a2o_cmd_count;    // commands on the page, 1..12
    wire [95:0]  a2o_cmd_key_b;    // 12 x 8-bit keys, cmd c at [8c +: 8]
    wire [95:0]  a2o_cmd_key2_b;   // 2nd keys; 0 when the cmd has one key
    wire [47:0]  a2o_cmd_klen_b;   // 12 x 4-bit key counts (v3 M3): 0 = display-only
    wire [767:0] a2o_cmd_keyseq_b; // 12 x 8 keys (M4b): full sequences for paced dispatch
    wire         a2o_game_abort;   // paced-sequence timeout pulse (M4c) -> overlay blink (M4d)
    wire [59:0]  a2o_cmd_len_b;    // 12 x 5-bit lengths, [5c +: 5]
    wire [1535:0] a2o_cmd_lbl_b;   // 12 cmds x 16 label bytes, [128c + 8j +: 8]
    a2o_text_cache a2o_text (
        .clk(clk),
        .reset(reset),
        .profile_valid(a2o_valid),
        .byte_busy(a2o_byte_busy),
        .pub_toggle(a2o_pub_toggle),
        .page_idx(game_page_idx),
        .pg_idx_r(a2o_pg_idx_r),
        .pg_start(a2o_pg_start),
        .byte_q(a2o_byte_q),
        .byte_addr(a2o_byte_addr),
        .cache_valid(a2o_cache_valid),
        .name_len(a2o_name_len),
        .name_b(a2o_name_b),
        .cmd_count(a2o_cmd_count),
        .cmd_key_b(a2o_cmd_key_b),
        .cmd_key2_b(a2o_cmd_key2_b),
        .cmd_klen_b(a2o_cmd_klen_b),
        .cmd_keyseq_b(a2o_cmd_keyseq_b),
        .cmd_len_b(a2o_cmd_len_b),
        .cmd_lbl_b(a2o_cmd_lbl_b)
    );

    virtual_keyboard_overlay oskov (
        .clk(clk),
        .reset(reset),
        .active(kb_active),
        .commands_page(kb_commands),
        .selected_row(kb_row),
        .selected_col(kb_col),
        .shift_latched(kb_shift_a),
        .control_latched(kb_ctrl_a),
        .caps_latched(kb_caps),
        .open_apple(kb_open_apple),
        .closed_apple(kb_closed_apple),
        .transparency(transp),          // cycled by face-select
        .overlay_top(osk_ov_top_w),
        .pixel_clock_double(1'b1),     // full 560-px raster: each font bit
                                       // renders individually (8-column
                                       // glyphs; pcd=0 OR-compresses 2 bits
                                       // per column - "I" rendered as "C")
        .hblank(hblank),
        .vblank(vblank),
        .rgb_in(m_rgb),
        .font_alternate(osk_font_alt),
        .font_lowercase(osk_font_lcase),
        .font_character(osk_font_char),
        .font_row(osk_font_row),
        .font_data(osk_font_data),
        .game_page(game_active),
        .game_cell(game_cell),
        .game_page_idx(game_page_idx),
        .game_page_count(a2o_page_count),
        .game_cache_valid(a2o_cache_valid),
        .game_name_len(a2o_name_len),
        .game_name_b(a2o_name_b),
        .game_cmd_count(a2o_cmd_count),
        .game_cmd_key_b(a2o_cmd_key_b),
        .game_cmd_klen_b(a2o_cmd_klen_b),
        .game_cmd_len_b(a2o_cmd_len_b),
        .game_cmd_lbl_b(a2o_cmd_lbl_b),
        .game_abort(a2o_game_abort),
        .rgb_out(osk_rgb)
    );

    // controller overlay_top output drives the overlay position input
    // 1-bit collapse on the R-channel threshold (see header)
    //
    // Debug button-indicator strip: while the OSK is open, 16 2-px blocks
    // (1-px gap) in the panel's empty bottom margin (panel lines 92..93)
    // light up for each cont1 bit that reads pressed - the on-hardware
    // polarity/bit-map diagnostic.
    localparam [9:0] DBG_PANEL_X = 10'd4;   // = overlay PANEL_X default
    reg  [9:0] dbg_x;
    reg  [7:0] dbg_y;
    reg        dbg_hbl_d, dbg_vbl_d;
    always @(posedge clk) begin
        dbg_hbl_d <= hblank;
        dbg_vbl_d <= vblank;
        if (hblank) dbg_x <= 10'd0;        // line start
        else dbg_x <= dbg_x + 1'b1;
        if (!hblank && dbg_hbl_d && !vblank) dbg_y <= dbg_y + 1'b1;
        if (dbg_vbl_d && !vblank) dbg_y <= 8'd0;   // VBL->active: line 0
    end
    wire [7:0] dbg_panel_y = osk_ov_top_w ? 8'd0 : 8'd94;
    wire       dbg_strip   = kb_active
                           && ((dbg_y == dbg_panel_y + 8'd92) ||
                               (dbg_y == dbg_panel_y + 8'd93))
                           && (dbg_x >= DBG_PANEL_X)
                           && (dbg_x <  DBG_PANEL_X + 10'd48);
    // 3-px grouping: btn = (x - PANEL_X) / 3  (0..15)
    wire [3:0] dbg_btn = (dbg_x - DBG_PANEL_X) / 3'd3;
    wire       dbg_lit = dbg_strip && cont1_key_s3[dbg_btn];

    // Key-press count row (panel lines 94..95, just below the button
    // strip): blocks 0..7 = key_press_cnt[7:0] in binary (block 0 =
    // bit 0, leftmost); blocks 8..15 = the "MANY" bar (all lit when
    // the count exceeds 5). Tap A once -> expect exactly ONE block lit
    // (block 0).
    wire [3:0] dbg_cnt_blk = (dbg_x - DBG_PANEL_X) / 3'd3;   // 0..15
    wire       dbg_cnt_row = kb_active
                           && ((dbg_y == dbg_panel_y + 8'd94) ||
                               (dbg_y == dbg_panel_y + 8'd95))
                           && (dbg_x >= DBG_PANEL_X)
                           && (dbg_x <  DBG_PANEL_X + 10'd48);
    wire       dbg_cnt_lit = dbg_cnt_row
                           && ((dbg_cnt_blk < 4'd8) ? key_press_cnt[dbg_cnt_blk[2:0]]
                                                    : key_press_many);

    assign video_out = osk_rgb[17] | dbg_lit | dbg_cnt_lit;
    assign video_rgb24 = osk_rgb;

endmodule
