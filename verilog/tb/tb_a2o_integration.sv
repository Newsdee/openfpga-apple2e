// tb_a2o_integration.sv - v2 acceptance test: the REAL loader + text cache +
// a2o_game_ctrl + canonical controller, end to end.
//
// The single highest-risk bug this release must not have: the key delivered
// to the Apple II must match the command visibly selected, including after
// paging or replacing a profile. The controller dispatches from the SAME
// current-page text cache that supplies the visible label, so this TB drives
// the full path (bridge DMA -> loader validate -> cache walk -> controller
// dispatch -> canonical virtual_event) and checks the delivered key.
//
// Profile (verilog/tb/a2o_vec/regr.hex): page 1 = 2 commands (K "Climb
// ladder", O "Open coffin"), page 2 = 9 commands (keys A..I, labels
// "Cmd0".."Cmd8").
//
// Wiring under test mirrors the shipping top (apf_stream_video_top.v):
// the loader's pg_idx is driven by the controller's selected page
// (page_idx), and the cache gates its S_WAIT on the loader's REGISTERED
// descriptor index (pg_idx_r) so a page change cannot walk the previous
// page's start address. With pg_idx tied to 0 (the old bench) the A1
// ninth-command check tests a bench wiring error, not the Pocket.
//
// Checks:
//   A1 page2 cell8 (9th command) dispatches its own key (I=0x49), not a
//       fixed-stride neighbour's key.
//   A2 profile replacement at the same page index: the cache invalidates,
//       a confirm pressed+held through the refill produces ZERO virtual
//       events (window counted, not one-cycle-sampled), and a fresh confirm
//       AFTER the refill dispatches exactly one press+release of the NEW
//       key. No footer/joystick leakage.
//
// Build+run: verilog/tb/run_tb_a2o_integration.sh (CWD = repo root).
`timescale 1ns/1ps
module tb_a2o_integration;

	reg clk_74a = 1'b0;
	reg clk_m   = 1'b0;
	initial forever #6.734  clk_74a = ~clk_74a;
	initial forever #34.922 clk_m   = ~clk_m;

	// fake host (bridge DMA)
	reg         bridge_wr = 1'b0;
	reg  [31:0] bridge_addr = 32'd0;
	reg  [31:0] bridge_wr_data = 32'd0;
	reg  [31:0] slot_size = 32'd0;
	reg         reset_m = 1'b1;

	// loader
	wire        profile_valid;
	wire [3:0]  page_count;
	wire [2:0]  reject_reason;
	wire [10:0] pg_start;
	wire [11:0] pg_len;
	wire [3:0]  pg_count;
	wire [6:0]  cmd_key;
	wire [6:0]  cmd_key2;
	wire [11:0] cmd_off;
	wire [4:0]  cmd_len;
	wire [7:0]  byte_q;
	wire        byte_busy;
	wire        pub_toggle;
	wire [10:0] byte_addr;

	a2o_loader loader (
		.clk_74a(clk_74a), .bridge_wr(bridge_wr), .bridge_addr(bridge_addr),
		.bridge_wr_data(bridge_wr_data), .slot_size(slot_size),
		.clk_m(clk_m), .reset_m(reset_m),
		.profile_valid(profile_valid), .page_count(page_count),
		.reject_reason(reject_reason), .pg_idx(page_idx),
		.pg_start(pg_start), .pg_len(pg_len), .pg_count(pg_count),
		.pg_idx_r(pg_idx_r),
		.cmd_idx(7'd0), .cmd_key(cmd_key), .cmd_key2(cmd_key2), .cmd_off(cmd_off), .cmd_len(cmd_len),
		.byte_addr(byte_addr), .byte_q(byte_q), .byte_busy(byte_busy),
		.pub_toggle(pub_toggle)
	);

	// text cache (driven by the controller's page_idx)
	wire        cache_valid;
	wire [4:0]  name_len;
	wire [127:0] name_b;
	wire [3:0]  cmd_count;
	wire [95:0] cmd_key_b;
	wire [95:0] cmd_key2_b;
	wire [47:0] cmd_klen_b;
	wire [767:0] cmd_keyseq_b;   // 12 x 8 keys (M4b): full sequences for paced dispatch
	wire [59:0] cmd_len_b;
	wire [1535:0] cmd_lbl_b;
	wire [2:0]  page_idx;
	wire [2:0]  pg_idx_r;   // loader's registered descriptor index

	// canonical controller + game controller
	reg [10:0] ps2_key = 11'd0;
	reg [15:0] joystick = 16'd0;
	reg [15:0] joystick_analog = 16'd0;
	reg en_r = 0;
	reg en_set = 0;
	wire enabled = en_r;
	wire game_active, game_nav_left, game_nav_right, game_nav_up, game_nav_down;
	wire game_confirm_pressed, game_confirm_released;
	wire seq_busy;
	wire [6:0] a2o_key; wire a2o_press, a2o_release;
	wire [3:0] gcell; wire on_cmd;
	wire active, commands_page; wire [2:0] selected_row; wire [3:0] selected_col;
	wire virtual_event, virtual_pressed; wire [6:0] virtual_code;
	wire enabled_toggle;

	a2o_text_cache cache (
		.clk(clk_m), .reset(reset_m), .profile_valid(profile_valid),
		.byte_busy(byte_busy), .pub_toggle(pub_toggle), .page_idx(page_idx),
		.pg_start(pg_start), .pg_idx_r(pg_idx_r), .byte_q(byte_q), .byte_addr(byte_addr),
		.cache_valid(cache_valid), .name_len(name_len), .name_b(name_b),
		.cmd_count(cmd_count), .cmd_key_b(cmd_key_b), .cmd_key2_b(cmd_key2_b), .cmd_klen_b(cmd_klen_b),
		.cmd_keyseq_b(cmd_keyseq_b),
		.cmd_len_b(cmd_len_b), .cmd_lbl_b(cmd_lbl_b)
	);

	a2o_game_ctrl game (
		.clk(clk_m), .reset(reset_m), .game_active(game_active),
		.nav_left(game_nav_left), .nav_right(game_nav_right),
		.nav_up(game_nav_up), .nav_down(game_nav_down),
		.confirm_pressed(game_confirm_pressed), .confirm_released(game_confirm_released),
		.profile_valid(profile_valid), .page_count(page_count),
		.cache_valid(cache_valid), .cmd_count(cmd_count), .cmd_key_b(cmd_key_b),
		.cmd_key2_b(cmd_key2_b), .cmd_klen_b(cmd_klen_b), .cmd_keyseq_b(cmd_keyseq_b),
		// keyboard-handshake stub (M4c): the shipping wiring feeds these from
		// the keyboard instance (K[7]/K[6:0] + reads, see apple2e_osk.v); A4's
		// paced test acks through the stub. Legacy klen<=2 dispatch never
		// reads them (tied-idle is invisible there).
		.kbd_key_ready(kd_m), .kbd_key_code(kcode_m), .kbd_reads(reads_m),
		.a2o_key(a2o_key), .a2o_press(a2o_press), .a2o_release(a2o_release),
		.game_abort(game_abort_i),
		.page_idx(page_idx), .gcell(gcell), .on_cmd(on_cmd),
		.seq_busy(seq_busy)
	);

	virtual_keyboard_controller kb (
		.clk(clk_m), .reset(reset_m), .ps2_key(ps2_key), .joystick(joystick),
		.joystick_analog(joystick_analog), .enabled(enabled),
		.active(active), .commands_page(commands_page),
		.selected_row(selected_row), .selected_col(selected_col),
		.virtual_event(virtual_event), .virtual_pressed(virtual_pressed),
		.virtual_code(virtual_code), .enabled_toggle(enabled_toggle),
		.a2o_valid(profile_valid), .a2o_key(a2o_key), .a2o_press(a2o_press),
		.a2o_release(a2o_release), .game_on_cmd(on_cmd), .game_active(game_active),
		.game_seq_busy(seq_busy),
		.game_nav_left(game_nav_left), .game_nav_right(game_nav_right),
		.game_nav_up(game_nav_up), .game_nav_down(game_nav_down),
		.game_confirm_pressed(game_confirm_pressed),
		.game_confirm_released(game_confirm_released)
	);

	int nfail = 0, ncheck = 0;
	task automatic chk(input bit cond, input string what);
		ncheck++;
		if (!cond) begin nfail++; $display("TB: FAIL %s (t=%0t)", what, $time); end
	endtask

	// virtual_event edge count (press + release = 2 edges per dispatch)
	int ev_count = 0;
	always @(virtual_event) ev_count++;

	// press-edge codes (v3 A3: a two-key sequence's two presses in order);
	// sized for the whole run, not per test (iv_n is cumulative; A4 adds 3)
	reg [6:0] ivec [0:15];
	int iv_n = 0;
	always @(posedge virtual_event) begin
		#1;
		if (virtual_pressed && iv_n < 16) begin
			ivec[iv_n] = virtual_code;
			iv_n = iv_n + 1;
		end
	end

	// M4c keyboard-handshake stub: mirrors the shipping wiring (the keyboard
	// instance's K[7]/K[6:0] + reads feed game_ctrl; see apple2e_osk.v).
	// keyboard.v virtual path: the press edge latches the code and raises
	// key_ready; the machine read strobe ($C010-class) consumes the key.
	// Statement order mirrors keyboard.v (reads clear first, the virtual
	// edge latch second - a latch on the same cycle wins).
	reg kd_m = 0;
	reg [6:0] kcode_m = 0;
	reg reads_m = 0;
	reg vev_d_m = 0;
	always @(posedge clk_m) begin
		vev_d_m <= virtual_event;
		if (reads_m) kd_m <= 1'b0;
		if (vev_d_m != virtual_event && virtual_pressed) begin
			kcode_m <= virtual_code;
			kd_m <= 1'b1;
		end
	end
	wire game_abort_i;
	int abort_n = 0;
	always @(posedge clk_m) if (game_abort_i) abort_n++;

	// top-level enabled <-> enabled_toggle feedback (Start toggles)
	always @(posedge clk_m) begin
		if (reset_m) en_r <= 0;
		else if (en_set) en_r <= 1;
		else if (enabled_toggle) en_r <= ~en_r;
	end

	// file image under test
	reg [7:0] img [0:512];
	task automatic load_hex(input string path, input int n);
		for (int i = 0; i <= 512; i++) img[i] = 8'hAA;
		$readmemh(path, img);
	endtask
	task automatic dma(input int n);
		int nw = (n + 3) / 4;
		for (int w = 0; w < nw; w++) begin
			@(negedge clk_74a);
			bridge_wr      = 1'b1;
			bridge_addr    = 32'h01F2_0000 + 32'(w * 4);
			bridge_wr_data = {img[4*w], img[4*w+1], img[4*w+2], img[4*w+3]};
			@(negedge clk_74a);
			bridge_wr      = 1'b0;
		end
	endtask
	task automatic set_size(input int n); @(negedge clk_74a); slot_size = 32'(n); endtask
	task automatic settle(input int n); repeat (n) @(posedge clk_m); #1; endtask
	task automatic dpad(input int b);
		@(negedge clk_m); joystick[b] = 1; settle(4);
		@(negedge clk_m); joystick[b] = 0; settle(4);
	endtask
	task automatic fire_press;  begin @(negedge clk_m); joystick[4] = 1; settle(3); end endtask
	task automatic fire_release; begin @(negedge clk_m); joystick[4] = 0; settle(3); end endtask
	task automatic tap_fire; begin fire_press(); fire_release(); end endtask

	// wait until the cache is valid for the current page (refill done)
	task automatic wait_cache;
		int t = 0;
		while (!cache_valid && t < 3000) begin @(posedge clk_m); t++; end
		chk(cache_valid, "cache valid");
	endtask

	// M4c: one machine read-strobe pulse ($C010-class) - the guest consumes
	// the pending key (key_ready falls on the same edge in the stub).
	task automatic guest_read;
		begin
			@(negedge clk_m); reads_m = 1;
			@(negedge clk_m); reads_m = 0;
		end
	endtask

	initial begin
		settle(20); reset_m = 0; settle(20);

		// open the overlay
		en_set = 1; settle(3); en_set = 0; settle(10);
		chk(active == 1, "overlay opens");

		// load the regr profile (page1 = 2 cmds, page2 = 9 cmds)
		load_hex("verilog/tb/a2o_vec/regr.hex", 109);
		set_size(109);
		dma(109);
		settle(300);
		chk(profile_valid == 1, "profile valid");
		chk(page_count == 4'd2, "page count 2");

		// CMD -> System -> Game (enter at BACK cell 13). Keyboard->System is
		// triggered by fire while the CMD key (row0/col14) is focused. The
		// controller homes the selection at (1,1) on reset/open, so walk
		// up to row 0, then right across it (one dpad tap = one navigation
		// step; snap/repeat needs ms-scale holds, so no snap shortcuts).
		dpad(3);                        // (1,1) -> (0,1)
		for (int i = 0; i < 13; i++) dpad(0);   // (0,1) -> (0,14)
		chk(selected_row == 3'd0 && selected_col == 4'd14, "focused CMD key (0,14)");
		tap_fire(); settle(5);
		chk(commands_page == 1, "CMD->System");
		tap_fire(); settle(5);
		chk(game_active == 1 && commands_page == 0, "System->Game");
		chk(gcell == 4'd13, "enter at BACK");

		// ---- A1: page2 cell8 (9th command) dispatches its own key ----
		// navigate to NEXT (cell 14) and page forward with A
		dpad(0); settle(5);
		chk(gcell == 4'd14, "reached Next");
		tap_fire(); settle(10);
		chk(page_idx == 3'd1, "A on NEXT paged to page2");
		wait_cache();
		chk(cmd_count == 4'd9, "page2 has 9 commands");
		// navigate to cell 8 (row2 col2): from Next (top band), down x3 -> row2 col2
		dpad(2); settle(5);
		dpad(2); settle(5);
		dpad(2); settle(5);
		chk(gcell == 4'd8, "reached cell8 (9th command)");
		begin int e0; e0 = ev_count;
			tap_fire(); settle(6);
			chk(ev_count - e0 == 2, "A1 exactly one press+release");
		end
		chk(virtual_code == 7'h49, "A1 dispatched key I (0x49), the 9th command's key");
		chk(virtual_pressed == 0, "A1 key released");

		// ---- A2: profile replacement at the same page index ----
		// Build a replacement profile: same page structure (2 + 9 commands) but
		// page2's 9th command key changed from I (0x49) to Z (0x5A). We reuse
		// the regr image and flip just that key byte.
		load_hex("verilog/tb/a2o_vec/regr.hex", 109);
		for (int i = 0; i <= 512; i++) img[i] = 8'hAA;
		$readmemh("verilog/tb/a2o_vec/regr.hex", img);
		// page2's 9th command key is the last single-key byte before its label;
		// find the 9th command's key (0x49) in the page2 region and flip to 0x5A.
		// Simpler: build the replacement inline (same as regr but key 0x49->0x5A).
		begin
			int j;
			// locate the 9th command's key byte: it is the last 0x49 in the file
			// that is followed by a label length byte (0x04) - the "Cmd09" cmd.
			for (j = 108; j >= 0; j = j - 1) begin
				if (img[j] == 8'h49) begin img[j] = 8'h5A; break; end
			end
		end
		// We are on page2 (page_idx=1); the replacement keeps the same page
		// index (profile_valid never drops on a valid replacement, so the
		// controller's saved_page survives). A confirm DURING the refill
		// must dispatch nothing: no press, no release, no stray event.
		// DMA the replacement (same size 109 -> size stays, offset-0 write anchors).
		dma(109);
		// wait for the cache to INVALIDATE on the replacement publish
		begin
			int t = 0;
			while (cache_valid && t < 5000) begin @(posedge clk_m); t++; end
			chk(!cache_valid, "A2 cache invalidated on replacement");
		end
		// press and HOLD through the refill, then release; require ZERO
		// virtual events for the whole window (sampling a2o_press a few
		// clocks after the press would miss a one-cycle pulse).
		begin
			int e0, t = 0;
			e0 = ev_count;
			fire_press();
			while (!cache_valid && t < 5000) begin @(posedge clk_m); t++; end
			chk(cache_valid, "A2 refill done");
			fire_release();
			settle(10);
			chk(ev_count == e0, "A2 zero virtual events across the replacement window");
		end
		// fresh confirm AFTER the refill: dispatches only the NEW key (Z=0x5A)
		begin int e0; e0 = ev_count;
			tap_fire(); settle(6);
			chk(ev_count - e0 == 2, "A2 exactly one press+release after refill");
		end
		chk(virtual_code == 7'h5A, "A2 dispatched NEW key Z (0x5A) after refill");
		chk(virtual_pressed == 0, "A2 key released");

		// ---- A3: v3 M3 end-to-end (v3mix: K=0 + K=1 + K=2 with NUL key2) ----
		// Eject, mount the v3 profile, re-enter via CMD -> System -> Game.
		// cell0 (display-only): Confirm is a total no-op. cell1 (K=1):
		// dispatches K. cell2 (K=2, legal NUL key2): two-key sequence T then
		// NUL, both auto-released.
		set_size(0);
		settle(20);
		chk(profile_valid == 0, "A3 eject drops the profile");
		chk(game_active == 0, "A3 eject force-exits the Game page");
		load_hex("verilog/tb/a2o_vec/v3mix.hex", 41);
		set_size(41);
		dma(41);
		settle(300);
		chk(profile_valid == 1, "A3 v3 profile valid");
		wait_cache();
		chk(cmd_count == 4'd3, "A3 three commands");
		chk(cmd_klen_b[0 +: 4] == 4'd0 && cmd_klen_b[4 +: 4] == 4'd1 &&
		    cmd_klen_b[8 +: 4] == 4'd2, "A3 klen field 0/1/2");
		tap_fire(); settle(5);                 // CMD -> System
		chk(commands_page == 1, "A3 CMD->System");
		tap_fire(); settle(5);                 // System -> Game
		chk(game_active == 1, "A3 System->Game");
		// from BACK (band col1): down -> cell1 (row0 col1), then WEST
		// to cell0 (row0 UP would exit to the band, so walk west)
		dpad(2); settle(5);
		dpad(1); settle(5);
		chk(gcell == 4'd0, "A3 at display-only cell0");
		begin int e0, n0; e0 = ev_count; n0 = iv_n;
			tap_fire(); settle(10);
			chk(ev_count == e0 && iv_n == n0, "A3 Confirm on display-only: total no-op");
		end
		chk(game_active == 1 && gcell == 4'd0, "A3 panel and focus unchanged");
		dpad(0); settle(5);
		chk(gcell == 4'd1, "A3 at K=1 cell1");
		begin int e0, n0; e0 = ev_count; n0 = iv_n;
			tap_fire(); settle(6);
			chk(ev_count - e0 == 2, "A3 K=1 dispatches one press+release");
			chk(iv_n - n0 == 1 && ivec[n0] == 7'h4B, "A3 dispatched key K");
		end
		chk(virtual_pressed == 0, "A3 key released");
		// K=2 with a legal NUL key2: sequence T then NUL, both auto-released
		dpad(0); settle(5);
		chk(gcell == 4'd2, "A3 at K=2 cell2");
		begin
			int e0, n0, t;
			e0 = ev_count; n0 = iv_n; t = 0;
			tap_fire();
			while (iv_n - n0 < 2 && t < 350000) begin @(negedge clk_m); t++; end
			settle(175000);   // key2 hold (10 ms) expires
			chk(iv_n - n0 == 2, "A3 sequence: two presses");
			chk(ivec[n0] == 7'h54 && ivec[n0+1] == 7'h00, "A3 sequence T then NUL");
			chk(ev_count - e0 == 4, "A3 sequence: two press + two release");
			chk(virtual_pressed == 0, "A3 sequence key released");
			chk(game_active == 1 && gcell == 4'd2, "A3 panel retained after sequence");
		end

		// ---- A4: v3 M4 paced dispatch end-to-end through the REAL chain ----
		// v3klen3: one 3-key command (A B C). Eject, mount, re-enter, confirm
		// on cell0: the paced dispatcher walks the cache's full cmd_keyseq_b
		// sequence (the M4b storage + the new port wiring); the handshake stub
		// acks each key with a read strobe - the only delivery proof the RTL
		// accepts.
		set_size(0);
		settle(20);
		chk(game_active == 0, "A4 eject force-exits");
		load_hex("verilog/tb/a2o_vec/v3klen3.hex", 14);
		set_size(14);
		dma(14);
		settle(300);
		chk(profile_valid == 1, "A4 v3 profile valid");
		wait_cache();
		chk(cmd_count == 4'd1, "A4 one command");
		chk(cmd_keyseq_b[0 +: 8] == 8'h41 && cmd_keyseq_b[8 +: 8] == 8'h42 &&
		    cmd_keyseq_b[16 +: 8] == 8'h43 && cmd_keyseq_b[24 +: 8] == 8'h00,
		    "A4 cache stores the full 3-key sequence (tail zeroed)");
		tap_fire(); settle(5);                 // CMD -> System
		chk(commands_page == 1, "A4 CMD->System");
		tap_fire(); settle(5);                 // System -> Game
		chk(game_active == 1, "A4 System->Game");
		dpad(2); settle(5);                    // BACK -> cell0 (np=1: down clamps)
		chk(gcell == 4'd0, "A4 at cell0");
		begin
			int e0, n0, a0, t;
			e0 = ev_count; n0 = iv_n; a0 = abort_n; t = 0;
			tap_fire();                        // confirm -> paced starts (A)
			for (int i = 0; i < 3; i = i + 1) begin
				t = 0;                         // per-key budget: the 20 ms
				while (iv_n - n0 < i + 1 && t < 400000) begin @(negedge clk_m); t++; end
				settle(5);                     // key_ready rise latency
				guest_read();
			end
			t = 0;
			while (seq_busy && t < 400000) begin @(negedge clk_m); t++; end
			chk(iv_n - n0 == 3, "A4 three paced presses");
			chk(ivec[n0] == 7'h41 && ivec[n0+1] == 7'h42 && ivec[n0+2] == 7'h43,
			    "A4 order A B C through the real loader->cache->ctrl chain");
			chk(ev_count - e0 == 6, "A4 three press + three release");
			chk(abort_n == a0, "A4 no abort on a fully acked sequence");
			chk(seq_busy == 0 && virtual_pressed == 0, "A4 sequence done, released");
			chk(game_active == 1 && gcell == 4'd0, "A4 panel retained");
		end

		$display("TB: A2O-INTEGRATION %s (nfail=%0d checks=%0d)",
		         nfail == 0 ? "PASS" : "FAIL", nfail, ncheck);
		if (nfail == 0) $display("TB: A2O-INTEGRATION PASS");
		$finish;
	end

	initial begin #400_000_000; $display("TB: A2O-INTEGRATION FAIL (watchdog)"); $finish; end

endmodule
