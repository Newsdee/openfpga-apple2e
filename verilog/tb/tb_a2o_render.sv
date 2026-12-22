// tb_a2o_render.sv - Milestone D Game-panel rendering gate.
// Positions the overlay's internal raster (source_x/video_y) and samples
// rgb_out to check the Game panel geometry: present-cell grid, SELECT highlight,
// header/label/key text regions, and the top-band Prev/Next/CMD controls. v3 M3 adds the
// display-only (K=0) cell styling gate: flat subdued body + border ring, no
// badge/shadow, inverted focused palette and grayscale-safe luminance cues.
// font_data is held all-ones so requested glyphs render solid (geometry, not
// font content).
`timescale 1ns/1ps
module tb_a2o_render;
	reg clk = 0; always #34.922 clk = ~clk;
	reg reset = 1;
	reg active = 1, commands_page = 0;
	reg [2:0] selected_row = 0; reg [3:0] selected_col = 0;
	reg shift_latched = 0, control_latched = 0, caps_latched = 0;
	reg open_apple = 0, closed_apple = 0;
	reg [1:0] transparency = 0;
	reg overlay_top = 0, pixel_clock_double = 1;
	reg hblank = 1, vblank = 0;
	reg [23:0] rgb_in = 24'h000000;
	reg [7:0] font_data = 8'hFF;
	wire font_alternate, font_lowercase;
	wire [6:0] font_character; wire [2:0] font_row;
	wire [23:0] rgb_out;
	reg game_page = 1;
	reg game_abort = 0;         // M4d overlay abort-blink input tie-off (.* connection)
	reg [3:0] game_cell = 0;
	reg [2:0] game_page_idx = 0;
	reg [3:0] game_page_count = 4;
	reg game_cache_valid = 1;
	reg [4:0] game_name_len = 7;
	reg [127:0] game_name_b;
	reg [3:0] game_cmd_count = 6;
	reg [95:0]  game_cmd_key_b;
	reg [47:0]  game_cmd_klen_b;
	reg [59:0]  game_cmd_len_b;
	reg [1535:0] game_cmd_lbl_b;
	virtual_keyboard_overlay dut (.*);
	int nfail = 0, ncheck = 0;
	task automatic chk(input bit cond, input string what);
		ncheck++;
		if (!cond) begin nfail++; $display("TB: FAIL %s (t=%0t)", what, $time); end
	endtask
	localparam [23:0] WELL = 24'h686A65, KEY = 24'h343633, SEL = 24'h506D61, TXT = 24'hF2EEE2;
	localparam [23:0] DISP_BG = 24'h454744, DISP_BORDER = 24'h8F8C84,
	                 DISP_BG_SEL = 24'hC9C5B9, DISP_BORDER_SEL = 24'h454744,
	                 DISP_TXT_SEL = 24'h2A2C29;
	// Rec. 601 luma: the display-only focus cue must survive grayscale
	function automatic int lum(input [23:0] col);
		lum = (col[23:16]*299 + col[15:8]*587 + col[7:0]*114) / 1000;
	endfunction
	// force the raster position and sample the combinational rgb_out
	task automatic sample(input int x, input int y, output [23:0] c);
		force dut.source_x = x[9:0];
		force dut.video_y = y[8:0];
		#1; c = rgb_out;
		release dut.source_x; release dut.video_y;
	endtask
	reg [23:0] c;
	integer i;
	initial begin
		game_name_b = 0; game_cmd_key_b = 0; game_cmd_klen_b = 48'h111111111111; game_cmd_len_b = 0; game_cmd_lbl_b = 0;
		game_name_b[0 +: 8]="D"; game_name_b[8 +: 8]="u"; game_name_b[16 +: 8]="n"; game_name_b[24 +: 8]="g";
		game_name_b[32 +: 8]="e"; game_name_b[40 +: 8]="o"; game_name_b[48 +: 8]="n";
		for (i = 0; i < 12; i++) begin
			game_cmd_key_b[i*8 +: 8] = {1'b0, 7'h4B + i[6:0]};   // K,L,M,N,O,P,Q,R,S
			game_cmd_len_b[i*5 +: 5] = 5'd4;
			game_cmd_lbl_b[i*128 + 0 +: 8] = 8'h41 + i[7:0];
			game_cmd_lbl_b[i*128 + 8 +: 8] = 8'h42;
			game_cmd_lbl_b[i*128 + 16 +: 8] = 8'h43;
			game_cmd_lbl_b[i*128 + 24 +: 8] = 8'h44;
		end
		hblank = 0; vblank = 0; reset = 0;
		repeat (4) @(negedge clk);
		// panel_y = 94 (overlay_top=0). Well x 11..487 rel PANEL_X=4 -> abs 15..491.
		// T1: focused cell 0 (row0 col0) body -> SELECT
		game_cell = 0;
		sample(4+100, 94+30, c); chk(c == SEL, "cell0 focused = SELECT");
		// T2: cell 1 (row0 col1, x[180,318)) body -> KEY (not focused)
		sample(4+230, 94+30, c); chk(c == KEY, "cell1 unfocused = KEY");
		// T3: cell 5 (row1 col2, x[325,463)) present -> KEY
		game_cell = 0;
		sample(4+370, 94+48, c); chk(c == KEY, "cell5 present = KEY");
		// T4: only 3 commands -> cell3 (row1 col0) absent -> WELL
		game_cmd_count = 3;
		sample(4+100, 94+48, c); chk(c == WELL, "cell3 absent = WELL");
		game_cmd_count = 6;
		// T5: header name text region -> TXT (font all-ones)
		sample(4+14+2, 94+11, c); chk(c == TXT, "header name glyph = TXT");
		// T6: command label text region (cell0 label slot0) -> TXT
		sample(4+35+4+2, 94+22+6, c); chk(c == TXT, "cell0 label glyph = TXT");
		// T7: key badge region (cell0 key char) -> TXT. 3-col cell0 body
		// [35,173), badge at key_left+120 = 155.
		sample(4+35+120+2, 94+22+6, c); chk(c == TXT, "cell0 key badge = TXT");
		// T8 (M5): game_cell 14 = NEXT (top band, center-right) -> the band NEXT
		// cell is SELECT. CMD (right column) is focusable only on game_cell 15,
		// so with NEXT focused its body sample at panel x=534 (right of the
		// "CMD" label) stays KEY; focusing CMD itself turns it SELECT.
		game_cell = 14;
		sample(4+282+44, 94+12, c); chk(c == SEL, "NEXT band focused = SELECT");
		sample(4+534, 94+14, c); chk(c == KEY, "CMD unselected while NEXT focused");
		game_cell = 15;
		sample(4+534, 94+14, c); chk(c == SEL, "CMD focused = SELECT");
		// T9 (M5): top-band labels PREV / BACK / NEXT -> TXT (font is all-ones).
		// Band glyph rows sit at key_top+3 (rel y[10,18) after the 2026-12-22
		// match-the-row band change); each label starts at key_left+4 with 4
		// slots of 8 px.
		game_cell = 0;
		sample(4+164+4+2, 94+12, c); chk(c == TXT, "PREV label = TXT");
		sample(4+222+4+2, 94+12, c); chk(c == TXT, "BACK label = TXT");
		sample(4+282+4+2, 94+12, c); chk(c == TXT, "NEXT label = TXT");
		// T10: focus cell5 (row1 col2) -> SELECT
		game_cell = 5;
		sample(4+370, 94+48, c); chk(c == SEL, "cell5 focused = SELECT");
		// T11: game_page=0 -> keyboard page (no game grid); cell0 area is keyboard well/key
		game_page = 0;
		sample(4+100, 94+30, c); chk(c != SEL, "game off: no game SELECT");
		game_page = 1;
		// T12: key badge rule (v3 M3): shown for klen==1 ONLY; klen>=2 has
		// no badge (the v2-era rule keyed on key2==0; v3 makes key2==0 legal
		// inside a two-key command, so klen is the classifier - the overlay
		// no longer reads key2 at all). cell5 (row1 col2): badge at rel
		// x[445,453), glyph rows rel y[42,49).
		game_cell = 0;
		sample(4+325+120+1, 94+41+4+2, c); chk(c == TXT, "klen1 cell5: badge glyph = TXT");
		sample(4+325+4+2, 94+41+4+2, c); chk(c == TXT, "cell5 label = TXT");
		game_cmd_klen_b[4*5 +: 4] = 4'd2;
		sample(4+325+120+1, 94+41+4+2, c); chk(c == KEY, "klen2 cell5: badge hidden (KEY body)");
		sample(4+325+4+2, 94+41+4+2, c); chk(c == TXT, "klen2 cell5: label still TXT");
		game_cmd_klen_b[4*5 +: 4] = 4'd1;
		// T13: display-only cell (klen=0, v3 M3): flat subdued body + 1 px
		// border ring; no bevel notches, no shadow, no badge; label intact.
		// cell2 (row0 col2, M5 grid): body x[329,467) abs, rows y[118,132) abs
		// (key_top = panel_y+24, 14 px tall; 1 px border ring at the rect edge).
		game_cmd_klen_b[4*2 +: 4] = 4'd0;
		sample(4+325+100, 94+27, c); chk(c == DISP_BG, "display cell2 body = DISP_BG (flat)");
		sample(4+325, 94+27, c); chk(c == DISP_BORDER, "display cell2 left border ring");
		sample(4+325+100, 94+24, c); chk(c == DISP_BORDER, "display cell2 top border ring");
		sample(4+325+137, 94+37, c); chk(c == DISP_BORDER, "display cell2 corner = border (no shadow)");
		sample(4+325+124, 94+27, c); chk(c == DISP_BG, "display cell2 badge region: no ink");
		sample(4+325+4+2, 94+22+6, c); chk(c == TXT, "display cell2 label = TXT");
		// T14: focused display cell INVERTS (light bg / dark text / dark ring)
		// so the focus cue does not rely on color alone; the luminance checks
		// below prove the cues survive a grayscale conversion.
		game_cell = 2;
		sample(4+325+100, 94+27, c); chk(c == DISP_BG_SEL, "display cell2 focused bg = inverted");
		sample(4+325, 94+27, c); chk(c == DISP_BORDER_SEL, "display cell2 focused border");
		sample(4+325+4+2, 94+22+6, c); chk(c == DISP_TXT_SEL, "display cell2 focused text = dark");
		chk(lum(DISP_BG_SEL) - lum(DISP_BG) >= 60, "display focus bg flip survives grayscale");
		chk(lum(TXT) - lum(DISP_BG) >= 100, "display label contrast on subdued bg");
		chk(lum(DISP_BG_SEL) - lum(DISP_TXT_SEL) >= 100, "display focused label contrast");
		game_cell = 0;
		game_cmd_klen_b[4*2 +: 4] = 4'd1;
		// T15 (M4d): abort blink. A game_abort pulse loads the ~1 s blink
		// counter; bit 20 starts HIGH so the focused cell's border ring is ON
		// immediately (the OFF phase is the pre-M4d look, covered by T1/T14
		// with game_abort=0). Normal focused cell0: light TXT ring on the dark
		// SELECT body at the top-edge mid pixel (rel 89,21 - away from the
		// notched corners). Display-only focused cell0: the dark border ring
		// is hidden by painting it with the light body color.
		game_abort = 1;
		@(posedge clk); #1;
		game_abort = 0;
		repeat (4) @(negedge clk);
		sample(4+89, 94+24, c); chk(c == TXT, "abort blink: focused cell0 border ring = TXT");
		sample(4+100, 94+30, c); chk(c == SEL, "abort blink: cell0 body still SELECT");
		game_cmd_klen_b[4*0 +: 4] = 4'd0;
		sample(4+89, 94+24, c); chk(c == DISP_BG_SEL, "abort blink: display cell ring hidden (body color)");
		sample(4+100, 94+30, c); chk(c == DISP_BG_SEL, "abort blink: display cell body inverted");
		game_cmd_klen_b[4*0 +: 4] = 4'd1;
		if (nfail == 0) $display("TB: A2O-RENDER PASS (nfail=%0d checks=%0d)", nfail, ncheck);
		else $display("TB: A2O-RENDER FAIL (nfail=%0d checks=%0d)", nfail, ncheck);
		$finish;
	end
	initial begin #5_000_000; $display("TB: A2O-RENDER FAIL (watchdog)"); $finish; end
endmodule
