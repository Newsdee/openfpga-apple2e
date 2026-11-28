// tb_a2o_visual.sv - .a2o Milestone D visual fine-tuning harness.
//
// Renders FULL 560x192 frames of virtual_keyboard_overlay with the REAL
// font ROM (rtl/roms/video2.hex, same 1-clock-latency wiring as
// apple2e_osk.v: overlay requests glyph, font ROM latches on clk, glyph_data
// fed straight back - identical to the shipping path) and dumps each
// scenario as a whitespace-separated pixel file (3 ints per pixel).
// The runner converts each dump to a PNG (tools/ppm2png.py).
//
// CWD must be the apple2e-pocket repo root (font ROM $readmemh path).
//
// Scenarios (one PNG each):
//   game0   Game page, Dungeon profile, cell 0 focused (top-left)
//   game4   Game page, cell 4 focused (bottom-left, PREV/CMD row visible)
//   kbd     Keyboard page, no game mode (parity reference)
//   game_t2 Game page, cell 0, transparency = 2 (50%)
//   game3c  Game page, cell 0, 3-column x 2-row layout preview (game_3col=1)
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
	reg [3:0] game_cell = 0;
	reg [2:0] game_page_idx = 0;
	reg [3:0] game_page_count = 1;
	reg game_cache_valid = 1;
	reg [4:0] game_name_len = 7;
	reg [127:0] game_name_b;
	reg [2:0] game_cmd_count = 6;
	reg [47:0]  game_cmd_key_b;
	reg [29:0]  game_cmd_len_b;
	reg [767:0] game_cmd_lbl_b;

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
	integer y, x, i;
	initial for (y = 0; y < 192; y++) for (x = 0; x < 560; x++) frame[y][x] = 0;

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

	// string literals go straight to $fopen (a 256-bit task argument mangles
	// the path through Verilator's vector<->string conversion)
	task automatic dump(input [2:0] idx);
		integer f;
		begin
			case (idx)
				3'd0: f = $fopen("obj_tb_a2o_visual/out_game0.txt");
				3'd1: f = $fopen("obj_tb_a2o_visual/out_game4.txt");
				3'd2: f = $fopen("obj_tb_a2o_visual/out_kbd.txt");
				3'd3: f = $fopen("obj_tb_a2o_visual/out_game_t2.txt");
				3'd4: f = $fopen("obj_tb_a2o_visual/out_game3c.txt");
			endcase
			if (f == 0) $display("TB: FAIL cannot open scenario %0d", idx);
			for (y = 0; y < 192; y++)
				for (x = 0; x < 560; x++)
					$fwrite(f, "%d %d %d ", frame[y][x][23:16], frame[y][x][15:8], frame[y][x][7:0]);
			$fclose(f);
			$display("TB: wrote scenario %0d (560x192)", idx);
		end
	endtask

	// explicit part-selects: byte j of field c lives at [8j +: 8] (LSB side)
	initial begin
		// "Dungeon"
		game_name_b = 0;
		game_name_b[0 +: 8]="D"; game_name_b[8 +: 8]="u"; game_name_b[16 +: 8]="n";
		game_name_b[24 +: 8]="g"; game_name_b[32 +: 8]="e"; game_name_b[40 +: 8]="o"; game_name_b[48 +: 8]="n";
		game_cmd_key_b = 0;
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

		// s1: game page, cell 0
		game_page = 1; commands_page = 0; game_cell = 0; transparency = 0;
		drive_frame();
		dump(2'd0);

		// s2: game page, cell 4 (bottom-left; PREV/CMD row visible)
		game_cell = 4;
		drive_frame();
		dump(2'd1);

		// s3: keyboard page parity
		game_page = 0;
		drive_frame();
		dump(2'd2);

		// s4: game page, cell 0, 50% transparency
		game_page = 1; game_cell = 0; transparency = 2;
		drive_frame();
		dump(2'd3);

		// s5: game page, cell 0, 3-column x 2-row preview layout
		transparency = 0;
		force dut.game_3col = 1'b1;
		drive_frame();
		dump(3'd4);
		release dut.game_3col;

		$display("TB: A2O-VISUAL DONE");
		$finish;
	end

	// clock half-period is 34.922 ns (69.8 ns/cycle): 4 frames ~ 30.2 ms
	initial begin #40_000_000; $display("TB: A2O-VISUAL FAIL (watchdog)"); $finish; end
endmodule
