// a2o_text_cache.v - Pocket-local (.a2o Milestone D, format v2/v3).
// Walks the published profile's current page out of the loader byte port into
// registers the canonical overlay renderer can read combinationally: the page
// name and, per command, the literal key + label. Refetches on page/profile
// change; only drives byte_addr while the loader byte port is idle (byte_busy
// low). byte_addr is a register and the loader BRAM read adds one cycle, so
// each byte takes an address cycle (A) then a latch cycle (Q).
//
// Format v2/v3 command record: key_len(K) + K key bytes + label_len(1..16) +
// label. Commands carry one or two keys (the loader rejects key_len 3..8
// until M4); v3 K=0 marks a display-only cell (no key bytes - the walk jumps
// to the label length and zeroes the descriptor keys). The walk honours a
// general K so a future multi-key change cannot silently misalign the
// labels. cmd_key2_b is 0 for single-key commands; cmd_klen_b carries the
// per-cell key count (0 = display-only, 1 = badge, >=2 = no badge).
// See docs/a2o_v2_plan.md and tools/A2O_README.md.
//
// Storage (2026-12-01): the per-page data lives in indexed byte arrays that
// are repacked to the packed output ports by static wiring. Writing through a
// variable part-select (`vec[var_base +: w] <= x`) synthesizes as a wide
// write-steering mux tree (the 9x16 label cache alone cost ~1k ALUTs as a
// 144:1 x 8b mux); `mem[index] <= x` is a plain indexed write (register
// bank / MLAB, no mux). Only the walked bytes are written, exactly as
// before: label tail bytes beyond the lengths stay stale and consumers gate
// on the *_len outputs.
module a2o_text_cache (
	input  wire        clk,
	input  wire        reset,
	input  wire        profile_valid,
	input  wire        byte_busy,      // loader validator owns the byte port
	input  wire        pub_toggle,     // loader publish strobe (toggle)
	input  wire [2:0]  page_idx,       // page to cache (game controller focus)
	input  wire [10:0] pg_start,      // page record offset (loader, pg_idx)
	// loader's REGISTERED descriptor index (1 cycle behind pg_idx). The
	// descriptors settle one cycle after a page change, so the walk must not
	// start until the loader is reporting THIS page's start address.
	input  wire [2:0]  pg_idx_r,
	input  wire [7:0]  byte_q,         // loader byte read (1-cycle latency)
	output reg  [10:0] byte_addr,
	output reg         cache_valid,
	output reg  [4:0]  name_len,
	output wire [127:0] name_b,        // 16 name bytes, byte i at [8i +: 8]
	output reg  [3:0]  cmd_count,      // commands on the page, 1..9
	output wire [71:0]  cmd_key_b,     // 9 x 8-bit keys, cmd c at [8c +: 8]
	output wire [71:0]  cmd_key2_b,   // 2nd keys; 0 when the cmd has one key
	output wire [35:0]  cmd_klen_b,   // 9 x 4-bit key counts (v3 M3): cell c at [4c +: 4]
	output wire [44:0]  cmd_len_b,     // 9 x 5-bit label lengths, [5c +: 5]
	output wire [1151:0] cmd_lbl_b     // 9 cmds x 16 label bytes, [128c + 8j +: 8]
);
// Packed (not unpacked-array) ports: Quartus 17's Verilog parser rejects
// unpacked array module ports (Error 10773). Verilator accepts both.

localparam [4:0] S_IDLE     = 5'd0,
                 S_WAIT     = 5'd1,
                 S_NLEN_A   = 5'd2, S_NLEN_Q   = 5'd3,
                 S_NAME_A   = 5'd4, S_NAME_Q   = 5'd5,
                 S_CNT_A    = 5'd6, S_CNT_Q    = 5'd7,
                 S_KEYLEN_A = 5'd8, S_KEYLEN_Q = 5'd9,
                 S_KEY_A    = 5'd10, S_KEY_Q   = 5'd11,
                 S_LLEN_A   = 5'd12, S_LLEN_Q  = 5'd13,
                 S_LBL_A    = 5'd14, S_LBL_Q   = 5'd15,
                 S_DONE     = 5'd16;

