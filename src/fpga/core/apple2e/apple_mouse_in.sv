// apple_mouse_in.sv - machine-domain mouse input converter (PLAN_MOUSE M2)
//
// Feeds the 341-0269 card (applemouse.v) from the two owner-specified
// sources, with the docked USB mouse taking priority:
//
//   1. Docked USB mouse (APF controller 4, pad slot 4): type
//      cont4_key[31:28] == 5. dx = cont4_joy[15:8] (signed-8 delta in the
//      HIGH byte; [7:0] unused - round-5 note at usb_x_in), dy =
//      cont4_trig[15:8] (same high-byte encoding), buttons = cont4_joy[31:16],
//      new-report edge = cont4_key[15:0] (report counter). The top
//      slices the words into the fields below.
//   2. Gamepad in "Mouse" Joystick Mode (joystick_input_ext MODE_MOUSE):
//      per-tick signed delta from the Ramp-mechanics outputs. Dead while
//      the OSK is open (joy_enable=0) - the card's single button comes from
//      the pad's fire buttons.
//   3. Idle: no strobe, zero motion.
//
// Domain: clk_core_14318 (machine domain), like the keyboard path. The
// cont4_* inputs arrive already 3-FF synced by the top; the joy-ext
// outputs are joy_clk-domain registers (joy_clk = clk & joy_enable) and
// are stable data in this domain.
//
// Card interface: STROBE is a one-machine-clock pulse per accepted
// motion report (the card latches signed X/Y into its 32-bit backlog on
// each STROBE). BUTTON is a continuous level - the 6805 polls it in its
// idle loop independent of STROBE, so a held button is reported even
// without motion. SCALE is tied 2'b00 (x1) for v1 (plan M4).

// Docked-only adjustments (owner hardware feedback 2026-12-14/15, rounds
// 3-6): USB_SHIFT decimation of the docked path, and both axes read as a
// signed-8 delta from the HIGH byte ([15:8]) of their 16-bit words. Byte
// position: round 3 (signed-16 read) -> a LEFT move slammed the cursor
// RIGHT (a 0xFB00-type word = -1280 -> clamp -255); round 4 (low-byte
// signed-8 read) -> X went DEAD (pinned at the software origin X=0), so
// [7:0] is NOT the delta - the firmware packs it big-endian-style into
// [15:8] (the plan doc's "(little-endian byte order)" note is idealized,
// not what the dock firmware does). Round 4 also showed Y "works but too
// sensitive": the signed-16 read gave dy8*256 -> halved = dy8*128 ->
// every move a +-64..255 step. Polarity (round 6, 2026-12-15 owner HW):
// the gamepad Mouse-mode path - straight to the card, NO flip, NO
// decimation - was confirmed correct, proving the card + guest software
// want plain HID-direction deltas (there is NO card-level P=-1 inversion
// to cancel; rounds 3-5's "flip both axes" theory was wrong). On the
// docked USB mouse the owner then measured: X INVERTED (right->left, both
// ways), Y direction CORRECT, and any vertical move dragging X LEFT. So
// the firmware packs X HID-convention (right=+) but Y sign-inverted
// (asymmetric joy-vs-trig packing): the X flip was wrong and is REMOVED
// (usb_x_in no longer negated); the Y flip is KEPT (it cancels the
// firmware's Y inversion). REMAINING DOCK-ONLY DEFECT, not fixable in this
// RTL: vertical motion drags X left - the dock firmware bleeds Y magnitude
// into the X byte. The converter is strictly per-axis and the card latches
// X/Y into independent backlogs (applemouse.v mx/my), and the gamepad on
// the same card is clean, so the mixing is firmware-side; flagged for the
// dock-firmware lane.

module apple_mouse_in #(
    parameter integer USB_SHIFT = 1   // docked-USB decimation: delta >>
                                      // USB_SHIFT with signed remainder
                                      // carry (0 = passthrough)
) (
    input  wire         clk,
    input  wire         reset,

    // Docked USB mouse (synced + sliced in the top)
    input  wire [3:0]   cont4_type,    // == cont4_key[31:28]; 4'd5 = mouse
    input  wire [15:0]  cont4_report,  // == cont4_key[15:0], report counter
    // [7:0] intentionally unused on BOTH words: the dock firmware places
    // the signed-8 delta in the HIGH byte (round-5 note at usb_x_in).
    // verilator lint_off UNUSEDSIGNAL
    input  wire [15:0]  cont4_dx,      // == cont4_joy[15:0]; signed-8 delta in [15:8]
    input  wire [15:0]  cont4_buttons, // == cont4_joy[31:16]
    input  wire [15:0]  cont4_dy,      // == cont4_trig[15:0]; signed-8 delta in [15:8]
    // verilator lint_on UNUSEDSIGNAL

    // Gamepad Mouse mode (joystick_input_ext outputs)
    input  wire         mouse_mode,  // joy_mode_m == MODE_MOUSE
    input  wire         joy_enable,  // OSK closed; 0 = pad path dead
    input  wire         mouse_tick,  // 1-clock pulse, motion pending
    input  wire signed  [8:0] mouse_dx,
    input  wire signed  [8:0] mouse_dy,
    input  wire         fire_btn,    // (joy_dig[4] | joy_dig[5]) & joy_enable - face A/B,
                                     // the pad's PB0/PB1 fire buttons (input.json).
                                     // NOT the joy wire's bits: the ext mask drops the
                                     // face A/B bits (replaced by axis-centred flags).

    // Card inputs
    output wire         strobe,
    output wire [8:0]   x,           // signed, clamped to +-255
    output wire [8:0]   y,
    output wire         button
);

