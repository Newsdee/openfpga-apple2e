// a2o_text_cache.v - Pocket-local (.a2o Milestone D, format v2).
// Walks the published profile's current page out of the loader byte port into
// registers the canonical overlay renderer can read combinationally: the page
// name and, per command, the literal key + label. Refetches on page/profile
// change; only drives byte_addr while the loader byte port is idle (byte_busy
// low). byte_addr is a register and the loader BRAM read adds one cycle, so
// each byte takes an address cycle (A) then a latch cycle (Q).
//
// Format v2 command record: key_len(1..8) + K key bytes + label_len(1..16) +
// label. Commands carry one or two keys (the loader rejects key_len 3..8); the
// walk below honours a general K so a future multi-key change cannot silently
// misalign the labels. cmd_key2_b is 0 for single-key commands.
// See docs/a2o_v2_plan.md and tools/A2O_README.md.
module a2o_text_cache (
	input  wire        clk,
	input  wire        reset,
	input  wire        profile_valid,
	input  wire        byte_busy,      // loader validator owns the byte port
	input  wire        pub_toggle,     // loader publish strobe (toggle)
	input  wire [2:0]  page_idx,       // page to cache (game controller focus)
	input  wire [9:0]  pg_start,       // page record offset (loader, pg_idx)
	// loader's REGISTERED descriptor index (1 cycle behind pg_idx). The
	// descriptors settle one cycle after a page change, so the walk must not
	// start until the loader is reporting THIS page's start address.
	input  wire [2:0]  pg_idx_r,
	input  wire [7:0]  byte_q,         // loader byte read (1-cycle latency)
	output reg  [8:0]  byte_addr,
	output reg         cache_valid,
	output reg  [4:0]  name_len,
	output reg  [127:0] name_b,        // 16 name bytes, byte i at [8i +: 8]
	output reg  [3:0]  cmd_count,      // commands on the page, 1..9
	output reg  [71:0]  cmd_key_b,     // 9 x 8-bit keys, cmd c at [8c +: 8]
	output reg  [71:0]  cmd_key2_b,   // 2nd keys; 0 when the cmd has one key
	output reg  [44:0]  cmd_len_b,     // 9 x 5-bit label lengths, [5c +: 5]
	output reg  [1151:0] cmd_lbl_b     // 9 cmds x 16 label bytes, [128c + 8j +: 8]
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
reg [8:0] base = 9'd0;
reg [4:0] nlen = 5'd0;
reg [4:0] ni = 5'd0;
reg [3:0] cc = 4'd0;
reg [3:0] ci = 4'd0;
reg [3:0] klen = 4'd0;
reg [3:0] ki = 4'd0;
reg [4:0] llen = 5'd0;
reg [4:0] lj = 5'd0;
reg [8:0] coff = 9'd0;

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
		byte_addr <= 9'd0;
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
					base <= pg_start[8:0];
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
					base <= pg_start[8:0];
					byte_addr <= pg_start[8:0];
					state <= S_NLEN_A;
				end
			end
			// name length
			S_NLEN_A: state <= S_NLEN_Q;
			S_NLEN_Q: begin
				nlen <= (byte_q > 8'd16) ? 5'd16 : byte_q[4:0];
				name_len <= (byte_q > 8'd16) ? 5'd16 : byte_q[4:0];
				ni <= 5'd0;
				byte_addr <= base + 9'd1;
				state <= S_NAME_A;
			end
			// name bytes
			S_NAME_A: state <= S_NAME_Q;
			S_NAME_Q: begin
				if (ni < nlen) name_b[8*ni[4:0] +: 8] <= byte_q;
				if (ni + 5'd1 >= nlen) begin
					byte_addr <= base + 9'd1 + {4'd0, nlen};
					state <= S_CNT_A;
				end else begin
					ni <= ni + 5'd1;
					byte_addr <= base + 9'd2 + {4'd0, ni};
					state <= S_NAME_A;
				end
			end
			// command count
			S_CNT_A: state <= S_CNT_Q;
			S_CNT_Q: begin
				cc <= (byte_q > 8'd9) ? 4'd9 : byte_q[3:0];
				cmd_count <= (byte_q > 8'd9) ? 4'd9 : byte_q[3:0];
				coff <= base + 9'd2 + {4'd0, nlen};
				ci <= 4'd0;
				byte_addr <= base + 9'd2 + {4'd0, nlen};
				state <= (byte_q == 8'd0) ? S_DONE : S_KEYLEN_A;
			end
			// command key length (v2): 1 or 2 key bytes
			S_KEYLEN_A: state <= S_KEYLEN_Q;
			S_KEYLEN_Q: begin
				klen <= (byte_q > 8'd8) ? 4'd8 : byte_q[3:0];
				ki <= 4'd0;
				cmd_key2_b[8*ci +: 8] <= 8'd0;   // clear per command (klen may be 1)
				byte_addr <= coff + 9'd1;   // first key byte
				state <= S_KEY_A;
			end
			// command key bytes (first = key1, second = key2)
			S_KEY_A: state <= S_KEY_Q;
			S_KEY_Q: begin
				if (ki == 4'd0) cmd_key_b[8*ci +: 8] <= byte_q[6:0];
				else if (ki == 4'd1) cmd_key2_b[8*ci +: 8] <= byte_q[6:0];
				if (ki + 4'd1 >= klen) begin
					byte_addr <= coff + 9'd1 + {5'd0, klen};   // label_len byte
					state <= S_LLEN_A;
				end else begin
					ki <= ki + 4'd1;
					byte_addr <= coff + 9'd2 + {5'd0, ki};
					state <= S_KEY_A;
				end
			end
			// label length
			S_LLEN_A: state <= S_LLEN_Q;
			S_LLEN_Q: begin
				llen <= (byte_q > 8'd16) ? 5'd16 : byte_q[4:0];
				cmd_len_b[5*ci +: 5] <= (byte_q > 8'd16) ? 5'd16 : byte_q[4:0];
				lj <= 5'd0;
				byte_addr <= coff + 9'd2 + {5'd0, klen};   // first label byte
				state <= S_LBL_A;
			end
			// label bytes
			S_LBL_A: state <= S_LBL_Q;
			S_LBL_Q: begin
				if (lj < llen) cmd_lbl_b[128*ci + 8*lj +: 8] <= byte_q;
				if (lj + 5'd1 >= llen) begin
					coff <= coff + 9'd2 + {5'd0, klen} + {4'd0, llen};
					if (ci + 4'd1 >= cc) begin
						state <= S_DONE;
					end else begin
						ci <= ci + 4'd1;
						byte_addr <= coff + 9'd2 + {5'd0, klen} + {4'd0, llen};
						state <= S_KEYLEN_A;
					end
				end else begin
					lj <= lj + 5'd1;
					byte_addr <= coff + 9'd3 + {5'd0, klen} + {4'd0, lj};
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