reg [4:0] state = S_IDLE;
reg [2:0] cached_page = 3'd0;
reg [10:0] base = 11'd0;
reg [4:0] nlen = 5'd0;
reg [4:0] ni = 5'd0;
reg [3:0] cc = 4'd0;
reg [3:0] ci = 4'd0;
reg [3:0] klen = 4'd0;
reg [3:0] ki = 4'd0;
reg [4:0] llen = 5'd0;
reg [4:0] lj = 5'd0;
reg [10:0] coff = 11'd0;   // live addresses are guarded < 2048; the
                           // post-last-command advance may wrap to 0 but
                           // is never read before re-init

// Per-page data storage: indexed byte arrays. Plain indexed writes synthesize
// as a register bank / MLAB - no write-steering mux trees (a variable
// part-select into the equivalent packed vectors cost ~1k ALUTs of muxes,
// map 2026-12-01). Repacked to the packed output ports below by static
// wiring only.
reg [7:0] name_mem [0:15];   // name byte i
reg [7:0] key_mem  [0:8];   // cmd c: key1 (index = ci, 0..8)
reg [7:0] key2_mem [0:8];   // cmd c: key2 (0 when the cmd has one key)
reg [3:0] klen_mem [0:8];   // cmd c: key count (v3 M3: 0 = display-only)
reg [4:0] len_mem  [0:8];   // cmd c: label length
reg [7:0] lbl_mem  [0:143]; // cmd c, label byte j; index = 16c + j = {ci, lj}

// Static repack: each output bit is driven by one fixed array element -
// pure routing, no muxes. (Packed ports: Quartus 17 rejects unpacked-array
// module ports, Error 10773.)
generate
genvar rc, rj;
for (rc = 0; rc < 9; rc = rc + 1) begin : g_cmd   // block name required by Quartus 17 (Error 10644)
	assign cmd_key_b [8*rc +: 8]   = key_mem[rc];
	assign cmd_key2_b[8*rc +: 8]   = key2_mem[rc];
	assign cmd_klen_b[4*rc +: 4]   = klen_mem[rc];
	assign cmd_len_b [5*rc +: 5]   = len_mem[rc];
	for (rj = 0; rj < 16; rj = rj + 1) begin : g_lbl
		assign cmd_lbl_b[128*rc + 8*rj +: 8] = lbl_mem[rc*16 + rj];
	end
end
endgenerate

generate
genvar rn;
for (rn = 0; rn < 16; rn = rn + 1) begin : g_name
	assign name_b[8*rn +: 8] = name_mem[rn];
end
endgenerate

// publish-edge detect: a replacement keeps profile_valid high and may keep
// the same page index, so the toggle is the only reliable "refetch" signal
reg [2:0] pt_sync = 3'd0;
always @(posedge clk) pt_sync <= {pt_sync[1:0], pub_toggle};
wire pub_edge = pt_sync[2] ^ pt_sync[1];

