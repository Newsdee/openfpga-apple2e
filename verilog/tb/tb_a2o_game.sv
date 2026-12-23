// tb_a2o_game.sv - Milestone C: canonical controller .a2o hook + a2o_game_ctrl.
// Self-driving; checks mode cycling, single-key dispatch, paging, focus graph,
// Option A (Start preserves the Game panel), and no-overlay donor parity.
// v3 M3 adds the display-only (klen=0) gate: the cell stays focusable but
// Confirm is a total no-op (T23).
// v3 M4c adds the paced multi-key dispatcher (klen 3..8): the TB models the
// keyboard handshake (key_ready/key_code latch on the press edge, the
// machine read strobe consumes the key) and drives T24-T28 - full sequence,
// phase timeouts + abort + recovery, cancel safety (eject / cache drop /
// START close), and nav/confirm suppression during a sequence.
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
reg [95:0] cmd_key_b = 96'h0;
reg [95:0] cmd_key2_b = 96'h0;   // 2nd key per command; 0 = single key
reg [47:0] cmd_klen_b = 48'h111111111111;   // 12 x 4-bit key counts; 0 = display-only
reg [767:0] cmd_keyseq_b = 768'h0;  // 12 x 8 keys (M4b): full sequences for paced dispatch

wire game_active, game_nav_left, game_nav_right, game_nav_up, game_nav_down;
wire game_confirm_pressed, game_confirm_released;
wire [6:0] a2o_key; wire a2o_press, a2o_release;
wire [2:0] page_idx; wire [3:0] gcell; wire on_cmd;
wire active, commands_page; wire [2:0] selected_row; wire [3:0] selected_col;
wire virtual_event, virtual_pressed; wire [6:0] virtual_code;
wire enabled_toggle;
wire seq_busy;   // game_ctrl dispatch in flight (SELECT gate, v3 M1)
wire tr_c;       // controller transparency_cycle pulse (M1 parity)
wire ov_top_w;   // overlay_top output - Diamond opacity cycle (T30)
wire game_abort; // paced-sequence timeout abort pulse (M4c)

