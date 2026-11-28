// a2o_game_ctrl.v - Pocket-local .a2o game-page focus graph + key dispatch.
//
// Owns navigation and confirm for the command-overlay Game page while the
// canonical virtual_keyboard_controller owns focus/mode and stays the single
// virtual_event owner (this module only requests dispatch via a2o_press /
// a2o_release). See docs/PLAN_A2O_COMMAND_OVERLAY_2026-11-27.md (Milestone C)
// and machine/osk/NOTICE.md.
//
// Layout: 2 columns x 3 rows of commands (row-major, cells 0..5), then a
// bottom row Prev(6) / Next(7) / CMD(8). Only present entries are reachable.
// Prev/Next change the profile page (unavailable on a one-page profile).
// Confirm on CMD requests a mode cycle (on_cmd); confirm on a command
// dispatches exactly one literal key press + release. The last page is
// remembered within a profile and reset to page one on replacement.
module a2o_game_ctrl (
	input  wire        clk,
	input  wire        reset,
	// mode / debounced controls from the canonical controller
	input  wire        game_active,
	input  wire        nav_left,
	input  wire        nav_right,
	input  wire        nav_up,
	input  wire        nav_down,
	input  wire        confirm_pressed,
	input  wire        confirm_released,
	// loader descriptor read ports (machine domain, registered 1-cycle)
	input  wire        profile_valid,
	input  wire [3:0]  page_count,
	output reg  [2:0]  pg_idx,
	input  wire [2:0]  pg_count,
	output reg  [5:0]  cmd_idx,
	input  wire [6:0]  cmd_key,
	// dispatch requests to the canonical controller (single event owner)
	output reg  [6:0]  a2o_key,
	output reg         a2o_press,
	output reg         a2o_release,
	// focus for the renderer + mode-cycle decision
	output reg  [2:0]  page_idx,
	output reg  [3:0]  gcell,
	output reg         on_cmd
);

localparam [3:0] CELL_PREV = 4'd6;
localparam [3:0] CELL_NEXT = 4'd7;
localparam [3:0] CELL_CMD  = 4'd8;

reg [2:0] np = 3'd0;          // commands on the current page (1..6)
reg       multipage = 1'b0;
reg       pending = 1'b0;     // a dispatched press awaits its release
reg [2:0] saved_page = 3'd0;  // last game page within the current profile
reg       have_profile = 1'b0;

wire [2:0] row = gcell[3:1];   // gcell / 2
wire       col = gcell[0];

// Present-cell navigation (combinational, default = hold).
reg [3:0] ncell;
always @* begin
	ncell = gcell;
	if (gcell <= 4'd5) begin
		// command grid
		if (nav_right) begin
			if (!col && (gcell + 4'd1) < np) ncell = gcell + 4'd1;
			else if (col) ncell = (gcell + 4'd2) < np ? gcell + 4'd2 :
			                      (multipage ? CELL_PREV : CELL_CMD);
			else ncell = multipage ? CELL_PREV : CELL_CMD;
		end else if (nav_left) begin
			if (col) ncell = gcell - 4'd1;
			else if (row != 3'd0) ncell = gcell - 4'd2;
			else ncell = CELL_CMD;
		end else if (nav_down) begin
			if ((gcell + 4'd2) < np) ncell = gcell + 4'd2;
			else ncell = col ? (multipage ? CELL_NEXT : CELL_CMD)
			                 : (multipage ? CELL_PREV : CELL_CMD);
		end else if (nav_up) begin
			if (row != 3'd0) ncell = gcell - 4'd2;
			else ncell = CELL_CMD;
		end
	end else begin
		// bottom row: Prev / Next / CMD. Prev/Next stay focused while paging.
		if (nav_left) begin
			if (gcell == CELL_PREV) ncell = CELL_PREV;      // page back, stay
			else if (gcell == CELL_NEXT) ncell = CELL_PREV;
			else ncell = CELL_NEXT;                         // CMD left -> Next
		end else if (nav_right) begin
			if (gcell == CELL_NEXT) ncell = CELL_NEXT;      // page forward, stay
			else if (gcell == CELL_PREV) ncell = CELL_NEXT;
			else ncell = CELL_PREV;                         // CMD right -> Prev
		end else if (nav_up) begin
			if (gcell == CELL_CMD) ncell = 4'd0;
			else if (np == 3'd1) ncell = 4'd0;
			else if (col) ncell = (np[0] == 1'b0) ? np - 3'd1 : np - 3'd2; // last odd
			else ncell = (np[0] == 1'b1) ? np - 3'd1 : np - 3'd2;          // last even
		end
		// nav_down on the bottom row holds
	end
end

// Descriptor read indices (registered outputs drive the loader's 1-cycle
// read; cmd_key arrives one cycle later and is latched on confirm).
always @* begin
	pg_idx = saved_page;
	cmd_idx = ({1'b0, saved_page, 2'd0} + {2'b0, saved_page, 1'b0}) + {2'b0, gcell}; // page*6 + cell
end

always @(posedge clk) begin
	a2o_press <= 1'b0;
	a2o_release <= 1'b0;
	if (reset) begin
		gcell <= 4'd0;
		page_idx <= 3'd0;
		on_cmd <= 1'b0;
		np <= 3'd0;
		multipage <= 1'b0;
		pending <= 1'b0;
		saved_page <= 3'd0;
		have_profile <= 1'b0;
		a2o_key <= 7'd0;
	end else begin
		// Profile replacement / eject: reset to page one, drop any pending key.
		if (!profile_valid) begin
			have_profile <= 1'b0;
			saved_page <= 3'd0;
			pending <= 1'b0;
		end else if (!have_profile) begin
			have_profile <= 1'b1;
			saved_page <= 3'd0;
		end
		if (saved_page >= page_count && page_count != 4'd0)
			saved_page <= 3'd0;

		np <= pg_count;
		multipage <= (page_count > 4'd1);
		page_idx <= saved_page;
		on_cmd <= (gcell == CELL_CMD);

		if (game_active) begin
			gcell <= ncell;
			// Prev / Next page change (only when present).
			if (multipage && nav_left && gcell == CELL_PREV && saved_page != 3'd0)
				saved_page <= saved_page - 3'd1;
			if (multipage && nav_right && gcell == CELL_NEXT &&
			    (saved_page + 3'd1) < page_count[2:0])
				saved_page <= saved_page + 3'd1;

			if (confirm_pressed && !pending) begin
				if (gcell == CELL_CMD) begin
					on_cmd <= 1'b1;          // request mode cycle (no key)
				end else if (gcell <= 4'd5 && gcell < np) begin
					a2o_key <= cmd_key;      // literal profile byte, no modifiers
					a2o_press <= 1'b1;
					pending <= 1'b1;
				end
				// Prev/Next confirm: no dispatch
			end
			if (confirm_released && pending) begin
				a2o_release <= 1'b1;
				pending <= 1'b0;
			end
		end else begin
			// Leaving game mode: release any held key, re-enter at CMD.
			if (pending) begin
				a2o_release <= 1'b1;
				pending <= 1'b0;
			end
			gcell <= CELL_CMD;
			on_cmd <= 1'b1;
		end
	end
end

endmodule