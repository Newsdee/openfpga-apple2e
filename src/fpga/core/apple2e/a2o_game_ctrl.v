// a2o_game_ctrl.v - Pocket-local .a2o game-page focus graph + key dispatch.
//
// Owns navigation and confirm for the command-overlay Game page while the
// canonical virtual_keyboard_controller owns focus/mode and stays the single
// virtual_event owner (this module only requests dispatch via a2o_press /
// a2o_release). See docs/a2o_v2_plan.md and machine/osk/NOTICE.md.
//
// Layout (format v2): a 3 x 3 grid of command cells 0..8 (row-major), then a
// footer 9=Prev / 10=Next / 11=CMD. Only present entries (cell < np) are
// reachable. The dispatched key comes from the SAME current-page text cache
// that supplies the visible label (cmd_key_b), so the highlighted label and
// the delivered key can never disagree after paging or replacing a profile.
// A confirm dispatches only while the cache is valid for the selected page
// and the current published profile; a confirm during a refill is neither
// queued nor replayed. Prev/Next change the profile page (unavailable on a
// one-page profile) and never send keys. The last page is remembered within
// a profile and reset to page one on replacement.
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
	// loader (machine domain)
	input  wire        profile_valid,
	input  wire [3:0]  page_count,
	// text cache (machine domain) - the same source as the visible label
	input  wire        cache_valid,
	input  wire [3:0]  cmd_count,      // commands on the current page (1..9)
	input  wire [71:0] cmd_key_b,      // 9 x 8-bit keys, cmd c at [8c +: 8]
	// dispatch requests to the canonical controller (single event owner)
	output reg  [6:0]  a2o_key,
	output reg         a2o_press,
	output reg         a2o_release,
	// focus for the renderer + mode-cycle decision
	output reg  [2:0]  page_idx,
	output reg  [3:0]  gcell,
	output reg         on_cmd
);

localparam [3:0] CELL_PREV = 4'd9;
localparam [3:0] CELL_NEXT = 4'd10;
localparam [3:0] CELL_CMD  = 4'd11;

reg [3:0] np = 4'd0;          // commands on the current page (1..9, from cache)
reg       multipage = 1'b0;
reg       pending = 1'b0;     // a dispatched press awaits its release
reg [2:0] saved_page = 3'd0;  // last game page within the current profile
reg       have_profile = 1'b0;

