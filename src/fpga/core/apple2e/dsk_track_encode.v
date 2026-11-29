//
// dsk_track_encode.v - DSK->WOZ import (PLAN_DSK_WOZ_IMPORT_2026-11-27 §2)
//
// Encodes ONE track of a 35-track/16-sector 6-and-2 GCR floppy image
// (50,688 valid bits = 6,336 bytes, MSB-first bit packing) from a
// 4,096-byte raw sector source. Synthesizable leaf, ctrl domain
// (sdram_ctrl_clk, 133.12 MHz). Bit-exact against the host oracle
// tools/dsk2woz/dsk-to-woz.cjs (gate: verilog/tb/tb_dsk_track_encode.sv).
// Oracle group formula (re-verified in node 2026-11-28):
//   six[k]    = pair(D[k]) | pair(D[k+86])<<2 | pair(D[k+172])<<4, k=0..85
//   six[86+j] = pair(D[j]) | pair(D[j+86])<<2,  j=0..85   (D[j+172] n/a)
//   six[172+j]= pair(D[j]),                     j=86..171 (D[j+86] n/a)
//   six[256+j]= D[j] >> 2,                      j=0..255
//   pair(v) = {v[0], v[1]};  D[j] = j-th data byte of the sector.
//
// REV C (2026-11-28, Quartus round 1 feedback): rev A used dynamic-index
// REGISTER FILES (256x8 sbuf, 86x6 lowbuf, 4 RMW write ports) -> ~2,760
// ALMs of 256:1 muxes and a -3.4 ns setup violation on the 133 MHz domain.
// Rev B tried a 3-lane sliding window over a single-port FIFO but the
// park/load schedule against the 1-cycle read latency was too fragile.
// Rev C uses ONE inferred block RAM (256x8 sector buffer, single read
// port, registered address - the proven sdram_sector_fetch sbuf shape) and
// a BYTE-SEQUENTIAL micro-sequencer: each output field byte is produced by
// reading the 1-3 sector bytes it needs (one per cycle), assembling, GCR-
// encoding, and pushing 8 bits into the output shifter. The encoder is not
// throughput-bound (one-time conversion; ~2k cycles/sector vs a floppy that
// consumes a track over milliseconds), so the extra cycles are free, and
// every timing path is a short RAM-read -> assemble -> table-lookup chain.
//
// Per-sector bit stream (continuous, MSB-first, no inter-field alignment):
//   20 syncs | D5 AA 96 | 4-and-4 {254,track,sec,254^track^sec} | DE AA EB
//   | 5 syncs | D5 AA AD | 342 differential GCR groups | gcr[chk] | DE AA EB
// After physical sector 15: 224-bit wrap gap = 111100 | 21 syncs |
// 11111111 (matches the reference's revolution phase).
//
// Interface contracts:
//  * start: 1-cycle pulse (idle only); track/order/base latched at accept.
//    done: 1-cycle pulse after the LAST output byte is accepted.
//  * Source reads: one 32-bit word at a time, word-owner level protocol
//    (req held until done, retire by dropping). [31:24] = first file byte.
//  * Output: valid/ready byte stream; out_byte stable on stalls; counters
//    advance only on completed transactions. Emission (RDY) waits for
//    can_step so out_byte only changes when the consumer accepts.
//
`timescale 1ns/10ps
module dsk_track_encode (
    input  wire        clk,            // sdram_ctrl_clk (133.12 MHz)
    input  wire        rst_n,          // core POR (async crossing)

    // ---- control ----
    input  wire        start,          // 1-cycle pulse (idle only)
    input  wire [5:0]  track,          // 0..34
    input  wire        order_prodos,   // 0 = DOS order, 1 = ProDOS order
    input  wire [23:0] src_base,       // absolute word address of byte 4096*track
    output wire        busy,
    output reg         done,           // 1-cycle pulse: last byte accepted

    // ---- source word read (word-owner level protocol) ----
    output reg         src_req,        // level; held until src_done
    output reg  [23:0] src_addr,       // stable while src_req
    input  wire        src_done,       // level: word complete (data valid)
    input  wire [31:0] src_data,

    // ---- encoded byte stream out ----
    output reg         out_valid,
    output reg  [7:0]  out_byte,
    input  wire        out_ready
);

    // ==================================================================
    // GCR 6-and-2 translation table (oracle `gcr` buffer)
    // ==================================================================
    function [7:0] gcr62;
        input [5:0] v;
        begin
            case (v)
            6'd0:  gcr62 = 8'h96; 6'd1:  gcr62 = 8'h97; 6'd2:  gcr62 = 8'h9A; 6'd3:  gcr62 = 8'h9B;
            6'd4:  gcr62 = 8'h9D; 6'd5:  gcr62 = 8'h9E; 6'd6:  gcr62 = 8'h9F; 6'd7:  gcr62 = 8'hA6;
            6'd8:  gcr62 = 8'hA7; 6'd9:  gcr62 = 8'hAB; 6'd10: gcr62 = 8'hAC; 6'd11: gcr62 = 8'hAD;
            6'd12: gcr62 = 8'hAE; 6'd13: gcr62 = 8'hAF; 6'd14: gcr62 = 8'hB2; 6'd15: gcr62 = 8'hB3;
            6'd16: gcr62 = 8'hB4; 6'd17: gcr62 = 8'hB5; 6'd18: gcr62 = 8'hB6; 6'd19: gcr62 = 8'hB7;
            6'd20: gcr62 = 8'hB9; 6'd21: gcr62 = 8'hBA; 6'd22: gcr62 = 8'hBB; 6'd23: gcr62 = 8'hBC;
            6'd24: gcr62 = 8'hBD; 6'd25: gcr62 = 8'hBE; 6'd26: gcr62 = 8'hBF; 6'd27: gcr62 = 8'hCB;
            6'd28: gcr62 = 8'hCD; 6'd29: gcr62 = 8'hCE; 6'd30: gcr62 = 8'hCF; 6'd31: gcr62 = 8'hD3;
            6'd32: gcr62 = 8'hD6; 6'd33: gcr62 = 8'hD7; 6'd34: gcr62 = 8'hD9; 6'd35: gcr62 = 8'hDA;
            6'd36: gcr62 = 8'hDB; 6'd37: gcr62 = 8'hDC; 6'd38: gcr62 = 8'hDD; 6'd39: gcr62 = 8'hDE;
            6'd40: gcr62 = 8'hDF; 6'd41: gcr62 = 8'hE5; 6'd42: gcr62 = 8'hE6; 6'd43: gcr62 = 8'hE7;
            6'd44: gcr62 = 8'hE9; 6'd45: gcr62 = 8'hEA; 6'd46: gcr62 = 8'hEB; 6'd47: gcr62 = 8'hEC;
            6'd48: gcr62 = 8'hED; 6'd49: gcr62 = 8'hEE; 6'd50: gcr62 = 8'hEF; 6'd51: gcr62 = 8'hF2;
            6'd52: gcr62 = 8'hF3; 6'd53: gcr62 = 8'hF4; 6'd54: gcr62 = 8'hF5; 6'd55: gcr62 = 8'hF6;
            6'd56: gcr62 = 8'hF7; 6'd57: gcr62 = 8'hF9; 6'd58: gcr62 = 8'hFA; 6'd59: gcr62 = 8'hFB;
            6'd60: gcr62 = 8'hFC; 6'd61: gcr62 = 8'hFD; 6'd62: gcr62 = 8'hFE; default: gcr62 = 8'hFF;
            endcase
        end
    endfunction

    // source index table (plan §2): physical sector id -> file sector index
    function [3:0] src_index;
        input [3:0]  s;
        input        prodos;
        begin
            if (!prodos)
                case (s)
                4'd0:  src_index = 4'd0;  4'd1:  src_index = 4'd7;
                4'd2:  src_index = 4'd14; 4'd3:  src_index = 4'd6;
                4'd4:  src_index = 4'd13; 4'd5:  src_index = 4'd5;
                4'd6:  src_index = 4'd12; 4'd7:  src_index = 4'd4;
                4'd8:  src_index = 4'd11; 4'd9:  src_index = 4'd3;
                4'd10: src_index = 4'd10; 4'd11: src_index = 4'd2;
                4'd12: src_index = 4'd9;  4'd13: src_index = 4'd1;
                4'd14: src_index = 4'd8;  default: src_index = 4'd15;
                endcase
            else
                case (s)
                4'd0:  src_index = 4'd0;  4'd1:  src_index = 4'd8;
                4'd2:  src_index = 4'd1;  4'd3:  src_index = 4'd9;
                4'd4:  src_index = 4'd2;  4'd5:  src_index = 4'd10;
                4'd6:  src_index = 4'd3;  4'd7:  src_index = 4'd11;
                4'd8:  src_index = 4'd4;  4'd9:  src_index = 4'd12;
                4'd10: src_index = 4'd5;  4'd11: src_index = 4'd13;
                4'd12: src_index = 4'd6;  4'd13: src_index = 4'd14;
                4'd14: src_index = 4'd7;  default: src_index = 4'd15;
                endcase
        end
    endfunction

    // pair(v) = {v[0], v[1]}  (oracle: ((v&1)<<1) | ((v>>1)&1))
    function [1:0] pair2;
        input [7:0] v;
        begin
            pair2 = {v[0], v[1]};
        end
    endfunction

    // ==================================================================
    // sector buffer: 256 x 8, inferred block RAM (single clocked write in
    // FILL, single clocked read in ENCODE; registered address rd_addr ->
    // rd_data valid the NEXT cycle). No reset (content qualified by use).
    // ==================================================================
    reg  [7:0]  sbuf [0:255];
    reg  [8:0]  wr_i;         // fill byte index 0..255
    reg  [31:0] fill_word;    // current source word being unpacked
    reg  [1:0]  fill_lane;    // which byte of fill_word is being written
    reg  [8:0]  rd_addr;      // registered read address
    reg  [7:0]  rd_data;      // sbuf[rd_addr[7:0]] from the previous cycle

    // ==================================================================
    // state
    // ==================================================================
    localparam [3:0] ST_IDLE  = 4'd0;
    localparam [3:0] ST_FILL  = 4'd1;   // fetch source word (level protocol)
    localparam [3:0] ST_UNPACK= 4'd2;   // write its 4 bytes into sbuf (1/cyc)
    localparam [3:0] ST_SYNC1 = 4'd3;   // 20 sync words (200 bits)
    localparam [3:0] ST_ADDRB = 4'd4;   // 14 address-field bytes
    localparam [3:0] ST_SYNC2 = 4'd5;   // 5 sync words (50 bits)
    localparam [3:0] ST_DH    = 4'd6;   // D5 AA AD
    localparam [3:0] ST_RDA   = 4'd7;   // six: read A=D[j]   (1 latency cycle)
    localparam [3:0] ST_RA2   = 4'd13;  // six: latch dA; park B=D[j+86]
    localparam [3:0] ST_RDB   = 4'd8;   // six: read B        (1 latency cycle)
    localparam [3:0] ST_RB2   = 4'd14;  // six: latch dB; park C=D[j+172]
    localparam [3:0] ST_RDC   = 4'd9;   // six: read C        (1 latency cycle)
    localparam [3:0] ST_RC2   = 4'd15;  // six: latch dC -> RDY
    localparam [3:0] ST_RDY   = 4'd10;  // six: assemble + GCR -> shifter
    localparam [3:0] ST_CHK   = 4'd11;  // gcr[checksum] + DE AA EB
    localparam [3:0] ST_GAP   = 4'd12;  // 224-bit wrap gap

    reg [3:0]  st;
    reg [5:0]  trk_l;         // latched track
    reg        ord_l;         // latched order select
    reg [23:0] base_l;        // latched source word base (track start)
    reg [5:0]  sec;           // physical sector id 0..15
    reg [6:0]  fill_w;        // fill word counter 0..63
    reg [4:0]  cnt5;          // sync word counter (0..19)
    reg [3:0]  cnt4;          // field byte / sync bit counter
    reg [8:0]  j;             // six data-byte index 0..255 (RDA/RDB/RDC/CHK)
    reg [7:0]  dA, dB, dC;    // latched sector bytes for the current six
    reg [5:0]  prev6;         // differential encoder memory
    reg [7:0]  sh;            // pending bits, LEFT-aligned (first bit sh[7])
    reg [3:0]  sh_n;          // valid bits in sh (0..7)
    reg        fin;           // all bits generated; draining sh
    reg        last_byte;     // byte in out_byte is the track's last
    reg [12:0] composed_cnt;  // composed-byte counter (last index = 6335)
    reg [7:0]  gap_c;         // wrap-gap bit position (0..223)
    reg [3:0]  gap_phase;     // 0..9 within each middle gap sync word

    // six-group assembly (combinational from the latched bytes + j).
    // Group space is 342 entries: j<86 = low groups (three interleaved
    // pair fields from D[j], D[j+86], D[j+172]); j>=86 = high groups
    // six[86+i] = D[i] >> 2 with i = j-86 (single byte, lane A).
    // Groups 84/85 have NO field-2 contribution (D[256]/D[257] do not
    // exist: the oracle loop covers i=0..255 only), so their C pair is 0.
    reg [5:0] six_val;
    always @(*) begin
        if (j < 9'd86)
            six_val = (j >= 9'd84) ? {2'b00, pair2(dB), pair2(dA)}
                                   : {pair2(dC), pair2(dB), pair2(dA)};
        else
            six_val = dA[7:2];                                   // six[j]
    end

    // 4-and-4 address-field value/byte (cnt4 = 3..10 -> value pairs)
    wire [7:0] a44_val = (cnt4 == 4'd3 || cnt4 == 4'd4) ? 8'd254 :
                         (cnt4 == 4'd5 || cnt4 == 4'd6) ? {2'b00, trk_l} :
                         (cnt4 == 4'd7 || cnt4 == 4'd8) ? {2'b00, sec} :
                                        (8'd254 ^ {2'b00, trk_l} ^ {2'b00, sec});
    wire [7:0] a44_b   = cnt4[0] ? (8'hAA | (a44_val >> 1))
                                 : (8'hAA | a44_val);

    // wrap-gap bit (position gap_c 0..223): 111100 | 21 syncs | 11111111
    wire gap_bit = (gap_c < 8'd4)   ? 1'b1 :
                   (gap_c < 8'd6)   ? 1'b0 :
                   (gap_c < 8'd216) ? (gap_phase != 4'd8 && gap_phase != 4'd9) :
                                      1'b1;

    // ==================================================================
    // bit source for the shifter (stall-safe: consumed only on can_step)
    // ==================================================================
    reg        gen_adv;
    reg [3:0]  src_n;
    reg [7:0]  src_bits;      // left-aligned (first bit at [7])

    always @(*) begin
        gen_adv  = 1'b0;
        src_n    = 4'd0;
        src_bits = 8'd0;
        case (st)
        ST_SYNC1, ST_SYNC2: begin
            // sync word = 1111111100 (TEN bits): cnt4 = bit phase 0..9
            gen_adv  = 1'b1; src_n = 4'd1;
            src_bits = (cnt4 < 4'd8) ? 8'h80 : 8'h00;
        end
        ST_ADDRB: begin
            gen_adv  = 1'b1; src_n = 4'd8;
            case (cnt4)
            4'd0:  src_bits = 8'hD5;
            4'd1:  src_bits = 8'hAA;
            4'd2:  src_bits = 8'h96;
            4'd11: src_bits = 8'hDE;
            4'd12: src_bits = 8'hAA;
            4'd13: src_bits = 8'hEB;
            default: src_bits = a44_b;                    // cnt4 3..10
            endcase
        end
        ST_DH: begin
            gen_adv  = 1'b1; src_n = 4'd8;
            src_bits = (cnt4 == 4'd0) ? 8'hD5 :
                       (cnt4 == 4'd1) ? 8'hAA : 8'hAD;
        end
        ST_RDY: begin
            gen_adv  = 1'b1; src_n = 4'd8;
            src_bits = gcr62(six_val ^ prev6);
        end
        ST_CHK: begin
            gen_adv  = 1'b1; src_n = 4'd8;
            src_bits = (cnt4 == 4'd0) ? gcr62(prev6) :
                       (cnt4 == 4'd1) ? 8'hDE :
                       (cnt4 == 4'd2) ? 8'hAA : 8'hEB;
        end
        ST_GAP: begin
            gen_adv  = 1'b1; src_n = 4'd1;
            src_bits = gap_bit ? 8'h80 : 8'h00;
        end
        default: begin
            gen_adv  = 1'b0; src_n = 4'd0; src_bits = 8'd0;
        end
        endcase
    end

    assign busy = (st != ST_IDLE);

    wire out_fire = out_valid && out_ready;
    wire can_step = !out_valid || out_fire;

    // composed byte / residual when the shift register fills
    wire [7:0] composed = sh | (src_bits >> sh_n);
    wire [3:0] tot_n    = sh_n + src_n;
    wire [7:0] resid    = src_bits << (4'd8 - sh_n);
    wire [3:0] resid_n  = tot_n - 4'd8;

    // fill_now: this cycle a new byte goes into out_byte (drain pad OR a
    // completed compose). The accept bookkeeping consults the SAME net, so
    // out_valid can never survive an accept without a fresh byte (rev-A
    // stale-fin double-accept fix, re-applied to rev C).
    wire drain_pad   = can_step && fin && (sh_n != 4'd0);
    wire fill_normal = can_step && !fin && gen_adv && (tot_n >= 4'd8);
    wire fill_now    = drain_pad || fill_normal;

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            st        <= ST_IDLE;
            src_req   <= 1'b0;
            src_addr  <= 24'd0;
            out_valid <= 1'b0;
            out_byte  <= 8'd0;
            done      <= 1'b0;
            fin       <= 1'b0;
            last_byte <= 1'b0;
            composed_cnt <= 13'd0;
            sh        <= 8'd0;
            sh_n      <= 4'd0;
            trk_l     <= 6'd0;
            ord_l     <= 1'b0;
            base_l    <= 24'd0;
            fill_w    <= 7'd0;
            sec       <= 6'd0;
            wr_i      <= 9'd0;
            fill_word <= 32'd0;
            fill_lane <= 2'd0;
            rd_addr   <= 9'd0;
            rd_data   <= 8'd0;
            cnt5      <= 5'd0;
            cnt4      <= 4'd0;
            j         <= 9'd0;
            dA        <= 8'd0;
            dB        <= 8'd0;
            dC        <= 8'd0;
            prev6     <= 6'd0;
            gap_c     <= 8'd0;
            gap_phase <= 4'd0;
        end else begin
            done <= 1'b0;   // default; set on the final accept

            // sbuf read port: registered address, 1-cycle latency
            rd_data <= sbuf[rd_addr[7:0]];

            case (st)
            // ==========================================================
            ST_IDLE: begin
                src_req <= 1'b0;
                if (start) begin
                    trk_l     <= track;
                    ord_l     <= order_prodos;
                    base_l    <= src_base;
                    sec       <= 6'd0;
                    src_addr  <= src_base +
                                 {14'd0, src_index(4'd0, order_prodos), 6'b000000};
                    fill_w    <= 7'd0;
                    wr_i      <= 9'd0;
                    composed_cnt <= 13'd0;
                    sh        <= 8'd0;
                    sh_n      <= 4'd0;
                    fin       <= 1'b0;
                    src_req   <= 1'b1;
                    st        <= ST_FILL;
                end
            end

            // ==========================================================
            // read 64 source words, unpack [31:24]-first into sbuf[0..255].
            // ONE byte written per cycle (single write address) so Quartus
            // infers a clean single-port block RAM (a 4-address write would
            // fall back to registers/MLAB - the rev-A blowup). Each source
            // word latches into fill_word, then its 4 lanes are written
            // over 4 cycles before the next word is fetched.
            ST_FILL: begin
                if (src_req && src_done) begin
                    fill_word <= src_data;       // latch the word
                    fill_lane <= 2'd0;
                    src_req   <= 1'b0;           // retire (level protocol)
                    st        <= ST_UNPACK;
                end
            end

            ST_UNPACK: begin
                // write one lane per cycle (single write address wr_i)
                case (fill_lane)
                2'd0:    sbuf[wr_i[7:0]] <= fill_word[31:24];
                2'd1:    sbuf[wr_i[7:0]] <= fill_word[23:16];
                2'd2:    sbuf[wr_i[7:0]] <= fill_word[15:8];
                default: sbuf[wr_i[7:0]] <= fill_word[7:0];
                endcase
                wr_i <= wr_i + 9'd1;
                if (fill_lane == 2'd3) begin
                    // word fully written
                    if (fill_w == 7'd63) begin
                        cnt5 <= 5'd0;
                        cnt4 <= 4'd0;
                        st   <= ST_SYNC1;
                    end else begin
                        fill_w   <= fill_w + 7'd1;
                        src_addr <= src_addr + 24'd1;
                        src_req  <= 1'b1;        // fetch next word
                        st       <= ST_FILL;
                    end
                end else
                    fill_lane <= fill_lane + 2'd1;
            end

            // ==========================================================
            ST_SYNC1: begin                      // 20 sync words, 10 bits each
                if (can_step) begin
                    if (cnt4 == 4'd9) begin
                        cnt4 <= 4'd0;
                        if (cnt5 == 5'd19) begin
                            cnt5 <= 5'd0;
                            st   <= ST_ADDRB;    // ADRB reuses cnt4 (0)
                        end else
                            cnt5 <= cnt5 + 5'd1;
                    end else
                        cnt4 <= cnt4 + 4'd1;
                end
            end

            ST_ADDRB: begin                      // 14 address-field bytes
                if (can_step) begin
                    if (cnt4 == 4'd13) begin
                        cnt5 <= 5'd0;
                        cnt4 <= 4'd0;
                        st   <= ST_SYNC2;
                    end else
                        cnt4 <= cnt4 + 4'd1;
                end
            end

            ST_SYNC2: begin                      // 5 sync words
                if (can_step) begin
                    if (cnt4 == 4'd9) begin
                        cnt4 <= 4'd0;
                        if (cnt5 == 5'd4) begin
                            cnt5 <= 5'd0;
                            st   <= ST_DH;       // DH reuses cnt4 (0)
                        end else
                            cnt5 <= cnt5 + 5'd1;
                    end else
                        cnt4 <= cnt4 + 4'd1;
                end
            end

            ST_DH: begin                         // D5 AA AD, then start six
                if (can_step) begin
                    if (cnt4 == 4'd2) begin
                        prev6   <= 6'd0;
                        j       <= 9'd0;
                        rd_addr <= 9'd0;         // park A = D[0]
                        st      <= ST_RDA;
                    end else
                        cnt4 <= cnt4 + 4'd1;
                end
            end

            // ---- 6-and-2 group engine. The sbuf read port has a 1-cycle
            // registered-address latency, so every byte read is a PARK
            // state (rd_addr set at entry; rd_data settles next cycle) then
            // a LATCH state (capture rd_data, park the next address).
            //   j<86:       A=D[j], B=D[j+86], C=D[j+172]
            //   86<=j<172:  A=D[j-86], B=D[j]
            //   172<=j<256: A=D[j-86]
            //   j>=256:     A=D[j-256] (high groups, value = A>>2)
            ST_RDA: begin                        // park cycle: rd_addr = A
                st <= ST_RA2;
            end

            ST_RA2: begin                        // rd_data = D[A] now
                dA <= rd_data;
                if (j < 9'd86) begin
                    rd_addr <= j + 9'd86;        // park B = D[j+86]
                    st      <= ST_RDB;
                end else begin
                    st <= ST_RDY;                // high groups: single byte
                end
            end

            ST_RDB: begin                        // park cycle: rd_addr = B
                st <= ST_RB2;
            end

            ST_RB2: begin                        // rd_data = D[B] now
                dB      <= rd_data;
                rd_addr <= j + 9'd172;           // park C = D[j+172]
                st      <= ST_RDC;
            end

            ST_RDC: begin                        // park cycle: rd_addr = C
                st <= ST_RC2;
            end

            ST_RC2: begin                        // rd_data = D[C] now
                dC <= rd_data;
                st <= ST_RDY;
            end

            ST_RDY: begin
                if (can_step) begin
                    prev6 <= six_val;
                    if (j == 9'd341) begin
                        cnt4 <= 4'd0;
                        st   <= ST_CHK;
                    end else begin
                        j <= j + 9'd1;
                        // park the next group's A byte: A(j') = D[j'] for
                        // j'<86, D[j'-86] for j'>=86
                        rd_addr <= ((j + 9'd1) < 9'd86) ? (j + 9'd1)
                                                        : (j + 9'd1 - 9'd86);
                        st <= ST_RDA;
                    end
                end
            end

            // ==========================================================
            ST_CHK: begin                        // gcr[chk] DE AA EB
                if (can_step) begin
                    if (cnt4 == 4'd3) begin
                        if (sec == 6'd15) begin
                            gap_c     <= 8'd0;
                            gap_phase <= 4'd0;
                            st        <= ST_GAP;
                        end else begin
                            sec      <= sec + 6'd1;
                            src_addr <= base_l +
                                        {14'd0, src_index(sec[3:0] + 4'd1, ord_l),
                                         6'b000000};
                            fill_w   <= 7'd0;
                            wr_i     <= 9'd0;
                            src_req  <= 1'b1;
                            st       <= ST_FILL;
                        end
                    end else
                        cnt4 <= cnt4 + 4'd1;
                end
            end

            ST_GAP: begin
                if (can_step) begin
                    if (gap_c == 8'd223) begin
                        fin <= 1'b1;             // all 50,688 bits generated
                    end else begin
                        gap_c <= gap_c + 8'd1;
                        if (gap_c >= 8'd6 && gap_c < 8'd215)
                            gap_phase <= (gap_phase == 4'd9) ? 4'd0
                                                             : gap_phase + 4'd1;
                    end
                end
                if (fin && can_step)
                    st <= ST_IDLE;               // drain path emitted any pad
            end

            default: st <= ST_IDLE;
            endcase

            // ==========================================================
            // bit shifter -> output byte (MSB-first). A byte is composed
            // only on can_step cycles; composed_cnt flags the track's last
            // byte (index 6335) for the done handshake.
            // ==========================================================
            if (can_step && fin) begin
                if (sh_n != 4'd0) begin          // defensive (50,688 % 8 == 0)
                    out_byte  <= sh;
                    out_valid <= 1'b1;
                    last_byte <= 1'b1;
                    sh_n      <= 4'd0;
                end
                fin <= 1'b0;
            end else if (fill_normal) begin
                out_byte     <= composed;
                out_valid    <= 1'b1;
                sh           <= resid;
                sh_n         <= resid_n;
                composed_cnt <= composed_cnt + 13'd1;
                if (composed_cnt == 13'd6335)
                    last_byte <= 1'b1;
            end else if (can_step && gen_adv) begin
                sh   <= composed;
                sh_n <= tot_n;
            end

            if (out_fire) begin
                if (last_byte) begin
                    done      <= 1'b1;
                    last_byte <= 1'b0;
                end
                if (!fill_now)
                    out_valid <= 1'b0;
            end
        end
    end

endmodule
