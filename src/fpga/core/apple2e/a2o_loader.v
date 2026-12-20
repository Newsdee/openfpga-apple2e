//
// a2o_loader.v - .a2o command-overlay slot: bridge capture + validator
//
// Slot id 4 (data.json): direct load, <=2048 bytes, bridge window
// 0x01F20000..0x01F207FF (write-only; no read-back arm needed). The host
// DMAs 32-bit BIG-ENDIAN words: file byte i arrives in word[i/4] at
// data[31-8*(i%4) : 24-8*(i%4)] (same convention as the .a2k capture).
//
// Capture (clk_74a): two ping-pong banks of 512x32. A write at window
// offset 0 starts a new transfer into the bank NOT being validated and
// resets the word counter; completion = polled slot_size nonzero AND
// words written >= ceil(min(size,2048)/4). A nonzero polled size alone is
// NOT proof of completion (same-size replacements keep the size constant)
// - the offset-0 write anchors each transfer. Eject (size 0) invalidates.
// A slot above the 2048-byte capacity freezes req_over with the request
// and is rejected (RJ_SIZE) at service time - never truncated, never
// wrapped into the banks.
//
// Validation (clk_m): a bounded FSM walks the frozen bank byte-exactly
// per format v2/v3 (tools/A2O_README.md): header "A2",<ver>,pages(1..8);
// per page name_len(1..16)+name+count(1..12); per command key_len(K)+
// K key bytes+label_len(1..16)+label. Printable 0x20..0x7E; keys also
// accept the 32 control codes 0x00-0x1F (an IIe Ctrl+<key> produces exactly
// these bytes, e.g. Ctrl+C = 0x03; the key path is a raw 7-bit passthrough
// to the K bus). Commands carry ONE or TWO keys (two-key sequences are
// executed sequentially by a2o_game_ctrl: key1, ~20 ms gap, key2):
// v2: key_len 0 or >8 malformed, 3..8 UNSUPPORTED; NUL legal as the FIRST
// key only (key2 == 0 is the "no second key" marker, rejected positionally);
// 512-byte packed limit (RJ_SIZE). v3 (M3): K=0 is the explicit
// display-only marker (no key bytes; a2o_game_ctrl dispatches nothing),
// NUL is legal at ANY key position (K counts), the 2048-byte capacity
// applies (req_over), and K=3..8 stay UNSUPPORTED until M4.
// Every read is bounds-checked against the
// frozen length BEFORE indexing; the walk must end exactly at the file
// length. Descriptors land in a shadow
// cache and are copied to the live cache in one cycle only after full
// validation (atomic publish together with the bank flip). Any failure
// keeps the previous profile; reject_reason is diagnostic.
//
// Guest reset (reset_m) clears only FSM progress - a mounted profile
// survives reboot. Eject/invalid replacement is handled above.
//
`default_nettype none

module a2o_loader (
    // bridge capture, clk_74a domain
    input  wire        clk_74a,
    input  wire        bridge_wr,
    input  wire [31:0] bridge_addr,
    input  wire [31:0] bridge_wr_data,
    input  wire [31:0] slot_size,      // datatable-polled size of slot id 4
    // consumer side, machine clock domain
    input  wire        clk_m,
    input  wire        reset_m,
    output wire        profile_valid,
    output reg         pub_toggle = 1'b0,   // flips on each successful publish
    output wire [3:0]  page_count,     // 1..8 when valid
    output wire [2:0]  reject_reason,  // 0 none; see localparams below
    // page descriptor read (synchronous, 1-cycle latency)
    input  wire [2:0]  pg_idx,
    output reg  [10:0] pg_start,      // byte offset of the page record
    output reg  [11:0] pg_len,        // page record length in bytes
    output reg  [3:0]  pg_count,       // commands on the page, 1..12
    // Registered copy of pg_idx: the descriptor outputs above reflect
    // pg_idx_r, i.e. they settle ONE machine cycle after pg_idx changes.
    // A consumer that switched pages must gate its refetch on
    // pg_idx_r == <its own page index> (a2o_text_cache's S_WAIT does),
    // otherwise it can latch the PREVIOUS page's start address.
    output reg [2:0]  pg_idx_r,
    // command descriptor read (synchronous, 1-cycle latency)
    input  wire [6:0]  cmd_idx,        // 0..95 global command index
    output reg  [6:0]  cmd_key,
    output reg  [6:0]  cmd_key2,       // 2nd key; 0 when key_len == 1
    output reg  [11:0] cmd_off,       // byte offset of the label
    output reg  [4:0]  cmd_len,        // label length 1..16
    // published-file byte read for the renderer (synchronous, 1-cycle)
    input  wire [10:0] byte_addr,
    output wire [7:0]  byte_q,
    // high while the validator owns the byte-read port; the renderer/text
    // cache must only drive byte_addr when this is low
    output wire        byte_busy
);

// reject reasons (diagnosable without a debug console)
localparam [2:0] RJ_NONE        = 3'd0;
localparam [2:0] RJ_MAGIC       = 3'd1;   // bad magic / version / page count
localparam [2:0] RJ_BOUNDS      = 3'd2;   // length/count/key_len out of range
localparam [2:0] RJ_PRINT       = 3'd3;   // non-printable name/label or illegal key
localparam [2:0] RJ_TRUNC       = 3'd4;   // truncated record
localparam [2:0] RJ_JUNK        = 3'd5;   // trailing bytes after the last page
localparam [2:0] RJ_SIZE        = 3'd6;   // slot > 2048 B capacity, or v2 file > 512 B (format limit)
localparam [2:0] RJ_UNSUPPORTED = 3'd7;   // v2 key_len 3..8 (v3 accepts: M4 paced dispatch)

// ------------------------------------------------------------------
// Capture (clk_74a)
// ------------------------------------------------------------------
wire        win_wr   = bridge_wr && (bridge_addr[31:11] == 21'h03E40);
wire        wr_first = win_wr && (bridge_addr[10:2] == 9'd0);
wire [8:0]  wr_word  = bridge_addr[10:2];

reg         cap_bank = 1'b0;      // bank the current transfer writes into
reg  [9:0]  wr_cnt   = 10'd0;     // words written since the offset-0 write
reg         cap_run  = 1'b0;      // a transfer is in progress
reg         req_tgl  = 1'b0;      // validation request toggle (to clk_m)
reg  [11:0] req_len  = 12'd0;     // frozen length of the requested file
reg         req_bank = 1'b0;      // frozen bank of the requested file
reg         req_over = 1'b0;      // frozen: slot_size exceeded 2048 B capacity

wire [11:0] size_clamped = (slot_size > 32'd2048) ? 12'd2048 : slot_size[11:0];
wire [9:0]  size_words   = size_clamped[11:2] + {8'd0, |size_clamped[1:0]};
wire        cap_done     = cap_run && (slot_size != 32'd0) &&
                           (wr_cnt >= size_words);   // no capacity gate: oversize completes on the clamped count and is rejected at service (the old <=512 gate made RJ_SIZE unreachable)

// val_busy_m: validation in flight (ack toggle differs from request toggle)
wire        val_busy_m;
// prot_bank_m: the bank holding the published profile or the file being
// validated. A new transfer must always target the OTHER bank - busy alone
// is not enough, because after publish the published bank still needs
// protection while idle.
reg         prot_bank_m = 1'b0;
reg         prot_s1 = 1'b0, prot_s2 = 1'b0;
always @(posedge clk_74a) begin
    prot_s1 <= prot_bank_m;
    prot_s2 <= prot_s1;
end

always @(posedge clk_74a) begin
    if (wr_first) begin
        cap_bank <= ~prot_s2;       // never overwrite published/validating bank
        wr_cnt   <= 10'd1;
        cap_run  <= 1'b1;
    end else if (win_wr && cap_run) begin
        wr_cnt <= wr_cnt + 10'd1;
    end
    if (cap_done) begin
        req_len  <= size_clamped;
        req_bank <= cap_bank;
        req_over <= (slot_size > 32'd2048);
        req_tgl  <= ~req_tgl;
        cap_run  <= 1'b0;
    end
end

// bank write ports: the offset-0 write already targets the NEW bank
// (cap_bank updates one cycle later, so mux it combinationally here)
wire        cap_target = wr_first ? ~prot_s2 : cap_bank;
wire wr_b0 = win_wr && (cap_target == 1'b0);
wire wr_b1 = win_wr && (cap_target == 1'b1);

// ------------------------------------------------------------------
// Request CDC (74a -> machine): toggle + frozen payload, ack back.
// Level-compare (req_s2 != ack_tgl) so a request issued while the
// machine is in reset is still serviced after reset releases.
// ------------------------------------------------------------------
reg req_s1 = 1'b0, req_s2 = 1'b0;
always @(posedge clk_m) begin
    req_s1 <= req_tgl;
    req_s2 <= req_s1;
end

reg ack_tgl = 1'b0;
reg ack_s1 = 1'b0, ack_s2 = 1'b0;
always @(posedge clk_74a) begin
    ack_s1 <= ack_tgl;
    ack_s2 <= ack_s1;
end
assign val_busy_m = (ack_s2 != req_tgl);

// slot_size CDC (74a poller -> machine): 2FF + settle hold, same pattern
// as the .a2k stable gate. A torn multi-bit sample must never look like
// an eject (size 0) or a wrong length.
reg [31:0] sz_s1 = 32'd0, sz_s2 = 32'd0, sz_s3 = 32'd0;
reg [31:0] size_m = 32'd0;
always @(posedge clk_m) begin
    sz_s1 <= slot_size;
    sz_s2 <= sz_s1;
    sz_s3 <= sz_s2;
    if (sz_s2 == sz_s3) size_m <= sz_s2;
end

// ------------------------------------------------------------------
// File storage: 2 banks x 512 x 32. Port A = 74a capture writes,
// port B = machine reads (validator walk OR renderer byte read, one
// shared address expression - RAM-inference rule).
// ------------------------------------------------------------------
reg  [8:0]  val_word = 9'd0;
reg  [1:0]  val_lane = 2'd0;
wire        val_active;
wire [8:0]  rd_word = val_active ? val_word : byte_addr[10:2];
wire [1:0]  rd_lane = val_active ? val_lane : byte_addr[1:0];
// renderer lane registered to align with the registered BRAM word (b0_q/b1_q);
// the validator keeps the combinational val_lane path
reg  [1:0]  byte_lane_q = 2'd0;
always @(posedge clk_m) byte_lane_q <= byte_addr[1:0];
wire [1:0]  pub_lane = val_active ? val_lane : byte_lane_q;

wire [31:0] b0_q, b1_q;
bram_block_dp #(.DATA(32), .ADDR(9)) u_bank0 (
    .a_clk (clk_74a), .a_wr (wr_b0), .a_addr (wr_word), .a_din (bridge_wr_data), .a_dout (),
    .b_clk (clk_m),   .b_wr (1'b0),  .b_addr (rd_word), .b_din (32'd0),          .b_dout (b0_q)
);
bram_block_dp #(.DATA(32), .ADDR(9)) u_bank1 (
    .a_clk (clk_74a), .a_wr (wr_b1), .a_addr (wr_word), .a_din (bridge_wr_data), .a_dout (),
    .b_clk (clk_m),   .b_wr (1'b0),  .b_addr (rd_word), .b_din (32'd0),          .b_dout (b1_q)
);

// published-bank byte extract for the renderer (file byte order is
// [31:24],[23:16],[15:8],[7:0])
reg        pub_bank = 1'b0;
wire [31:0] pub_q = pub_bank ? b1_q : b0_q;
reg  [7:0]  pub_byte;
always @(*) begin
    case (pub_lane)
        2'd0: pub_byte = pub_q[31:24];
        2'd1: pub_byte = pub_q[23:16];
        2'd2: pub_byte = pub_q[15:8];
        default: pub_byte = pub_q[7:0];
    endcase
end
assign byte_q = pub_byte;
assign byte_busy = val_active;

// validator-bank byte extract (same lanes, bank being walked)
reg         v_bank = 1'b0;
wire [31:0] val_q = v_bank ? b1_q : b0_q;
reg  [7:0]  val_byte;
always @(*) begin
    case (val_lane)
        2'd0: val_byte = val_q[31:24];
        2'd1: val_byte = val_q[23:16];
        2'd2: val_byte = val_q[15:8];
        default: val_byte = val_q[7:0];
    endcase
end

// ------------------------------------------------------------------
// Validator FSM (clk_m). One byte per two cycles (registered RAM read):
// v_wait=1 presents the address, v_wait=0 consumes val_byte.
// ------------------------------------------------------------------
localparam [3:0] V_IDLE       = 4'd0,
                 V_HDR        = 4'd1,
                 V_PG_NLEN    = 4'd2,
                 V_PG_NAME    = 4'd3,
                 V_PG_CNT     = 4'd4,
                 V_CMD_KEYLEN = 4'd5,
                 V_CMD_KEY    = 4'd6,
                 V_CMD_LEN    = 4'd7,
                 V_CMD_LBL    = 4'd8,
                 V_NEXT       = 4'd9,
                 V_PUB        = 4'd10,
                 V_REJ        = 4'd11;

reg [3:0]  vstate = V_IDLE;
assign val_active = (vstate != V_IDLE);
reg [11:0] cursor = 12'd0;        // byte cursor, 0..2048
reg [11:0] v_len = 12'd0;
reg [3:0]  v_pages = 4'd0;
reg [2:0]  v_pi = 3'd0;
reg [3:0]  v_ci = 4'd0;
reg [4:0]  v_rem = 5'd0;
reg [10:0] v_rec_start = 11'd0;
reg [11:0] v_cmd_off = 12'd0;     // cursor+1: length domain (can transiently
                                  // hit 2048 on a truncated file); the
                                  // descriptor chain stays 12-bit so there
                                  // is no truncation point
reg [6:0]  v_key = 7'd0;
reg [6:0]  v_key2 = 7'd0;
reg [3:0]  v_klen = 4'd1;
reg [3:0]  v_ki = 4'd0;
reg        v_v3 = 1'b0;          // version byte of the file being walked
reg [2:0]  v_reason = RJ_NONE;
reg [6:0]  v_cmd_total = 7'd0;
reg        v_req = 1'b0;          // toggle value of the request being serviced
reg        v_wait = 1'b0;

// published state
reg        pub_valid = 1'b0;
reg [3:0]  pub_pages = 4'd0;
reg [2:0]  pub_reason = RJ_NONE;
assign profile_valid = pub_valid;
assign page_count    = pub_pages;
assign reject_reason = pub_reason;

// shadow descriptors (validator writes) and live cache (consumer reads);
// the one-cycle copy at V_PUB is the atomic publish.
reg [10:0] sh_start [0:7];
reg [11:0] sh_len   [0:7];
reg [3:0]  sh_count [0:7];
reg [6:0]  sh_key [0:95];
reg [6:0]  sh_key2 [0:95];
reg [11:0] sh_off [0:95];
reg [4:0]  sh_llen [0:95];
reg [10:0] pt_start [0:7];
reg [11:0] pt_len   [0:7];
reg [3:0]  pt_count [0:7];
reg [6:0]  ct_key [0:95];
reg [6:0]  ct_key2 [0:95];
reg [11:0] ct_off [0:95];
reg [4:0]  ct_len [0:95];

integer pi_i, ci_i;
always @(posedge clk_m) begin
    pg_idx_r <= pg_idx;
    pg_start <= pt_start[pg_idx];
    pg_len   <= pt_len[pg_idx];
    pg_count <= pt_count[pg_idx];
    cmd_key  <= ct_key[cmd_idx];
    cmd_key2 <= ct_key2[cmd_idx];
    cmd_off  <= ct_off[cmd_idx];
    cmd_len  <= ct_len[cmd_idx];
end

wire byte_ok = (val_byte >= 8'h20) && (val_byte <= 8'h7E);
// 2026-12-02: keys also accept the 32 control codes 0x00-0x1F - an IIe
// Ctrl+<key> produces exactly these bytes (Ctrl+C = 0x03) and the key
// path is a raw 7-bit passthrough (a2o_game_ctrl -> virtual_code -> K
// bus), so they reach the CPU as genuine Ctrl codes. 0x00 (NUL) is legal
// as the FIRST key only: key2 == 0 is the "no second key" marker and is
// rejected positionally in V_CMD_KEY.
wire key_ok  = (val_byte <= 8'h1F) || byte_ok;
wire have_byte = (cursor < v_len);   // bounds BEFORE every byte consumption

// advance the byte cursor by one (word/lane walk)
task automatic step_byte;
    begin
        cursor   <= cursor + 12'd1;
        val_lane <= val_lane + 2'd1;
        if (val_lane == 2'd3) val_word <= val_word + 9'd1;
        v_wait   <= 1'b1;
    end
endtask

task automatic v_reject(input [2:0] reason);
    begin
        v_reason <= reason;
        vstate   <= V_REJ;
    end
endtask

always @(posedge clk_m) begin
    if (reset_m) begin
        // guest reboot: drop FSM progress only; the published profile and
        // the ack toggle survive so no stale request is re-serviced.
        vstate <= V_IDLE;
        v_wait <= 1'b0;
    end else begin
        case (vstate)
        V_IDLE: begin
            // req_s2 == req_s1: the request toggle (and its frozen payload)
            // has been stable for two machine cycles before sampling.
            if ((req_s2 != ack_tgl) && (req_s2 == req_s1)) begin
                if (req_over) begin
                    // oversize slot (>2048 B): reject without walking. The
                    // previous profile stays published and protection never
                    // moved off it (prot_bank_m only changes when a walk
                    // starts or finishes).
                    pub_reason <= RJ_SIZE;
                    ack_tgl    <= req_s2;
                end else if (req_len == 12'd0) begin
                    // size dropped to 0 between completion and service: eject
                    pub_valid  <= 1'b0;
                    pub_pages  <= 4'd0;
                    pub_reason <= RJ_NONE;
                    ack_tgl    <= req_s2;
                end else begin
                    v_len    <= req_len;
                    v_bank   <= req_bank;
                    prot_bank_m <= req_bank;
                    v_req    <= req_s2;
                    v_cmd_total <= 7'd0;
                    cursor   <= 12'd0;
                    val_word <= 9'd0;
                    val_lane <= 2'd0;
                    v_wait   <= 1'b1;
                    v_reason <= RJ_NONE;
                    v_v3     <= 1'b0;
                    vstate   <= V_HDR;
                end
            end
        end
        V_HDR: begin
            if (v_wait) v_wait <= 1'b0;
            else if (!have_byte) v_reject(RJ_TRUNC);
            else begin
                case (cursor[1:0])
                2'd0: if (val_byte != 8'h41) v_reject(RJ_MAGIC); else step_byte;
                2'd1: if (val_byte != 8'h32) v_reject(RJ_MAGIC); else step_byte;
                2'd2: if ((val_byte != 8'h02) && (val_byte != 8'h03)) v_reject(RJ_MAGIC);
                    // version-conditional size rules: v2 keeps its 512 B
                    // packed limit; v3 uses the 2048 B capacity (req_over
                    // already rejected >2048 at service time, and a legal
                    // K<=2 v3 structure reaches 1588 B at 9 cmds/page; M5
                    // 12-cmd pages can pass 2048 (gated first); trailing bytes are RJ_JUNK).
                    else if ((val_byte == 8'h02) && (v_len > 12'd512)) v_reject(RJ_SIZE);
                    else begin
                        v_v3 <= (val_byte == 8'h03);
                        step_byte;
                    end
                default: begin
                    if ((val_byte < 8'd1) || (val_byte > 8'd8)) v_reject(RJ_MAGIC);
                    else begin
                        v_pages <= val_byte[3:0];
                        v_pi    <= 3'd0;
                        step_byte;
                        vstate  <= V_PG_NLEN;
                    end
                end
                endcase
            end
        end
        V_PG_NLEN: begin
            if (v_wait) v_wait <= 1'b0;
            else if (!have_byte) v_reject(RJ_TRUNC);
            else if ((val_byte < 8'd1) || (val_byte > 8'd16)) v_reject(RJ_BOUNDS);
            else begin
                v_rec_start <= cursor[10:0];   // page start < 2048: exact slice
                v_rem       <= val_byte[4:0];
                step_byte;
                vstate      <= V_PG_NAME;
            end
        end
        V_PG_NAME: begin
            if (v_wait) v_wait <= 1'b0;
            else if (!have_byte) v_reject(RJ_TRUNC);
            else if (!byte_ok) v_reject(RJ_PRINT);
            else begin
                step_byte;
                v_rem <= v_rem - 5'd1;
                if (v_rem == 5'd1) vstate <= V_PG_CNT;
            end
        end
        V_PG_CNT: begin
            if (v_wait) v_wait <= 1'b0;
            else if (!have_byte) v_reject(RJ_TRUNC);
            else if ((val_byte < 8'd1) || (val_byte > 8'd12)) v_reject(RJ_BOUNDS);
            else begin
                sh_start[v_pi] <= v_rec_start;
                sh_count[v_pi] <= val_byte[3:0];
                v_ci           <= 4'd0;
                step_byte;
                vstate         <= V_CMD_KEYLEN;
            end
        end
        V_CMD_KEYLEN: begin
            // key_len byte: 1 or 2 keys per command (two-key commands are
            // executed sequentially by a2o_game_ctrl). v2: 0 or >8 malformed,
            // 3..8 UNSUPPORTED. v3 (M3): 0 is the explicit display-only
            // marker (no key bytes follow; the walk jumps straight to the
            // label length and the descriptor keys stay zero - nothing is
            // ever dispatched from a K=0 cell); 3..8 are accepted in v3
            // (M4: paced literal sequences, dispatch in a2o_game_ctrl);
            // v2 keeps 3..8 UNSUPPORTED; >8 malformed.
            if (v_wait) v_wait <= 1'b0;
            else if (!have_byte) v_reject(RJ_TRUNC);
            else if (((val_byte == 8'd0) && !v_v3) || (val_byte > 8'd8)) v_reject(RJ_BOUNDS);
            else if (!v_v3 && (val_byte > 8'd2)) v_reject(RJ_UNSUPPORTED);
            else begin
                v_klen  <= val_byte[3:0];
                v_ki    <= 4'd0;
                v_key   <= 7'd0;          // K=0: deterministic zero descriptor
                v_key2  <= 7'd0;
                step_byte;
                vstate  <= (val_byte == 8'd0) ? V_CMD_LEN : V_CMD_KEY;
            end
        end
        V_CMD_KEY: begin
            if (v_wait) v_wait <= 1'b0;
            else if (!have_byte) v_reject(RJ_TRUNC);
            else if (!key_ok) v_reject(RJ_PRINT);
            else if (!v_v3 && (v_ki == 4'd1) && (val_byte == 8'h00)) v_reject(RJ_PRINT); // v2: NUL = "no second key" marker (v3: K counts, NUL legal anywhere)
            else begin
                // consume all K key bytes; the descriptor keeps only the
                // first two (the cache stores the full literal from its own
                // byte-port walk)
                if (v_ki == 4'd0) v_key  <= val_byte[6:0];
                else if (v_ki == 4'd1) v_key2 <= val_byte[6:0];
                step_byte;
                if (v_ki + 4'd1 == v_klen)
                    vstate <= V_CMD_LEN;     // all K key bytes consumed
                else
                    v_ki <= v_ki + 4'd1;
            end
        end
        V_CMD_LEN: begin
            if (v_wait) v_wait <= 1'b0;
            else if (!have_byte) v_reject(RJ_TRUNC);
            else if ((val_byte < 8'd1) || (val_byte > 8'd16)) v_reject(RJ_BOUNDS);
            else begin
                v_cmd_off <= cursor + 12'd1;
                v_rem     <= val_byte[4:0];
                sh_key[v_cmd_total] <= v_key;
                sh_key2[v_cmd_total] <= v_key2;
                sh_llen[v_cmd_total] <= val_byte[4:0];
                step_byte;
                vstate <= V_CMD_LBL;
            end
        end
        V_CMD_LBL: begin
            if (v_wait) v_wait <= 1'b0;
            else if (!have_byte) v_reject(RJ_TRUNC);
            else if (!byte_ok) v_reject(RJ_PRINT);
            else begin
                step_byte;
                v_rem <= v_rem - 5'd1;
                if (v_rem == 5'd1) begin
                    sh_off[v_cmd_total] <= v_cmd_off;
                    v_cmd_total <= v_cmd_total + 7'd1;
                    vstate <= V_NEXT;
                end
            end
        end
        V_NEXT: begin
            if (v_ci + 4'd1 < sh_count[v_pi]) begin
                v_ci   <= v_ci + 4'd1;
                v_wait <= 1'b1;
                vstate <= V_CMD_KEYLEN;
            end else begin
                sh_len[v_pi] <= cursor - v_rec_start;
                if ({1'b0, v_pi} + 4'd1 < v_pages) begin
                    v_pi   <= v_pi + 3'd1;
                    v_wait <= 1'b1;
                    vstate <= V_PG_NLEN;
                end else begin
                    vstate <= V_PUB;
                end
            end
        end
        V_PUB: begin
            if (cursor != v_len) begin
                v_reject(RJ_JUNK);
            end else begin
                // atomic publish: bank flip + descriptor copy in one cycle
                pub_bank   <= v_bank;
                pub_pages  <= v_pages;
                pub_valid  <= 1'b1;
                pub_toggle <= ~pub_toggle;
                pub_reason <= RJ_NONE;
                for (pi_i = 0; pi_i < 8; pi_i = pi_i + 1) begin
                    pt_start[pi_i] <= sh_start[pi_i];
                    pt_len[pi_i]   <= sh_len[pi_i];
                    pt_count[pi_i] <= sh_count[pi_i];
                end
                for (ci_i = 0; ci_i < 96; ci_i = ci_i + 1) begin
                    ct_key[ci_i]  <= sh_key[ci_i];
                    ct_key2[ci_i] <= sh_key2[ci_i];
                    ct_off[ci_i]  <= sh_off[ci_i];
                    ct_len[ci_i]  <= sh_llen[ci_i];
                end
                ack_tgl <= v_req;
                vstate  <= V_IDLE;
            end
        end
        V_REJ: begin
            // keep any previously published profile; record the reason.
            // Protection returns to the published bank (the rejected bank
            // is free again); with no profile published either bank is free.
            pub_reason <= v_reason;
            if (pub_valid) prot_bank_m <= pub_bank;
            ack_tgl    <= v_req;
            vstate     <= V_IDLE;
        end
        default: vstate <= V_IDLE;
        endcase

        // eject: host cleared the slot size -> disable commands immediately
        if (size_m == 32'd0) begin
            pub_valid  <= 1'b0;
            pub_pages  <= 4'd0;
            pub_reason <= RJ_NONE;
        end
    end
end

endmodule

`default_nettype wire