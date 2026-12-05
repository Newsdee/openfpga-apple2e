//
// joystick_input_ext.sv - Pocket-local response-mode handler
//
// DERIVATIVE of the byte-pinned donor src/fpga/core/apple2e/joystick_input.sv
// (itself an unmodified import of the MiSTer Apple II core: Copyright (c) 2026
// Newsdee, Copyright (c) 2016 Sorgelig; LICENSE / NOTICE.md in this directory
// cover it - this file is the same license family).
//
// WHY A DERIVATIVE AND NOT AN EDIT
// The donor is byte-pinned to MiSTer and is the executable ORACLE for the two
// shipped modes: verilog/tb/tb_joystick_input.sv and src/fpga/core/apple2e/
// NOTICE.md depend on it staying identical. So the donor is untouched and this
// file carries the extension. Per docs/PLAN_JOYSTICK_RELATIVE_MODES_2026-11-30.md
// ("instantiate only one handler in the production top") the top instantiates
// THIS module instead of the donor - never both.
//
// VERBATIM FROM THE DONOR - do not "clean up", the parity TB depends on it:
// paddle_value / axes mux, the analog deadzone+gain shaping, the x_center trim
// table, the whole absolute path (including the d-pad override and the Y sign
// mapping), the relative delta ladder with its exact thresholds and its
// d-pad-over-analog PRIORITY, RELATIVE_UPDATE_CYCLES, the -256..254 internal
// clamp, the >>>1 output halving, and the joy/face-button output.
//
// WHAT IS NEW: `mode[2:0]` replaces the single `relative_mode` input, and the
// delta entering the accumulator is scaled per mode. Modes change only the
// accumulator INPUT - position storage, clamping and output halving stay the
// donor's, because the plan forbids scaling the final position.
//
//   0 Absolute   identical to donor relative_mode=0
//   1 Relative   identical to donor relative_mode=1        (tb_joy_modes P)
//   2 Fast       every delta x2: d-pad +-3 -> +-6, analog bands +-1..6 ->
//                +-2..12. Same clamp, so the paddle reaches full deflection in
//                half the ticks (it does NOT travel further).
//   3 Ramp       D-PAD delta grows with hold duration, tracked PER AXIS:
//                steps 1-20 x1, 21-50 x2, 51+ x4. The ANALOG stick keeps its
//                six bands at x1 (owner decision 2026-11-30: the accumulator
//                saturates within a couple of seconds, so ramping the stick as
//                well would make Ramp indistinguishable from Relative).
//                At the proven 10 ms cadence (143182 @ 14.318 MHz) the stages
//                are 0-0.2 s / 0.2-0.5 s / beyond 0.5 s.
//   4 Relative Spring - ordinary Relative while an axis is held; once that axis
//                is NEUTRAL it walks back toward centre at SPRING_RETURN
//                internal units per update tick, clamped exactly at centre so it
//                cannot overshoot or oscillate. This is the plan's "holding
//                position (Relative) vs returning to centre (Spring)" split.
//                Neutral uses the EXISTING deadband - an axis is neutral exactly
//                when the donor ladder yields a zero delta for it - so a centred
//                D-pad with a displaced stick is NOT neutral, and no new
//                threshold constant is invented that could disagree with it.
//   5..7         undefined menu values, decoded as plain Relative so a stray
//                write can never produce an undefined response.
//
// RAMP bookkeeping: an axis's counter advances only on update ticks where that
// axis is actively driven by the d-pad, and resets on release or reversal.
// Analog-driven ticks never advance it, which is what keeps a docked stick
// byte-identical to plain Relative.
//
// SPRING bookkeeping: X and Y are independent, so releasing one axis of a
// diagonal returns that axis while the other keeps accumulating. The return
// REPLACES delta integration on a neutral tick instead of adding to it, which is
// the plan's "at neutral do not integrate a residual velocity" rule - and the
// two can never double-count, because a neutral axis has zero delta by
// definition. The accumulator is shared with the other modes, so switching
// between Relative variants keeps the held position and Spring simply starts
// returning from wherever it is. pdl_timer reloads cx/cy only on a paddle read,
// so a value that changes between reads is normal input, not a hazard: each read
// arms exactly one one-shot.
//
// MODE TRANSITIONS (plan step 3):
//   - the donor's accumulator reset is keyed on the RISING EDGE into relative,
//     so Absolute->Relative centres exactly as today, while Relative<->Fast<->
//     Ramp keeps relative_active asserted and therefore PRESERVES position.
//   - ramp history is cleared when the decoded mode VALUE changes. It is keyed
//     on the value, not on a bridge write strobe, so repeated identical writes
//     are a no-op and cannot restart a ramp mid-throw.
//
// CLOCK/RESET: runs on the clock the top passes (clk_core_14318 gated by
// joy_enable, as for the donor) with synchronous machine_reset. Because the
// clock itself is gated, no catch-up ticks accumulate while the OSK owns input.
//
// Quartus: .sv, so SystemVerilog is accepted, but this file stays in the same
// Verilog-2001 subset as the donor - no size casts, no logic/bit types, no
// always_ff (17.0.2 rejects those in .v and the family is deliberately shared).
//
module joystick_input_ext #(
	parameter integer RELATIVE_UPDATE_CYCLES = 143182
) (
	input  wire        clk,
	input  wire        reset,
	input  wire [15:0] joystick_digital,
	input  wire [15:0] joystick_analog,
	input  wire  [7:0] paddle,
	input  wire        swap_axes,
	input  wire        paddle_as_x,
	input  wire        paddle_as_y,
	input  wire  [2:0] x_center,
	input  wire  [2:0] mode,          // 0=Absolute 1=Relative 2=Fast 3=Ramp 4=Spring 5=Mouse
	output wire [15:0] joy_an,
	output wire  [7:0] joy,
	// ---- Mouse mode (PLAN_MOUSE_2026-12-05, step 4) ----
	// One pulse + signed delta pair per relative update tick while
	// mode==MODE_MOUSE and the delta is non-zero. Consumed by
	// apple_mouse_in.sv (gamepad Mouse mode path); the paddle accumulator
	// keeps running in this mode exactly as in the other relative variants.
	output reg        mouse_tick,
	output reg  signed [8:0] mouse_dx,
	output reg  signed [8:0] mouse_dy
);

