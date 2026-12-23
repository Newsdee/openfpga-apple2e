// a2o_game_ctrl.v - Pocket-local .a2o game-page focus graph + key dispatch.
//
// Owns navigation and confirm for the command-overlay Game page while the
// canonical virtual_keyboard_controller owns focus/mode and stays the single
// virtual_event owner (this module only requests dispatch via a2o_press /
// a2o_release). See docs/a2o_v2_plan.md and machine/osk/NOTICE.md.
//
// Layout (format v2/v3, M5 2026-12-20): a 4 x 3 grid of command cells 0..11
// (row-major), a top band 12=Prev / 13=Back / 14=Next (center-right of the
// page-name row) and 15=CMD (right-column chrome; its Confirm exits to the
// keyboard like Back). Only present entries (cell < np) are
// reachable. The dispatched key comes from the SAME current-page text cache
// that supplies the visible label (cmd_key_b), so the highlighted label and
// the delivered key can never disagree after paging or replacing a profile.
// A v3 display-only cell (cmd_klen_b == 0) is focusable and reachable, but
// Confirm does nothing there: no key, no release, no command, no repeat and
// no panel change (the dispatch branch is gated on klen != 0).
// Key counts 3..8 (v3, M4a) dispatch through the PACED sequencer (M4c): one
// ordered press/release pair per key, each key proven delivered by the
// guest's real read strobe (kbd_key_ready/kbd_key_code/kbd_reads) before the
// next goes down; a phase timeout (~250 ms) aborts the suffix, releases the
// held key and pulses game_abort (no retry, no faked ack). Navigation and
// Confirm are ignored during a paced sequence; the v2 one/two-key timings
// (pending flag, SEQ_K1/GAP/K2) are unchanged.
// A confirm dispatches only while the cache is valid for the selected page
// and the current published profile; a confirm during a refill is neither
// queued nor replayed. A on Prev/Next changes the profile page (unavailable
// on a one-page profile) and never sends keys; A on Back (or CMD) returns to the
// main keyboard. The last page is remembered within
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
	input  wire [3:0]  cmd_count,      // commands on the current page (1..12)
	input  wire [95:0] cmd_key_b,      // 12 x 8-bit keys, cmd c at [8c +: 8]
	input  wire [95:0] cmd_key2_b,     // 2nd keys; 0 when the cmd has one key
	input  wire [47:0]  cmd_klen_b,     // 12 x 4-bit key counts (v3 M3): 0 = display-only cell
	input  wire [767:0] cmd_keyseq_b,   // 12 x 8 keys (M4b): full sequences for paced dispatch
	// keyboard handshake (M4c, machine domain): key_ready/key_code are the
	// keyboard's K[7]/K[6:0] (the latched virtual key + its pending flag),
	// reads is the machine read strobe that clears key_ready. The paced
	// dispatcher proves delivery with these - a fixed delay or a random
	// reads pulse proves nothing.
	input  wire        kbd_key_ready,
	input  wire [6:0]  kbd_key_code,
	input  wire        kbd_reads,
	// dispatch requests to the canonical controller (single event owner)
	output reg  [6:0]  a2o_key,
	output reg         a2o_press,
	output reg         a2o_release,
	// One-shot pulse (M4c): a paced sequence timed out and was aborted -
	// the overlay blinks the focused cell border ~1 s (M4d).
	output reg         game_abort,
	// focus for the renderer + mode-cycle decision
	output reg  [2:0]  page_idx,
	output reg  [3:0]  gcell,
	output reg         on_cmd,
	// High while a dispatch is in flight (single-key hold or two-key
	// sequence): the controller ignores the SELECT quick switch then.
	output wire        seq_busy
);

localparam [3:0] CELL_PREV = 4'd12;   // top band (M5: moved out of the footer)
localparam [3:0] CELL_BACK = 4'd13;
localparam [3:0] CELL_NEXT = 4'd14;
localparam [3:0] CELL_CMD  = 4'd15;   // right-column chrome: A exits to keyboard

// Sequential two-key dispatch (2026-12-01): a confirm on a two-key command
// sends key1, an imperceptible gap, then key2 held briefly. The guest sees
// two clean press/release pairs; A is free during the gap and the key2
// hold. Timings at the 14.318 MHz machine clock: gap ~20 ms, hold ~10 ms.
localparam [2:0] SEQ_NONE = 3'd0;
localparam [2:0] SEQ_K1   = 3'd1;   // key1 down, awaiting confirm release
localparam [2:0] SEQ_GAP  = 3'd2;   // gap countdown
localparam [2:0] SEQ_K2   = 3'd3;   // key2 down, auto-release countdown
localparam [19:0] SEQ_GAP_CYCLES  = 20'd286360;  // 20 ms
localparam [19:0] SEQ_HOLD_CYCLES = 20'd143180;  // 10 ms

