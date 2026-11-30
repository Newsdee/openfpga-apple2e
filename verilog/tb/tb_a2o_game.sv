// tb_a2o_game.sv - Milestone C: canonical controller .a2o hook + a2o_game_ctrl.
// Self-driving; checks mode cycling, single-key dispatch, paging, focus graph,
// Option A (Start preserves the Game panel), and no-overlay donor parity.
// A descriptor model stands in for a2o_loader.
`timescale 1ns/1ps
module tb_a2o_game;
reg clk = 0; always #34.922 clk = ~clk;   // ~14.318 MHz
reg reset = 1;
reg [10:0] ps2_key = 11'd0;
reg [15:0] joystick = 16'd0;
reg [15:0] joystick_analog = 16'd0;
reg en_r = 0;
reg en_set = 0;
wire enabled = en_r;

// descriptor model (loader page_count + text cache: cache_valid, cmd_count,
// cmd_key_b). The game controller dispatches the key from cmd_key_b.
reg profile_valid = 0;
reg [3:0] page_count = 0;
reg cache_valid = 0;
reg [3:0] cmd_count_r = 4'd1;
reg [71:0] cmd_key_b = 72'h0;

wire game_active, game_nav_left, game_nav_right, game_nav_up, game_nav_down;
wire game_confirm_pressed, game_confirm_released;
wire [6:0] a2o_key; wire a2o_press, a2o_release;
wire [2:0] page_idx; wire [3:0] gcell; wire on_cmd;
wire active, commands_page; wire [2:0] selected_row; wire [3:0] selected_col;
wire virtual_event, virtual_pressed; wire [6:0] virtual_code;
wire enabled_toggle;

virtual_keyboard_controller dut (
	.clk(clk), .reset(reset), .ps2_key(ps2_key), .joystick(joystick),
	.joystick_analog(joystick_analog), .enabled(enabled),
	.active(active), .commands_page(commands_page),
	.selected_row(selected_row), .selected_col(selected_col),
	.virtual_event(virtual_event), .virtual_pressed(virtual_pressed),
	.virtual_code(virtual_code), .enabled_toggle(enabled_toggle),
	.a2o_valid(profile_valid), .a2o_key(a2o_key), .a2o_press(a2o_press),
	.a2o_release(a2o_release), .game_on_cmd(on_cmd), .game_active(game_active),
	.game_nav_left(game_nav_left), .game_nav_right(game_nav_right),
	.game_nav_up(game_nav_up), .game_nav_down(game_nav_down),
	.game_confirm_pressed(game_confirm_pressed),
	.game_confirm_released(game_confirm_released)
);

a2o_game_ctrl game (
	.clk(clk), .reset(reset), .game_active(game_active),
	.nav_left(game_nav_left), .nav_right(game_nav_right),
	.nav_up(game_nav_up), .nav_down(game_nav_down),
	.confirm_pressed(game_confirm_pressed), .confirm_released(game_confirm_released),
	.profile_valid(profile_valid), .page_count(page_count),
	.cache_valid(cache_valid), .cmd_count(cmd_count_r), .cmd_key_b(cmd_key_b),
	.a2o_key(a2o_key), .a2o_press(a2o_press), .a2o_release(a2o_release),
	.page_idx(page_idx), .gcell(gcell), .on_cmd(on_cmd)
);

int nfail = 0, ncheck = 0;
task chk(input bit cond, input string what);
	ncheck++;
	if (!cond) begin nfail++; $display("TB: FAIL %s (t=%0t)", what, $time); end
endtask

int ev_count = 0;
always @(virtual_event) ev_count++;  // count both edges

// model the top-level enabled <-> enabled_toggle feedback (Start toggles)
always @(posedge clk) begin
	if (reset) en_r <= 0;
	else if (en_set) en_r <= 1;
	else if (enabled_toggle) en_r <= ~en_r;
end

task settle(input int n); repeat (n) @(posedge clk); #1; endtask
task fire_press; begin @(negedge clk); joystick[4] = 1; settle(3); end endtask
task fire_release; begin @(negedge clk); joystick[4] = 0; settle(3); end endtask
task tap_fire; begin fire_press(); fire_release(); end endtask
task dpad(input int b); begin
	@(negedge clk); joystick[b] = 1; settle(4);
	@(negedge clk); joystick[b] = 0; settle(4);
end endtask
task start_toggle; begin
	@(negedge clk); joystick[6] = 1; settle(4);
	@(negedge clk); joystick[6] = 0; settle(6);
end endtask

// adaptive keyboard navigation to CMD (row0 col14)
task goto_cmd; int g; begin
	g = 0;
	while (!(selected_row == 0 && selected_col == 14) && g < 40) begin
		if (selected_row != 0) dpad(3);
		else if (selected_col < 14) dpad(0);
		else dpad(1);
		g++;
	end
end endtask

// adaptive game navigation to the CMD cell (11)
task game_goto_cmd; int g; begin
	g = 0;
	while (gcell != 4'd11 && g < 30) begin
		dpad(3);   // up: grid rows->row0->CMD
		g++;
	end
end endtask

initial begin
	settle(20); reset = 0; settle(20);
	en_set = 1; settle(3); en_set = 0; settle(10);
	chk(active == 1, "overlay opens");

	// ---- T1: no-overlay parity: CMD -> System -> Keyboard (no Game) ----
	goto_cmd();
	chk(selected_row == 0 && selected_col == 14, "T1 cursor at CMD");
	tap_fire(); settle(5);
	chk(commands_page == 1 && game_active == 0, "T1 CMD->System (no game)");
	tap_fire(); settle(5);
	chk(commands_page == 0 && game_active == 0, "T1 System->Keyboard baseline");
	chk(selected_row == 0 && selected_col == 14, "T1 back at CMD");

	// ---- T2: with profile: CMD -> System -> Game, enter at CMD ----
	profile_valid = 1; page_count = 4'd1; cache_valid = 1;
	cmd_count_r = 4'd1; cmd_key_b = 72'h4B; settle(10);
	tap_fire(); settle(5);
	chk(commands_page == 1, "T2 CMD->System");
	tap_fire(); settle(5);
	chk(game_active == 1 && commands_page == 0, "T2 System->Game");
	chk(gcell == 4'd11 && on_cmd == 1, "T2 enter game at CMD");

	// ---- T3: direction reaches first action; confirm = one press+release ----
	dpad(3); settle(3);
	chk(gcell == 4'd0, "T3 up from CMD -> cell0");
	begin int e0; e0 = ev_count;
		tap_fire(); settle(5);
		chk(ev_count - e0 == 2, "T3 exactly one press+release (2 edges)");
	end
	chk(virtual_code == 7'h4B, "T3 dispatched key K");
	chk(virtual_pressed == 0, "T3 key released");

	// ---- T4: confirm on CMD cycles back to Keyboard ----
	game_goto_cmd();
	chk(gcell == 4'd11, "T4 back to CMD cell");
	tap_fire(); settle(5);
	chk(game_active == 0 && commands_page == 0, "T4 Game->Keyboard");
	chk(selected_row == 0 && selected_col == 14, "T4 land on CMD");

	// ---- T5: multipage paging + last-page memory ----
	page_count = 4'd3; cmd_count_r = 4'd6; cmd_key_b = 72'h41;
	cache_valid = 1; settle(10);
	tap_fire(); settle(5); // CMD->System
	tap_fire(); settle(5); // System->Game
	chk(game_active == 1, "T5 in game");
	chk(page_idx == 3'd0, "T5 replacement reset to page0");
	// reach Next cell (10): from CMD, left -> Next
	dpad(1); settle(3);
	chk(gcell == 4'd10, "T5 reached Next cell");
	dpad(0); settle(3); chk(page_idx == 3'd1, "T5 Next -> page1");
	dpad(0); settle(3); chk(page_idx == 3'd2, "T5 Next -> page2");
	dpad(0); settle(3); chk(page_idx == 3'd2, "T5 Next clamps at last page");
	// exit to keyboard, re-enter: last page remembered
	game_goto_cmd();
	tap_fire(); settle(5); chk(game_active == 0, "T5 exited to keyboard");
	tap_fire(); settle(5); // CMD->System
	tap_fire(); settle(5); // System->Game
	chk(page_idx == 3'd2, "T5 last page remembered");

	// ---- T7: Option A - Start closes from Game, reopen stays in Game ----
	chk(game_active == 1, "T7 in game before Start");
	start_toggle(); settle(5);
	chk(active == 0, "T7 Start closes overlay");
	start_toggle(); settle(5);
	chk(active == 1 && game_active == 1, "T7 reopen stays in Game panel");
	chk(page_idx == 3'd2, "T7 reopen keeps last page");
	// CMD returns to normal keyboard
	game_goto_cmd();
	tap_fire(); settle(5);
	chk(game_active == 0 && commands_page == 0, "T7 CMD -> keyboard");

	// ---- T8: EAST/WEST at the grid edges page (2026-11-30 UX) ----
	// re-enter game: CMD -> System -> Game (at the saved page 2 from T5/T7)
	tap_fire(); settle(5);
	tap_fire(); settle(5);
	chk(game_active == 1 && page_idx == 3'd2, "T8 re-enter at saved page");
	dpad(3); settle(3);
	chk(gcell == 4'd0, "T8 at cell0 (col 0)");
	dpad(1); settle(3);
	chk(page_idx == 3'd1, "T8 WEST at left edge -> previous page");
	dpad(1); settle(3);
	chk(page_idx == 3'd0, "T8 WEST clamps at first page");
	dpad(0); settle(3);
	dpad(0); settle(3);
	chk(gcell == 4'd2, "T8 at cell2 (col 2)");
	dpad(0); settle(3);
	chk(page_idx == 3'd1 && gcell == 4'd2, "T8 EAST at right edge -> next page, focus held");
	dpad(0); settle(3);
	chk(page_idx == 3'd2, "T8 EAST -> page2");
	dpad(0); settle(3);
	chk(page_idx == 3'd2, "T8 EAST clamps at last page");

	// ---- T9: single-page profile: edges do not page (old wrap behavior) ----
	page_count = 4'd1;
	settle(10);
	chk(page_idx == 3'd0, "T9 single page clamped to page0");
	dpad(0); settle(3);
	chk(gcell == 4'd5, "T9 EAST at edge wraps to row1, no page change");
	dpad(1); settle(3);
	dpad(1); settle(3);
	chk(gcell == 4'd3, "T9 WEST walks left within the grid");
	dpad(1); settle(3);
	chk(gcell == 4'd0 && page_idx == 3'd0, "T9 WEST at left edge wraps up, no page");

	// ---- T10: page change onto a shorter page clamps focus ----
	page_count = 4'd2;
	settle(10);
	dpad(0); settle(3);
	dpad(0); settle(3);
	dpad(2); settle(3);
	chk(gcell == 4'd5, "T10 at cell5");
	// model the shorter page-1 refill (np 6 -> 3): cache invalid, new count
	cache_valid = 0; settle(3);
	cmd_count_r = 4'd3; cache_valid = 1; settle(3);
	chk(gcell == 4'd2, "T10 focus clamped to last present cell (2)");
	dpad(0); settle(3);
	chk(page_idx == 3'd1, "T10 EAST at edge -> short page");

	// ---- T6: eject while IN the Game page (forced exit, 2026-11-30) ----
	// Ejecting the profile force-exits to the keyboard (CMD cursor); the
	// ctrl releases any held key in the same transition. Option-A restore
	// is a2o_valid-gated, so reopening without a profile lands on the
	// keyboard; a new profile re-enters via the OVERLAY key (T11).
	chk(game_active == 1, "T6 in game mode before eject");
	profile_valid = 0; settle(10);
	chk(game_active == 0, "T6 eject force-exits the Game page");
	chk(selected_row == 0 && selected_col == 14, "T6 cursor lands on CMD");
	start_toggle(); settle(5);
	start_toggle(); settle(5);
	chk(active == 1 && game_active == 0, "T6 reopen with no profile lands on keyboard");

	// ---- T11: OVERLAY key on the System page (direct Game entry) ----
	profile_valid = 1; settle(5);
	tap_fire(); settle(5);                       // keyboard CMD -> System
	chk(commands_page == 1, "T11 on System page");

	// ---- T12: OVERLAY key absent without a profile (donor parity) ----
	profile_valid = 0; settle(5);
	dpad(2); settle(3);                          // DOWN on System page
	chk(selected_row == 0 && selected_col == 0, "T12 no profile: System down is a no-op");
	dpad(0); settle(3);                          // RIGHT still works on row 0
	chk(selected_col == 1, "T12 no profile: System right works (row 0)");
	profile_valid = 1; settle(5);
	dpad(2); settle(3);
	chk(selected_row == 1 && selected_col == 0, "T12 profile: System down -> OVERLAY key (1,0)");
	dpad(3); settle(3);
	chk(selected_row == 0 && selected_col == 0, "T12 System up -> back to row 0 (col 0)");
	dpad(2); settle(3);                          // DOWN again -> (1,0) (col forced 0)
	chk(selected_row == 1 && selected_col == 0, "T12 back on OVERLAY key");
	tap_fire(); settle(5);
	chk(commands_page == 0 && game_active == 1, "T11 OVERLAY fire -> Game page");

	settle(20);
	if (nfail == 0) $display("TB: A2O-GAME PASS (nfail=%0d checks=%0d)", nfail, ncheck);
	else $display("TB: A2O-GAME FAIL (nfail=%0d checks=%0d)", nfail, ncheck);
	$finish;
end

initial begin
	#20_000_000;
	$display("TB: A2O-GAME FAIL (watchdog)");
	$finish;
end
endmodule