// Present-cell navigation (combinational, default = hold). 3 x 3 grid,
// row-major; only present cells (cell < np) are reachable.
reg [3:0] ncell;
wire [3:0] gcell_row = gcell / 4'd3;
wire [3:0] gcell_col = gcell % 4'd3;
// Dispatch byte, split so no double part-select reaches the
// synthesizer (Quartus 17 rejects "array[.. +: 8][6:0]; range must
// be the final index" - Verilator accepts it, so sim gates pass).
wire [7:0] cmd_key_sel = cmd_key_b[8*((gcell < 4'd9) ? gcell : 4'd0) +: 8];
always @* begin
	ncell = gcell;
	if (gcell < 4'd9) begin
		// command grid (cells 0..8), gated on cache validity so a refill
		// cannot move focus into a stale grid.
		if (cache_valid) begin
			if (nav_right) begin
				if (gcell_col < 4'd2)
					ncell = (gcell + 4'd1 < np) ? gcell + 4'd1 :
					         (multipage ? CELL_PREV : CELL_CMD);
				else if (multipage && gcell < np)
					ncell = gcell;   // EAST at the right edge pages forward
				else
					ncell = (gcell + 4'd3 < np) ? gcell + 4'd3 :
					         (multipage ? CELL_PREV : CELL_CMD);
			end else if (nav_left) begin
				if (gcell_col > 4'd0) ncell = gcell - 4'd1;
				else if (multipage && gcell < np)
					ncell = gcell;   // WEST at the left edge pages back
				else if (gcell_row > 4'd0)
					ncell = (gcell - 4'd3 < np) ? gcell - 4'd3 : CELL_CMD;
				else ncell = CELL_CMD;
			end else if (nav_down) begin
				if (gcell_row < 4'd2)
					ncell = (gcell + 4'd3 < np) ? gcell + 4'd3 :
					         (gcell_col ? (multipage ? CELL_NEXT : CELL_CMD)
					              : (multipage ? CELL_PREV : CELL_CMD));
				else
					ncell = gcell_col ? (multipage ? CELL_NEXT : CELL_CMD)
					           : (multipage ? CELL_PREV : CELL_CMD);
			end else if (nav_up) begin
				if (gcell_row > 4'd0) ncell = gcell - 4'd3;
				else ncell = CELL_CMD;
			end
		end
	end else begin
		// footer: Prev(9) / Next(10) / CMD(11). Prev/Next stay focused while
		// paging; CMD is the mode-cycle key.
		if (nav_left) begin
			if (gcell == CELL_PREV) ncell = CELL_PREV;      // page back, stay
			else if (gcell == CELL_NEXT) ncell = CELL_PREV;
			else ncell = CELL_NEXT;                         // CMD left -> Next
		end else if (nav_right) begin
			if (gcell == CELL_NEXT) ncell = CELL_NEXT;      // page forward, stay
			else if (gcell == CELL_PREV) ncell = CELL_NEXT;
			else ncell = CELL_PREV;                         // CMD right -> Prev
		end else if (nav_up && cache_valid) begin
			// CMD (top-right) -> first cell; Prev/Next (bottom) -> last present
			// cell of the grid (np is 1..9, so np-1 is 0..8).
			if (gcell == CELL_CMD) ncell = 4'd0;
			else if (np > 4'd0) ncell = np - 4'd1;
		end
		// nav_down on the footer holds
	end
end

// The cache refetches on page change / profile replacement (cache_valid low);
// register the command count only when the cache is valid for this page.
always @(posedge clk) begin
	a2o_press <= 1'b0;
	a2o_release <= 1'b0;
	if (reset) begin
		gcell <= 4'd0;
		page_idx <= 3'd0;
		on_cmd <= 1'b0;
		np <= 4'd0;
		multipage <= 1'b0;
		pending <= 1'b0;
		saved_page <= 3'd0;
		have_profile <= 1'b0;
		a2o_key <= 7'd0;
	end else begin
		if (cache_valid) np <= cmd_count;

		// Profile replacement / eject: reset to page one, drop any pending key.
		if (!profile_valid) begin
			have_profile <= 1'b0;
			saved_page <= 3'd0;
			if (pending) begin
				a2o_release <= 1'b1;
				pending <= 1'b0;
			end
		end else if (!have_profile) begin
			have_profile <= 1'b1;
			saved_page <= 3'd0;
		end
		if (saved_page >= page_count && page_count != 4'd0)
			saved_page <= 3'd0;

		// Cache invalid (refetch: profile replacement or page change) while a
		// key is held: the held key is stale - release it, do not leave it
		// stuck and do not replay it after the refill.
		if (!cache_valid && pending) begin
			a2o_release <= 1'b1;
			pending <= 1'b0;
		end

		multipage <= (page_count > 4'd1);
		page_idx <= saved_page;
		on_cmd <= (gcell == CELL_CMD);

		if (game_active) begin
			// A page change can land focus past a shorter page's command
			// count (9-cmd page -> 3-cmd page): re-seat on the last present
			// cell instead of highlighting an empty one.
			if (cache_valid && gcell < 4'd9 && gcell >= cmd_count)
				gcell <= cmd_count - 4'd1;
			else
				gcell <= ncell;
			// Prev / Next page change (only when present).
			if (multipage && nav_left && gcell == CELL_PREV && saved_page != 3'd0)
				saved_page <= saved_page - 3'd1;
			if (multipage && nav_right && gcell == CELL_NEXT &&
			    (saved_page + 3'd1) < page_count[2:0])
				saved_page <= saved_page + 3'd1;
			// EAST/WEST at the grid edges page (owner request 2026-11-30);
			// footer Prev/Next paging above stays as a second path.
			if (multipage && cache_valid && gcell < 4'd9 && gcell < np &&
			    nav_left && gcell_col == 4'd0 && saved_page != 3'd0)
				saved_page <= saved_page - 3'd1;
			if (multipage && cache_valid && gcell < 4'd9 && gcell < np &&
			    nav_right && gcell_col == 4'd2 &&
			    (saved_page + 3'd1) < page_count[2:0])
				saved_page <= saved_page + 3'd1;

			// Dispatch only while the cache is valid for this page + profile;
			// a confirm during a refill is neither queued nor replayed.
			if (confirm_pressed && !pending && cache_valid) begin
				if (gcell == CELL_CMD) begin
					on_cmd <= 1'b1;          // request mode cycle (no key)
				end else if (gcell < 4'd9 && gcell < np) begin
					// key from the SAME cache that supplies the visible label
					a2o_key <= cmd_key_sel[6:0];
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