// Paced multi-key dispatch (M4c, klen 3..8): per key - P_KD (press
// accepted: key_ready with the matching code) -> P_CLR (the guest's read
// strobe consumed the pending key) -> release -> P_GAP (MIN_GAP, the v2
// two-key precedent) -> next key. Each phase is bounded by SEQ_TO_CYCLES
// (~250 ms at 14.318 MHz); a timeout stops the suffix, releases the held
// key and pulses game_abort.
localparam [2:0]  SEQ_P_KD  = 3'd4;
localparam [2:0]  SEQ_P_CLR = 3'd5;
localparam [2:0]  SEQ_P_GAP = 3'd6;
localparam [21:0] SEQ_TO_CYCLES = 22'd3579500;   // ~250 ms per phase

reg [3:0] np = 4'd0;          // commands on the current page (1..12, from cache)
reg       multipage = 1'b0;
reg       pending = 1'b0;     // a dispatched press awaits its release
reg [2:0] saved_page = 3'd0;  // last game page within the current profile
reg       have_profile = 1'b0;
reg [2:0] seq = SEQ_NONE;       // two-key dispatch state
reg [19:0] gap_cnt = 20'd0;
reg [19:0] rel_cnt = 20'd0;
reg [6:0]  k2_q = 7'd0;         // latched key2 of the in-flight sequence
reg [63:0] pseq = 64'd0;        // latched key sequence of the paced command
reg [3:0]  plen = 4'd0;         // keys in pseq (3..8)
reg [3:0]  pki = 4'd0;          // index of the key currently in flight
reg        clr_seen = 1'b0;     // P_CLR: a read strobe consumed the key
reg [21:0] to_cnt = 22'd0;      // phase timeout counter (P_KD / P_CLR)
wire       paced = (seq == SEQ_P_KD) || (seq == SEQ_P_CLR) || (seq == SEQ_P_GAP);

// Paced-dispatch next key (M4c): variable shift keeps the read in range (a
// shift >= the width yields 0, and the value is consumed only while the next
// index is live). The byte select is split off so no double part-select
// reaches the synthesizer (same Quartus 17 rule as cmd_key_sel above).
wire [3:0]  pki_n1 = pki + 4'd1;
wire [63:0] pseq_next = pseq >> (8 * pki_n1);

assign seq_busy = pending || (seq != SEQ_NONE);