localparam integer RELATIVE_UPDATE_BITS = $clog2(RELATIVE_UPDATE_CYCLES);

localparam [2:0] MODE_ABSOLUTE = 3'd0;
localparam [2:0] MODE_RELATIVE = 3'd1;
localparam [2:0] MODE_FAST     = 3'd2;
localparam [2:0] MODE_RAMP     = 3'd3;
localparam [2:0] MODE_SPRING   = 3'd4;
localparam [2:0] MODE_MOUSE    = 3'd5;   // gamepad emulates the mouse (Ramp response)

// Spring return rate in INTERNAL accumulator units per update tick (the plan's
// number). Shipped cadence = 143182 cycles = 10.0 ms at 14.318 MHz, and the
// accumulator saturates at +-254, so a full-throw paddle returns to centre in
// ceil(254/3) = 85 ticks ~ 0.85 s. The output stage halves it, so successive
// PDLx reads see a smooth shortening rather than a jump. Direction is NOT taken
// from here: spring_step() derives it from the accumulator's sign, because a
// neutral axis has zero delta by definition and so carries no direction of its
// own. Re-tune against a paddle-reading program, not a number.
localparam signed [7:0] SPRING_RATE = 8'sd3;   // signed; spring_step extends it

// Ramp stage boundaries, counted in update ticks (see the header for the ms
// equivalent at the shipped cadence).
localparam [6:0] RAMP_STAGE1 = 7'd20;
localparam [6:0] RAMP_STAGE2 = 7'd50;
// MODE_MOUSE profile (hardware feedback 2026-12-05: "ramps up a little
// too fast, slow motion is difficult - have to light tap"): the pointer
// needs a finer minimum and a gentler climb than arcade paddle Ramp.
// Stage thresholds doubled (x1 for 400 ms, x2 to 1 s, x4 after) and the
// d-pad base dropped +-3 -> +-1 in this mode only (see base_*_delta_m
// below). Full speed is 1/3 of RAMP's (4/tick vs 12/tick).
localparam [6:0] RAMP_STAGE1_MOUSE = 7'd40;
localparam [6:0] RAMP_STAGE2_MOUSE = 7'd80;

