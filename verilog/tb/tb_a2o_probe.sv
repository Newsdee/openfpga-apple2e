// tb_a2o_probe.sv - print the overlay's computed internals at specific pixels
// to identify which branch draws the double label / bottom bleed.
`timescale 1ns/1ps
module tb_a2o_probe;
	reg clk = 0; always #34.922 clk = ~clk;
	reg reset = 1;
	reg active = 1, commands_page = 0;
	reg [2:0] selected_row = 0; reg [3:0] selected_col = 0;
	reg shift_latched = 0, control_latched = 0, caps_latched = 0;
	reg open_apple = 0, closed_apple = 0;
	reg [1:0] transparency = 0;
	reg overlay_top = 0, pixel_clock_double = 1;
	reg hblank = 0, vblank = 0;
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
	reg [2:0] game_cmd_count = 6;
	reg [47:0]  game_cmd_key_b;
	reg [29:0]  game_cmd_len_b;
	reg [767:0] game_cmd_lbl_b;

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

	task automatic probe(input [9:0] vx, input [8:0] vy, input [255:0] tag);
		begin
			force dut.source_x = vx;
			force dut.video_y = vy;
			#1;
			$display("PROBE %0s x=%0d y=%0d(rel %0d): row=%0d col=%0d keypx=%b sel=%b txtslot=%0d reqch=%06h lbl=%b glyphpx=%b fontch=%06h fontrw=%0d rgb=%06h",
				tag, vx, vy, vy - 9, dut.pixel_row, dut.pixel_col, dut.key_pixel,
				dut.selected_pixel, dut.text_slot, dut.requested_character,
				dut.label_pixel, dut.glyph_pixel, font_character, font_row, rgb_out);
			release dut.source_x;
			release dut.video_y;
		end
	endtask

	initial begin
		game_name_b = 0;
		game_name_b[0 +: 8]="D"; game_name_b[8 +: 8]="u"; game_name_b[16 +: 8]="n";
		game_name_b[24 +: 8]="g"; game_name_b[32 +: 8]="e"; game_name_b[40 +: 8]="o"; game_name_b[48 +: 8]="n";
		game_cmd_key_b = 0;
		game_cmd_key_b[0 +: 8]="K"; game_cmd_key_b[8 +: 8]="O";
		game_cmd_len_b = 0;
		game_cmd_len_b[0 +: 5]=12; game_cmd_len_b[5 +: 5]=11;
		game_cmd_lbl_b = 0;
		game_cmd_lbl_b[0 +: 8]="C"; game_cmd_lbl_b[8 +: 8]="l"; game_cmd_lbl_b[16 +: 8]="i";
		game_cmd_lbl_b[24 +: 8]="m"; game_cmd_lbl_b[32 +: 8]="b"; game_cmd_lbl_b[40 +: 8]=" ";
		game_cmd_lbl_b[48 +: 8]="l"; game_cmd_lbl_b[56 +: 8]="a"; game_cmd_lbl_b[64 +: 8]="d";
		game_cmd_lbl_b[72 +: 8]="d"; game_cmd_lbl_b[80 +: 8]="e"; game_cmd_lbl_b[88 +: 8]="r";
		game_cmd_lbl_b[128 +: 8]="O"; game_cmd_lbl_b[136 +: 8]="p"; game_cmd_lbl_b[144 +: 8]="e";
		game_cmd_lbl_b[152 +: 8]="n"; game_cmd_lbl_b[160 +: 8]=" "; game_cmd_lbl_b[168 +: 8]="c";
		game_cmd_lbl_b[176 +: 8]="o"; game_cmd_lbl_b[184 +: 8]="f"; game_cmd_lbl_b[192 +: 8]="f";
		game_cmd_lbl_b[200 +: 8]="i"; game_cmd_lbl_b[208 +: 8]="n";
		hblank = 0; vblank = 0; reset = 0;
		repeat (4) @(negedge clk);
		// row0 left cell: first label copy (slot 0), second copy (slot 16), badge
		probe(10'd23, 9'd120, "row0 slot0  ");
		probe(10'd151, 9'd120, "row0 slot16 ");
		probe(10'd229, 9'd120, "row0 badge  ");
		// bottom row and below
		probe(10'd100, 9'd176, "bottom y82  ");
		probe(10'd100, 9'd184, "below  y90  ");
		probe(10'd100, 9'd190, "below  y96  ");
		// top band
		probe(10'd100, 9'd96, "top    y2   ");
		probe(10'd100, 9'd100, "top    y6   ");
		$finish;
	end
endmodule
