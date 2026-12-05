// apple_mouse_in.sv - machine-domain mouse input converter (PLAN_MOUSE M2)
//
// Feeds the 341-0269 card (applemouse.v) from the two owner-specified
// sources, with the docked USB mouse taking priority:
//
//   1. Docked USB mouse (APF controller 4, pad slot 4): type
//      cont4_key[31:28] == 5. dx = cont4_joy[15:0] (signed),
//      dy = cont4_trig[15:0] (signed), buttons = cont4_joy[31:16],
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

module apple_mouse_in (
    input  wire         clk,
    input  wire         reset,

    // Docked USB mouse (synced + sliced in the top)
    input  wire [3:0]   cont4_type,    // == cont4_key[31:28]; 4'd5 = mouse
    input  wire [15:0]  cont4_report,  // == cont4_key[15:0], report counter
    input  wire [15:0]  cont4_dx,      // == cont4_joy[15:0], signed
    input  wire [15:0]  cont4_buttons, // == cont4_joy[31:16]
    input  wire [15:0]  cont4_dy,      // == cont4_trig[15:0], signed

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

wire signed [8:0] x_out = usb_new ? clamp9($signed(cont4_dx))
                          : gp_new  ? mouse_dx
                                    : 9'sd0;
wire signed [8:0] y_out = usb_new ? clamp9($signed(cont4_dy))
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
