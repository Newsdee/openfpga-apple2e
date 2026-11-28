// a2o_text_cache.v - Pocket-local (.a2o Milestone D).
// Walks the published profile's current page out of the loader byte port into
// registers the canonical overlay renderer can read combinationally: the page
// name and, per command, the literal key + label. Refetches on page/profile
// change; only drives byte_addr while the loader byte port is idle (byte_busy
// low). byte_addr is a register and the loader BRAM read adds one cycle, so
// each byte takes an address cycle (A) then a latch cycle (Q).
// See docs/PLAN_A2O_COMMAND_OVERLAY_2026-11-27.md and tools/A2O_README.md.
module a2o_text_cache (
	input  wire        clk,
	input  wire        reset,
	input  wire        profile_valid,
	input  wire        byte_busy,      // loader validator owns the byte port
	input  wire        pub_toggle,     // loader publish strobe (toggle)
	input  wire [2:0]  page_idx,       // page to cache (game controller focus)
	input  wire [9:0]  pg_start,       // page record offset (loader, pg_idx)
	input  wire [7:0]  byte_q,         // loader byte read (1-cycle latency)
	output reg  [8:0]  byte_addr,
	output reg         cache_valid,
	output reg  [4:0]  name_len,
	output reg  [127:0] name_b,        // 16 name bytes, byte i at [8i +: 8]
	output reg  [2:0]  cmd_count,
	output reg  [47:0]  cmd_key_b,     // 6 x 8-bit keys, cmd c at [8c +: 8]
	output reg  [29:0]  cmd_len_b,     // 6 x 5-bit label lengths, [5c +: 5]
	output reg  [767:0] cmd_lbl_b      // 6 cmds x 16 label bytes, [128c + 8j +: 8]
);
// Packed (not unpacked-array) ports: Quartus 17's Verilog parser rejects
// unpacked array module ports (Error 10773). Verilator accepts both.

localparam [3:0] S_IDLE  = 4'd0,
                 S_WAIT  = 4'd1,
                 S_NLEN_A = 4'd2, S_NLEN_Q = 4'd3,
                 S_NAME_A = 4'd4, S_NAME_Q = 4'd5,
                 S_CNT_A  = 4'd6, S_CNT_Q  = 4'd7,
                 S_KEY_A  = 4'd8, S_KEY_Q  = 4'd9,
                 S_LLEN_A = 4'd10, S_LLEN_Q = 4'd11,
                 S_LBL_A  = 4'd12, S_LBL_Q  = 4'd13,
                 S_DONE   = 4'd14;

reg [3:0] state = S_IDLE;
reg [2:0] cached_page = 3'd0;
reg [8:0] base = 9'd0;
reg [4:0] nlen = 5'd0;
reg [4:0] ni = 5'd0;
reg [2:0] cc = 3'd0;
reg [2:0] ci = 3'd0;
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
		cmd_count <= 3'd0;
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
					ni <= 5'd0; ci <= 3'd0; lj <= 5'd0;
					state <= S_WAIT;
				end
			end
			S_WAIT: begin
				if (!byte_busy) begin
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
				cc <= (byte_q > 8'd6) ? 3'd6 : byte_q[2:0];
				cmd_count <= (byte_q > 8'd6) ? 3'd6 : byte_q[2:0];
				coff <= base + 9'd2 + {4'd0, nlen};
				ci <= 3'd0;
				byte_addr <= base + 9'd2 + {4'd0, nlen};
				state <= (byte_q == 8'd0) ? S_DONE : S_KEY_A;
			end
			// command key
			S_KEY_A: state <= S_KEY_Q;
			S_KEY_Q: begin
				cmd_key_b[8*ci +: 8] <= byte_q[6:0];
				byte_addr <= coff + 9'd1;
				state <= S_LLEN_A;
			end
			// label length
			S_LLEN_A: state <= S_LLEN_Q;
			S_LLEN_Q: begin
				llen <= (byte_q > 8'd16) ? 5'd16 : byte_q[4:0];
				cmd_len_b[5*ci +: 5] <= (byte_q > 8'd16) ? 5'd16 : byte_q[4:0];
				lj <= 5'd0;
				byte_addr <= coff + 9'd2;
				state <= S_LBL_A;
			end
			// label bytes
			S_LBL_A: state <= S_LBL_Q;
			S_LBL_Q: begin
				if (lj < llen) cmd_lbl_b[128*ci + 8*lj +: 8] <= byte_q;
				if (lj + 5'd1 >= llen) begin
					coff <= coff + 9'd2 + {4'd0, llen};
					if (ci + 3'd1 >= cc) begin
						state <= S_DONE;
					end else begin
						ci <= ci + 3'd1;
						byte_addr <= coff + 9'd2 + {4'd0, llen};
						state <= S_KEY_A;
					end
				end else begin
					lj <= lj + 5'd1;
					byte_addr <= coff + 9'd3 + {4'd0, lj};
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