always @(posedge clk) begin
	if (reset) begin
		state <= S_IDLE;
		cache_valid <= 1'b0;
		cached_page <= 3'd0;
		name_len <= 5'd0;
		cmd_count <= 4'd0;
		byte_addr <= 11'd0;
	end else if (!profile_valid) begin
		cache_valid <= 1'b0;
		state <= S_IDLE;
	end else if (pub_edge) begin
		cache_valid <= 1'b0;
		state <= S_IDLE;
	end else begin
		case (state)
			S_IDLE: begin
				if (!byte_busy && (page_idx != cached_page || !cache_valid)) begin
					base <= pg_start;
					cached_page <= page_idx;
					cache_valid <= 1'b0;
					ni <= 5'd0; ci <= 4'd0; lj <= 5'd0;
					state <= S_WAIT;
				end
			end
			S_WAIT: begin
				// pg_idx_r == page_idx: the loader's registered descriptor index
				// has caught up, so pg_start is THIS page's start (the S_IDLE
				// trigger can fire one cycle before the loader settles).
				if (!byte_busy && (pg_idx_r == page_idx)) begin
					base <= pg_start;
					byte_addr <= pg_start;
					state <= S_NLEN_A;
				end
			end
			// name length
			S_NLEN_A: state <= S_NLEN_Q;
			S_NLEN_Q: begin
				nlen <= (byte_q > 8'd16) ? 5'd16 : byte_q[4:0];
				name_len <= (byte_q > 8'd16) ? 5'd16 : byte_q[4:0];
				ni <= 5'd0;
				byte_addr <= base + 11'd1;
				state <= S_NAME_A;
			end
			// name bytes
			S_NAME_A: state <= S_NAME_Q;
			S_NAME_Q: begin
				if (ni < nlen) name_mem[ni[3:0]] <= byte_q;
				if (ni + 5'd1 >= nlen) begin
					byte_addr <= base + 11'd1 + {6'd0, nlen};
					state <= S_CNT_A;
				end else begin
					ni <= ni + 5'd1;
					byte_addr <= base + 11'd2 + {6'd0, ni};
					state <= S_NAME_A;
				end
			end
			// command count
			S_CNT_A: state <= S_CNT_Q;
			S_CNT_Q: begin
				cc <= (byte_q > 8'd9) ? 4'd9 : byte_q[3:0];
				cmd_count <= (byte_q > 8'd9) ? 4'd9 : byte_q[3:0];
				coff <= base + 11'd2 + {6'd0, nlen};
				ci <= 4'd0;
				byte_addr <= base + 11'd2 + {6'd0, nlen};
				state <= (byte_q == 8'd0) ? S_DONE : S_KEYLEN_A;
			end
			// command key length: v2 1..2 key bytes; v3 K=0 = display-only
			// (no key bytes - jump to the label length; zero the keys so
			// nothing stale can dispatch)
			S_KEYLEN_A: state <= S_KEYLEN_Q;
			S_KEYLEN_Q: begin
				klen <= (byte_q > 8'd8) ? 4'd8 : byte_q[3:0];
				klen_mem[ci] <= (byte_q > 8'd8) ? 4'd8 : byte_q[3:0];
				ki <= 4'd0;
				key2_mem[ci] <= 8'd0;            // clear per command (klen may be 1)
				if (byte_q == 8'd0) key_mem[ci] <= 8'd0;   // display-only: no stale key
				byte_addr <= coff + 11'd1;   // first key byte (or label_len if K=0)
				state <= (byte_q == 8'd0) ? S_LLEN_A : S_KEY_A;
			end
			// command key bytes (first = key1, second = key2)
			S_KEY_A: state <= S_KEY_Q;
			S_KEY_Q: begin
				if (ki == 4'd0) key_mem[ci] <= byte_q[6:0];
				else if (ki == 4'd1) key2_mem[ci] <= byte_q[6:0];
				if (ki + 4'd1 >= klen) begin
					byte_addr <= coff + 11'd1 + {7'd0, klen};   // label_len byte
					state <= S_LLEN_A;
				end else begin
					ki <= ki + 4'd1;
					byte_addr <= coff + 11'd2 + {7'd0, ki};
					state <= S_KEY_A;
				end
			end
			// label length
			S_LLEN_A: state <= S_LLEN_Q;
			S_LLEN_Q: begin
				llen <= (byte_q > 8'd16) ? 5'd16 : byte_q[4:0];
				len_mem[ci] <= (byte_q > 8'd16) ? 5'd16 : byte_q[4:0];
				lj <= 5'd0;
				byte_addr <= coff + 11'd2 + {7'd0, klen};   // first label byte
				state <= S_LBL_A;
			end
			// label bytes
			S_LBL_A: state <= S_LBL_Q;
			S_LBL_Q: begin
				if (lj < llen) lbl_mem[{ci[3:0], lj[3:0]}] <= byte_q;
				if (lj + 5'd1 >= llen) begin
					coff <= coff + 11'd2 + {7'd0, klen} + {6'd0, llen};
					if (ci + 4'd1 >= cc) begin
						state <= S_DONE;
					end else begin
						ci <= ci + 4'd1;
						byte_addr <= coff + 11'd2 + {7'd0, klen} + {6'd0, llen};
						state <= S_KEYLEN_A;
					end
				end else begin
					lj <= lj + 5'd1;
					byte_addr <= coff + 11'd3 + {7'd0, klen} + {6'd0, lj};
					state <= S_LBL_A;
				end
			end
			S_DONE: begin
				cache_valid <= 1'b1;
				state <= S_IDLE;
			end
			default: state <= S_IDLE;
		endcase
	end
end

endmodule
