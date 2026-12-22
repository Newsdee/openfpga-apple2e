// tb_a2o_visual.sv - .a2o Milestone D visual fine-tuning harness.
//
// Renders FULL 560x192 frames of virtual_keyboard_overlay with the REAL
// font ROM (rtl/roms/video2.hex, same 1-clock-latency wiring as
// apple2e_osk.v: overlay requests glyph, font ROM latches on clk, glyph_data
// fed straight back - identical to the shipping path) and dumps each
// scenario as a whitespace-separated pixel file (3 ints per pixel).
// The runner converts each dump to a PNG (tools/python/ppm2png.py).
//
// CWD must be the apple2e-pocket repo root (font ROM $readmemh path).
//
// Capture offset: the DUT's source_x counts 1..560 over the active run, so
// dump column x holds the pixel rendered at source_x = x+1 (a uniform 1-px
// column shift of the whole raster; rows are exact). All rectangle
// coordinates below are therefore DUMP coordinates:
//   right-column keys (RTL abs x [503,543), panel_y=94):
//     CMD       dump x[502,542) y[101,115)
//     panel-mv  dump x[502,542) y[118,132)
//     diamond   dump x[502,542) y[135,149)
//     badge     dump x[502,542) y[165,185)
//   former keyboard Return key (RTL abs x [450,488) y [118,149)):
//     dump x[449,487) y[118,149) - must be plain game well + separator 133.
//
// Raw-pixel parity (the assertion core): the Game page's right column must
// be pixel-identical to the keyboard page's, with matched focus, background,
// panel position and transparency. The TB compares the rectangles above
// (zero differing pixels required) and only prints A2O-VISUAL DONE when
// every comparison passes. A 560x504 (10:9 display-aspect, nearest-neighbor)
// preview is dumped per scenario for viewing; the 560x192 image is the
// assertion image.
//
// Scenarios:
//   game0    Game page, 6-cmd fixture, cell 0 focused, transparency 0
//   game4    Game page, 6-cmd fixture, cell 4 focused, transparency 0
//   kbd      Keyboard page, selection (0,0), transparency 0
//   game_t2  Game page, 6-cmd fixture, cell 0, transparency 2
//   game3c   Game page, 6-cmd fixture, cell 8 (absent), transparency 0
//   game9    Game page, 9-cmd fixture, cell 8 focused, transparency 0
//   game11   Game page, 9-cmd fixture, cell 14 (band NEXT key) focused, transparency 0
//   kbd00    Keyboard page, selection (0,0), transparency 0      (pairs w/ game9)
//   kbd014   Keyboard page, selection (0,14) = CMD, transparency 0 (keyboard-only ref)
//   game9_t2   Game page, 9 cmds, cell 8, transparency 2
//   game11_t2  Game page, 9 cmds, cell 14, transparency 2
//   kbd00_t2   Keyboard, selection (0,0), transparency 2       (pairs w/ game9_t2)
//   kbd014_t2  Keyboard, selection (0,14), transparency 2      (keyboard-only ref)
//   gamev3   Game page, v3 mixed grid (cells 3+7 display-only, cell 8 K=2), cell 3 focused
//   gamev3b  Game page, same v3 grid, cell 0 focused (display cells unfocused)
`timescale 1ns/1ps
module tb_a2o_visual;
	reg clk = 0; always #34.922 clk = ~clk;
	reg reset = 1;
	reg active = 1, commands_page = 0;
	reg [2:0] selected_row = 0; reg [3:0] selected_col = 0;
	reg shift_latched = 0, control_latched = 0, caps_latched = 0;
	reg open_apple = 0, closed_apple = 0;
	reg [1:0] transparency = 0;
	reg overlay_top = 0, pixel_clock_double = 1;
	reg hblank = 1, vblank = 1;
	reg [23:0] rgb_in = 24'h182418;
	wire [7:0] font_data;
	wire font_alternate, font_lowercase;
	wire [6:0] font_character; wire [2:0] font_row;
	wire [23:0] rgb_out;
	reg game_page = 1;
	reg game_abort = 0;         // M4d overlay abort-blink input tie-off (.* connection)
	reg [3:0] game_cell = 0;
	reg [2:0] game_page_idx = 0;
	reg [3:0] game_page_count = 1;
	reg game_cache_valid = 1;
	reg [4:0] game_name_len = 7;
	reg [127:0] game_name_b;
	reg [3:0] game_cmd_count = 6;
	reg [95:0]  game_cmd_key_b;
	reg [47:0]  game_cmd_klen_b;
	reg [59:0]  game_cmd_len_b;
	reg [1535:0] game_cmd_lbl_b;

	localparam [23:0] WELL = 24'h686A65;
	localparam [23:0] LINE = 24'h4F504C;
	localparam [23:0] KEY  = 24'h343633;
	localparam [23:0] SEL  = 24'h506D61;
	localparam [23:0] TXT  = 24'hF2EEE2;
	// v3 M3 display-only (K=0) cell palette - must match the overlay localparams
	localparam [23:0] DISP_BG = 24'h454744, DISP_BORDER = 24'h8F8C84,
	                 DISP_BG_SEL = 24'hC9C5B9, DISP_BORDER_SEL = 24'h454744,
	                 DISP_TXT_SEL = 24'h2A2C29;

	// real font ROM, shipping wiring (ROMSWITCH=0, glyph_data direct)
	apple2_font_rom u_font (
		.CLK_14M(clk), .ROMSWITCH(1'b0),
		.alternate_character(font_alternate),
		.lowercase_character(font_lowercase),
		.character_code(font_character),
		.glyph_row(font_row),
		.ioctl_addr(25'd0), .ioctl_data(8'd0), .ioctl_wr(1'b0),
		.glyph_data(font_data)
	);

	virtual_keyboard_overlay dut (.*);

	// ---- frame capture ----------------------------------------------------
	reg [23:0] frame [0:191][0:559];
	reg [23:0] saved [0:191][0:559];   // previous frame, for rectangle compare
	integer y, x, i;
	int nfail = 0, ncheck = 0;
	task automatic chk(input bit cond, input string what);
		ncheck++;
		if (!cond) begin nfail++; $display("TB: FAIL %s (t=%0t)", what, $time); end
	endtask

	// one frame: vblank pulse, then 192 lines of (2 blank + 560 active).
	// The DUT's source_x counts 1..560 over the active run (it resets to 0
	// during blank and increments on the first active edge), so driver
	// column x captures the pixel rendered at source_x = x+1: a uniform
	// 1-px shift of the whole raster, irrelevant for layout tuning.
	// Font latency is exactly the shipping behavior: the clocked ROM's
	// glyph_data (latched at the previous posedge) is fed straight in.
	task automatic drive_frame;
		begin
			vblank = 1; hblank = 1;
			repeat (3) @(negedge clk);
			vblank = 0;
			for (y = 0; y < 192; y++) begin
				hblank = 1;
				repeat (2) @(negedge clk);
				hblank = 0;
				for (x = 0; x < 560; x++) begin
					@(negedge clk);
					frame[y][x] = rgb_out;
				end
			end
			repeat (4) @(negedge clk);
		end
	endtask

	task automatic save_frame;
		begin
			for (y = 0; y < 192; y++)
				for (x = 0; x < 560; x++)
					saved[y][x] = frame[y][x];
		end
	endtask

	// string literals go straight to $fopen (a 256-bit task argument mangles
	// the path through Verilator's vector<->string conversion)
	task automatic dump(input [4:0] idx);
		integer f;
		begin
			case (idx)
				5'd0:  f = $fopen("verilog/obj_tb_a2o_visual/out_game0.txt");
				5'd1:  f = $fopen("verilog/obj_tb_a2o_visual/out_game4.txt");
				5'd2:  f = $fopen("verilog/obj_tb_a2o_visual/out_kbd.txt");
				5'd3:  f = $fopen("verilog/obj_tb_a2o_visual/out_game_t2.txt");
				5'd4:  f = $fopen("verilog/obj_tb_a2o_visual/out_game3c.txt");
				5'd5:  f = $fopen("verilog/obj_tb_a2o_visual/out_game9.txt");
				5'd6:  f = $fopen("verilog/obj_tb_a2o_visual/out_game11.txt");
				5'd7:  f = $fopen("verilog/obj_tb_a2o_visual/out_kbd00.txt");
				5'd8:  f = $fopen("verilog/obj_tb_a2o_visual/out_kbd014.txt");
				5'd9:  f = $fopen("verilog/obj_tb_a2o_visual/out_game9_t2.txt");
				5'd10: f = $fopen("verilog/obj_tb_a2o_visual/out_game11_t2.txt");
				5'd11: f = $fopen("verilog/obj_tb_a2o_visual/out_kbd00_t2.txt");
				5'd12: f = $fopen("verilog/obj_tb_a2o_visual/out_kbd014_t2.txt");
				5'd13: f = $fopen("verilog/obj_tb_a2o_visual/out_osy.txt");
				5'd14: f = $fopen("verilog/obj_tb_a2o_visual/out_gamev3.txt");
				5'd15: f = $fopen("verilog/obj_tb_a2o_visual/out_gamev3b.txt");
				5'd16: f = $fopen("verilog/obj_tb_a2o_visual/out_dedup.txt");
			endcase
			if (f == 0) $display("TB: FAIL cannot open scenario %0d", idx);
			for (y = 0; y < 192; y++)
				for (x = 0; x < 560; x++)
					$fwrite(f, "%d %d %d ", frame[y][x][23:16], frame[y][x][15:8], frame[y][x][7:0]);
			$fclose(f);
			$display("TB: wrote scenario %0d (560x192)", idx);
		end
	endtask

	// 560x504 display-aspect preview (video.json 10:9): nearest-neighbor
	// vertical stretch of the raw 192-row frame. VIEWING PREVIEW ONLY - the
	// assertion image stays 560x192.
	task automatic dump_preview(input [4:0] idx);
		integer f, p, sr;
		begin
			case (idx)
				5'd0:  f = $fopen("verilog/obj_tb_a2o_visual/out_game0_prev.txt");
				5'd1:  f = $fopen("verilog/obj_tb_a2o_visual/out_game4_prev.txt");
				5'd2:  f = $fopen("verilog/obj_tb_a2o_visual/out_kbd_prev.txt");
				5'd3:  f = $fopen("verilog/obj_tb_a2o_visual/out_game_t2_prev.txt");
				5'd4:  f = $fopen("verilog/obj_tb_a2o_visual/out_game3c_prev.txt");
				5'd5:  f = $fopen("verilog/obj_tb_a2o_visual/out_game9_prev.txt");
				5'd6:  f = $fopen("verilog/obj_tb_a2o_visual/out_game11_prev.txt");
				5'd7:  f = $fopen("verilog/obj_tb_a2o_visual/out_kbd00_prev.txt");
				5'd8:  f = $fopen("verilog/obj_tb_a2o_visual/out_kbd014_prev.txt");
				5'd9:  f = $fopen("verilog/obj_tb_a2o_visual/out_game9_t2_prev.txt");
				5'd10: f = $fopen("verilog/obj_tb_a2o_visual/out_game11_t2_prev.txt");
				5'd11: f = $fopen("verilog/obj_tb_a2o_visual/out_kbd00_t2_prev.txt");
				5'd12: f = $fopen("verilog/obj_tb_a2o_visual/out_kbd014_t2_prev.txt");
				5'd13: f = $fopen("verilog/obj_tb_a2o_visual/out_osy_prev.txt");
				5'd14: f = $fopen("verilog/obj_tb_a2o_visual/out_gamev3_prev.txt");
				5'd15: f = $fopen("verilog/obj_tb_a2o_visual/out_gamev3b_prev.txt");
				5'd16: f = $fopen("verilog/obj_tb_a2o_visual/out_dedup_prev.txt");
			endcase
			if (f == 0) $display("TB: FAIL cannot open preview %0d", idx);
			for (p = 0; p < 504; p++) begin
				sr = (p * 192) / 504;
				for (x = 0; x < 560; x++)
					$fwrite(f, "%d %d %d ", frame[sr][x][23:16], frame[sr][x][15:8], frame[sr][x][7:0]);
			end
			$fclose(f);
		end
	endtask

	// Raw-pixel parity: every pixel of the four right-column rectangles must
	// equal the saved (keyboard-page) frame. Zero differing pixels required.
	task automatic cmp_rcol(input string what);
		int nd;
		begin
			nd = 0;
			// CMD key y[101,115)
			for (y = 101; y < 115; y++)
				for (x = 502; x < 542; x++)
					if (frame[y][x] != saved[y][x]) nd++;
			// panel-move key y[118,132)
			for (y = 118; y < 132; y++)
				for (x = 502; x < 542; x++)
					if (frame[y][x] != saved[y][x]) nd++;
			// diamond key y[135,149)
			for (y = 135; y < 149; y++)
				for (x = 502; x < 542; x++)
					if (frame[y][x] != saved[y][x]) nd++;
			// Apple badge y[165,185)
			for (y = 165; y < 185; y++)
				for (x = 502; x < 542; x++)
					if (frame[y][x] != saved[y][x]) nd++;
			chk(nd == 0, {"right-column parity ", what, " (diffpx=", nd, ")"});
		end
	endtask

	// explicit part-selects: byte j of field c lives at [8j +: 8] (LSB side)
	initial begin
		// "Dungeon"
		game_name_b = 0;
		game_name_b[0 +: 8]="D"; game_name_b[8 +: 8]="u"; game_name_b[16 +: 8]="n";
		game_name_b[24 +: 8]="g"; game_name_b[32 +: 8]="e"; game_name_b[40 +: 8]="o"; game_name_b[48 +: 8]="n";
		game_cmd_key_b = 0;
		game_cmd_klen_b = 48'h111111111111;   // all fixtures single-key (K=1): badge gate on
		game_cmd_key_b[0 +: 8]="K"; game_cmd_key_b[8 +: 8]="O"; game_cmd_key_b[16 +: 8]="I";
		game_cmd_key_b[24 +: 8]="A"; game_cmd_key_b[32 +: 8]="U"; game_cmd_key_b[40 +: 8]="C";
		game_cmd_len_b = 0;
		game_cmd_len_b[0 +: 5]=12; game_cmd_len_b[5 +: 5]=11; game_cmd_len_b[10 +: 5]=6;
		game_cmd_len_b[15 +: 5]=6;  game_cmd_len_b[20 +: 5]=12; game_cmd_len_b[25 +: 5]=10;
		game_cmd_lbl_b = 0;
		// "Climb ladder"
		game_cmd_lbl_b[0 +: 8]="C"; game_cmd_lbl_b[8 +: 8]="l"; game_cmd_lbl_b[16 +: 8]="i";
		game_cmd_lbl_b[24 +: 8]="m"; game_cmd_lbl_b[32 +: 8]="b"; game_cmd_lbl_b[40 +: 8]=" ";
		game_cmd_lbl_b[48 +: 8]="l"; game_cmd_lbl_b[56 +: 8]="a"; game_cmd_lbl_b[64 +: 8]="d";
		game_cmd_lbl_b[72 +: 8]="d"; game_cmd_lbl_b[80 +: 8]="e"; game_cmd_lbl_b[88 +: 8]="r";
		// "Open coffin" (cmd 1, base 128)
		game_cmd_lbl_b[128 +: 8]="O"; game_cmd_lbl_b[136 +: 8]="p"; game_cmd_lbl_b[144 +: 8]="e";
		game_cmd_lbl_b[152 +: 8]="n"; game_cmd_lbl_b[160 +: 8]=" "; game_cmd_lbl_b[168 +: 8]="c";
		game_cmd_lbl_b[176 +: 8]="o"; game_cmd_lbl_b[184 +: 8]="f"; game_cmd_lbl_b[192 +: 8]="f";
		game_cmd_lbl_b[200 +: 8]="i"; game_cmd_lbl_b[208 +: 8]="n";
		// "Search" (cmd 2, base 256)
		game_cmd_lbl_b[256 +: 8]="S"; game_cmd_lbl_b[264 +: 8]="e"; game_cmd_lbl_b[272 +: 8]="a";
		game_cmd_lbl_b[280 +: 8]="r"; game_cmd_lbl_b[288 +: 8]="c"; game_cmd_lbl_b[296 +: 8]="h";
		// "Attack" (cmd 3, base 384)
		game_cmd_lbl_b[384 +: 8]="A"; game_cmd_lbl_b[392 +: 8]="t"; game_cmd_lbl_b[400 +: 8]="t";
		game_cmd_lbl_b[408 +: 8]="a"; game_cmd_lbl_b[416 +: 8]="c"; game_cmd_lbl_b[424 +: 8]="k";
		// "Unlock chest" (cmd 4, base 512)
		game_cmd_lbl_b[512 +: 8]="U"; game_cmd_lbl_b[520 +: 8]="n"; game_cmd_lbl_b[528 +: 8]="l";
		game_cmd_lbl_b[536 +: 8]="o"; game_cmd_lbl_b[544 +: 8]="c"; game_cmd_lbl_b[552 +: 8]="k";
		game_cmd_lbl_b[560 +: 8]=" "; game_cmd_lbl_b[568 +: 8]="c"; game_cmd_lbl_b[576 +: 8]="h";
		game_cmd_lbl_b[584 +: 8]="e"; game_cmd_lbl_b[592 +: 8]="s"; game_cmd_lbl_b[600 +: 8]="t";
		// "Cast spell" (cmd 5, base 640)
		game_cmd_lbl_b[640 +: 8]="C"; game_cmd_lbl_b[648 +: 8]="a"; game_cmd_lbl_b[656 +: 8]="s";
		game_cmd_lbl_b[664 +: 8]="t"; game_cmd_lbl_b[672 +: 8]=" "; game_cmd_lbl_b[680 +: 8]="s";
		game_cmd_lbl_b[688 +: 8]="p"; game_cmd_lbl_b[696 +: 8]="e"; game_cmd_lbl_b[704 +: 8]="l";
		game_cmd_lbl_b[712 +: 8]="l";
	end

	initial begin
		hblank = 1; vblank = 1; reset = 1;
		repeat (4) @(negedge clk);
		reset = 0;
		repeat (4) @(negedge clk);

		// ---- baseline scenarios (6-cmd fixture) ----
		// s1: game page, cell 0
		game_page = 1; commands_page = 0; game_cell = 0; transparency = 0;
		drive_frame();
		dump(5'd0); dump_preview(5'd0);

		// s2: game page, cell 4
		game_cell = 4;
		drive_frame();
		dump(5'd1); dump_preview(5'd1);

		// s3: keyboard page parity (selection 0/0, transparency 0)
		game_page = 0; selected_row = 0; selected_col = 0;
		drive_frame();
		dump(5'd2); dump_preview(5'd2);

		// s4: game page, cell 0, 50% transparency
		game_page = 1; game_cell = 0; transparency = 2;
		drive_frame();
		dump(5'd3); dump_preview(5'd3);

		// s5: game page, cell 8 (absent in the 6-cmd fixture)
		transparency = 0;
		game_cell = 8;
		drive_frame();
		dump(5'd4); dump_preview(5'd4);

		// ---- 9-command fixture (cell 8 = "Zap troll", key badge Z) ----
		game_cmd_count = 9;
		game_cmd_key_b[48 +: 8]="D"; game_cmd_key_b[56 +: 8]="E"; game_cmd_key_b[64 +: 8]="Z";
		game_cmd_len_b[30 +: 5]=12; game_cmd_len_b[35 +: 5]=8;  game_cmd_len_b[40 +: 5]=9;
		// "Drink potion" (cmd 6, base 768)
		game_cmd_lbl_b[768 +: 8]="D"; game_cmd_lbl_b[776 +: 8]="r"; game_cmd_lbl_b[784 +: 8]="i";
		game_cmd_lbl_b[792 +: 8]="n"; game_cmd_lbl_b[800 +: 8]="k"; game_cmd_lbl_b[808 +: 8]=" ";
		game_cmd_lbl_b[816 +: 8]="p"; game_cmd_lbl_b[824 +: 8]="o"; game_cmd_lbl_b[832 +: 8]="t";
		game_cmd_lbl_b[840 +: 8]="i"; game_cmd_lbl_b[848 +: 8]="o"; game_cmd_lbl_b[856 +: 8]="n";
		// "Eat food" (cmd 7, base 896)
		game_cmd_lbl_b[896 +: 8]="E"; game_cmd_lbl_b[904 +: 8]="a"; game_cmd_lbl_b[912 +: 8]="t";
		game_cmd_lbl_b[920 +: 8]=" "; game_cmd_lbl_b[928 +: 8]="f"; game_cmd_lbl_b[936 +: 8]="o";
		game_cmd_lbl_b[944 +: 8]="o"; game_cmd_lbl_b[952 +: 8]="d";
		// "Zap troll" (cmd 8, base 1024) - distinctive bottom-right command
		game_cmd_lbl_b[1024 +: 8]="Z"; game_cmd_lbl_b[1032 +: 8]="a"; game_cmd_lbl_b[1040 +: 8]="p";
		game_cmd_lbl_b[1048 +: 8]=" "; game_cmd_lbl_b[1056 +: 8]="t"; game_cmd_lbl_b[1064 +: 8]="r";
		game_cmd_lbl_b[1072 +: 8]="o"; game_cmd_lbl_b[1080 +: 8]="l"; game_cmd_lbl_b[1088 +: 8]="l";

		// ---- game9: cell 8 (9th command) focused, transparency 0 ----
		game_page = 1; transparency = 0; game_cell = 8;
		drive_frame();
		save_frame();
		dump(5'd5); dump_preview(5'd5);
		// cell 8 (M5 row2 col2): focused body = SELECT, label + key badge inked
		//   key body abs x[329,467) y[152,166) -> dump x[328,466) y[152,166)
		//   body samples avoid the label (abs [333,445)) and badge (abs [449,457))
		chk(frame[163][460] == SEL, "game9: cell8 focused body = SELECT");
		// cell 0 (row0 col0, abs body x[39,177) y[118,132), label abs [43,155),
		// badge abs [159,167)) unfocused = KEY
		chk(frame[128][170] == KEY, "game9: cell0 unfocused body = KEY");
		begin
			int nink = 0, nbadge = 0;
			// label region: key_left+4 abs 333 -> dump [332,444), glyph rows [156,164)
			for (y = 156; y < 164; y++)
				for (x = 332; x < 444; x++)
					if (frame[y][x] == TXT) nink++;
			// badge region: key_left+120 abs 449 -> dump [448,456), rows [156,164)
			for (y = 156; y < 164; y++)
				for (x = 448; x < 456; x++)
					if (frame[y][x] == TXT) nbadge++;
			chk(nink > 20, {"game9: cell8 label 'Zap troll' inked (inkpx=", nink, ")"});
			chk(nbadge > 3, {"game9: cell8 key badge 'Z' inked (inkpx=", nbadge, ")"});
		end
		// strip right of the centered grid (abs[467,488), incl. the former
		// keyboard Return column): plain game well + separator 133
		begin
			int nbad = 0;
			reg [23:0] c_exp;
			for (y = 118; y < 149; y++)
				for (x = 466; x < 487; x++) begin
					c_exp = (y == 133) ? LINE : WELL;
					if (frame[y][x] != c_exp) nbad++;
				end
			chk(nbad == 0, {"game9: former-Return footprint is game background (badpx=", nbad, ")"});
		end

		// ---- kbd00 (selection 0/0) vs game9: right-column parity ----
		game_page = 0; selected_row = 0; selected_col = 0;
		drive_frame();
		dump(5'd7); dump_preview(5'd7);
		cmp_rcol("game9 vs kbd00 (transp 0, CMD unselected)");

		// ---- game11 (M5): band NEXT key (cell 14) focused, transparency 0 ----
		game_page = 1; game_cell = 14;
		drive_frame();
		save_frame();
		dump(5'd6); dump_preview(5'd6);

		// ---- game11 parity: right column is all-unselected on the Game page
		// (band NEXT focused, CMD unselected; exit is CMD/BACK), so pair against kbd00 ----
		game_page = 0; selected_row = 0; selected_col = 0;
		drive_frame();   // saved frame = game11 (above)
		dump(5'd8); dump_preview(5'd8);
		cmp_rcol("game11 vs kbd00 (transp 0, band NEXT selected, rcol unselected)");

		// ---- transparency 2 pairs (diamond latched on both pages) ----
		game_page = 1; transparency = 2; game_cell = 8;
		drive_frame();
		save_frame();
		dump(5'd9); dump_preview(5'd9);
		game_page = 0; selected_row = 0; selected_col = 0;
		drive_frame();
		dump(5'd11); dump_preview(5'd11);
		cmp_rcol("game9_t2 vs kbd00_t2 (transp 2, CMD unselected, diamond latched)");

		game_page = 1; game_cell = 14;
		drive_frame();
		save_frame();
		dump(5'd10); dump_preview(5'd10);
		// game11_t2 right column all-unselected: pair against kbd00_t2
		game_page = 0; selected_row = 0; selected_col = 0;
		drive_frame();
		dump(5'd12); dump_preview(5'd12);
		cmp_rcol("game11_t2 vs kbd00_t2 (transp 2, band NEXT selected, diamond latched)");

		// ---- s13: System page, OVERLAY key selected (profile present) ----
		game_page = 0; commands_page = 1; transparency = 0;
		selected_row = 1; selected_col = 0;
		drive_frame();
		save_frame();
		dump(5'd13); dump_preview(5'd13);
		// OVERLAY key (selected): abs x[18,132) y[152,166) -> dump x[17,131)
		//   label occupies abs x[47,103) x rows [156,164); body-only sample
		chk(frame[160][119] == SEL, "osy: OVERLAY key body = SELECT");
		// BACK key above (abs x[18,132) y[118,149)) unfocused = KEY
		chk(frame[130][119] == KEY, "osy: BACK key unfocused = KEY");
		begin
			int nink = 0;
			// OVERLAY label: 7 glyphs abs[47,103) x rows [156,164) -> dump [46,102)
			for (y = 156; y < 164; y++)
				for (x = 46; x < 102; x++)
					if (frame[y][x] == TXT) nink++;
			chk(nink > 25, "osy: OVERLAY label inked");
		end
		commands_page = 0;

		// ---- s14/s15: v3 mixed grid (v3 M3): cells 3+7 display-only (klen=0),
		// cell 8 a two-key command (klen=2), the rest single-key. Pixel
		// assertions: flat subdued display styling, inverted focused palette,
		// no badge on K=0/K=2 cells, labels intact. Dump coords (M5 grid): cell3
		// (row1 col0) body x[38,176) y[132,146), label x[42,90) rows [136,144),
		// badge x[158,166) same rows; cell7 (row2 col1) body sample (280,160);
		// cell8 (row2 col2) body x[328,466) y[149,163), badge x[448,456) rows
		// [153,161), label x[332,444) same rows.
		game_page = 1; transparency = 0;
		game_cmd_klen_b = 48'h111201110111;   // cell3=0 cell7=0 cell8=2 rest=1
		game_cell = 3;                     // focus the display-only cell
		drive_frame();
		dump(5'd14); dump_preview(5'd14);
		chk(frame[142][170] == DISP_BG_SEL, "gamev3: focused display body = inverted bg");
		chk(frame[142][38] == DISP_BORDER_SEL, "gamev3: focused display left ring");
		chk(frame[135][100] == DISP_BORDER_SEL, "gamev3: focused display top ring");
		chk(frame[148][175] == DISP_BORDER_SEL, "gamev3: display corner = ring (no shadow)");
		begin
			int nink = 0, nbad = 0;
			// badge region must stay flat bg: no key glyph on a display-only cell
			for (y = 139; y < 147; y++)
				for (x = 158; x < 166; x++)
					if (frame[y][x] != DISP_BG_SEL) nbad++;
			chk(nbad == 0, {"gamev3: display badge region flat (badpx=", nbad, ")"});
			// label 'Attack' inked in the inverted focus text color
			for (y = 139; y < 147; y++)
				for (x = 42; x < 90; x++)
					if (frame[y][x] == DISP_TXT_SEL) nink++;
			chk(nink > 8, {"gamev3: focused display label inked dark (inkpx=", nink, ")"});
		end
		// sanity: an unfocused single-key cell keeps the normal KEY body
		chk(frame[128][170] == KEY, "gamev3: cell0 unfocused = KEY (mixed grid sane)");

		// s15: same grid, cell 0 focused -> display cells unfocused, the K=2
		// cell has no badge but keeps its label
		game_cell = 0;
		drive_frame();
		dump(5'd15); dump_preview(5'd15);
		chk(frame[128][170] == SEL, "gamev3b: cell0 focused = SELECT");
		chk(frame[142][170] == DISP_BG, "gamev3b: cell3 display body (unfocused)");
		chk(frame[142][38] == DISP_BORDER, "gamev3b: cell3 display ring (unfocused)");
		chk(frame[160][280] == DISP_BG, "gamev3b: cell7 display body (unfocused)");
		chk(frame[160][420] == KEY, "gamev3b: cell8 (klen=2) body = KEY");
		begin
			int nink = 0, nbad = 0;
			// klen=2 has no badge: cell8 badge region is flat KEY body
			for (y = 153; y < 161; y++)
				for (x = 448; x < 456; x++)
					if (frame[y][x] != KEY) nbad++;
			chk(nbad == 0, {"gamev3b: klen2 badge region flat (badpx=", nbad, ")"});
			// label 'Zap troll' still inked
			for (y = 153; y < 161; y++)
				for (x = 332; x < 444; x++)
					if (frame[y][x] == TXT) nink++;
			chk(nink > 15, {"gamev3b: cell8 label inked (inkpx=", nink, ")"});
		end
		game_cmd_klen_b = 48'h111111111111;

		// ---- s16: dedupe + center (owner feedback 2026-12-21): every cell's 1-char
		// label equals its key, so each cell renders ONE centered glyph instead of
		// label-left + badge-right. Inspect cell0 (row0 col0, unfocused): body dump
		// x[38,176) y[115,129), glyph rows [119,127); the centered glyph lands at dump
		// x[103,111) (equal 65px margins); the old label slot x[42,50) and badge
		// x[158,166) stay blank.
		game_page = 1; transparency = 0; game_cmd_count = 6;
		game_cmd_klen_b = 48'h111111111111;   // all single-key (klen==1)
		game_cmd_key_b = 0;
		game_cmd_key_b[0 +: 8]="1";  game_cmd_key_b[8 +: 8]="2";
		game_cmd_key_b[16 +: 8]="3"; game_cmd_key_b[24 +: 8]="4";
		game_cmd_key_b[32 +: 8]="5"; game_cmd_key_b[40 +: 8]="6";
		game_cmd_len_b = 0;
		game_cmd_len_b[0 +: 5]=1;  game_cmd_len_b[5 +: 5]=1;  game_cmd_len_b[10 +: 5]=1;
		game_cmd_len_b[15 +: 5]=1; game_cmd_len_b[20 +: 5]=1; game_cmd_len_b[25 +: 5]=1;
		game_cmd_lbl_b = 0;
		game_cmd_lbl_b[0 +: 8]="1";   game_cmd_lbl_b[128 +: 8]="2";
		game_cmd_lbl_b[256 +: 8]="3"; game_cmd_lbl_b[384 +: 8]="4";
		game_cmd_lbl_b[512 +: 8]="5"; game_cmd_lbl_b[640 +: 8]="6";
		game_cell = 1;                  // focus cell1; inspect cell0 (unfocused)
		drive_frame();
		dump(5'd16); dump_preview(5'd16);
		begin
			int nc = 0, nl = 0, nb = 0;
			for (y = 119; y < 127; y++) begin
				for (x = 103; x < 111; x++) if (frame[y][x] == TXT) nc++;
				for (x = 42;  x < 50;  x++) if (frame[y][x] == TXT) nl++;
				for (x = 158; x < 166; x++) if (frame[y][x] == TXT) nb++;
			end
			chk(nc > 2, {"dedup: centered glyph inked (ink=", nc, ")"});
			chk(nl == 0, {"dedup: old label slot blank (ink=", nl, ")"});
			chk(nb == 0, {"dedup: badge region blank (ink=", nb, ")"});
		end

		$display("TB: A2O-VISUAL %s (nfail=%0d checks=%0d)",
		         nfail == 0 ? "PASS" : "FAIL", nfail, ncheck);
		if (nfail == 0) $display("TB: A2O-VISUAL DONE");
		$finish;
	end

	// clock half-period is 34.922 ns (69.8 ns/cycle): 15 frames ~ 63 ms
	initial begin #200_000_000; $display("TB: A2O-VISUAL FAIL (watchdog)"); $finish; end
endmodule
