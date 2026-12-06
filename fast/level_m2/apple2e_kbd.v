//
// apple2e_kbd.v - level_m2 keyboard path (add-only derivative of apple2e_osk.v)
//
// v3.2 scope: KEEP the keyboard path (USB HID -> hid_to_ps2 ->
// virtual_keyboard_controller -> keyboard -> Apple II K/READ_KEY/AKD), REMOVE
// the on-screen video overlay (virtual_keyboard_overlay + apple2_font_rom +
// a2o_game_ctrl + a2o_text_cache). This module is the OSK keyboard path only;
// the shipping apple2e_osk.v is left unmodified. The a2o game-panel ports are
// tied off (a2o_valid=0) since the a2o_loader is removed in the derivative.
//
// Self-contained keyboard path: APF buttons + docked USB HID keyboard ->
// virtual_keyboard_controller -> keyboard.v (Apple II K/READ_KEY interface).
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

module apple2e_kbd (
    input  wire        clk,          // 14.318 MHz (machine domain)
    input  wire        reset,        // machine reset
    input  wire [31:0] cont1_key,    // APF pad domain (74.25 MHz) - synced internally
    // Docked USB HID keyboard (framework PAD bus, Player-3 slot, type 4).
    // See the sync/gate block below (PLAN_USB_KEYBOARD_2026-11-02.md).
    input  wire [31:0] cont3_key,    //   [31:28] controller type (4 = HID kbd), [15:8] modifier byte
    input  wire [31:0] cont3_joy,    //   HID usage codes 1-4 (6-bit slots)
    input  wire [15:0] cont3_trig,   //   HID usage codes 5-6
    // Apple II keyboard interface (to the machine core)
    output wire [7:0]  K,
    input  wire        reads,      // machine-driven read strobe (clears the key)
    output wire        akd,
    // Apple-button state -> machine GAMEPORT[1]/[2] (cold/warm/self-test)
    output wire        open_apple,
    output wire        closed_apple,
    // OSK command (warm/cold) reset - OR into the machine reset
    output wire        command_reset,
    // joy2key (2026-10-26, PLAN_JOY2KEY_2026-10-26.md): gamepad -> Apple II
    // keystrokes. The top's joy_to_key instance drives these; kbd injects
    // them independently of the OSK/virtual path (the JOY_TO_KEY macro is
    // defined in the QSF / Verilator build). The top gates the feature's
    // enable, so this is a straight pass-through.
    input  wire [6:0]  joy_key_code,
    input  wire        joy_key_press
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
    // APF buttons -> controller joystick[10:0]
    //   dpad NOTE: the controller's joystick[3:0] convention is
    //   [0]=right [1]=left [2]=down [3]=up (see its requested_direction),
    //   while APF cont1 bits are [0]=up [1]=down [2]=left [3]=right -
    //   the dpad nibble is therefore bit-reversed.
    //   [4] fire (face-A)
    //   [6] visibility = start [15]       [7] transparency = select [14]
    //   [8] move (top/bottom) = trig-L1 [8]   [9] enter (trig-R1)
    //   [10] space (face-X)                [5] back (face-Y)
    // ------------------------------------------------------------------
    wire [10:0] btn_raw = {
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
    reg  [10:0] btn_stable = 11'h0;
    reg  [15:0] btn_cnt [0:10];
    localparam [20:0] BTN_RELEASE_CNT = 21'd430_000;  // ~30 ms
    reg  [10:0] btn_latched = 11'h0;
    reg  [20:0] btn_rel [0:10];
    integer bi;
    always @(posedge clk) begin
        for (bi = 0; bi < 11; bi = bi + 1) begin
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
        for (bi = 0; bi < 11; bi = bi + 1) begin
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
    wire [10:0] osk_joystick = btn_latched;

    // OSK enable: toggled by the controller's enabled_toggle pulse
    // (face-B press), cleared on machine reset.
    reg osk_en;
    wire osk_enabled_toggle;
    always @(posedge clk or posedge reset) begin
        if (reset) osk_en <= 1'b0;
        else if (osk_enabled_toggle) osk_en <= ~osk_en;
    end

    // (v3.2: osk_visible removed - the on-screen overlay is dropped; the
    // keyboard path no longer reports visibility to the top.)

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
    // v3.2: the a2o game-mode seam (game_* wires + a2o_page_idx assign) is
    // removed - the a2o_game_ctrl and the controller's a2o/game outputs are
    // dropped with the on-screen overlay.

    /* verilator lint_off PINMISSING */  // v3.2: dropped-overlay a2o/game outputs left unconnected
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
        // v3.2: transparency_cycle / overlay_top (video-only controller
        // outputs) left unconnected - the on-screen overlay is dropped.
        .virtual_event(kb_v_event),
        .virtual_pressed(kb_v_pressed),
        .virtual_code(kb_v_code),
        .command_reset(command_reset),
        // v3.2: the a2o game panel (a2o_game_ctrl + a2o_text_cache) is removed.
        // The controller's a2o/game INPUTS are tied to 0 (a2o_valid=0 keeps the
        // donor behaviour: game_page stays 0, so the a2o/game logic is inert).
        // The a2o/game OUTPUTS are left unconnected (legal).
        .a2o_valid(1'b0),
        .a2o_key(7'b0),
        .a2o_press(1'b0),
        .a2o_release(1'b0),
        .game_on_cmd(1'b0)
    );
    /* verilator lint_on PINMISSING */

    // v3.2: the a2o_game_ctrl instance, the on-hardware key-press diagnostic
    // (key_press_cnt / dbg strip), and the on-screen video overlay are all
    // dropped. The keyboard path (controller -> keyboard) is retained.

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

    // v3.2: the video section (transparency cycling, 1-bit->RGB expansion,
    // apple2_font_rom, a2o_text_cache, virtual_keyboard_overlay, and the
    // on-hardware debug button strip / key-press count row) is dropped. The
    // derivative's video pipeline uses the machine's native video directly.

endmodule