virtual_keyboard_controller dut (
	.clk(clk), .reset(reset), .ps2_key(ps2_key), .joystick(joystick),
	.joystick_analog(joystick_analog), .enabled(enabled),
	.active(active), .commands_page(commands_page),
	.selected_row(selected_row), .selected_col(selected_col),
	.virtual_event(virtual_event), .virtual_pressed(virtual_pressed),
	.virtual_code(virtual_code), .enabled_toggle(enabled_toggle),
	.overlay_top(ov_top_w),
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
	.cmd_key2_b(cmd_key2_b), .cmd_klen_b(cmd_klen_b), .cmd_keyseq_b(cmd_keyseq_b),
	.kbd_key_ready(kd_m), .kbd_key_code(kcode_m), .kbd_reads(reads_m),
	.a2o_key(a2o_key), .a2o_press(a2o_press), .a2o_release(a2o_release),
	.game_abort(game_abort),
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

// M4c: game_abort pulse counter + the keyboard-handshake model.
// keyboard.v virtual path: the press edge latches the code and raises
// key_ready (K[7]); the machine read strobe ($C010-class) consumes the
// key. $C000-class polling never pulses reads - no pulse, no delivery.
// Statement order mirrors keyboard.v (reads clear first, the virtual
// edge latch second - a latch on the same cycle wins). model_latch_en=0
// models a guest keyboard that never accepts (the P_KD timeout path).
int abort_n = 0;
always @(posedge clk) if (game_abort) abort_n++;
reg kd_m = 0;
reg [6:0] kcode_m = 0;
reg reads_m = 0;
reg model_latch_en = 1;
reg vev_d_m = 0;
always @(posedge clk) begin
	vev_d_m <= virtual_event;
	if (reads_m) kd_m <= 1'b0;
	if (vev_d_m != virtual_event && virtual_pressed && model_latch_en) begin
		kcode_m <= virtual_code;
		kd_m <= 1'b1;
	end
end

// two-key sequence capture: press codes + times, in order. CUMULATIVE for
// the whole run (hygiene rule): T1-T23 use ~7 presses, the M4c paced tests
// T24-T28 add ~23 more - size for all of them.
reg [6:0]  press_code [0:63];
reg [31:0] press_time [0:63];
int press_n = 0;
int p0 = 0, e0 = 0, t = 0, a0 = 0;   // per-test scratch (module scope: this Verilator
// build does not parse int declarations inside the initial block)
always @(posedge virtual_event) begin
	#1;
	if (virtual_pressed && press_n < 64) begin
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

// M4c paced-dispatch helpers -------------------------------------------

// one machine read-strobe pulse ($C010-class): the guest consumes the
// pending key (key_ready falls on the same edge in the model).
task guest_read; begin
	@(negedge clk); reads_m = 1;
	@(negedge clk); reads_m = 0;
end endtask

// descriptor: cell0 = the 4-key command W A R P (klen=4). The legacy repack
// ports mirror the cache's static wiring: key1=W, key2=A.
task set_seq4; begin
	cmd_keyseq_b = 768'h0;
	cmd_keyseq_b[0 +: 8]  = 8'h57;   // W
	cmd_keyseq_b[8 +: 8]  = 8'h41;   // A
	cmd_keyseq_b[16 +: 8] = 8'h52;   // R
	cmd_keyseq_b[24 +: 8] = 8'h50;   // P
	cmd_key_b  = 96'h0; cmd_key_b[0 +: 8]  = 8'h57;
	cmd_key2_b = 96'h0; cmd_key2_b[0 +: 8] = 8'h41;
	cmd_klen_b = 48'h0; cmd_klen_b[0 +: 4] = 4'd4;
	cmd_count_r = 4'd1;
	page_count = 4'd1;
	cache_valid = 1; settle(10);
end endtask

// enter the Game page from any state and land on cell 0 (np=1: down from
// the BACK band reaches cell 0 - the band sits above the grid in M5).
task enter_game_cell0; begin
	if (game_active) begin game_goto_cmd(); dpad(0); dpad(0); settle(3); tap_fire(); settle(5); end   // CMD confirm -> keyboard
	select_tap(); settle(5);                              // -> Game (gcell retained)
	chk(game_active == 1, "enter: landed on the Game page");
	game_goto_cmd(); settle(3);                           // -> BACK
	dpad(2); settle(5);                                   // BACK -> cell0 (np=1 clamps)
	chk(gcell == 4'd0, "enter: focus on cell 0");
end endtask

// guest acks keys `first..first+n-1` of the sequence anchored at `base`:
// wait for each press to land, let key_ready rise (2-cycle latch latency),
// then pulse the read strobe. A reads pulse without key_ready consumes
// nothing, so the settle is load-bearing.
task ack_keys(input int base, input int first, input int n);
	int i, tt;
	begin
		for (i = first; i < first + n; i = i + 1) begin
			tt = 0;
			while (press_n - base < i + 1 && tt < 500000) begin @(negedge clk); tt++; end
			settle(5);
			guest_read();
		end
	end
endtask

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

// adaptive game navigation to the BACK cell (13, M5 top band)
task game_goto_cmd; int g; begin
	g = 0;
	while (gcell != 4'd13 && g < 50) begin
		if (gcell == 4'd12) dpad(0);      // PREV -> BACK
		else if (gcell == 4'd14) dpad(1); // NEXT -> BACK
		else if (gcell == 4'd15) dpad(1); // CMD -> NEXT (then NEXT -> BACK)
		else if (gcell >= 4'd3) dpad(3);  // grid rows 1-3: up toward row 0
		else if (gcell == 4'd0) dpad(0);  // row0 col0 -> col1
		else if (gcell == 4'd2) dpad(1);  // row0 col2 -> col1
		else dpad(3);                     // row0 col1: up -> BACK
		settle(3);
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

	// ---- T2: with profile: CMD -> System -> Game, enter at BACK ----
	profile_valid = 1; page_count = 4'd1; cache_valid = 1;
	cmd_count_r = 4'd1; cmd_key_b = 96'h4B; settle(10);
	tap_fire(); settle(5);
	chk(commands_page == 1, "T2 CMD->System");
	tap_fire(); settle(5);
	chk(game_active == 1 && commands_page == 0, "T2 System->Game");
	chk(gcell == 4'd13 && on_cmd == 1, "T2 enter game at BACK");

	// ---- T3: direction reaches first action; confirm = one press+release ----
	dpad(2); settle(3);
	chk(gcell == 4'd0, "T3 down from BACK -> cell0");
	begin int e0; e0 = ev_count;
		tap_fire(); settle(5);
		chk(ev_count - e0 == 2, "T3 exactly one press+release (2 edges)");
	end
	chk(virtual_code == 7'h4B, "T3 dispatched key K");
	chk(virtual_pressed == 0, "T3 key released");

	// ---- T4: confirm on CMD cycles back to Keyboard ----
	game_goto_cmd();
	chk(gcell == 4'd13, "T4 back to BACK cell");
	tap_fire(); settle(5);
	chk(game_active == 0 && commands_page == 0, "T4 Game->Keyboard");
	chk(selected_row == 0 && selected_col == 14, "T4 land on CMD");

	// ---- T5: multipage paging via A on NEXT + last-page memory ----
	page_count = 4'd3; cmd_count_r = 4'd6; cmd_key_b = 96'h41;
	cache_valid = 1; settle(10);
	tap_fire(); settle(5); // CMD->System
	tap_fire(); settle(5); // System->Game (enter at BACK)
	chk(game_active == 1, "T5 in game");
	chk(page_idx == 3'd0, "T5 replacement reset to page0");
	// from BACK (13): right -> NEXT cell (14); A pages forward, stays on NEXT
	dpad(0); settle(3);
	chk(gcell == 4'd14, "T5 at NEXT cell");
	tap_fire(); settle(5); chk(page_idx == 3'd1 && gcell == 4'd14, "T5 A on NEXT -> page1, stays");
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
	dpad(2); settle(3); dpad(0); settle(3); dpad(2); settle(3);
	chk(gcell == 4'd5, "T8 down-right-down from BACK -> cell5 (row1 col2)");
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
	chk(gcell == 4'd13 && page_idx == 3'd0, "T9 WEST at top-left corner -> BACK, no page");

	// ---- T10: edge landing vs the shorter-page clamp ----
	// state: page_count 2, np 6 (page 0), entered at BACK (13). The loader
	// refetches asynchronously: the transition cycle still sees the OLD
	// count, so a landing only survives if it is inside the old extent;
	// otherwise the existing clamp seats the last present (old) cell.
	page_count = 4'd2;
	settle(10);
	chk(page_idx == 3'd0 && gcell == 4'd13, "T10 clamp to page0, at BACK");
	dpad(2); settle(3); dpad(0); settle(3); dpad(2); settle(3);
	chk(gcell == 4'd5, "T10 down-right-down from BACK -> cell5 (row1 col2)");
	// EAST at row1 right edge: page 0->1, landing on row1 col0 (3)
	dpad(0); settle(3);
	cache_valid = 0; settle(2);
	cache_valid = 1; settle(3);   // page-1 refetch, count still 6
	chk(page_idx == 3'd1 && gcell == 4'd3, "T10 EAST at edge -> page1, lands left (3)");
	// model page 1 as the short page (2 commands): the landing clamps
	cache_valid = 0; settle(2);
	cmd_count_r = 4'd2; cache_valid = 1; settle(3);
	chk(gcell == 4'd1, "T10 short page: landing clamps to last present cell (1)");
	// EAST past the last cell on the short page: -> PREV (12)
	dpad(0); settle(3);
	chk(gcell == 4'd12, "T10 EAST at edge on short page -> PREV");
	// A on PREV pages back to page 0 and stays on PREV
	tap_fire(); settle(5);
	cache_valid = 0; settle(2);
	cmd_count_r = 4'd6; cache_valid = 1; settle(3);   // page-0 refetch
	chk(page_idx == 3'd0 && gcell == 4'd12, "T10 A on PREV -> page0, stays on PREV");
	// band walk: PREV -> BACK -> NEXT; A on NEXT pages forward
	dpad(0); settle(3);
	chk(gcell == 4'd13, "T10 band right -> BACK");
	dpad(0); settle(3);
	chk(gcell == 4'd14, "T10 band right -> NEXT");
	tap_fire(); settle(5);
	cache_valid = 0; settle(2);
	cmd_count_r = 4'd2; cache_valid = 1; settle(3);   // short page refill
	chk(page_idx == 3'd1 && gcell == 4'd14, "T10 A on NEXT -> short page, stays on NEXT");
	// WEST at the row0 left edge of the short page: page back; the landing
	// (2) is beyond the old extent (2), so the clamp seats cell 1
	dpad(2); settle(3);
	chk(gcell == 4'd1, "T10 down from NEXT -> last present cell (1)");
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
	cmd_key_b  = 96'h0; cmd_key_b[0 +: 8]  = 8'h54;   // T
	cmd_key2_b = 96'h0; cmd_key2_b[0 +: 8] = 8'h42;   // B
	cmd_klen_b[0 +: 4] = 4'd2;   // v3 M3: klen classifies a two-key command
	cache_valid = 1; settle(10);
	chk(game_active == 1, "T13 in game");
	// re-entry focus is on BACK (band); down from the band lands on row0
	// col1 (np=1 clamps to cell 0 here)
	dpad(2);; settle(5);   // band -> cell 0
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
	cmd_key_b  = 96'h0; cmd_key_b[0 +: 8]  = 8'h54;   // T
	cmd_key2_b = 96'h0; cmd_key2_b[0 +: 8] = 8'h42;   // B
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
	cmd_key_b  = 96'h41;
	cmd_key2_b = 96'h0;
	cache_valid = 1; settle(10);
	chk(game_active == 0 && selected_row == 0 && selected_col == 14,
	    "T15 on keyboard at CMD after T14 eject");
	tap_fire(); settle(5);   // CMD -> System
	tap_fire(); settle(5);   // System -> Game
	chk(game_active == 1 && page_idx == 3'd0 && gcell == 4'd13,
	    "T15 re-enter 8-page profile at page0 on BACK");
	dpad(0); settle(3);
	chk(gcell == 4'd14, "T15 on NEXT");
	tap_fire(); settle(5);
	chk(page_idx == 3'd1 && gcell == 4'd14, "T15 A on NEXT pages 0->1 (8-page profile)");
	tap_fire(); settle(5);
	chk(page_idx == 3'd2 && gcell == 4'd14, "T15 A on NEXT pages 1->2");
	// EAST at the right edge uses the same guard: page 2->3, land on left
	dpad(2); settle(3);
	chk(gcell == 4'd2, "T15 down from NEXT -> last cell (2)");
	dpad(0); settle(3);
	chk(page_idx == 3'd3 && gcell == 4'd0, "T15 EAST at right edge pages 2->3, lands left");

	// ---- T16: SELECT toggles Game <-> Keyboard (owner 2026-12-23) ----
	// SELECT on the Game page returns to the keyboard and restores the saved
	// cursor; SELECT from the keyboard snapshots it and enters Game. The
	// overlay-closed open stays on the Game page. T15 left us in the Game
	// page with the saved keyboard cursor at (0,14).
	chk(game_active == 1, "T16 in game before SELECT");
	select_tap();
	chk(game_active == 0 && commands_page == 0, "T16 SELECT on Game returns to keyboard");
	chk(selected_row == 0 && selected_col == 14, "T16 return restores saved keyboard cursor");
	select_tap();
	chk(game_active == 1, "T16 SELECT from Keyboard switches to Game");
	select_tap();
	chk(game_active == 0, "T16 second return keeps the toggle");
	select_tap();
	chk(game_active == 1, "T16 keyboard -> Game again");
	game_goto_cmd(); dpad(0); dpad(0); settle(3);
	tap_fire(); settle(5);
	chk(game_active == 0 && commands_page == 0, "T16 Confirm-on-CMD exits to keyboard");
	select_tap();
	chk(game_active == 1, "T16 re-enter Game for T17");

	// ---- T17: page detours keep the keyboard walk and exits intact ----
	game_goto_cmd(); dpad(0); dpad(0); settle(3);
	tap_fire(); settle(5);
	dpad(1); dpad(1); dpad(1); settle(3);
	chk(selected_row == 0 && selected_col == 11, "T17 cursor walked to (0,11)");
	select_tap();
	chk(game_active == 1, "T17 into Game");
	game_goto_cmd(); dpad(0); dpad(0); settle(3);
	tap_fire(); settle(5);
	chk(game_active == 0 && selected_row == 0 && selected_col == 14,
	    "T17 CMD exit parks the cursor at CMD (donor)");
	goto_cmd();
	tap_fire(); settle(5);
	chk(commands_page == 1, "T17 CMD -> System");
	select_tap();
	chk(game_active == 1 && commands_page == 0, "T17 SELECT: System -> Game");
	game_goto_cmd(); dpad(0); dpad(0); settle(3);
	tap_fire(); settle(5);
	chk(game_active == 0 && selected_row == 0 && selected_col == 14,
	    "T17 System detour ended back on keyboard at CMD");

	// ---- T18: held SELECT = one transition, no replay ----
	@(negedge clk); joystick[7] = 1; settle(100);
	chk(game_active == 1, "T18 held SELECT switched once");
	settle(100);
	chk(game_active == 1, "T18 hold does not retrigger");
	@(negedge clk); joystick[7] = 0; settle(10);
	chk(game_active == 1, "T18 release does not retrigger");
	select_tap();
	chk(game_active == 0, "T18 fresh tap on Game returns to keyboard");
	select_tap();
	chk(game_active == 1, "T18 re-enter keeps the toggle");

	// ---- T19: SELECT ignored while a virtual key is held; no replay ----
	game_goto_cmd(); dpad(0); dpad(0); settle(3);
	tap_fire(); settle(5);
	chk(game_active == 0, "T19 on keyboard");
	dpad(1); settle(3);   // off CMD: Confirm there would enter System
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
	cmd_key_b  = 96'h0; cmd_key_b[0 +: 8]  = 8'h54;   // T
	cmd_key2_b = 96'h0; cmd_key2_b[0 +: 8] = 8'h42;   // B
	cmd_klen_b[0 +: 4] = 4'd2;   // v3 M3: klen classifies a two-key command
	cache_valid = 1; settle(10);
	chk(game_active == 1, "T20 in game");
	dpad(1); dpad(1); dpad(1); settle(3);   // CMD -> band PREV
	dpad(2); settle(5);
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
	chk(game_active == 0, "T20 SELECT after sequence returns to keyboard");

	// ---- T21: no profile -> SELECT no longer cycles opacity (owner 2026-12-22) ----
	// Opacity is Diamond-key only now; SELECT without a profile just opens
	// (or stays on) the keyboard page.
	profile_valid = 0; settle(10);
	chk(game_active == 0 && commands_page == 0, "T21 keyboard, no profile");
	begin int c0; c0 = tr_count;
		select_tap(); settle(5);
		chk(tr_count == c0, "T21 SELECT no longer cycles opacity (no profile)");
		chk(game_active == 0, "T21 SELECT did not open Game");
	end
	start_toggle(); settle(5);
	chk(active == 0, "T21 Start closes");
	select_tap(); settle(5);
	chk(active == 1 && game_active == 0, "T21 SELECT opens on keyboard without profile");
	goto_cmd();
	tap_fire(); settle(5);
	chk(commands_page == 1, "T21 CMD -> System");
	begin int c0; c0 = tr_count;
		select_tap(); settle(5);
		chk(tr_count == c0 && commands_page == 1, "T21 SELECT on System: stays, no opacity");
	end
	tap_fire(); settle(5);
	chk(commands_page == 0 && selected_row == 0 && selected_col == 14, "T21 System exit (donor)");
	profile_valid = 1; settle(5);
	// ---- T22: START close/open after SELECT entry keeps Game + cursor ----
	page_count = 4'd1; cmd_count_r = 4'd1;
	cmd_key_b = 96'h41; cmd_key2_b = 96'h0;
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
	game_goto_cmd(); dpad(0); dpad(0); settle(3);
	tap_fire(); settle(5);
	chk(game_active == 0 && selected_row == 0 && selected_col == 14, "T22 CMD exit parks cursor at CMD");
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
	chk(game_active == 0, "T22 SELECT on Game returns to keyboard");
	select_tap();
	chk(game_active == 1, "T22 SELECT re-enters Game");
	game_goto_cmd(); dpad(0); dpad(0); settle(3);
	tap_fire(); settle(5);
	chk(game_active == 0, "T22 CMD exit to keyboard");

	// ---- T23: v3 display-only cell (klen=0): focusable, Confirm = no-op ----
	// Two commands: cell0 is display-only (klen=0), cell1 is a real single-key
	// command (klen=1, key B). The display-only cell must stay reachable by
	// navigation, but Confirm there must produce no key, no release, no virtual
	// event, no busy and no panel/focus change - while the real cell next door
	// still dispatches normally.
	page_count = 4'd1;
	cmd_count_r = 4'd2;
	cmd_key_b  = 96'h0; cmd_key_b[0 +: 8] = 8'h4B;   // K (cell0, display-only)
	cmd_key_b[8 +: 8] = 8'h42;                       // B (cell1, real)
	cmd_klen_b = 48'h000000000010;   // cell0 klen=0 (display-only), cell1 klen=1
	cache_valid = 1; settle(10);
	chk(game_active == 0, "T23 on keyboard after T22 exit");
	select_tap(); settle(5);
	chk(game_active == 1, "T23 SELECT into Game");
	game_goto_cmd(); settle(3);   // deterministic entry: BACK
	dpad(2); settle(5);
	chk(gcell == 4'd1, "T23 down from BACK -> last present cell (1)");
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
	cmd_klen_b = 48'h111111111111;
	cmd_count_r = 4'd1; cmd_key_b = 96'h41; cmd_key2_b = 96'h0;

	// ---- T24: paced 4-key sequence (M4c): one PROVEN press/release pair
	// per key (guest acks each with the read strobe), >= ~20 ms between keys
	// (the v2 two-key gap precedent), exact order, no abort, idle at the end.
	set_seq4;
	enter_game_cell0;
	p0 = press_n; e0 = ev_count; a0 = abort_n;
	tap_fire();                     // confirm -> paced starts, W down
	ack_keys(p0, 0, 4);             // guest acks W A R P as they land
	t = 0;
	while (seq_busy && t < 500000) begin @(negedge clk); t++; end
	chk(press_n - p0 == 4, "T24 exactly four keypresses");
	chk(press_code[p0] == 7'h57 && press_code[p0+1] == 7'h41 &&
	    press_code[p0+2] == 7'h52 && press_code[p0+3] == 7'h50,
	    "T24 order W A R P (no case conversion, nothing appended)");
	chk(press_time[p0+1] - press_time[p0] > 32'd19_000_000,
	    "T24 >= ~20 ms between paced keys");
	chk(ev_count - e0 == 8, "T24 eight events: 4 press + 4 release");
	chk(abort_n == a0, "T24 no abort on a fully acked sequence");
	chk(kd_m == 0, "T24 every key consumed by the guest");
	chk(seq_busy == 0 && virtual_pressed == 0, "T24 sequence done, key released");

	// ---- T25: P_CLR timeout (the guest stops acking): abort releases the
	// held key, stops the suffix, pulses game_abort ONCE, no retry - and a
	// fresh confirm dispatches the full sequence again (no faked ack, no
	// stuck state). The held key stays pending in the keyboard model until
	// read (keyboard.v semantics: release does not clear key_ready).
	set_seq4;
	enter_game_cell0;
	p0 = press_n; e0 = ev_count; a0 = abort_n;
	tap_fire();
	ack_keys(p0, 0, 1);             // W delivered; A lands and is NOT acked
	t = 0;
	while (abort_n == a0 && t < 4200000) begin @(negedge clk); t++; end
	chk(abort_n == a0 + 1, "T25 P_CLR timeout raised exactly one abort");
	chk(press_n - p0 == 2, "T25 suffix stopped after the timeout");
	chk(press_code[p0+1] == 7'h41, "T25 the held key at timeout was A");
	chk(ev_count - e0 == 4, "T25 press+release for W, press+release for A");
	chk(virtual_pressed == 0, "T25 held key released on abort");
	chk(seq_busy == 0, "T25 sequence cleared");
	chk(game_active == 1 && gcell == 4'd0, "T25 abort keeps page + focus");
	// recovery: a fresh confirm dispatches the full sequence again
	p0 = press_n;
	tap_fire();
	ack_keys(p0, 0, 4);
	t = 0;
	while (seq_busy && t < 500000) begin @(negedge clk); t++; end
	chk(press_n - p0 == 4 && seq_busy == 0, "T25 recovery: full sequence after abort");
	chk(abort_n == a0 + 1, "T25 recovery raised no second abort");

	// ---- T26: P_KD timeout (the guest keyboard never latches the press):
	// the press event still fired once, then the same abort contract.
	set_seq4;
	enter_game_cell0;
	model_latch_en = 0;             // kd never rises -> P_KD can never accept
	p0 = press_n; e0 = ev_count; a0 = abort_n;
	tap_fire();
	t = 0;
	while (abort_n == a0 && t < 4200000) begin @(negedge clk); t++; end
	chk(abort_n == a0 + 1, "T26 P_KD timeout raised exactly one abort");
	chk(press_n - p0 == 1, "T26 one press event, no suffix");
	chk(ev_count - e0 == 2, "T26 press + release only");
	chk(virtual_pressed == 0, "T26 held key released on abort");
	chk(seq_busy == 0, "T26 sequence cleared");
	model_latch_en = 1;
	p0 = press_n;
	tap_fire();
	ack_keys(p0, 0, 4);
	t = 0;
	while (seq_busy && t < 500000) begin @(negedge clk); t++; end
	chk(press_n - p0 == 4 && seq_busy == 0 && abort_n == a0 + 1,
	    "T26 recovery: full sequence, no extra abort");

	// ---- T27: cancel safety - eject, cache drop and START close all stop a
	// paced sequence SILENTLY (release the held key, no game_abort pulse).
	// T27a eject mid-sequence with A idle: the controller releases the held
	// dispatch key in its eject branch (game_active falls on the same edge,
	// so the game controller's a2o_release pulse alone could not reach it).
	set_seq4;
	enter_game_cell0;
	p0 = press_n; e0 = ev_count; a0 = abort_n;
	tap_fire(); settle(20);         // key0 held (P_KD/P_CLR, no ack yet)
	profile_valid = 0;              // eject while the paced key is held
	settle(10);
	chk(press_n - p0 == 1, "T27a eject: only key0 pressed");
	chk(ev_count - e0 == 2, "T27a eject: press + release (held key released)");
	chk(virtual_pressed == 0 && seq_busy == 0, "T27a eject: released, sequence cleared");
	chk(abort_n == a0, "T27a eject: silent cancel (no abort)");
	chk(game_active == 0, "T27a eject: force-exit");
	profile_valid = 1; settle(5);
	// T27b cache drop mid-sequence (after one delivered key): the game page
	// is kept, the held key releases through the normal a2o path.
	set_seq4;
	enter_game_cell0;
	p0 = press_n; e0 = ev_count; a0 = abort_n;
	tap_fire();
	ack_keys(p0, 0, 1);             // W delivered
	t = 0;
	while (press_n - p0 < 2 && t < 500000) begin @(negedge clk); t++; end
	settle(5);                      // A held in P_KD/P_CLR
	cache_valid = 0; settle(5);     // refetch starts -> cancel
	cache_valid = 1; settle(10);
	chk(press_n - p0 == 2, "T27b cache drop: suffix stopped");
	chk(ev_count - e0 == 4, "T27b cache drop: 2 presses + 2 releases");
	chk(virtual_pressed == 0 && seq_busy == 0, "T27b cache drop: released, cleared");
	chk(abort_n == a0, "T27b cache drop: silent cancel");
	chk(game_active == 1, "T27b cache drop: game page kept");
	// T27c START close mid-sequence: close_overlay releases the SOURCE_SELECT
	// key and game_ctrl cancels silently; reopen stays in the Game page.
	set_seq4;
	enter_game_cell0;
	p0 = press_n; e0 = ev_count; a0 = abort_n;
	tap_fire(); settle(20);         // key0 held
	start_toggle(); settle(10);
	chk(active == 0, "T27c overlay closed mid-sequence");
	chk(press_n - p0 == 1 && ev_count - e0 == 2, "T27c press + release only");
	chk(virtual_pressed == 0 && seq_busy == 0, "T27c released, sequence cleared");
	chk(abort_n == a0, "T27c silent cancel");
	start_toggle(); settle(10);
	chk(game_active == 1, "T27c reopen stays in Game (Option A)");

	// ---- T28: navigation and Confirm are ignored during a paced sequence
	// (the v2 SEQ_GAP/SEQ_K2 nav behavior is unchanged and stays tested by
	// T13/T20). The sequence still completes after the ignored inputs.
	set_seq4;
	enter_game_cell0;
	p0 = press_n; e0 = ev_count;
	tap_fire();
	ack_keys(p0, 0, 1);             // W delivered -> gap running
	settle(5);
	dpad(0); dpad(1); dpad(2); dpad(3);   // all four directions ignored
	tap_fire();                          // Confirm ignored mid-sequence
	chk(gcell == 4'd0, "T28 nav+confirm ignored during paced sequence");
	chk(seq_busy == 1, "T28 sequence still busy");
	ack_keys(p0, 1, 3);             // guest acks A R P
	t = 0;
	while (seq_busy && t < 500000) begin @(negedge clk); t++; end
	chk(press_n - p0 == 4, "T28 sequence completed after ignored inputs");
	chk(press_code[p0+3] == 7'h50, "T28 last key is P");
	chk(seq_busy == 0 && virtual_pressed == 0, "T28 idle after completion");
	// restore single-key defaults for any later use
	cmd_klen_b = 48'h111111111111;
	cmd_keyseq_b = 768'h0;
	cmd_count_r = 4'd1; cmd_key_b = 96'h41; cmd_key2_b = 96'h0;

	// ---- T29: right-column walk v2 chains (owner HW 2026-12-23; expert T9) ----
	// down (0,14)->(2,13)->(4,8); up mirrors; RETURN (1,13) keeps its own
	// chain: right (2,12)->(1,13), generic up (1,13)->(0,13), down
	// (1,13)->(3,12)->(4,7).
	if (game_active) begin select_tap(); settle(5); end
	chk(active == 1 && game_active == 0 && commands_page == 0, "T29 keyboard start");
	profile_valid = 1; settle(5);
	goto_cmd(); settle(3);
	chk(selected_row == 0 && selected_col == 14, "T29 parked at CMD (0,14)");
	dpad(2); settle(5);
	chk(selected_row == 2 && selected_col == 13, "T29 down (0,14)->(2,13)");
	dpad(2); settle(5);
	chk(selected_row == 4 && selected_col == 8, "T29 down (2,13)->(4,8)");
	dpad(3); settle(5);
	chk(selected_row == 2 && selected_col == 13, "T29 up (4,8)->(2,13)");
	dpad(3); settle(5);
	chk(selected_row == 0 && selected_col == 14, "T29 up (2,13)->(0,14)");
	dpad(2); settle(5);
	chk(selected_row == 2 && selected_col == 13, "T29 re-down to (2,13)");
	dpad(1); settle(5);
	chk(selected_row == 2 && selected_col == 12, "T29 left to (2,12)");
	dpad(0); settle(5);
	chk(selected_row == 1 && selected_col == 13, "T29 right (2,12)->(1,13) RETURN");
	dpad(3); settle(5);
	chk(selected_row == 0 && selected_col == 13, "T29 generic up (1,13)->(0,13)");
	dpad(2); settle(5);
	chk(selected_row == 1 && selected_col == 13, "T29 generic down (0,13)->(1,13)");
	dpad(2); settle(5);
	chk(selected_row == 3 && selected_col == 12, "T29 down (1,13)->(3,12)");
	dpad(2); settle(5);
	chk(selected_row == 4 && selected_col == 7, "T29 down (3,12)->(4,7)");

	// ---- T30: SELECT toggle completion (expert T1/T3/T5 remnants) ----
	// (a) snapshot-restore proof across a Game-page detour; (b) opacity
	// isolation WITH a profile + Diamond still cycles it; (c) closed+SELECT
	// with a profile opens ON the Game page.
	goto_cmd(); dpad(1); dpad(1); dpad(1); settle(5);
	chk(selected_row == 0 && selected_col == 11, "T30 cursor at (0,11)");
	begin int t0; t0 = tr_count;
	select_tap(); settle(5);
	chk(game_active == 1, "T30 into Game (keyboard cursor snapshotted)");
	dpad(0); dpad(0); dpad(2); settle(5);
	select_tap(); settle(5);
	chk(game_active == 0 && selected_row == 0 && selected_col == 11,
	    "T30 SELECT back restores the snapshot, not the game focus");
	chk(tr_count == t0, "T30 SELECT toggle never cycles opacity (profile mounted)");
	end
	begin int t1; t1 = ov_top_w;
	@(negedge clk); joystick[8] = 1; settle(4);
	@(negedge clk); joystick[8] = 0; settle(6);
	chk(ov_top_w != t1, "T30 Diamond still cycles overlay opacity");
	end
	start_toggle(); settle(5);
	chk(active == 0, "T30 overlay closed");
	select_tap(); settle(6);
	chk(active == 1 && game_active == 1, "T30 closed+SELECT opens on Game (profile)");
	select_tap(); settle(5);
	chk(game_active == 0 && active == 1, "T30 SELECT back to keyboard, overlay stays open");

	settle(20);
	if (nfail == 0) $display("TB: A2O-GAME PASS (nfail=%0d checks=%0d)", nfail, ncheck);
	else $display("TB: A2O-GAME FAIL (nfail=%0d checks=%0d)", nfail, ncheck);
	$finish;
end

initial begin
	#2_000_000_000;   // 2 s: the T25/T26 timeout tests alone burn ~250 ms each
	$display("TB: A2O-GAME FAIL (watchdog)");
	$finish;
end
endmodule