// Forward-page guard, 4-bit: the old 3-bit test (saved_page + 1) <
// page_count[2:0] was always false at page_count == 8 (the format max),
// so a full 8-page profile could not page forward at all.
wire can_page_fwd = (page_count > 4'd1) &&
                    ({1'b0, saved_page} + 4'd1 < page_count);

// Present-cell navigation (combinational, default = hold). 4 x 3 grid,
// row-major; only present cells (cell < np) are reachable.
reg [3:0] ncell;
wire [3:0] gcell_row = gcell / 4'd3;
wire [3:0] gcell_col = gcell % 4'd3;
// Dispatch byte, split so no double part-select reaches the
// synthesizer (Quartus 17 rejects "array[.. +: 8][6:0]; range must
// be the final index" - Verilator accepts it, so sim gates pass).
wire [7:0] cmd_key_sel = cmd_key_b[8*((gcell < 4'd12) ? gcell : 4'd0) +: 8];
wire [7:0] cmd_key2_sel = cmd_key2_b[8*((gcell < 4'd12) ? gcell : 4'd0) +: 8];
wire [3:0] cmd_klen_sel = cmd_klen_b[4*((gcell < 4'd12) ? gcell : 4'd0) +: 4];
always @* begin
	ncell = gcell;
	if (gcell < 4'd12) begin
		// command grid (cells 0..11), gated on cache validity so a refill
		// cannot move focus into a stale grid.
		if (cache_valid) begin
			if (nav_right) begin
				if (gcell_col < 4'd2)
					ncell = (gcell + 4'd1 < np) ? gcell + 4'd1 :
					         (multipage ? CELL_PREV : CELL_BACK);
				else if (multipage && gcell < np && can_page_fwd)
					// EAST at the right edge pages forward; land on the left
					// edge of the NEW page (same row) so continued EAST keeps
					// walking right across it. (On the last page this branch
					// is skipped and the old row-wrap below applies.)
					ncell = gcell - gcell_col;
				else
					ncell = (gcell + 4'd3 < np) ? gcell + 4'd3 :
					         (multipage ? CELL_PREV : CELL_BACK);
			end else if (nav_left) begin
				if (gcell_col > 4'd0) ncell = gcell - 4'd1;
				else if (multipage && gcell < np && saved_page != 3'd0)
					// WEST at the left edge pages back; land on the right edge
					// of the NEW page (same row) so continued WEST keeps walking.
					// (On the first page this branch is skipped and the old
					// row-walk below applies.)
					ncell = gcell - gcell_col + 4'd2;
				else if (gcell_row > 4'd0)
					ncell = (gcell - 4'd3 < np) ? gcell - 4'd3 : CELL_BACK;
				else ncell = CELL_BACK;
			end else if (nav_down) begin
				// rows 0..2 (or wrap from a shorter row) -> top band by column:
				// col0 -> PREV, col1 -> BACK, col2 -> NEXT. Row 3 (last) holds:
				// the band moved above the grid, not below it.
				if (gcell_row < 4'd3)
					ncell = (gcell + 4'd3 < np) ? gcell + 4'd3 :
					         (gcell_col == 4'd0) ? CELL_PREV :
					         (gcell_col == 4'd2) ? CELL_NEXT : CELL_BACK;
			end else if (nav_up) begin
				if (gcell_row > 4'd0) ncell = gcell - 4'd3;
				// row 0 up -> top band by column (col1 = BACK quick exit)
				else ncell = (gcell_col == 4'd0) ? CELL_PREV :
				             (gcell_col == 4'd2) ? CELL_NEXT : CELL_BACK;
			end
		end
	end else if (gcell <= CELL_NEXT) begin
		// top band: Prev(12) / Back(13) / Next(14), left to right (M5 moved
		// them out of the footer). A (confirm) activates them (clocked block
		// below); left/right walk the band and on into CMD.
		if (nav_left) begin
			if (gcell == CELL_NEXT) ncell = CELL_BACK;
			else if (gcell == CELL_BACK) ncell = CELL_PREV;
			// else hold on PREV
		end else if (nav_right) begin
			if (gcell == CELL_PREV) ncell = CELL_BACK;
			else if (gcell == CELL_BACK) ncell = CELL_NEXT;
			else if (gcell == CELL_NEXT) ncell = CELL_CMD;  // owner 2026-12-20
		end else if (nav_down && cache_valid && np > 4'd0) begin
			// down from the band -> row 0 by column, clamped to the last
			// present cell (short pages land on np-1).
			ncell = ((gcell - CELL_PREV) >= np) ? (np - 4'd1) : (gcell - CELL_PREV);
		end
		// up on the band holds (nothing above the top row); nav_down holds
		// while the cache refetches
	end else begin
		// CMD(15): right-column chrome. LEFT walks back to NEXT; Confirm
		// exits to the keyboard via on_cmd (clocked block below). Up, down
		// and right hold.
		if (nav_left) ncell = CELL_NEXT;
	end
	// M4c: navigation is ignored during a paced sequence (the v2 SEQ_GAP/
	// SEQ_K2 states keep their legacy nav behavior; Confirm is already
	// gated on seq == SEQ_NONE, and the clocked edge-paging guards above
	// carry the matching !paced terms).
	if (paced) ncell = gcell;
end

// The cache refetches on page change / profile replacement (cache_valid low);
// register the command count only when the cache is valid for this page.
always @(posedge clk) begin
	a2o_press <= 1'b0;
	a2o_release <= 1'b0;
	game_abort <= 1'b0;
	if (reset) begin
		gcell <= 4'd0;
		page_idx <= 3'd0;
		on_cmd <= 1'b0;
		np <= 4'd0;
		multipage <= 1'b0;
		pending <= 1'b0;
		seq <= SEQ_NONE;
		saved_page <= 3'd0;
		have_profile <= 1'b0;
		a2o_key <= 7'd0;
		pseq <= 64'd0;
		plen <= 4'd0;
		pki <= 4'd0;
		clr_seen <= 1'b0;
		to_cnt <= 22'd0;
	end else begin
		if (cache_valid) np <= cmd_count;

		// Profile replacement / eject: reset to page one, drop any pending
		// key, cancel an in-flight sequence (release the key that is
		// actually down: key1 in SEQ_K1, key2 in SEQ_K2, the held paced key
		// in SEQ_P_KD/SEQ_P_CLR, none in SEQ_GAP/SEQ_P_GAP). Cancellation is
		// silent - game_abort marks a TIMEOUT, not a cancel.
		if (!profile_valid) begin
			have_profile <= 1'b0;
			saved_page <= 3'd0;
			if (pending || seq == SEQ_K1 || seq == SEQ_K2 ||
			    seq == SEQ_P_KD || seq == SEQ_P_CLR) a2o_release <= 1'b1;
			pending <= 1'b0;
			seq <= SEQ_NONE;
		end else if (!have_profile) begin
			have_profile <= 1'b1;
			saved_page <= 3'd0;
		end
		if (saved_page >= page_count && page_count != 4'd0)
			saved_page <= 3'd0;

		// Cache invalid (refetch: profile replacement or page change) while a
		// key is held or a sequence is running: the held key is stale -
		// release it, do not leave it stuck and do not replay it after the
		// refill.
		if (!cache_valid && (pending || seq != SEQ_NONE)) begin
			if (pending || seq == SEQ_K1 || seq == SEQ_K2 ||
			    seq == SEQ_P_KD || seq == SEQ_P_CLR) a2o_release <= 1'b1;
			pending <= 1'b0;
			seq <= SEQ_NONE;
		end

		multipage <= (page_count > 4'd1);
		page_idx <= saved_page;
		on_cmd <= (gcell == CELL_BACK) || (gcell == CELL_CMD);

		if (game_active) begin
			// A page change can land focus past a shorter page's command
			// count (12-cmd page -> 3-cmd page): re-seat on the last present
			// cell instead of highlighting an empty one.
			if (cache_valid && gcell < 4'd12 && gcell >= cmd_count)
				gcell <= cmd_count - 4'd1;
			else
				gcell <= ncell;
			// EAST/WEST at the grid edges page (owner request 2026-11-30);
			// top-band Prev/Next are A-activated (confirm branch below).
			// Paced dispatch (M4c) ignores navigation entirely: the !paced
			// guards keep the edge-paging from moving the page mid-sequence.
			if (multipage && cache_valid && gcell < 4'd12 && gcell < np && !paced &&
			    nav_left && gcell_col == 4'd0 && saved_page != 3'd0)
				saved_page <= saved_page - 3'd1;
			if (can_page_fwd && cache_valid && gcell < 4'd12 && gcell < np && !paced &&
			    nav_right && gcell_col == 4'd2)
				saved_page <= saved_page + 3'd1;

			// Dispatch only while the cache is valid for this page + profile;
			// a confirm during a refill is neither queued nor replayed. A
			// confirm also waits for a running two-key sequence to finish.
			if (confirm_pressed && seq == SEQ_NONE && !pending &&
			    profile_valid && cache_valid) begin
				if (gcell == CELL_BACK || gcell == CELL_CMD) begin
					on_cmd <= 1'b1;          // Back/CMD -> main keyboard (no key)
				end else if (gcell == CELL_PREV && multipage &&
					 saved_page != 3'd0) begin
					saved_page <= saved_page - 3'd1;   // A pages back, stays
				end else if (gcell == CELL_NEXT && can_page_fwd) begin
					saved_page <= saved_page + 3'd1;   // A pages forward, stays
				end else if (gcell < 4'd12 && gcell < np && cmd_klen_sel != 4'd0) begin
					// key from the SAME cache that supplies the visible label;
					// a two-key command (klen == 2; v3 M3: klen classifies -
					// v2 K=2 always carries key2 != 0, and v3 allows a legal
					// NUL as key2 inside a two-key command) runs the SEQ_*
					// sequence instead of the single pending flag. klen 3..8
					// (v3, M4a) run the PACED sequencer (M4c): latch the full
					// sequence, press key 0 now, prove each key's delivery
					// before the next. A display-only cell (K=0) never
					// reaches this branch: Confirm falls through - no key, no
					// release, no panel change.
					a2o_key <= cmd_key_sel[6:0];
					a2o_press <= 1'b1;
					if (cmd_klen_sel == 4'd2) begin
						k2_q <= cmd_key2_sel[6:0];
						seq <= SEQ_K1;
					end else if (cmd_klen_sel >= 4'd3) begin
						pseq <= cmd_keyseq_b[64*gcell +: 64];   // gcell < 12 here
						plen <= cmd_klen_sel;
						pki <= 4'd0;
						clr_seen <= 1'b0;
						to_cnt <= SEQ_TO_CYCLES;
						seq <= SEQ_P_KD;
					end else begin
						pending <= 1'b1;
					end
				end
			end
			if (confirm_released) begin
				if (pending) begin
					a2o_release <= 1'b1;
					pending <= 1'b0;
				end else if (seq == SEQ_K1) begin
					// key1 released: imperceptible gap, then key2
					a2o_release <= 1'b1;
					seq <= SEQ_GAP;
					gap_cnt <= SEQ_GAP_CYCLES;
				end
				// SEQ_K2 auto-releases on its own; a confirm release during
				// the key2 hold is deliberately ignored (no double release).
			end
			if (seq == SEQ_GAP) begin
				if (gap_cnt == 20'd0) begin
					a2o_key <= k2_q;
					a2o_press <= 1'b1;
					rel_cnt <= SEQ_HOLD_CYCLES;
					seq <= SEQ_K2;
				end else
					gap_cnt <= gap_cnt - 20'd1;
			end else if (seq == SEQ_K2) begin
				if (rel_cnt == 20'd0) begin
					a2o_release <= 1'b1;
					seq <= SEQ_NONE;
				end else
					rel_cnt <= rel_cnt - 20'd1;
			end else if (seq == SEQ_P_KD) begin
				// press accepted: the keyboard latched OUR code (key_ready
				// with a matching code). Ready without the match is not
				// acceptance (another source could own the flag).
				if (kbd_key_ready && (kbd_key_code == a2o_key)) begin
					if (kbd_reads) begin
						// Collision: the guest's read strobe landed on the
						// very edge that accepted the press - the pending key
						// is already consumed (the strobe clears key_ready on
						// this edge). Skip P_CLR; release and gap as usual.
						// Without this branch P_CLR would enter with
						// key_ready already low and never see its proof.
						a2o_release <= 1'b1;
						gap_cnt <= SEQ_GAP_CYCLES;
						seq <= SEQ_P_GAP;
					end else begin
						clr_seen <= 1'b0;
						to_cnt <= SEQ_TO_CYCLES;
						seq <= SEQ_P_CLR;
					end
				end else if (to_cnt == 22'd0) begin
					// timeout: the press never reached the guest keyboard.
					// Stop the suffix, release the held key, signal abort.
					a2o_release <= 1'b1;
					game_abort <= 1'b1;
					seq <= SEQ_NONE;
				end else
					to_cnt <= to_cnt - 22'd1;
			end else if (seq == SEQ_P_CLR) begin
				// delivery proof: the guest's read strobe consumed the
				// pending key (ready was high when reads fired; the strobe
				// clears it on the same edge).
				if (kbd_reads && kbd_key_ready) clr_seen <= 1'b1;
				if (clr_seen && !kbd_key_ready) begin
					// delivered: release the key, then the v2-precedent gap
					a2o_release <= 1'b1;
					gap_cnt <= SEQ_GAP_CYCLES;
					seq <= SEQ_P_GAP;
				end else if (to_cnt == 22'd0) begin
					a2o_release <= 1'b1;
					game_abort <= 1'b1;
					seq <= SEQ_NONE;
				end else
					to_cnt <= to_cnt - 22'd1;
			end else if (seq == SEQ_P_GAP) begin
				if (gap_cnt == 20'd0) begin
					if (pki_n1 >= plen) begin
						seq <= SEQ_NONE;   // last key released: sequence done
					end else begin
						pki <= pki_n1;
						a2o_key <= pseq_next[6:0];
						a2o_press <= 1'b1;
						clr_seen <= 1'b0;
						to_cnt <= SEQ_TO_CYCLES;
						seq <= SEQ_P_KD;
					end
				end else
					gap_cnt <= gap_cnt - 20'd1;
			end
		end else begin
			// Leaving game mode: release any held key, cancel a running
			// sequence, re-enter at BACK.
			if (pending || seq == SEQ_K1 || seq == SEQ_K2 ||
			    seq == SEQ_P_KD || seq == SEQ_P_CLR)
				a2o_release <= 1'b1;
			pending <= 1'b0;
			seq <= SEQ_NONE;
			gcell <= CELL_BACK;
			on_cmd <= 1'b1;
		end
	end
end

endmodule
