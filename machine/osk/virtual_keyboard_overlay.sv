module virtual_keyboard_overlay #(
	parameter integer PANEL_X = 4,
	parameter integer PANEL_Y = 94,
	parameter integer PANEL_WIDTH = 552,
	parameter integer PANEL_HEIGHT = 98
) (
	input  wire        clk,
	input  wire        reset,
	input  wire        active,
	input  wire        commands_page,
	input  wire [2:0]  selected_row,
	input  wire [3:0]  selected_col,
	input  wire        shift_latched,
	input  wire        control_latched,
	input  wire        caps_latched,
	input  wire        open_apple,
	input  wire        closed_apple,
	input  wire [1:0]  transparency,
	input  wire        overlay_top,
	input  wire        pixel_clock_double,
	input  wire        hblank,
	input  wire        vblank,
	input  wire [23:0] rgb_in,
	output reg         font_alternate,
	output reg         font_lowercase,
	output reg  [6:0]  font_character,
	output reg  [2:0]  font_row,
	input  wire [7:0]  font_data,
	input  wire        game_page,
	input  wire [3:0]  game_cell,
	input  wire [2:0]  game_page_idx,
	input  wire [3:0]  game_page_count,
	input  wire        game_cache_valid,
	input  wire [4:0]  game_name_len,
	input  wire [127:0] game_name_b,    // 16 name bytes, byte i at [8i +: 8]
	input  wire [3:0]  game_cmd_count,   // 1..12
	input  wire [95:0]  game_cmd_key_b,  // 12 x 8-bit keys, cmd c at [8c +: 8]
	input  wire [47:0]  game_cmd_klen_b, // 12 x 4-bit key counts (v3 M3): cell c at [4c +: 4]
	input  wire [59:0]  game_cmd_len_b,  // 12 x 5-bit lengths, [5c +: 5]
	input  wire [1535:0] game_cmd_lbl_b, // 12 cmds x 16 label bytes, [128c + 8j +: 8]
	input  wire        game_abort,      // M4d: one-shot pulse - a paced sequence timed out (blink the focused cell's border ~1 s)
	output reg  [23:0] rgb_out
);

localparam [23:0] PANEL_COLOR = 24'hD0C4B1;
localparam [23:0] BORDER_COLOR = 24'hB8B8B0;
localparam [23:0] WELL_COLOR = 24'h686A65;
localparam [23:0] LINE_COLOR = 24'h4F504C;
localparam [23:0] KEY_COLOR = 24'h343633;
localparam [23:0] SELECT_COLOR = 24'h506D61;
localparam [23:0] LATCH_COLOR = 24'h8A7040;
localparam [23:0] TEXT_COLOR = 24'hF2EEE2;
localparam [23:0] INACTIVE_TEXT_COLOR = 24'h8F8C84;
localparam [23:0] ON_HOUSING_COLOR = 24'h656864;
localparam [23:0] ON_LIGHT_COLOR = 24'hA8D89A;
localparam [23:0] ON_BORDER_COLOR = 24'h20211F;
localparam [23:0] SELECT_SHADOW_COLOR = 24'h3B5148;
localparam [23:0] LATCH_SHADOW_COLOR = 24'h66522F;
// Display-only (v3 K=0) cell palette: subdued flat background + thin ring;
// the focused cell INVERTS (light bg / dark text) so focus stays visible
// without relying on color alone (grayscale-safe luminance flip).
localparam [23:0] DISP_BG_COLOR         = 24'h454744;
localparam [23:0] DISP_BORDER_COLOR     = 24'h8F8C84;
localparam [23:0] DISP_BG_SEL_COLOR     = 24'hC9C5B9;
localparam [23:0] DISP_BORDER_SEL_COLOR = 24'h454744;
localparam [23:0] DISP_TEXT_SEL_COLOR   = 24'h2A2C29;
localparam [23:0] BADGE_BEVEL_COLOR = 24'h5B5D57;
localparam [23:0] BADGE_INNER_BEVEL_COLOR = 24'h484A45;
localparam [23:0] BADGE_INNER_SHADOW_COLOR = 24'h292A27;
localparam [23:0] BADGE_SHADOW_COLOR = 24'h161715;
localparam [23:0] BADGE_GREEN = 24'h63C65A;
localparam [23:0] BADGE_YELLOW = 24'hF2C84B;
localparam [23:0] BADGE_ORANGE = 24'hF28B3C;
localparam [23:0] BADGE_RED = 24'hE9564F;
localparam [23:0] BADGE_PURPLE = 24'hA64D9B;
localparam [23:0] BADGE_BLUE = 24'h3D91C9;

reg [9:0] source_x = 0;
reg [8:0] video_y = 0;
reg hblank_d = 1;

