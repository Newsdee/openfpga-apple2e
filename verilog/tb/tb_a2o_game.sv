// tb_a2o_game.sv - Milestone C: canonical controller .a2o hook + a2o_game_ctrl.
// Self-driving; checks mode cycling, single-key dispatch, paging, focus graph,
// Option A (Start preserves the Game panel), and no-overlay donor parity.
// v3 M3 adds the display-only (klen=0) gate: the cell stays focusable but
// Confirm is a total no-op (T23).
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
reg [71:0] cmd_key2_b = 72'h0;   // 2nd key per command; 0 = single key
reg [35:0] cmd_klen_b = 36'h111111111;   // 9 x 4-bit key counts; 0 = display-only

wire game_active, game_nav_left, game_nav_right, game_nav_up, game_nav_down;
wire game_confirm_pressed, game_confirm_released;
wire [6:0] a2o_key; wire a2o_press, a2o_release;
wire [2:0] page_idx; wire [3:0] gcell; wire on_cmd;
wire active, commands_page; wire [2:0] selected_row; wire [3:0] selected_col;
wire virtual_event, virtual_pressed; wire [6:0] virtual_code;
wire enabled_toggle;
wire seq_busy;   // game_ctrl dispatch in flight (SELECT gate, v3 M1)
wire tr_c;       // controller transparency_cycle pulse (M1 parity)

virtual_keyboard_controller dut (
	.clk(clk), .reset(reset), .ps2_key(ps2_key), .joystick(joystick),
	.joystick_analog(joystick_analog), .enabled(enabled),
	.active(active), .commands_page(commands_page),
	.selected_row(selected_row), .selected_col(selected_col),
	.virtual_event(virtual_event), .virtual_pressed(virtual_pressed),
	.virtual_code(virtual_code), .enabled_toggle(enabled_toggle),
	.a2o_valid(profile_valid), .a2o_key(a2o_key), .a2o_press(a2o_press),
	.a2o_release(a2o_release), .game_on_cmd(on_cmd), .game_active(game_active),
	.game_seq_busy(seq_busy), .transparency_cycle(tr_c),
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
	.cmd_key2_b(cmd_key2_b), .cmd_klen_b(cmd_klen_b),
	.a2o_key(a2o_key), .a2o_press(a2o_press), .a2o_release(a2o_release),
	.page_idx(page_idx), .gcell(gcell), .on_cmd(on_cmd),
	.seq_busy(seq_busy)
);

int nfail = 0, ncheck = 0;
task chk(input bit cond, input string what);
	ncheck++;
	if (!cond) begin nfail++; $display("TB: FAIL %s (t=%0t)", what, $time); end
endtask

int ev_count = 0;
always @(virtual_event) ev_count++;  // count both edges

int tr_count = 0;
always @(posedge clk) if (tr_c) tr_count++;   // SELECT opacity pulses (M1)

// two-key sequence capture: press codes + times, in order
reg [6:0]  press_code [0:7];
reg [31:0] press_time [0:7];
int press_n = 0;
int p0 = 0, e0 = 0, t = 0;   // per-test scratch (module scope: this Verilator
// build does not parse int declarations inside the initial block)
always @(posedge virtual_event) begin
	#1;
	if (virtual_pressed && press_n < 8) begin
		 press_code[press_n] = virtual_code;
		 press_time[press_n] = $time;
		 press_n = press_n + 1;
	end
end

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

task select_tap; begin
	@(negedge clk); joystick[7] = 1; settle(4);
	@(negedge clk); joystick[7] = 0; settle(6);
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