// ---------------------------------------------------------------------------
// donor verbatim begins
// ---------------------------------------------------------------------------
wire [7:0] paddle_value = {~paddle[7], paddle[6:0]};
wire [15:0] axes = swap_axes ? joystick_analog :
	{joystick_analog[7:0], joystick_analog[15:8]};

localparam signed [7:0] ANALOG_DEADZONE = 8'sd4;
localparam signed [5:0] ANALOG_GAIN_NUM = 6'sd22; // gain = NUM/16 (1.375x)
function automatic signed [8:0] analog_shape;
	input signed [7:0] v;
	reg signed [7:0]  dz;
	reg signed [15:0] scaled;
	begin
		if (v > ANALOG_DEADZONE)       dz = v - ANALOG_DEADZONE;
		else if (v < -ANALOG_DEADZONE) dz = v + ANALOG_DEADZONE;
		else                           dz = 8'sd0;
		scaled = (dz * ANALOG_GAIN_NUM) >>> 4;
		if (scaled > 16'sd127)         analog_shape = 9'sd127;
		else if (scaled < -16'sd128)   analog_shape = -9'sd128;
		else                           analog_shape = scaled[8:0];
	end
endfunction
wire signed [8:0] axis_x_shaped = analog_shape($signed(axes[15:8]));
wire signed [8:0] axis_y_shaped = analog_shape($signed(axes[7:0]));

wire [15:0] absolute_untrimmed = {
	paddle_as_x ? paddle_value : axis_x_shaped[7:0],
	paddle_as_y ? paddle_value : axis_y_shaped[7:0]
};

reg signed [7:0] x_center_offset;
always @(*) begin
	case(x_center)
		3'd1: x_center_offset = -8'sd16;
		3'd2: x_center_offset = -8'sd32;
		3'd3: x_center_offset = -8'sd48;
		3'd4: x_center_offset = -8'sd64;
		3'd5: x_center_offset = -8'sd72;
		3'd6: x_center_offset =  8'sd32;
		3'd7: x_center_offset =  8'sd48;
		default: x_center_offset = 8'sd0;
	endcase
end

wire signed [8:0] absolute_x_adjusted =
	$signed({absolute_untrimmed[15], absolute_untrimmed[15:8]}) + x_center_offset;
wire [7:0] absolute_x = absolute_x_adjusted > 9'sd127 ? 8'h7F :
	absolute_x_adjusted < -9'sd128 ? 8'h80 : absolute_x_adjusted[7:0];
wire [7:0] absolute_axes_x =
	joystick_digital[0] && !joystick_digital[1] ? 8'h7F :
	joystick_digital[1] && !joystick_digital[0] ? 8'h81 : absolute_x;
wire signed [8:0] absolute_y_machine =
	swap_axes ? $signed({absolute_untrimmed[7], absolute_untrimmed[7:0]}) :
	-$signed({absolute_untrimmed[7], absolute_untrimmed[7:0]});
wire [7:0] absolute_axes_y =
	joystick_digital[2] && !joystick_digital[3] ? 8'h7F :
	joystick_digital[3] && !joystick_digital[2] ? 8'h81 :
	absolute_y_machine > 9'sd127 ? 8'h7F :
	absolute_y_machine < -9'sd128 ? 8'h80 : absolute_y_machine[7:0];
wire [15:0] absolute_axes = {absolute_axes_x, absolute_axes_y};
// ---------------------------------------------------------------------------
// donor verbatim ends
// ---------------------------------------------------------------------------

wire relative_active = (mode != MODE_ABSOLUTE);

reg [RELATIVE_UPDATE_BITS-1:0] relative_update_counter = 0;
reg signed [8:0] relative_x = 0;
reg signed [8:0] relative_y = 0;
reg        relative_active_d = 1'b0;
reg [2:0]  mode_d = MODE_ABSOLUTE;

// ---- base delta ladder: donor verbatim (thresholds, priority, widths) ----
reg signed [4:0] base_x_delta;
reg signed [4:0] base_y_analog_delta;

always @(*) begin
	base_x_delta = 5'sd0;
	base_y_analog_delta = 5'sd0;
	if(joystick_digital[0] && !joystick_digital[1])
		base_x_delta = 5'sd3;
	else if(joystick_digital[1] && !joystick_digital[0])
		base_x_delta = -5'sd3;
	else if($signed(axes[15:8]) > 8'sd112)
		base_x_delta = 5'sd6;
	else if($signed(axes[15:8]) > 8'sd96)
		base_x_delta = 5'sd5;
	else if($signed(axes[15:8]) > 8'sd80)
		base_x_delta = 5'sd4;
	else if($signed(axes[15:8]) > 8'sd64)
		base_x_delta = 5'sd3;
	else if($signed(axes[15:8]) > 8'sd40)
		base_x_delta = 5'sd2;
	else if($signed(axes[15:8]) > 8'sd16)
		base_x_delta = 5'sd1;
	else if($signed(axes[15:8]) < -8'sd112)
		base_x_delta = -5'sd6;
	else if($signed(axes[15:8]) < -8'sd96)
		base_x_delta = -5'sd5;
	else if($signed(axes[15:8]) < -8'sd80)
		base_x_delta = -5'sd4;
	else if($signed(axes[15:8]) < -8'sd64)
		base_x_delta = -5'sd3;
	else if($signed(axes[15:8]) < -8'sd40)
		base_x_delta = -5'sd2;
	else if($signed(axes[15:8]) < -8'sd16)
		base_x_delta = -5'sd1;

	// donor comment: the d-pad is a physical direction, not a raw axis, so it
	// is handled outside the ladder (see base_y_delta below).
	if($signed(axes[7:0]) > 8'sd112)
		base_y_analog_delta = 5'sd6;
	else if($signed(axes[7:0]) > 8'sd96)
		base_y_analog_delta = 5'sd5;
	else if($signed(axes[7:0]) > 8'sd80)
		base_y_analog_delta = 5'sd4;
	else if($signed(axes[7:0]) > 8'sd64)
		base_y_analog_delta = 5'sd3;
	else if($signed(axes[7:0]) > 8'sd40)
		base_y_analog_delta = 5'sd2;
	else if($signed(axes[7:0]) > 8'sd16)
		base_y_analog_delta = 5'sd1;
	else if($signed(axes[7:0]) < -8'sd112)
		base_y_analog_delta = -5'sd6;
	else if($signed(axes[7:0]) < -8'sd96)
		base_y_analog_delta = -5'sd5;
	else if($signed(axes[7:0]) < -8'sd80)
		base_y_analog_delta = -5'sd4;
	else if($signed(axes[7:0]) < -8'sd64)
		base_y_analog_delta = -5'sd3;
	else if($signed(axes[7:0]) < -8'sd40)
		base_y_analog_delta = -5'sd2;
	else if($signed(axes[7:0]) < -8'sd16)
		base_y_analog_delta = -5'sd1;
end

// donor verbatim expression; only the identifier pair is renamed
wire signed [4:0] base_y_delta =
	joystick_digital[2] && !joystick_digital[3] ? 5'sd3 :
	joystick_digital[3] && !joystick_digital[2] ? -5'sd3 :
	swap_axes ? base_y_analog_delta : -base_y_analog_delta;

// ---- new: per-axis d-pad detection (drives the Ramp counter only) ----
// An axis counts as d-pad-driven exactly when the donor's PRIORITY took the
// d-pad branch for it; opposite directions held at once fall through to the
// analog ladder and therefore are not a d-pad hold.
wire x_is_dpad = (joystick_digital[0] && !joystick_digital[1]) ||
                 (joystick_digital[1] && !joystick_digital[0]);
wire y_is_dpad = (joystick_digital[2] && !joystick_digital[3]) ||
                 (joystick_digital[3] && !joystick_digital[2]);
wire x_dir     =  joystick_digital[0] && !joystick_digital[1];  // 1 = positive
wire y_dir     =  joystick_digital[2] && !joystick_digital[3];

wire x_hold_now = relative_active && ((mode == MODE_RAMP) || (mode == MODE_MOUSE)) && x_is_dpad;
wire y_hold_now = relative_active && ((mode == MODE_RAMP) || (mode == MODE_MOUSE)) && y_is_dpad;


reg [6:0] ramp_x_steps = 7'd0;
reg [6:0] ramp_y_steps = 7'd0;
reg       ramp_x_dir   = 1'b0;
reg       ramp_y_dir   = 1'b0;

// same direction as the accumulated hold -> keep climbing; opposite -> restart
wire x_continue = x_hold_now && (ramp_x_steps != 7'd0) && (x_dir == ramp_x_dir);
wire y_continue = y_hold_now && (ramp_y_steps != 7'd0) && (y_dir == ramp_y_dir);
wire x_restart  = x_hold_now && ((ramp_x_steps == 7'd0) || (x_dir != ramp_x_dir));
wire y_restart  = y_hold_now && ((ramp_y_steps == 7'd0) || (y_dir != ramp_y_dir));

// ---- new: stage multiplier (3 bits: 1, 2 and 4 must all be representable) ----
// 4-bit SIGNED: a signed 3-bit field tops out at +3 and would store 4 as -4,
// silently reversing the paddle instead of speeding it up.
function signed [3:0] ramp_mult;
	input [6:0] steps;
	input [6:0] s1;
	input [6:0] s2;
	begin
		if (steps <= s1)      ramp_mult = 4'sd1;
		else if (steps <= s2) ramp_mult = 4'sd2;
		else                  ramp_mult = 4'sd4;
	end
endfunction
// Per-mode stage thresholds: Mouse ramps 2x slower than the paddle Ramp.
wire [6:0] ramp_stage1 = (mode == MODE_MOUSE) ? RAMP_STAGE1_MOUSE : RAMP_STAGE1;
wire [6:0] ramp_stage2 = (mode == MODE_MOUSE) ? RAMP_STAGE2_MOUSE : RAMP_STAGE2;

// Ramp multiplies a d-pad-driven axis only (stick stays x1); Fast multiplies
// everything by 2; plain Relative and the reserved values are x1.
// ramp_mult is indexed by the CURRENT press index (steps holds completed
// ticks), so the plan's boundaries land exactly: presses 1-20 x1, 21-50 x2,
// 51+ x4. Clamped at 7'd127 because a 7-bit +1 would wrap to 0 and reset the
// player to x1 mid-throw.
// A fresh press AND a reversal are both press index 1 (x1). Gating on
// x_continue rather than on the raw count is what makes the reversal tick
// restart the ramp instead of inheriting the previous hold's stage: an
// earlier draft used steps+1 unconditionally and applied x2 for one tick
// of a reversed throw (caught by tb_joy_modes Z-reversal, 2026-11-30).
wire [6:0] x_press = x_continue ? ((ramp_x_steps == 7'h7F) ? 7'h7F : (ramp_x_steps + 7'd1)) : 7'd1;
wire [6:0] y_press = y_continue ? ((ramp_y_steps == 7'h7F) ? 7'h7F : (ramp_y_steps + 7'd1)) : 7'd1;
// ---- Mouse-mode base (2026-12-05 hardware feedback) ----
// Pointer work: the d-pad base drops +-3 -> +-1 in MODE_MOUSE (the card's
// single-step packet, the finest motion it can deliver). Stick-driven
// deltas and every other mode keep the donor ladder untouched.
wire mouse_x = (mode == MODE_MOUSE) && x_is_dpad;
wire mouse_y = (mode == MODE_MOUSE) && y_is_dpad;
wire signed [4:0] base_x_delta_m = mouse_x ? (x_dir ? 5'sd1 : -5'sd1) : base_x_delta;
wire signed [4:0] base_y_delta_m = mouse_y ? (y_dir ? 5'sd1 : -5'sd1) : base_y_delta;

wire signed [3:0] x_mult = (mode == MODE_RAMP || mode == MODE_MOUSE) ? (x_is_dpad ? ramp_mult(x_press, ramp_stage1, ramp_stage2) : 4'sd1)
                     : (mode == MODE_FAST)    ? 4'sd2
                     :                          4'sd1;
wire signed [3:0] y_mult = (mode == MODE_RAMP || mode == MODE_MOUSE) ? (y_is_dpad ? ramp_mult(y_press, ramp_stage1, ramp_stage2) : 4'sd1)
                     : (mode == MODE_FAST)    ? 4'sd2
                     :                          4'sd1;

// signed x signed: both operands declared signed, so a negative base delta
// scales correctly (a mixed signed/unsigned product would silently go
// unsigned and truncate -3*4 to +116 in an 8-bit container).
wire signed [7:0] x_delta = base_x_delta_m * x_mult;
wire signed [7:0] y_delta = base_y_delta_m * y_mult;

// ---- Spring: neutral-axis detection ----
// Derived from the ladder rather than a new window: an axis is neutral exactly
// when it produces no delta at all. That already encodes the plan's rule -
// a held d-pad gives +-3 (not neutral) and a displaced stick gives +-1..6 (not
// neutral), "a neutral D-pad with a displaced stick is not neutral input" falls
// straight out of the definition. The effective deadband is the ladder's +-16,
// NOT the absolute path's ANALOG_DEADZONE=4, because this is the relative path;
// reusing the ladder's own threshold is the plan's "use the existing dead zone".
wire x_neutral = (x_delta == 8'sd0);
wire y_neutral = (y_delta == 8'sd0);

// ---- Spring return step ----
// Moves one accumulator toward zero by SPRING_RATE, stopping exactly on zero.
// Both directions are computed in a 10-bit container and only narrowed after the
// clamp, so the +-256 boundary needs no cast: -256 is stored as 9'sh100 (the
// donor's own clamp value), and 9'sh100 + 3 = -253 is produced without ever
// asking a 9-bit signed literal to hold -256.
function signed [8:0] spring_step;
	input signed [8:0] acc;
	input signed [7:0] rate;
	reg signed [9:0] down, up, rext;
	begin
		rext = {{2{rate[7]}}, rate};      // explicit sign extension: an 8-bit
		                                 // operand widens by the tool itself,
		                                 // which lints as WIDTHEXPAND here
		down = {acc[8], acc} - rext;      // toward zero from positive
		up   = {acc[8], acc} + rext;      // toward zero from negative
		if (acc > 0)      spring_step = (down <= 10'sd0) ? 9'sd0 : down[8:0];
		else if (acc < 0) spring_step = (up   >= 10'sd0) ? 9'sd0 : up[8:0];
		else              spring_step = 9'sd0;
	end
endfunction

// donor accumulator shape, widened for the larger delta (max +-24 fits)
wire signed [9:0] relative_x_next =
	{relative_x[8], relative_x} + {{2{x_delta[7]}}, x_delta};
wire signed [9:0] relative_y_next =
	{relative_y[8], relative_y} + {{2{y_delta[7]}}, y_delta};

wire signed [8:0] relative_x_output = relative_x[8] ?
	(relative_x + 9'sd1) >>> 1 : relative_x >>> 1;
wire signed [8:0] relative_y_output = relative_y[8] ?
	(relative_y + 9'sd1) >>> 1 : relative_y >>> 1;

always @(posedge clk) begin
	relative_active_d <= relative_active;
	mode_d            <= mode;

	if(reset || (relative_active && !relative_active_d)) begin
		// entering Relative from Absolute: centre, exactly as the donor does
		relative_update_counter <= 0;
		relative_x <= 0;
		relative_y <= 0;
		ramp_x_steps <= 0;
		ramp_y_steps <= 0;
	end else if(mode != mode_d) begin
		// switching between Relative variants: the plan requires the held
		// position to SURVIVE (relative_x/relative_y untouched) while the ramp
		// history is DROPPED, so the new mode starts from its own first step.
		ramp_x_steps <= 0;
		ramp_y_steps <= 0;
		relative_update_counter <= 0;
	end else if(relative_active) begin
		if(relative_update_counter == RELATIVE_UPDATE_CYCLES - 1) begin
			relative_update_counter <= 0;
			// Donor clamp unchanged: +-254/-256 internal, so Fast and Ramp
			// saturate at the same paddle byte as Relative. A Spring axis that
			// is NEUTRAL returns toward centre instead of integrating; every
			// other case is the donor path byte-for-byte.
			relative_x <= (mode == MODE_SPRING && x_neutral) ?
					spring_step(relative_x, SPRING_RATE) :
				relative_x_next > 10'sd254 ? 9'sh0FE :
				relative_x_next < -10'sd256 ? 9'sh100 : relative_x_next[8:0];
			relative_y <= (mode == MODE_SPRING && y_neutral) ?
					spring_step(relative_y, SPRING_RATE) :
				relative_y_next > 10'sd254 ? 9'sh0FE :
				relative_y_next < -10'sd256 ? 9'sh100 : relative_y_next[8:0];

			// ramp duration advances once per update tick, per axis
			if(x_restart) begin
				ramp_x_steps <= 7'd1;
				ramp_x_dir   <= x_dir;
			end else if(x_continue) begin
				if(ramp_x_steps != 7'h7F) ramp_x_steps <= ramp_x_steps + 7'd1;
			end else begin
				ramp_x_steps <= 7'd0;          // release / not-a-d-pad-hold
			end

			if(y_restart) begin
				ramp_y_steps <= 7'd1;
				ramp_y_dir   <= y_dir;
			end else if(y_continue) begin
				if(ramp_y_steps != 7'h7F) ramp_y_steps <= ramp_y_steps + 7'd1;
			end else begin
				ramp_y_steps <= 7'd0;
			end
		end else begin
			relative_update_counter <= relative_update_counter + 1'd1;
		end
	end else begin
		relative_update_counter <= 0;
		ramp_x_steps <= 0;
		ramp_y_steps <= 0;
	end
end

// ---- Mouse mode capture (PLAN_MOUSE step 4) ----
// One clk-wide pulse + signed delta pair on the relative update tick, only
// while mode==MODE_MOUSE and the delta is non-zero. x_delta/y_delta are the
// same values the accumulator consumes (the paddle keeps working in this
// mode); the converter strobes the card exactly on mouse_tick.
always @(posedge clk) begin
	if (reset || (mode != MODE_MOUSE) || !relative_active
		|| (relative_update_counter
		    != RELATIVE_UPDATE_CYCLES - 1)
		|| ((x_delta == 8'sd0) && (y_delta == 8'sd0))) begin
		mouse_tick <= 1'b0;
	end else begin
		mouse_tick <= 1'b1;
		// explicit sign extension (an 8-bit signed -> 9-bit assignment widens
		// by the tool itself, which lints as WIDTHEXPAND)
		mouse_dx   <= {x_delta[7], x_delta};
		mouse_dy   <= {y_delta[7], y_delta};
	end
end

// donor verbatim
assign joy_an = relative_active ?
	{relative_x_output[7:0], relative_y_output[7:0]} : absolute_axes;
assign joy = joystick_digital[7:0] &
	{2'b11, 2'b11, {2{~|axes[7:0]}}, {2{~|axes[15:8]}}};

endmodule