wire [9:0] video_x = pixel_clock_double ? source_x : {source_x[9:1], 1'b0};

reg [9:0] key_left;
reg [8:0] key_top;
reg [7:0] key_width;
reg [5:0] key_height;
reg [2:0] text_length;
reg [9:0] text_left;
reg [3:0] text_slot;
// 3-column x 2-row game layout preview. Internal (not a port): the visual TB
// forces it; in synthesis it is a constant 0 so the 3-col path is optimized
// out. If the layout is adopted, wire a real input/parameter and delete the
// other path (see docs/a2o_layout_review.md Q5).
// NOTE: the 3 x 3 grid is the only game layout in format v2/v3 (the old
// 2-col / 3-col preview switch is gone).
reg [3:0] gcell;
reg [10:0] label_right;
reg [10:0] badge_left;
reg [2:0] glyph_column;
reg [3:0] glyph_y;
reg [8:0] panel_y;
reg [4:0] badge_x;
reg [4:0] badge_y;
reg [2:0] pixel_row;
reg [3:0] pixel_col;
reg key_pixel;
reg key_shadow_pixel;
reg badge_pixel;
reg [23:0] badge_color;
reg [23:0] overlay_color;
reg panel_pixel;
reg border_pixel;
reg well_pixel;
reg separator_pixel;
reg selected_pixel;
reg latched_pixel;
reg glyph_pixel;
reg glyph_inactive;
reg label_pixel;
reg on_light_pixel;
reg on_light_border_pixel;
reg on_light_lit_pixel;
reg [7:0] requested_character;
reg [7:0] game_key_sel;   // selected game command's key byte (split from the
reg [3:0] game_klen_sel;  // key count of the cell under the cursor (v3 M3)
reg       game_dedup;     // single-key cell whose 1-char label == its key glyph (center it; owner 2026-12-21)
reg       game_disp_cell; // pixel is inside a display-only (K=0) grid cell
reg       game_disp_border; // pixel is on that cell's 1 px border ring
                          // part-select split: Quartus 17 rejects a range applied
                          // directly to a variable part-select, Error 10768)
reg       game_abort_ring;   // pixel is on the focused cell's abort-blink border ring (M4d)

// Right-column chrome (CMD 0/14, Panel-move 2/13, Diamond 4/8) - the keys
// that carry the keyboard page's row/col identities on every page. On the
// Game page the key_pixel dispatch below routes these to the keyboard text
// path so the icons render exactly like the keyboard page (one canonical
// label/diamond renderer, no game-specific copy).
wire rcol_chrome = (pixel_row == 3'd0 && pixel_col == 4'd14) ||
	(pixel_row == 3'd2 && pixel_col == 4'd13) ||
	(pixel_row == 3'd4 && pixel_col == 4'd8);

function automatic [7:0] key_character(input [2:0] row, input [3:0] col);
	begin
		key_character = 0;
		case(row)
			0: case(col)
				1: key_character = "1"; 2: key_character = "2";
				3: key_character = "3"; 4: key_character = "4";
				5: key_character = "5"; 6: key_character = "6";
				7: key_character = "7"; 8: key_character = "8";
				9: key_character = "9"; 10: key_character = "0";
				11: key_character = "-"; 12: key_character = "=";
				default: key_character = 0;
			endcase
			1: case(col)
				1: key_character = "Q"; 2: key_character = "W";
				3: key_character = "E"; 4: key_character = "R";
				5: key_character = "T"; 6: key_character = "Y";
				7: key_character = "U"; 8: key_character = "I";
				9: key_character = "O"; 10: key_character = "P";
				11: key_character = "["; 12: key_character = "]";
				default: key_character = 0;
			endcase
			2: case(col)
				1: key_character = "A"; 2: key_character = "S";
				3: key_character = "D"; 4: key_character = "F";
				5: key_character = "G"; 6: key_character = "H";
				7: key_character = "J"; 8: key_character = "K";
				9: key_character = "L"; 10: key_character = ";";
				11: key_character = "'"; 12: key_character = 8'h60;
				default: key_character = 0;
			endcase
			3: case(col)
				1: key_character = 7'h5C;
				2: key_character = "Z"; 3: key_character = "X";
				4: key_character = "C"; 5: key_character = "V";
				6: key_character = "B"; 7: key_character = "N";
				8: key_character = "M"; 9: key_character = ",";
				10: key_character = "."; 11: key_character = "/";
				default: key_character = 0;
			endcase
			default: key_character = 0;
		endcase
	end
endfunction

function automatic [7:0] shown_character(
	input [2:0] row,
	input [3:0] col,
	input shifted,
	input caps
);
	reg [7:0] code;
	begin
		code = key_character(row, col);
		shown_character = code;
		if(code >= "A" && code <= "Z") begin
			if(!(shifted ^ caps)) shown_character = code + 8'h20;
		end else if(row == 0 && shifted) begin
			case(col)
				1: shown_character = "!"; 2: shown_character = "@";
				3: shown_character = "#"; 4: shown_character = "$";
				5: shown_character = "%"; 6: shown_character = "^";
				7: shown_character = "&"; 8: shown_character = "*";
				9: shown_character = "("; 10: shown_character = ")";
				11: shown_character = "_"; 12: shown_character = "+";
				default: shown_character = code;
			endcase
		end else if(row == 1 && shifted) begin
			if(col == 11) shown_character = "{";
			else if(col == 12) shown_character = "}";
		end else if(row == 2 && shifted) begin
			if(col == 10) shown_character = ":";
			else if(col == 11) shown_character = 8'h22;
			else if(col == 12) shown_character = "~";
		end else if(row == 3 && shifted) begin
			if(col == 1) shown_character = "|";
			else if(col == 9) shown_character = "<";
			else if(col == 10) shown_character = ">";
			else if(col == 11) shown_character = "?";
		end
	end
endfunction

function automatic has_symbol_pair(input [2:0] row, input [3:0] col);
	begin
		has_symbol_pair = (row == 0 && col >= 1 && col <= 12) ||
			(row == 1 && (col == 11 || col == 12)) ||
			(row == 2 && (col >= 10 && col <= 12)) ||
			(row == 3 && (col == 1 || (col >= 9 && col <= 11)));
	end
endfunction

function automatic [2:0] label_length(input [2:0] row, input [3:0] col, input commands);
	begin
		if(commands && row == 1 && col == 0) label_length = 7;  // .a2o OVERLAY key
		else if(commands && row == 0 && col <= 3) label_length = 4;
		else if(row == 0 && (col == 0 || col == 13 || col == 14)) label_length = 3;
		else if(row == 1 && col == 0) label_length = 2;
		else if(row == 1 && col == 13) label_length = 1;
		else if(row == 2 && col == 0) label_length = 4;
		else if(row == 2 && col == 13) label_length = 2;
		else if(row == 3 && col == 0) label_length = 1;
		else if(row == 3 && col == 12) label_length = 5;
		else if(row == 4 && col == 0) label_length = 4;
		else if(row == 4 && ((col >= 1 && col <= 7) && col != 2)) label_length = 1;
		else if(row == 4 && col == 8) label_length = 1;
		else label_length = key_character(row, col) == 0 ? 3'd0 : 3'd1;
	end
endfunction

function automatic [7:0] label_character(
	input [2:0] row,
	input [3:0] col,
	input [3:0] slot,
	input commands
);
	begin
		label_character = shown_character(row, col, shift_latched, caps_latched);
		if(commands && row == 1 && col == 0) begin
			// .a2o OVERLAY key label; the key itself is only drawn while a
			// profile is present, so this branch is donor-dead otherwise.
			case(slot)
				0: label_character=8'h4F; 1: label_character=8'h56; 2: label_character=8'h45;
				3: label_character=8'h52; 4: label_character=8'h4C; 5: label_character=8'h41;
				6: label_character=8'h59; default: label_character=8'h00;
			endcase
		end else if(commands && row == 0 && col <= 3) begin
			case(col)
				0: case(slot) 0: label_character="B"; 1: label_character="A"; 2: label_character="C"; default: label_character="K"; endcase
				1: case(slot) 0: label_character="W"; 1: label_character="A"; 2: label_character="R"; default: label_character="M"; endcase
				2: case(slot) 0: label_character="C"; 1: label_character="O"; 2: label_character="L"; default: label_character="D"; endcase
				default: case(slot) 0: label_character="T"; 1: label_character="E"; 2: label_character="S"; default: label_character="T"; endcase
			endcase
		end else if(row == 0 && col == 0) begin
			case(slot) 0: label_character="E"; 1: label_character="s"; default: label_character="c"; endcase
		end else if(row == 0 && col == 13) begin
			case(slot) 0: label_character="D"; 1: label_character="e"; default: label_character="l"; endcase
		end else if(row == 0 && col == 14) begin
			case(slot) 0: label_character="C"; 1: label_character="M"; default: label_character="D"; endcase
		end else if(row == 1 && col == 0) begin
			case(slot) 0: label_character=8'h55; default: label_character=8'h5F; endcase
		end else if(row == 1 && col == 13) begin
			label_character = 8'h4D;
		end else if(row == 2 && col == 0) begin
			case(slot) 0: label_character="C"; 1: label_character="t"; 2: label_character="r"; default: label_character="l"; endcase
		end else if(row == 2 && col == 13) begin
			if(slot == 0) label_character = 8'h46;
			else label_character = 8'h47;
		end else if(row == 3 && col == 0) begin
			label_character = 8'h52;
		end else if(row == 3 && col == 12) begin
			case(slot) 0: label_character="S"; 1: label_character="h"; 2: label_character="i"; 3: label_character="f"; default: label_character="t"; endcase
		end else if(row == 4 && col == 0) begin
			case(slot) 0: label_character="C"; 1: label_character="a"; 2: label_character="p"; default: label_character="s"; endcase
		end else if(row == 4 && col == 1) begin
			label_character = 8'h41;
		end else if(row == 4 && col == 3) begin
			label_character = 8'h40;
		end else if(row == 4) begin
			case(col)
				4: label_character = 8'h48;
				5: label_character = 8'h55;
				6: label_character = 8'h4A;
				7: label_character = 8'h4B;
				default: label_character = 0;
			endcase
		end
	end
endfunction

function automatic diamond_pixel(
	input [2:0] x,
	input [2:0] y
);
	begin
		diamond_pixel = (y == 1 && x == 3) ||
			(y == 2 && (x == 2 || x == 4)) ||
			(y == 3 && (x == 1 || x == 5)) ||
			(y == 4 && (x == 2 || x == 4)) ||
			(y == 5 && x == 3);
	end
endfunction

function automatic rendered_diamond_pixel(
	input [2:0] x,
	input [2:0] y
);
	reg [2:0] pair_x;
	begin
		pair_x = {x[2:1], 1'b0};
		rendered_diamond_pixel = pixel_clock_double ? diamond_pixel(x, y) :
			(diamond_pixel(pair_x, y) || diamond_pixel(pair_x + 1'd1, y));
	end
endfunction

function automatic rendered_font_pixel(
	input [7:0] data,
	input [2:0] column,
	input alternate
);
	reg [2:0] pair_column;
	begin
		pair_column = {column[2:1], 1'b0};
		if(pixel_clock_double)
			rendered_font_pixel = alternate ? !data[column] : data[column];
		else if(alternate)
			rendered_font_pixel = !(data[pair_column] && data[pair_column + 1'd1]);
		else
			rendered_font_pixel = data[pair_column] || data[pair_column + 1'd1];
	end
endfunction

function automatic horizontal_edge(input [9:0] target);
	begin
		horizontal_edge = pixel_clock_double ? video_x == target :
			video_x[9:1] == target[9:1];
	end
endfunction

function automatic [9:0] badge_logo_row(input [3:0] row);
	begin
		case(row)
			0: badge_logo_row = 10'b0011110000;
			1: badge_logo_row = 10'b0111111100;
			2: badge_logo_row = 10'b1111111110;
			3: badge_logo_row = 10'b1111110000;
			4: badge_logo_row = 10'b1111111000;
			5: badge_logo_row = 10'b1111111110;
			6: badge_logo_row = 10'b0111111110;
			7: badge_logo_row = 10'b0011111100;
			8: badge_logo_row = 10'b0001111000;
			default: badge_logo_row = 0;
		endcase
	end
endfunction

function automatic badge_logo_pixel(input signed [5:0] x, input signed [5:0] y);
	reg [9:0] row_bits;
	begin
		row_bits = badge_logo_row(y);
		badge_logo_pixel = x >= 0 && x < 10 && y >= 0 && y < 9 && row_bits[9-x];
	end
endfunction

function automatic [23:0] blend50(input [23:0] background, input [23:0] foreground);
	begin
		blend50[23:16] = {1'b0, background[23:17]} + {1'b0, foreground[23:17]};
		blend50[15:8] = {1'b0, background[15:9]} + {1'b0, foreground[15:9]};
		blend50[7:0] = {1'b0, background[7:1]} + {1'b0, foreground[7:1]};
	end
endfunction

function automatic [23:0] blend25(input [23:0] background, input [23:0] foreground);
	reg [9:0] red_sum;
	reg [9:0] green_sum;
	reg [9:0] blue_sum;
	begin
		red_sum = {2'b0, background[23:16]} + {1'b0, foreground[23:16], 1'b0} + {2'b0, foreground[23:16]};
		green_sum = {2'b0, background[15:8]} + {1'b0, foreground[15:8], 1'b0} + {2'b0, foreground[15:8]};
		blue_sum = {2'b0, background[7:0]} + {1'b0, foreground[7:0], 1'b0} + {2'b0, foreground[7:0]};
		blend25 = {red_sum[9:2], green_sum[9:2], blue_sum[9:2]};
	end
endfunction

function automatic [23:0] blend75(input [23:0] background, input [23:0] foreground);
	reg [9:0] red_sum;
	reg [9:0] green_sum;
	reg [9:0] blue_sum;
	begin
		red_sum = {2'b0, background[23:16]} + {1'b0, background[23:16], 1'b0} + {2'b0, foreground[23:16]};
		green_sum = {2'b0, background[15:8]} + {1'b0, background[15:8], 1'b0} + {2'b0, foreground[15:8]};
		blue_sum = {2'b0, background[7:0]} + {1'b0, background[7:0], 1'b0} + {2'b0, foreground[7:0]};
		blend75 = {red_sum[9:2], green_sum[9:2], blue_sum[9:2]};
	end
endfunction

function automatic [23:0] blend_color(
	input [23:0] background,
	input [23:0] foreground,
	input [1:0] mode
);
	begin
		case(mode)
			1: blend_color = blend25(background, foreground);
			2: blend_color = blend50(background, foreground);
			3: blend_color = blend75(background, foreground);
			default: blend_color = foreground;
		endcase
	end
endfunction

always @(posedge clk) begin
	hblank_d <= hblank;
	if(reset || vblank) begin
		source_x <= 0;
		video_y <= 0;
	end else begin
		if(hblank) source_x <= 0;
		else source_x <= source_x + 1'd1;
		if(!hblank_d && hblank) video_y <= video_y + 1'd1;
	end
end

// M4d abort blink: game_ctrl pulses game_abort when a paced multi-key
// sequence times out (a2o_game_ctrl). The focused grid cell's border ring
// blinks for ~1 s afterwards so the abort is visible without relying on
// the (single, easy-to-miss) key events. Own dedicated block: single-driver
// safe (the raster block above owns source_x/video_y only).
localparam [23:0] ABORT_BLINK_CYCLES = 24'd14318000;   // ~1 s @ 14.318 MHz
reg [23:0] game_abort_cnt = 24'd0;
always @(posedge clk) begin
	if(reset)
		game_abort_cnt <= 24'd0;
	else if(game_abort)
		game_abort_cnt <= ABORT_BLINK_CYCLES;
	else if(game_abort_cnt != 24'd0)
		game_abort_cnt <= game_abort_cnt - 24'd1;
end
// ~3.4 Hz blink phase (bit 20 toggles every 2^21 cycles ~= 146 ms)
wire abort_blink_on = (game_abort_cnt != 24'd0) && game_abort_cnt[20];

always @(*) begin
	key_pixel = 0;
	key_shadow_pixel = 0;
	badge_pixel = 0;
	badge_color = KEY_COLOR;
	overlay_color = PANEL_COLOR;
	panel_pixel = 0;
	border_pixel = 0;
	well_pixel = 0;
	separator_pixel = 0;
	selected_pixel = 0;
	latched_pixel = 0;
	glyph_pixel = 0;
	glyph_inactive = 0;
	label_pixel = 0;
	on_light_pixel = 0;
	on_light_border_pixel = 0;
	on_light_lit_pixel = 0;
	font_character = 0;
	font_row = 0;
	font_alternate = 0;
	font_lowercase = 0;
	requested_character = 0;
	game_key_sel = 0;
	game_klen_sel = 0;
	game_dedup = 0;
	game_disp_cell = 0;
	game_disp_border = 0;
	game_abort_ring = 0;
	pixel_row = 0;
	pixel_col = 0;
	key_left = 0;
	key_top = 0;
	key_width = 0;
	key_height = 0;
	text_length = 0;
	text_left = 0;
	text_slot = 0;
	glyph_column = 0;
	glyph_y = 0;
	badge_x = 0;
	badge_y = 0;
	panel_y = overlay_top ? 9'd0 : 9'(PANEL_Y);

	if(active && !hblank && !vblank &&
		video_x >= PANEL_X && video_x < PANEL_X + PANEL_WIDTH &&
		video_y >= panel_y && video_y < panel_y + PANEL_HEIGHT) begin
		panel_pixel = video_x >= PANEL_X + 1 && video_x < PANEL_X + 551 &&
			video_y >= panel_y + 1 && video_y < panel_y + 97 &&
			!(((video_y == panel_y + 1 || video_y == panel_y + 96) &&
				(video_x < PANEL_X + 6 || video_x >= PANEL_X + 547)) ||
			  ((video_y == panel_y + 2 || video_y == panel_y + 95) &&
				(video_x == PANEL_X + 1 || video_x == PANEL_X + 550)));
		border_pixel = panel_pixel &&
			(video_y == panel_y + 1 || video_y == panel_y + 96 ||
			 horizontal_edge(PANEL_X + 1) || horizontal_edge(PANEL_X + 550));
		well_pixel = panel_pixel && video_x >= PANEL_X + 11 && video_x < PANEL_X + 487 &&
			video_y >= panel_y + 6 && video_y < panel_y + 90;
		separator_pixel = well_pixel && (video_y == panel_y + 22 || video_y == panel_y + 39 ||
			video_y == panel_y + 56 || video_y == panel_y + 73);
		// ON-light box (with the Apple logo): right-column chrome, shown on
		// all pages (keyboard, commands, and game) at its normal position.
		if(video_x >= PANEL_X + 499 && video_x < PANEL_X + 539 &&
			video_y >= panel_y + 71 && video_y < panel_y + 91) begin
			badge_x = 5'((video_x - PANEL_X - 499) >> 1);
			badge_y = 5'(video_y - panel_y - 71);
			badge_pixel = !((badge_x == 0 || badge_x == 19) &&
				(badge_y == 0 || badge_y == 19));
			if(badge_y == 0 || badge_x == 0)
				badge_color = ON_BORDER_COLOR;
			else if(badge_y == 19 || badge_x == 19)
				badge_color = BADGE_BEVEL_COLOR;
			else
				badge_color = KEY_COLOR;
			if(badge_logo_pixel(badge_x - 6, badge_y - 7))
				badge_color = BADGE_SHADOW_COLOR;
			if(badge_logo_pixel(badge_x - 5, badge_y - 6)) begin
				case(badge_y)
					6, 7: badge_color = BADGE_GREEN;
					8: badge_color = BADGE_YELLOW;
					9: badge_color = BADGE_ORANGE;
					10, 11: badge_color = BADGE_RED;
					12: badge_color = BADGE_PURPLE;
					default: badge_color = BADGE_BLUE;
				endcase
			end
			if((badge_y == 4 && (badge_x == 11 || badge_x == 12)) ||
				(badge_y == 5 && badge_x == 11))
				badge_color = BADGE_GREEN;
		end
		if(game_page) begin
			key_height = 6'd16;
			// Header + top-band buttons here; command rows 0-3 are derived in the
			// Y-gated block below (their old chain branches were the fall-through bug).
			if(video_y >= panel_y + 9'd7 && video_y < panel_y + 9'd21) begin
				// Top band (M5, 2026-12-20): PREV/BACK/NEXT moved here from the
				// footer, center-right at the old footer x positions; the page
				// name + n/N keep the left (header marker 3/3, text below).
				// Buttons: marker 5/col, key_top = band top, 14 px tall.
				// 2026-12-22 (owner, post-HW screenshots 20261222_1829*): band
				// matched to the top key row exactly - 14 px at rel [7,21), the
				// same rect as the CMD key and keyboard row0; glyphs offset +3
				// to stay centered. The earlier +2 px shift (12 px at rel
				// [9,21)) left the band top 2 px below the row and erased the
				// gap row above the grid. Command gate starts 22: the band owns
				// y<=20, so there is no band/command y overlap to clear (row0
				// body starts at 24, one gap row below the separator line at 22).
				if(video_x >= PANEL_X + 10'd164 && video_x < PANEL_X + 10'd218) begin
					pixel_row = 3'd5; pixel_col = 4'd0; key_top = panel_y + 9'd7;
					key_height = 6'd14; key_left = PANEL_X + 10'd164;
					key_width = 8'd54; key_pixel = 1;
				end else if(video_x >= PANEL_X + 10'd222 && video_x < PANEL_X + 10'd278) begin
					pixel_row = 3'd5; pixel_col = 4'd1; key_top = panel_y + 9'd7;
					key_height = 6'd14; key_left = PANEL_X + 10'd222;
					key_width = 8'd56; key_pixel = 1;
				end else if(video_x >= PANEL_X + 10'd282 && video_x < PANEL_X + 10'd336) begin
					pixel_row = 3'd5; pixel_col = 4'd2; key_top = panel_y + 9'd7;
					key_height = 6'd14; key_left = PANEL_X + 10'd282;
					key_width = 8'd54; key_pixel = 1;
				end else begin
					pixel_row = 3'd3; pixel_col = 4'd3; key_top = panel_y + 9'd7;
				end
				selected_pixel = key_pixel &&
					((game_cell == 4'd12 && pixel_col == 4'd0) ||
					 (game_cell == 4'd13 && pixel_col == 4'd1) ||
					 (game_cell == 4'd14 && pixel_col == 4'd2));
			end
			// Command rows 0-3. Gated on the Y range (not on pixel_row < 4):
			// outside [22,88) the defaults (row=0,col=0) would otherwise fall
			// through here and draw row-0 cell body + label in the top band of
			// the panel.
			// Key-style cells: body inset 2 px above / 1 px below inside the 17 px
			// row slot (2026-12-22 owner pass 2: +1 px down; pass 1 left the body
			// flush against the separator line). Corner notches + bottom-right
			// shadow come from the shared cutout/shadow logic below.
			if(video_y >= panel_y + 9'd22 && video_y < panel_y + 9'd88) begin
				// 4 x 3 grid (cells 0..11, row-major): rows [22,39) [39,56)
				// [56,73) [73,90), 3 cols centered in the well x[35,463) (well
				// [11,487)) so the right column (running-man x[446,484),
				// CMD/lozange/logo x[499,539)) stays clear. Body 138 x 14; pass-2 tops
				// leave a 1 px gap row under each line. Cell index = row*3+col (per-cell).
				if(video_y < panel_y + 9'd39) begin
					pixel_row = 3'd0; key_top = panel_y + 9'd24;
				end else if(video_y < panel_y + 9'd56) begin
					pixel_row = 3'd1; key_top = panel_y + 9'd41;
				end else if(video_y < panel_y + 9'd73) begin
					pixel_row = 3'd2; key_top = panel_y + 9'd58;
				end else begin
					pixel_row = 3'd3; key_top = panel_y + 9'd75;
				end
				if(video_x >= PANEL_X + 10'd35 && video_x < PANEL_X + 10'd173) begin
					pixel_col = 4'd0; key_left = PANEL_X + 10'd35; key_width = 8'd138;
				end else if(video_x >= PANEL_X + 10'd180 && video_x < PANEL_X + 10'd318) begin
					pixel_col = 4'd1; key_left = PANEL_X + 10'd180; key_width = 8'd138;
				end else if(video_x >= PANEL_X + 10'd325 && video_x < PANEL_X + 10'd463) begin
					pixel_col = 4'd2; key_left = PANEL_X + 10'd325; key_width = 8'd138;
				end
				key_height = 6'd14;
				key_pixel = (pixel_col < 4'd3) &&
					(video_x >= key_left) && (video_x < key_left + key_width) &&
					(video_y >= key_top) && (video_y < key_top + key_height) &&
					(3*{1'b0, pixel_row[1:0]} + pixel_col[1:0] < game_cmd_count);
				selected_pixel = key_pixel && (game_cell < 4'd12) &&
					(3*{1'b0, pixel_row[1:0]} + pixel_col[1:0] == game_cell[3:0]);
				// v3 M3 display-only cells (K=0): flat subdued styling, no key
				// badge. Computed here (before the cutout/shadow logic) so the
				// flat-style gates below see it; key_pixel already restricts to
				// present cells (cell < game_cmd_count).
				game_disp_cell = key_pixel &&
					(game_cmd_klen_b[4*(3*{1'b0, pixel_row[1:0]} + pixel_col[1:0]) +: 4] == 4'd0);
			end
			// Right-column chrome at the keyboard page's positions: CMD
			// (col14, y[7,21)), Panel-move (col13, y[24,38)), Diamond
			// (col8, y[41,55)). The Apple-logo badge is drawn by the badge
			// logic below. The Game page does NOT draw the Return key (the
			// keyboard's tall row1/col13 key at x[446,484)).
			if(video_y >= panel_y + 9'd7 && video_y < panel_y + 9'd21 &&
				video_x >= PANEL_X + 10'd499 && video_x < PANEL_X + 10'd539) begin
				pixel_row = 3'd0; pixel_col = 4'd14;
				key_left = PANEL_X + 10'd499; key_top = panel_y + 9'd7;
				key_width = 8'd40; key_height = 6'd14; key_pixel = 1;
				// M5 (2026-12-20): CMD is focusable - the SELECT body follows
				// game_cell == CELL_CMD (15); Confirm on it exits to the keyboard
				// (on_cmd from a2o_game_ctrl). The text stays the keyboard path.
				selected_pixel = (game_cell == 4'd15);
			end else if(video_y >= panel_y + 9'd24 && video_y < panel_y + 9'd38 &&
				video_x >= PANEL_X + 10'd499 && video_x < PANEL_X + 10'd539) begin
				pixel_row = 3'd2; pixel_col = 4'd13;
				key_left = PANEL_X + 10'd499; key_top = panel_y + 9'd24;
				key_width = 8'd40; key_height = 6'd14; key_pixel = 1;
			end else if(video_y >= panel_y + 9'd41 && video_y < panel_y + 9'd55 &&
				video_x >= PANEL_X + 10'd499 && video_x < PANEL_X + 10'd539) begin
				pixel_row = 3'd4; pixel_col = 4'd8;
				key_left = PANEL_X + 10'd499; key_top = panel_y + 9'd41;
				key_width = 8'd40; key_height = 6'd14; key_pixel = 1;
				// parity with the keyboard page: the diamond (transparency)
				// key latches (LATCH_COLOR) while transparency > 1
				latched_pixel = (transparency > 1);
			end
		end else if(commands_page) begin
			if(video_y >= panel_y + 24 && video_y < panel_y + 55 &&
				video_x >= PANEL_X + 14 && video_x < PANEL_X + 482) begin
				pixel_row = 0;
				if(video_x < PANEL_X + 132) begin
					pixel_col = 0; key_left = 10'(PANEL_X + 14);
				end else if(video_x < PANEL_X + 250) begin
					pixel_col = 1; key_left = 10'(PANEL_X + 132);
				end else if(video_x < PANEL_X + 368) begin
					pixel_col = 2; key_left = 10'(PANEL_X + 250);
				end else begin
					pixel_col = 3; key_left = 10'(PANEL_X + 368);
				end
				key_top = 9'(panel_y + 24);
				key_width = 114;
				key_height = 31;
				key_pixel = pixel_col < 4 && video_x < key_left + key_width;
				selected_pixel = key_pixel && selected_row == 0 && pixel_col == selected_col;
			end else if(game_page_count > 4'd0 &&
				video_x >= PANEL_X + 14 && video_x < PANEL_X + 128 &&
				video_y >= panel_y + 58 && video_y < panel_y + 72) begin
				// .a2o OVERLAY key (under BACK, identity row1/col0): direct
				// entry to the Game page. Hidden without a profile.
				pixel_row = 1; pixel_col = 0; key_left = 10'(PANEL_X + 14);
				key_top = 9'(panel_y + 58); key_width = 114; key_height = 14; key_pixel = 1;
				selected_pixel = selected_row == 1 && selected_col == 0;
			end else if(video_x >= PANEL_X + 499 && video_x < PANEL_X + 539 &&
				video_y >= panel_y + 7 && video_y < panel_y + 21) begin
				pixel_row = 0; pixel_col = 14; key_left = 10'(PANEL_X + 499);
				key_top = 9'(panel_y + 7); key_width = 40; key_height = 14; key_pixel = 1;
			end else if(video_x >= PANEL_X + 499 && video_x < PANEL_X + 539 &&
				video_y >= panel_y + 24 && video_y < panel_y + 38) begin
				pixel_row = 2; pixel_col = 13; key_left = 10'(PANEL_X + 499);
				key_top = 9'(panel_y + 24); key_width = 40; key_height = 14; key_pixel = 1;
			end else if(video_x >= PANEL_X + 499 && video_x < PANEL_X + 539 &&
				video_y >= panel_y + 41 && video_y < panel_y + 55) begin
				pixel_row = 4; pixel_col = 8; key_left = 10'(PANEL_X + 499);
				key_top = 9'(panel_y + 41); key_width = 40; key_height = 14; key_pixel = 1;
			end
		end else if(video_y >= panel_y + 7 && video_y < panel_y + 89) begin
			key_height = 14;
			if(video_y >= panel_y + 24 && video_y < panel_y + 55 &&
				((video_y < panel_y + 38 && video_x >= PANEL_X + 446 && video_x < PANEL_X + 484) ||
				 (video_y >= panel_y + 38 && video_x >= PANEL_X + 460 && video_x < PANEL_X + 484))) begin
				pixel_row = 1; pixel_col = 13; key_left = 10'(PANEL_X + 446);
				key_top = 9'(panel_y + 24); key_width = 38; key_height = 31; key_pixel = 1;
			end else if(video_y < panel_y + 21) begin
				pixel_row = 0; key_top = 9'(panel_y + 7);
				if(video_x >= PANEL_X + 14 && video_x < PANEL_X + 52) begin
					pixel_col = 0; key_left = 10'(PANEL_X + 14); key_width = 38; key_pixel = 1;
				end else if(video_x >= PANEL_X + 54 && video_x < PANEL_X + 436) begin
					pixel_col = 4'(1 + ((video_x - PANEL_X - 54) >> 5));
					key_left = 10'(PANEL_X + 54 + ((pixel_col - 1) << 5));
					key_width = 30; key_pixel = video_x < key_left + key_width;
				end else if(video_x >= PANEL_X + 438 && video_x < PANEL_X + 484) begin
					pixel_col = 13; key_left = 10'(PANEL_X + 438); key_width = 46; key_pixel = 1;
				end else if(video_x >= PANEL_X + 499 && video_x < PANEL_X + 539) begin
					pixel_col = 14; key_left = 10'(PANEL_X + 499); key_width = 40; key_pixel = 1;
				end
			end else if(video_y >= panel_y + 24 && video_y < panel_y + 38) begin
				pixel_row = 1; key_top = 9'(panel_y + 24);
				if(video_x >= PANEL_X + 14 && video_x < PANEL_X + 60) begin
					pixel_col = 0; key_left = 10'(PANEL_X + 14); key_width = 46; key_pixel = 1;
				end else if(video_x >= PANEL_X + 62 && video_x < PANEL_X + 444) begin
					pixel_col = 4'(1 + ((video_x - PANEL_X - 62) >> 5));
					key_left = 10'(PANEL_X + 62 + ((pixel_col - 1) << 5));
					key_width = 30; key_pixel = video_x < key_left + 30;
				end else if(video_x >= PANEL_X + 499 && video_x < PANEL_X + 539) begin
					pixel_row = 2; pixel_col = 13; key_left = 10'(PANEL_X + 499); key_width = 40; key_pixel = 1;
				end
			end else if(video_y >= panel_y + 41 && video_y < panel_y + 55) begin
				pixel_row = 2; key_top = 9'(panel_y + 41);
				if(video_x >= PANEL_X + 14 && video_x < PANEL_X + 74) begin
					pixel_col = 0; key_left = 10'(PANEL_X + 14); key_width = 60; key_pixel = 1;
				end else if(video_x >= PANEL_X + 76 && video_x < PANEL_X + 458) begin
					pixel_col = 4'(1 + ((video_x - PANEL_X - 76) >> 5));
					key_left = 10'(PANEL_X + 76 + ((pixel_col - 1) << 5));
					key_width = 30; key_pixel = video_x < key_left + 30;
				end else if(video_x >= PANEL_X + 499 && video_x < PANEL_X + 539) begin
					pixel_row = 4; pixel_col = 8; key_left = 10'(PANEL_X + 499); key_width = 40; key_pixel = 1;
				end
			end else if(video_y >= panel_y + 58 && video_y < panel_y + 72) begin
				pixel_row = 3; key_top = 9'(panel_y + 58);
				if(video_x >= PANEL_X + 14 && video_x < PANEL_X + 57) begin
					pixel_col = 0; key_left = 10'(PANEL_X + 14); key_width = 43; key_pixel = 1;
				end else if(video_x >= PANEL_X + 59 && video_x < PANEL_X + 409) begin
					pixel_col = 4'(1 + ((video_x - PANEL_X - 59) >> 5));
					key_left = 10'(PANEL_X + 59 + ((pixel_col - 1) << 5));
					key_width = 30; key_pixel = video_x < key_left + 30;
				end else if(video_x >= PANEL_X + 411 && video_x < PANEL_X + 484) begin
					pixel_col = 12; key_left = 10'(PANEL_X + 411); key_width = 73; key_pixel = 1;
				end
			end else if(video_y >= panel_y + 75 && video_y < panel_y + 89) begin
				pixel_row = 4; key_top = 9'(panel_y + 75);
				on_light_pixel = video_x >= PANEL_X + 64 && video_x < PANEL_X + 94 &&
					video_y >= key_top && video_y < key_top + 14 &&
					!((horizontal_edge(PANEL_X + 64) || horizontal_edge(PANEL_X + 93)) &&
					  (video_y == key_top || video_y == key_top + 13));
				on_light_border_pixel = on_light_pixel &&
					(horizontal_edge(PANEL_X + 64) || horizontal_edge(PANEL_X + 93) ||
					 video_y == key_top || video_y == key_top + 13);
				on_light_lit_pixel = video_x >= PANEL_X + 74 && video_x < PANEL_X + 84 &&
					video_y >= key_top + 4 && video_y < key_top + 10;
				if(video_x >= PANEL_X + 14 && video_x < PANEL_X + 62) begin
					pixel_col=0; key_left=10'(PANEL_X+14); key_width=48; key_pixel=1;
				end else if(video_x >= PANEL_X + 96 && video_x < PANEL_X + 126) begin
					pixel_col=1; key_left=10'(PANEL_X+96); key_width=30; key_pixel=1;
				end else if(video_x >= PANEL_X + 128 && video_x < PANEL_X + 318) begin
					pixel_col=2; key_left=10'(PANEL_X+128); key_width=190; key_pixel=1;
				end else if(video_x >= PANEL_X + 320 && video_x < PANEL_X + 350) begin
					pixel_col=3; key_left=10'(PANEL_X+320); key_width=30; key_pixel=1;
				end else if(video_x >= PANEL_X + 352 && video_x < PANEL_X + 383) begin
					pixel_col=4; key_left=10'(PANEL_X+352); key_width=31; key_pixel=1;
				end else if(video_x >= PANEL_X + 385 && video_x < PANEL_X + 416) begin
					pixel_col=5; key_left=10'(PANEL_X+385); key_width=31; key_pixel=1;
				end else if(video_x >= PANEL_X + 418 && video_x < PANEL_X + 449) begin
					pixel_col=6; key_left=10'(PANEL_X+418); key_width=31; key_pixel=1;
				end else if(video_x >= PANEL_X + 451 && video_x < PANEL_X + 484) begin
					pixel_col=7; key_left=10'(PANEL_X+451); key_width=33; key_pixel=1;
				end
			end
			selected_pixel = pixel_row == selected_row && pixel_col == selected_col;
			latched_pixel = (pixel_row == 2 && pixel_col == 0 && control_latched) ||
				(pixel_row == 3 && (pixel_col == 0 || pixel_col == 12) && shift_latched) ||
				(pixel_row == 4 && pixel_col == 0 && caps_latched) ||
				(pixel_row == 4 && pixel_col == 1 && open_apple) ||
				(pixel_row == 4 && pixel_col == 3 && closed_apple) ||
				(pixel_row == 4 && pixel_col == 8 && transparency > 1);
		end

		if(key_pixel && !game_disp_cell && (game_page || commands_page || pixel_row != 1 || pixel_col != 13) &&
			((video_y == key_top &&
				(horizontal_edge(key_left) || horizontal_edge(key_left + key_width - 1))) ||
			 (video_y == key_top + key_height - 1 && horizontal_edge(key_left))))
			key_pixel = 0;
		if(key_pixel && !commands_page && pixel_row == 1 && pixel_col == 13 &&
			((video_y == key_top &&
				(horizontal_edge(key_left) || horizontal_edge(key_left + key_width - 1))) ||
			 (video_y == key_top + 13 && horizontal_edge(key_left))))
			key_pixel = 0;
		key_shadow_pixel = key_pixel && !game_disp_cell && horizontal_edge(key_left + key_width - 1) &&
			video_y == key_top + key_height - 1;
		// display-only cell border: 1 px ring inside the cell rect (the flat
		// style replaces the key bevel; the ring is the cell's outline)
		game_disp_border = game_disp_cell && key_pixel &&
			((video_y == key_top || video_y == key_top + key_height - 1) ||
			 horizontal_edge(key_left) || horizontal_edge(key_left + key_width - 1));
		// M4d abort blink ring: the focused grid cell's 1 px border ring while
		// the ~1 s abort blink runs. selected_pixel already restricts to the
		// focused cell; the game_cell < 12 gate keeps the band/CMD cells out (the
		// dispatch always lives on a grid cell). The ring uses the cell's own
		// text color, so it contrasts with the focused body in both the RGB
		// and the 1-bit-collapsed Pocket video.
		game_abort_ring = game_page && selected_pixel && (game_cell < 4'd12) &&
			key_pixel && abort_blink_on &&
			((video_y == key_top || video_y == key_top + key_height - 1) ||
			 horizontal_edge(key_left) || horizontal_edge(key_left + key_width - 1));

		if(game_page && pixel_row == 3'd3 && pixel_col == 4'd3) begin
			// Game header row: page name + n/N over the well (no key box -
			// key_pixel stays 0, so this text is not gated on key_pixel).
			font_alternate = 0;
			if(video_x >= PANEL_X + 10'd14 && video_x < PANEL_X + 10'd142 && game_cache_valid) begin
				text_slot = 4'((video_x - PANEL_X - 10'd14) >> 3);
				if(text_slot < game_name_len) begin
					requested_character = game_name_b[8*text_slot +: 8];
					glyph_y = 4'(video_y - panel_y - 9'd9);
					glyph_column = 3'((video_x - PANEL_X - 10'd14) & 7);
					label_pixel = (glyph_y < 4'd8);
				end
			end else if(video_x >= PANEL_X + 10'd440 && video_x < PANEL_X + 10'd464) begin
				text_slot = 4'((video_x - PANEL_X - 10'd440) >> 3);
				requested_character = (text_slot == 4'd0) ? (8'h30 + {5'd0, game_page_idx} + 8'd1) :
					(text_slot == 4'd1) ? 8'h2F : (8'h30 + {5'd0, game_page_count});
				glyph_y = 4'(video_y - panel_y - 9'd9);
				glyph_column = 3'((video_x - PANEL_X - 10'd440) & 7);
				label_pixel = (glyph_y < 4'd8);
			end
			if(label_pixel && requested_character != 0) begin
				font_character = requested_character[6:0];
				font_row = glyph_y[2:0];
				font_lowercase = requested_character >= 8'h60;
				glyph_pixel = rendered_font_pixel(font_data, glyph_column, 1'b0);
			end
		end else if(key_pixel) begin
			// Game-page right-column chrome (CMD 0/14, Panel-move 2/13, Diamond
			// 4/8) keeps the keyboard page's row/col identities, so it falls
			// through to the keyboard text path below - the SAME
			// label_character / rendered_diamond_pixel / font_alternate logic.
			if(game_page && !rcol_chrome) begin
				font_alternate = 0;
				if(pixel_row < 4'd4) begin
					// 3-col x 4-row grid: cell index = row*3+col (0..11). Label
					// region 14 slots (112 px, key_left+4 .. +116) so it cannot
					// overlap the key badge at +120 (8 px, to +128) in the 138 px
					// cell; a 16-char label clips at 14 (the packer warns).
					gcell = 3*{1'b0, pixel_row[1:0]} + pixel_col[1:0];
					label_right = key_left + 10'd116;
					badge_left = key_left + 10'd120;
					// dedupe (owner feedback 2026-12-21): a single-key cell (klen==1) whose
					// 1-char label equals its key glyph renders that char ONCE, centered -
					// not label-left + badge-right. Compare the rendered glyph bits [6:0].
					game_dedup = (game_cmd_klen_b[4*gcell +: 4] == 4'd1) &&
						(game_cmd_len_b[5*gcell +: 5] == 5'd1) &&
						(game_cmd_lbl_b[128*gcell +: 7] == game_cmd_key_b[8*gcell +: 7]);
					if(video_x >= key_left + 10'd4 && video_x < label_right && game_cache_valid && !game_dedup) begin
						text_slot = 4'((video_x - key_left - 10'd4) >> 3);
						if(text_slot < game_cmd_len_b[5*gcell +: 5]) begin
							requested_character = game_cmd_lbl_b[128*gcell + 8*text_slot +: 8];
							glyph_y = 4'(video_y - key_top - 9'd4);
							glyph_column = 3'((video_x - key_left - 10'd4) & 7);
							label_pixel = (glyph_y < 4'd8);
						end
					end else if(video_x >= badge_left && video_x < badge_left + 10'd8 &&
						game_cache_valid && !game_dedup) begin
						// key badge rule (v3 M3, 2026-12-19): shown for single-key
						// commands ONLY (klen == 1). Display-only cells (klen == 0)
						// and multi-key commands (klen >= 2) have no badge; the
						// label stands alone. (The v2-era rule keyed on key2 == 0;
						// v3 makes key2 == 0 legal inside a two-key command, so
						// klen is the classifier.)
						game_klen_sel = game_cmd_klen_b[4*gcell +: 4];
						if(game_klen_sel == 4'd1) begin
							game_key_sel = game_cmd_key_b[8*gcell +: 8];
							requested_character = {1'b0, game_key_sel[6:0]};
							glyph_y = 4'(video_y - key_top - 9'd4);
							glyph_column = 3'(video_x - badge_left);
							label_pixel = (glyph_y < 4'd8);
						end
					end else if(video_x >= key_left + 10'd65 && video_x < key_left + 10'd73 &&
						game_cache_valid && game_dedup) begin
						// centered single glyph: 138 px cell -> center +68.5; the 8 px glyph
						// sits at +65..+72 (glyph_column 0..7). Vertical stays +4 like text.
						game_key_sel = game_cmd_key_b[8*gcell +: 8];
						requested_character = {1'b0, game_key_sel[6:0]};
						glyph_y = 4'(video_y - key_top - 9'd4);
						glyph_column = 3'(video_x - key_left - 10'd65);
						label_pixel = (glyph_y < 4'd8);
					end
				end else begin
					// Top band: PREV (col0), BACK (col1), NEXT (col2).
					text_length = 3'd4;
					text_left = key_left + 10'd4;
					if(video_x >= text_left && video_x < text_left + 10'd32) begin
						text_slot = 4'((video_x - text_left) >> 3);
						if(text_slot < text_length) begin
							requested_character = (pixel_col == 4'd0) ?
								((text_slot == 4'd0) ? 8'h50 : (text_slot == 4'd1) ? 8'h52 :
								 (text_slot == 4'd2) ? 8'h45 : 8'h56) :
								(pixel_col == 4'd1) ?
								((text_slot == 4'd0) ? 8'h42 : (text_slot == 4'd1) ? 8'h41 :
								 (text_slot == 4'd2) ? 8'h43 : 8'h4B) :
								((text_slot == 4'd0) ? 8'h4E : (text_slot == 4'd1) ? 8'h45 :
								 (text_slot == 4'd2) ? 8'h58 : 8'h54);
							glyph_y = 4'(video_y - key_top - 9'd3);
							glyph_column = 3'((video_x - text_left) & 7);
							label_pixel = (glyph_y < 4'd8);
						end
					end
				end
				// Shared tail for grid + band buttons (font_alternate = 0 for both):
				// grid label/badge and PREV/NEXT text set label_pixel in the
				// branches above; this is where the glyph is actually rendered.
				if(label_pixel && requested_character != 0) begin
					font_character = requested_character[6:0];
					font_row = glyph_y[2:0];
					font_lowercase = requested_character >= 8'h60;
					glyph_pixel = rendered_font_pixel(font_data, glyph_column, font_alternate);
				end
			end else if(!commands_page && has_symbol_pair(pixel_row, pixel_col)) begin
				if(video_y < key_top + 6 ||
					((video_y == key_top + 6 || video_y == key_top + 7) && video_x < key_left + 16)) begin
					glyph_y = 4'(video_y - key_top);
					requested_character = shown_character(pixel_row, pixel_col, 1, caps_latched);
					glyph_inactive = !shift_latched;
					if(video_x >= key_left + 4 && video_x < key_left + 12 && glyph_y < 8) begin
						glyph_column = 3'(video_x - key_left - 4);
						label_pixel = 1;
					end
				end else begin
					glyph_y = 4'(video_y - key_top - 6);
					requested_character = shown_character(pixel_row, pixel_col, 0, caps_latched);
					glyph_inactive = shift_latched;
					if(video_x >= key_left + 18 && video_x < key_left + 26 && glyph_y < 8) begin
						glyph_column = 3'(video_x - key_left - 18);
						label_pixel = 1;
					end
				end
				if(requested_character != 0) begin
					font_character = requested_character[6:0];
					font_row = glyph_y[2:0];
					font_lowercase = requested_character >= 8'h60;
					if(label_pixel) glyph_pixel = rendered_font_pixel(font_data, glyph_column, 1'b0);
				end
			end else begin
				glyph_inactive = commands_page && !((pixel_row == 0 && pixel_col <= 3) ||
					(pixel_row == 1 && pixel_col == 0));
				text_length = label_length(pixel_row, pixel_col, commands_page);
				if(pixel_row == 1 && pixel_col == 13) begin
					text_left = 10'(key_left + ((key_width - (text_length << 3)) >> 1));
					if(video_y >= key_top + 3 && video_y < key_top + 11) begin
						glyph_y = 4'(video_y - key_top - 3);
						if(video_x >= text_left && video_x < text_left + 8) begin
							glyph_column = 3'(video_x - text_left);
							label_pixel = 1;
						end
					end
				end else begin
					text_left = 10'(key_left + ((key_width - (text_length << 3)) >> 1));
					if(video_y >= key_top + ((key_height - 8) >> 1) &&
						video_y < key_top + ((key_height - 8) >> 1) + 8) begin
						glyph_y = 4'(video_y - key_top - ((key_height - 8) >> 1));
						if(pixel_row == 2 && pixel_col == 13 &&
							video_x >= text_left + 2 && video_x < text_left + 10) begin
							text_slot = 0;
							glyph_column = 3'(video_x - text_left - 2);
							label_pixel = 1;
						end else if(pixel_row == 2 && pixel_col == 13 &&
							video_x >= text_left + 8 && video_x < text_left + 16) begin
							text_slot = 1;
							glyph_column = 3'(video_x - text_left - 8);
							label_pixel = 1;
						end else if(video_x < text_left) text_slot = 0;
						else begin
							text_slot = 4'((video_x - text_left + 1) >> 3);
							if(text_slot >= text_length) text_slot = 4'(text_length - 1'd1);
						end
						if(!(pixel_row == 2 && pixel_col == 13) &&
							video_x >= text_left && video_x < text_left + (text_length << 3)) begin
							glyph_column = 3'((video_x - text_left) & 7);
							label_pixel = 1;
						end
					end
				end
				if(text_length != 0 && glyph_y >= 0 && glyph_y < 8) begin
					requested_character = label_character(pixel_row, pixel_col, text_slot, commands_page);
					font_character = requested_character[6:0];
					font_row = glyph_y[2:0];
					font_lowercase = requested_character >= 8'h60;
					font_alternate = !((commands_page && pixel_row == 0 && pixel_col <= 3) ||
						(commands_page && pixel_row == 1 && pixel_col == 0)) &&
						((pixel_row == 1 && (pixel_col == 0 || pixel_col == 13)) ||
						 (pixel_row == 2 && pixel_col == 13) ||
						 (pixel_row == 3 && pixel_col == 0) ||
						 (pixel_row == 4 && ((pixel_col >= 1 && pixel_col <= 7) && pixel_col != 2)));
					if(pixel_row == 4 && pixel_col == 8 && label_pixel)
						glyph_pixel = rendered_diamond_pixel(glyph_column, glyph_y);
					else if(label_pixel)
						glyph_pixel = rendered_font_pixel(font_data, glyph_column, font_alternate);
				end
			end
		end
	end

	if(panel_pixel) begin
		overlay_color = border_pixel ? BORDER_COLOR : PANEL_COLOR;
		if(well_pixel)
			overlay_color = separator_pixel ? LINE_COLOR : WELL_COLOR;
		if(badge_pixel)
			overlay_color = badge_color;
		if(on_light_pixel) overlay_color = ON_HOUSING_COLOR;
		if(on_light_border_pixel) overlay_color = ON_BORDER_COLOR;
		if(on_light_lit_pixel) overlay_color = ON_LIGHT_COLOR;
		if(key_pixel) begin
			if(game_disp_cell) begin
				if(game_disp_border)
					overlay_color = selected_pixel ? DISP_BORDER_SEL_COLOR : DISP_BORDER_COLOR;
				else if(selected_pixel)
					overlay_color = DISP_BG_SEL_COLOR;
				else
					overlay_color = DISP_BG_COLOR;
			end else if(selected_pixel)
				overlay_color = SELECT_COLOR;
			else if(latched_pixel)
				overlay_color = LATCH_COLOR;
			else
				overlay_color = KEY_COLOR;
		end
		if(key_shadow_pixel) begin
			if(selected_pixel)
				overlay_color = SELECT_SHADOW_COLOR;
			else if(latched_pixel)
				overlay_color = LATCH_SHADOW_COLOR;
			else
				overlay_color = LINE_COLOR;
		end
		if(game_abort_ring)
			// blink ON: a normal focused cell gains a light TEXT_COLOR ring on
			// its dark SELECT body; a display-only focused cell's dark border
			// ring is hidden by painting it with the light body color - either
			// way the border visibly blinks at ~3.4 Hz for ~1 s.
			overlay_color = game_disp_cell ? DISP_BG_SEL_COLOR : TEXT_COLOR;
		if(glyph_pixel) begin
			if(game_disp_cell && selected_pixel)
				overlay_color = DISP_TEXT_SEL_COLOR;   // inverted focus cue
			else
				overlay_color = glyph_inactive ? INACTIVE_TEXT_COLOR : TEXT_COLOR;
		end
	end
	rgb_out = panel_pixel ? blend_color(rgb_in, overlay_color, transparency) : rgb_in;
end

endmodule