// ---- USB path: new-report edge on the 16-bit counter ----
reg  [15:0] usb_cnt_d;
wire usb_mouse = (cont4_type == 4'd5);
wire usb_new   = usb_mouse && (cont4_report != usb_cnt_d);
always @(posedge clk) begin
    if (reset)
        usb_cnt_d <= 16'd0;
    else if (usb_mouse)
        usb_cnt_d <= cont4_report;
end

// ---- Gamepad path: one strobe per motion tick, OSK-gated ----
wire gp_new = mouse_mode && joy_enable && mouse_tick;

// Priority: USB report beats a simultaneous gamepad tick (the tick is
// dropped - a 10 ms tick lost once per USB report is imperceptible, and
// the backlog keeps any earlier motion).

// Button-edge strobe (donor protocol): applemouse.v latches
// `pressed <= BUTTON` ONLY on STROBE - a click with no motion would
// otherwise never reach the 6805. Pulse one clk with X=Y=0 on any
// button-level change (press OR release); the card updates `pressed`
// and leaves its motion backlog untouched.
reg  btn_d;
wire btn_edge = (button != btn_d);
always @(posedge clk)
    if (reset)
        btn_d <= 1'b0;
    else
        btn_d <= button;

wire strobe_active = usb_new | gp_new | (btn_edge & ~usb_new & ~gp_new);
assign strobe = strobe_active;

// 16-bit signed -> 9-bit signed, clamped at +-255 (the card's packet
// format is 9-bit signed; 255 keeps both the sign and headroom).
function signed [8:0] clamp9;
    input signed [15:0] v;
    begin
        if (v > 16'sd255)
            clamp9 = 9'sd255;
        else if (v < -16'sd255)
            clamp9 = -9'sd255;
        else
            clamp9 = v[8:0];
    end
endfunction

// x/y are 0 on a button-only strobe (neither usb_new nor gp_new).

// ---- Docked-USB decimation + Y-axis flip (dock path only) ----
// Spatial halving (USB_SHIFT=1) with a signed remainder carry keeps the
// average speed halved WITHOUT zeroing 1-count deltas (spatial decimation
// without carry would). The carry registers update only on an accepted
// report. Polarity (round 6, 2026-12-15 owner HW): ONLY Y is sign-flipped.
// The gamepad Mouse-mode path (straight to the card, no flip) is correct,
// so the card wants HID-direction deltas; the dock firmware packs X
// HID-convention (X must NOT flip - the rounds 3-5 X flip measured
// inverted on HW, so it is removed) and Y sign-inverted (the Y flip
// cancels it; Y direction measured correct). See header for the full
// evidence chain and the firmware-side vertical-drag defect.
reg signed [16:0] usb_x_acc;
reg signed [16:0] usb_y_acc;
// The delta is the signed-8 in [15:8] of each word (round-4 HW: the
// low-byte read killed X -> [7:0] is not the delta; round-3 HW: the
// full-word signed-16 read slammed LEFT moves RIGHT). Sign-extend from
// bit 15. Polarity (round 6, 2026-12-15): X is NOT flipped - the firmware
// packs X HID-convention and the gamepad (no flip) proved the card wants
// HID direction, so the rounds 3-5 X flip measured inverted and is
// removed. Y IS flipped - the firmware packs Y sign-inverted (asymmetric
// joy-vs-trig packing) and the flip cancels it (Y measured correct).
// Magnitude +-0..128 pre-decimation (clamp9 stays a pure guard -
// unreachable from an 8-bit source).
wire signed [16:0] usb_x_in  =  $signed({{9{cont4_dx[15]}}, cont4_dx[15:8]});  // round 6: X unflipped
wire signed [16:0] usb_y_in  = -$signed({{9{cont4_dy[15]}}, cont4_dy[15:8]});  // round 6: Y flipped
wire signed [16:0] usb_x_sum = usb_x_acc + usb_x_in;
wire signed [16:0] usb_y_sum = usb_y_acc + usb_y_in;
wire signed [16:0] usb_x_out = usb_x_sum >>> USB_SHIFT;
wire signed [16:0] usb_y_out = usb_y_sum >>> USB_SHIFT;

always @(posedge clk) begin
    if (reset)
        begin
            usb_x_acc <= 17'sd0;
            usb_y_acc <= 17'sd0;
        end
    else if (usb_new)
        begin
            usb_x_acc <= usb_x_sum - (usb_x_out <<< USB_SHIFT);
            usb_y_acc <= usb_y_sum - (usb_y_out <<< USB_SHIFT);
        end
end

wire signed [8:0] x_out = usb_new ? clamp9(usb_x_out[15:0])
                          : gp_new  ? mouse_dx
                                    : 9'sd0;
wire signed [8:0] y_out = usb_new ? clamp9(usb_y_out[15:0])
                          : gp_new  ? mouse_dy
                                    : 9'sd0;
assign x = x_out;
assign y = y_out;

// Button level: the 6805 polls continuously. USB buttons while a USB
// mouse is docked, else the pad fire buttons in Mouse mode, else 0.
wire usb_btn  = |cont4_buttons;
wire gp_btn   = mouse_mode && joy_enable && fire_btn;
assign button = usb_mouse ? usb_btn : gp_btn;

// SCALE stays 2'b00 (x1) at the card connection (plan M4); no port needed.

endmodule