// adaptive game navigation to the BACK cell (10)
task game_goto_cmd; int g; begin
	g = 0;
	while (gcell != 4'd10 && g < 30) begin
		dpad(3);   // up: grid rows->row0->BACK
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
	chk(gcell == 4'd10 && on_cmd == 1, "T2 enter game at BACK");

	// ---- T3: direction reaches first action; confirm = one press+release ----
	dpad(3); settle(3);
	chk(gcell == 4'd0, "T3 up from BACK -> cell0");
	begin int e0; e0 = ev_count;
		tap_fire(); settle(5);
		chk(ev_count - e0 == 2, "T3 exactly one press+release (2 edges)");
	end
	chk(virtual_code == 7'h4B, "T3 dispatched key K");
	chk(virtual_pressed == 0, "T3 key released");

	// ---- T4: confirm on CMD cycles back to Keyboard ----
	game_goto_cmd();
	chk(gcell == 4'd10, "T4 back to BACK cell");
	tap_fire(); settle(5);
	chk(game_active == 0 && commands_page == 0, "T4 Game->Keyboard");
	chk(selected_row == 0 && selected_col == 14, "T4 land on CMD");

	// ---- T5: multipage paging via A on NEXT + last-page memory ----
	page_count = 4'd3; cmd_count_r = 4'd6; cmd_key_b = 72'h41;
	cache_valid = 1; settle(10);
	tap_fire(); settle(5); // CMD->System
	tap_fire(); settle(5); // System->Game (enter at BACK)
	chk(game_active == 1, "T5 in game");
	chk(page_idx == 3'd0, "T5 replacement reset to page0");
	// from BACK (10): right -> NEXT cell (11); A pages forward, stays on NEXT
	dpad(0); settle(3);
	chk(gcell == 4'd11, "T5 at NEXT cell");
	tap_fire(); settle(5); chk(page_idx == 3'd1 && gcell == 4'd11, "T5 A on NEXT -> page1, stays");
	tap_fire(); settle(5); chk(page_idx == 3'd2, "T5 A on NEXT -> page2");
	tap_fire(); settle(5); chk(page_idx == 3'd2, "T5 A on NEXT clamps at last page");
	// exit via BACK, re-enter: last page remembered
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
	// BACK returns to normal keyboard
	game_goto_cmd();
	tap_fire(); settle(5);
	chk(game_active == 0 && commands_page == 0, "T7 BACK -> keyboard");

	// ---- T8: EAST/WEST at grid edges page, landing on the far side ----
	// re-enter game: CMD -> System -> Game (at the saved page 2 from T5/T7)
	tap_fire(); settle(5);
	tap_fire(); settle(5);
	chk(game_active == 1 && page_idx == 3'd2, "T8 re-enter at saved page");
	dpad(3); settle(3);
	chk(gcell == 4'd5, "T8 up from BACK -> last grid cell (5)");
	// walk to the row1 left edge, WEST: page 2->1, land on row1 right edge (5)
	dpad(1); settle(3);
	dpad(1); settle(3);
	dpad(1); settle(3);
	chk(page_idx == 3'd1 && gcell == 4'd5, "T8 WEST at left edge -> previous page, lands right");
	// keep walking west: 4, 3 (row1 col0); up -> 0; WEST: page 1->0, land 2
	dpad(1); settle(3);
	dpad(1); settle(3);
	dpad(3); settle(3);
	dpad(1); settle(3);
	chk(page_idx == 3'd0 && gcell == 4'd2, "T8 WEST at left edge -> page0, lands right");
	// EAST at row0 col2: page 0->1, land on the left edge (0)
	dpad(0); settle(3);
	chk(page_idx == 3'd1 && gcell == 4'd0, "T8 EAST at right edge -> next page, lands left");
	// walk right to the edge: 1, 2; EAST: page 1->2, land 0
	dpad(0); settle(3);
	dpad(0); settle(3);
	dpad(0); settle(3);
	chk(page_idx == 3'd2 && gcell == 4'd0, "T8 EAST -> page2, lands left");
	// EAST at the edge on the LAST page does not page: old row-wrap (2 -> 5)
	dpad(0); settle(3);
	dpad(0); settle(3);
	dpad(0); settle(3);
	chk(page_idx == 3'd2 && gcell == 4'd5, "T8 EAST at edge on last page wraps within page");

	// ---- T9: single-page profile: edges do not page (old walk behavior) ----
	page_count = 4'd1;
	settle(10);
	chk(page_idx == 3'd0, "T9 single page clamped to page0");
	dpad(1); settle(3);
	dpad(1); settle(3);
	chk(gcell == 4'd3, "T9 WEST walks left within the grid");
	dpad(3); settle(3);
	dpad(0); settle(3);
	dpad(0); settle(3);
	dpad(0); settle(3);
	chk(gcell == 4'd5 && page_idx == 3'd0, "T9 EAST at row0 edge wraps to row1, no page");
	dpad(1); settle(3);
	dpad(1); settle(3);
	dpad(3); settle(3);
	dpad(1); settle(3);
	chk(gcell == 4'd10 && page_idx == 3'd0, "T9 WEST at top-left corner -> BACK, no page");

	// ---- T10: edge landing vs the shorter-page clamp ----
	// state: page_count 2, np 6 (page 0), entered at BACK (10). The loader
	// refetches asynchronously: the transition cycle still sees the OLD
	// count, so a landing only survives if it is inside the old extent;
	// otherwise the existing clamp seats the last present (old) cell.
	page_count = 4'd2;
	settle(10);
	chk(page_idx == 3'd0 && gcell == 4'd10, "T10 clamp to page0, at BACK");
	dpad(3); settle(3);
	chk(gcell == 4'd5, "T10 up from BACK -> last grid cell (5)");
	// EAST at row1 right edge: page 0->1, landing on row1 col0 (3)
	dpad(0); settle(3);
	cache_valid = 0; settle(2);
	cache_valid = 1; settle(3);   // page-1 refetch, count still 6
	chk(page_idx == 3'd1 && gcell == 4'd3, "T10 EAST at edge -> page1, lands left (3)");
	// model page 1 as the short page (2 commands): the landing clamps
	cache_valid = 0; settle(2);
	cmd_count_r = 4'd2; cache_valid = 1; settle(3);
	chk(gcell == 4'd1, "T10 short page: landing clamps to last present cell (1)");
	// EAST at the row0 edge on the short page: row-wrap to PREV (9)
	dpad(0); settle(3);
	chk(gcell == 4'd9, "T10 EAST at edge on short page -> PREV");
	// A on PREV pages back to page 0 and stays on PREV
	tap_fire(); settle(5);
	cache_valid = 0; settle(2);
	cmd_count_r = 4'd6; cache_valid = 1; settle(3);   // page-0 refetch
	chk(page_idx == 3'd0 && gcell == 4'd9, "T10 A on PREV -> page0, stays on PREV");
	// footer walk: PREV -> BACK -> NEXT; A on NEXT pages forward
	dpad(0); settle(3);
	chk(gcell == 4'd10, "T10 footer right -> BACK");
	dpad(0); settle(3);
	chk(gcell == 4'd11, "T10 footer right -> NEXT");
	tap_fire(); settle(5);
	cache_valid = 0; settle(2);
	cmd_count_r = 4'd2; cache_valid = 1; settle(3);   // short page refill
	chk(page_idx == 3'd1 && gcell == 4'd11, "T10 A on NEXT -> short page, stays on NEXT");
	// WEST at the row0 left edge of the short page: page back; the landing
	// (2) is beyond the old extent (2), so the clamp seats cell 1
	dpad(3); settle(3);
	chk(gcell == 4'd1, "T10 up from NEXT -> last grid cell (1)");
	dpad(1); settle(3);
	chk(gcell == 4'd0, "T10 WEST within the short page");
	dpad(1); settle(3);
	cache_valid = 0; settle(2);
	cmd_count_r = 4'd6; cache_valid = 1; settle(3);   // page-0 refetch
	chk(page_idx == 3'd0 && gcell == 4'd1, "T10 WEST landing clamps to old last cell (1)");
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

	// ---- T13: two-key command dispatches sequentially (2026-12-01) ----
	// one two-key command (T then B): a confirm sends key1, an
	// imperceptible gap (~20 ms machine time -> ~10 ms sim here), then
	// key2 held ~10 ms and auto-released. A is free during the sequence.
	page_count = 4'd1;
	cmd_count_r = 4'd1;
	cmd_key_b  = 72'h0; cmd_key_b[0 +: 8]  = 8'h54;   // T
	cmd_key2_b = 72'h0; cmd_key2_b[0 +: 8] = 8'h42;   // B
	cmd_klen_b[0 +: 4] = 4'd2;   // v3 M3: klen classifies a two-key command
	cache_valid = 1; settle(10);
	chk(game_active == 1, "T13 in game");
	// re-entry focus is on BACK (footer); up from the footer lands on the
	// last present cell (np-1 = cell 0 here)
	dpad(3); settle(5);   // footer -> cell 0
	chk(gcell == 4'd0 && on_cmd == 0, "T13 focused on command cell 0 (not BACK)");
	p0 = press_n;
	e0 = ev_count;
	t = 0;
	fire_press();   settle(5);   // key1 goes down (A held)
	fire_release(); settle(5);   // key1 released -> gap starts
	while (press_n - p0 < 2 && t < 350000) begin @(negedge clk); t++; end
	settle(175000);   // let the ~5 ms key2 hold expire before the release check
	chk(press_n - p0 == 2, "T13 exactly two keypresses");
	chk(press_code[p0] == 7'h54, "T13 first press is key1 (T)");
	chk(press_code[p0+1] == 7'h42, "T13 second press is key2 (B)");
	chk(press_time[p0+1] - press_time[p0] > 32'd9_000_000,
	    "T13 imperceptible gap between the keys (>= ~10 ms)");
	chk(ev_count - e0 == 4, "T13 four events: 2 press + 2 release");
	chk(virtual_pressed == 0, "T13 key2 auto-released after the sequence");

	// ---- T14: eject mid-sequence: key1 releases, key2 never fires ----
	page_count = 4'd1;
	cmd_count_r = 4'd1;
	cmd_key_b  = 72'h0; cmd_key_b[0 +: 8]  = 8'h54;   // T
	cmd_key2_b = 72'h0; cmd_key2_b[0 +: 8] = 8'h42;   // B
	cmd_klen_b[0 +: 4] = 4'd2;   // v3 M3: klen classifies a two-key command
	cache_valid = 1; settle(10);
	chk(game_active == 1, "T14 in game before eject");
	p0 = press_n; e0 = ev_count;
	fire_press();   settle(30);   // key1 down, A still held (SEQ_K1)
	profile_valid = 0;            // eject while key1 is held
	settle(10);
	fire_release(); settle(10);
	chk(press_n - p0 == 1, "T14 eject: exactly one keypress (key1 only)");
	chk(press_code[p0] == 7'h54, "T14 eject: key1 is T");
	chk(ev_count - e0 == 2, "T14 eject: press + release only");
	chk(virtual_pressed == 0, "T14 eject: key1 released");
	chk(game_active == 0, "T14 eject force-exits the Game page");
	profile_valid = 1; settle(5);

	// ---- T15: 8-page profile pages forward (2026-12-01 corner fix) ----
	// the old 3-bit test (saved_page + 1) < page_count[2:0] was always false
	// at page_count == 8 (the format max): an 8-page profile could not page
	// forward at all. The 4-bit can_page_fwd guard fixes A on NEXT and the
	// EAST edge alike.
	page_count = 4'd8;
	cmd_count_r = 4'd3;
	cmd_key_b  = 72'h41;
	cmd_key2_b = 72'h0;
	cache_valid = 1; settle(10);
	chk(game_active == 0 && selected_row == 0 && selected_col == 14,
	    "T15 on keyboard at CMD after T14 eject");
	tap_fire(); settle(5);   // CMD -> System
	tap_fire(); settle(5);   // System -> Game
	chk(game_active == 1 && page_idx == 3'd0 && gcell == 4'd10,
	    "T15 re-enter 8-page profile at page0 on BACK");
	dpad(0); settle(3);
	chk(gcell == 4'd11, "T15 on NEXT");
	tap_fire(); settle(5);
	chk(page_idx == 3'd1 && gcell == 4'd11, "T15 A on NEXT pages 0->1 (8-page profile)");
	tap_fire(); settle(5);
	chk(page_idx == 3'd2 && gcell == 4'd11, "T15 A on NEXT pages 1->2");
	// EAST at the right edge uses the same guard: page 2->3, land on left
	dpad(3); settle(3);
	chk(gcell == 4'd2, "T15 up from NEXT -> last cell (2)");
	dpad(0); settle(3);
	chk(page_idx == 3'd3 && gcell == 4'd0, "T15 EAST at right edge pages 2->3, lands left");

	// ---- T16: SELECT quick switch Game <-> Keyboard (v3 M1) ----
	// T15 left us in the Game page with the saved keyboard cursor at (0,14)
	// (written by the T6 close). SELECT exits to the keyboard and restores it.
	chk(game_active == 1, "T16 in game before SELECT");
	select_tap();
	chk(game_active == 0 && commands_page == 0, "T16 SELECT: Game -> Keyboard");
	chk(selected_row == 0 && selected_col == 14, "T16 SELECT restored saved cursor");
	select_tap();
	chk(game_active == 1, "T16 SELECT: Keyboard -> Game direct");
	chk(gcell == 4'd10, "T16 game entry lands on BACK");
	select_tap();
	chk(game_active == 0, "T16 SELECT: Game -> Keyboard again");

	// ---- T17: a System detour must not clobber the saved cursor ----
	dpad(1); dpad(1); dpad(1); settle(3);
	chk(selected_row == 0 && selected_col == 11, "T17 cursor walked to (0,11)");
	select_tap();
	chk(game_active == 1, "T17 into Game (cursor snapshotted)");
	select_tap();
	chk(selected_row == 0 && selected_col == 11, "T17 cursor restored (0,11)");
	dpad(0); dpad(0); dpad(0); settle(3);
	tap_fire(); settle(5);
	chk(commands_page == 1, "T17 CMD -> System");
	select_tap();
	chk(game_active == 1 && commands_page == 0, "T17 SELECT: System -> Game");
	select_tap();
	chk(game_active == 0 && selected_row == 0 && selected_col == 11,
	    "T17 System detour kept the saved cursor (0,11)");

	// ---- T18: held SELECT = exactly one transition, no replay ----
	@(negedge clk); joystick[7] = 1; settle(100);
	chk(game_active == 1, "T18 held SELECT switched once");
	settle(100);
	chk(game_active == 1, "T18 hold does not retrigger");
	@(negedge clk); joystick[7] = 0; settle(10);
	chk(game_active == 1, "T18 release does not retrigger");
	select_tap();
	chk(game_active == 0, "T18 fresh tap exits cleanly");

	// ---- T19: SELECT ignored while a virtual key is held; no replay ----
	chk(game_active == 0, "T19 on keyboard");
	fire_press(); settle(5);
	chk(virtual_pressed == 1, "T19 key held down");
	select_tap();
	chk(game_active == 0 && commands_page == 0, "T19 SELECT ignored during key hold");
	fire_release(); settle(5);
	chk(virtual_pressed == 0, "T19 key released");
	chk(game_active == 0 && commands_page == 0, "T19 ignored SELECT did not replay");
	select_tap();
	chk(game_active == 1, "T19 fresh SELECT after release switches");

	// ---- T20: SELECT ignored during a two-key sequence ----
	page_count = 4'd1;
	cmd_count_r = 4'd1;
	cmd_key_b  = 72'h0; cmd_key_b[0 +: 8]  = 8'h54;   // T
	cmd_key2_b = 72'h0; cmd_key2_b[0 +: 8] = 8'h42;   // B
	cmd_klen_b[0 +: 4] = 4'd2;   // v3 M3: klen classifies a two-key command
	cache_valid = 1; settle(10);
	chk(game_active == 1, "T20 in game");
	dpad(3); settle(5);
	chk(gcell == 4'd0, "T20 focused on command cell 0");
	p0 = press_n;
	fire_press(); settle(5);    // key1 down (SEQ_K1)
	fire_release(); settle(5);  // key1 released -> gap (sequence running)
	chk(seq_busy == 1, "T20 sequence busy");
	select_tap();
	chk(game_active == 1 && seq_busy == 1, "T20 SELECT ignored during sequence");
	t = 0;
	while (press_n - p0 < 2 && t < 350000) begin @(negedge clk); t++; end
	settle(175000);             // key2 hold expires
	chk(press_n - p0 == 2 && press_code[p0] == 7'h54 && press_code[p0+1] == 7'h42,
	    "T20 sequence completed T then B");
	chk(seq_busy == 0 && virtual_pressed == 0, "T20 sequence done, key released");
	select_tap();
	chk(game_active == 0, "T20 SELECT works after the sequence");

	// ---- T21: no profile -> SELECT stays the opacity cycle (donor) ----
	profile_valid = 0; settle(10);
	chk(game_active == 0 && commands_page == 0, "T21 keyboard, no profile");
	begin int c0; c0 = tr_count;
		select_tap(); settle(5);
		chk(tr_count == c0 + 1, "T21 SELECT cycles opacity (no profile)");
		chk(game_active == 0, "T21 SELECT did not open Game");
	end
	goto_cmd();
	tap_fire(); settle(5);
	chk(commands_page == 1, "T21 CMD -> System");
	begin int c0; c0 = tr_count;
		select_tap(); settle(5);
		chk(tr_count == c0 + 1 && commands_page == 1, "T21 SELECT on System: opacity, stays");
	end
	tap_fire(); settle(5);
	chk(commands_page == 0 && selected_row == 0 && selected_col == 14, "T21 System exit (donor)");
	profile_valid = 1; settle(5);

	// ---- T22: START close/open after SELECT entry keeps Game + cursor ----
	page_count = 4'd1; cmd_count_r = 4'd1;
	cmd_key_b = 72'h41; cmd_key2_b = 72'h0;
	cache_valid = 1; settle(10);
	dpad(1); dpad(1); settle(3);            // (0,14) -> (0,12)
	chk(selected_row == 0 && selected_col == 12, "T22 cursor at (0,12)");
	select_tap();
	chk(game_active == 1, "T22 SELECT into Game (snapshot (0,12))");
	start_toggle(); settle(5);
	chk(active == 0, "T22 Start closes from Game");
	start_toggle(); settle(5);
	chk(active == 1 && game_active == 1, "T22 reopen stays in Game");
	chk(selected_row == 0 && selected_col == 12, "T22 cursor memory intact across close");
	select_tap();
	chk(game_active == 0 && selected_row == 0 && selected_col == 12, "T22 SELECT exit restores cursor");
	// System detour + Start close: the guard must not save System coords
	dpad(0); dpad(0); settle(3);            // (0,12) -> (0,14) CMD
	tap_fire(); settle(5);                  // CMD -> System (selected -> (0,0))
	chk(commands_page == 1, "T22 on System");
	select_tap();
	chk(game_active == 1 && commands_page == 0, "T22 SELECT: System -> Game");
	start_toggle(); settle(5);
	start_toggle(); settle(5);
	chk(active == 1 && game_active == 1, "T22 reopen after System-detour close");
	chk(selected_row == 0 && selected_col == 12,
	    "T22 close from Game did not save System coords");
	select_tap();
	chk(game_active == 0 && selected_row == 0 && selected_col == 12, "T22 final cursor (0,12)");

	// ---- T23: v3 display-only cell (klen=0): focusable, Confirm = no-op ----
	// Two commands: cell0 is display-only (klen=0), cell1 is a real single-key
	// command (klen=1, key B). The display-only cell must stay reachable by
	// navigation, but Confirm there must produce no key, no release, no virtual
	// event, no busy and no panel/focus change - while the real cell next door
	// still dispatches normally.
	page_count = 4'd1;
	cmd_count_r = 4'd2;
	cmd_key_b  = 72'h0; cmd_key_b[0 +: 8] = 8'h4B;   // K (cell0, display-only)
	cmd_key_b[8 +: 8] = 8'h42;                       // B (cell1, real)
	cmd_klen_b = 36'h000000010;   // cell0 klen=0 (display-only), cell1 klen=1
	cache_valid = 1; settle(10);
	chk(game_active == 0, "T23 on keyboard after T22 exit");
	select_tap(); settle(5);
	chk(game_active == 1, "T23 SELECT into Game");
	dpad(3); settle(5);
	chk(gcell == 4'd1, "T23 up from BACK -> last present cell (1)");
	dpad(1); settle(5);
	chk(gcell == 4'd0, "T23 display-only cell is reachable by nav");
	p0 = press_n; e0 = ev_count;
	tap_fire(); settle(10);
	chk(press_n - p0 == 0, "T23 confirm on display-only: no keypress");
	chk(ev_count - e0 == 0, "T23 confirm on display-only: no virtual events");
	chk(seq_busy == 0, "T23 confirm on display-only: dispatch not started");
	chk(game_active == 1 && gcell == 4'd0, "T23 panel and focus unchanged");
	// the real command next door still dispatches
	dpad(0); settle(5);
	chk(gcell == 4'd1, "T23 walked to real cell 1");
	p0 = press_n; e0 = ev_count;
	tap_fire(); settle(10);
	chk(press_n - p0 == 1 && press_code[p0] == 7'h42, "T23 real cell dispatches B");
	chk(ev_count - e0 == 2, "T23 real cell: press + release");
	chk(game_active == 1 && gcell == 4'd1, "T23 game page retained after dispatch");
	// restore single-key defaults for any later use
	cmd_klen_b = 36'h111111111;
	cmd_count_r = 4'd1; cmd_key_b = 72'h41; cmd_key2_b = 72'h0;

	settle(20);
	if (nfail == 0) $display("TB: A2O-GAME PASS (nfail=%0d checks=%0d)", nfail, ncheck);
	else $display("TB: A2O-GAME FAIL (nfail=%0d checks=%0d)", nfail, ncheck);
	$finish;
end

initial begin
	#300_000_000;
	$display("TB: A2O-GAME FAIL (watchdog)");
	$finish;
end
endmodule