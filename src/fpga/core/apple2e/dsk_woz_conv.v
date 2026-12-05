//
// dsk_woz_conv.v - DSK->WOZ import container builder
// (PLAN_DSK_WOZ_IMPORT_2026-11-27 §3)
//
// Builds a complete 234,496-byte WOZ2 image in SDRAM from a staged
// 143,360-byte raw source (35 tracks x 16 sectors x 256 bytes) by
// streaming dsk_track_encode's GCR output into the TRKS data blocks and
// generating the 1,536-byte prefix (INFO + TMAP + TRKS directory) plus
// the reflected CRC32 over offsets 12..EOF (patched into bytes 8..11
// AFTER the stream drains; done fires only on the patch's write
// completion). Ctrl domain (sdram_ctrl_clk, 133.12 MHz).
//
// SDRAM layout (WORD addresses; byte offset = word*4; the word byte order
// matches the store: [31:24] = first file byte):
//   output: dst_base + [0, 58624)  words   (234,496 bytes)
//   source: src_base + [0, 35840)  words   (143,360 bytes)
// Non-overlap (source staged above the destination) is asserted by the
// storage integration; this module only ever writes inside
// [dst_base, dst_base+58624) and reads inside [src_base, src_base+35840).
//
// Container geometry (byte-exact with the host oracle
// tools/dsk2woz/dsk-to-woz.cjs - see that file for the provenance):
//   word 0        'WOZ2' | 0xFF 0x0A 0x0D 0x0A            (words 0..1)
//   word 2        CRC32 little-endian - 0 during the build, patched last
//   words 3..19   INFO chunk: 'INFO', len 60, version 2, 5.25" floppy,
//                 write-protected, cleaned, creator "Pocket DSK
//                 prototype" (space-padded to 32), 1 side, bit timing 32,
//                 plus the oracle's out[64]=blocks quirk word (0x0D000000)
//   words 20..61  TMAP chunk: 'TMAP', len 160; quarter-track map - track
//                 t owns 4t-1/4t/4t+1 where in range (all t <= 34 are),
//                 everything else 0xFF (including entry 159)
//   words 62..383 TRKS chunk: 'TRKS', len 234240; 160-entry directory -
//                 track t starts at block 3+13t, occupies 13 blocks, has
//                 50688 valid bits; entries 45..159 zero
//   track t data: block 3+13t = words (3+13t)*128 .. +1663: the 6,336
//                 encoded bytes followed by 320 zero pad bytes
//
// CRC: reflected IEEE CRC32 (poly 0xEDB88320, init 0xFFFFFFFF, final XOR)
// over every output word from index 3 (byte offset 12) in write order,
// 4 bytes per word MSB-first. Byte-serial engine (4 cycles per word, 8 XOR
// stages per cycle) - the rev-A 32-stage parallel path failed 133 MHz
// setup timing (Quartus round 1: -3.373 ns).
//
// Word-port write protocol (sdram_word_owner pulse client, sswr shape):
//   the owner MASKS the write level combinationally while any read client
//   is armed, and the port's write queue is an EDGE latch - a write level
//   HELD through a mask window re-rises and double-queues the stale
//   payload (measured: duplicate writes into the prefix during encoder
//   read windows). So writes are 1-CYCLE PULSES issued only when
//   (!cv_wr_busy && port_wr_idle), with the payload held in registers and
//   a lost-pulse watchdog that re-pulses (idempotent: same addr/data),
//   exactly the savestate_slot.v sswr discipline. 15 lost re-pulses latch
//   fault_code 1 (write stall) and abandon the job.
//
// Word-port read protocol: level (cv_rd_req held until cv_rd_done, retire
// by dropping) - served by dsk_track_encode; reads are never masked, they
// queue through the owner's read grant (lowest priority).
//
// Flow control: the byte packer strictly alternates - it accepts encoder
// bytes only while no write is committed/pending, and stalls the encoder
// (enc_out_ready low) from the moment a word is committed until its
// cv_wr_done. The encoder holds its output stable on stalls, so no byte
// is lost.
//
// Lifecycle: start pulse (idle only; order/src_base/dst_base latched at
// accept) -> busy -> done pulse. abort_req level -> quiet idle + aborted
// pulse (the caller invalidates by generation; any in-flight write
// completes harmlessly inside this generation's output region).
//
`timescale 1ns/10ps
module dsk_woz_conv #(
    // ---- geometry (constants; parameters for TB visibility) ----
    parameter integer OUT_WORDS        = 58624,   // 234496 / 4
    parameter integer PREFIX_WORDS     = 384,     // 1536 / 4
    parameter integer TRACK_WORDS      = 1664,    // 6656 / 4
    parameter integer TRACK_DATA_WORDS = 1584,    // 6336 / 4
    parameter [23:0]  WRITE_TIMEOUT    = 24'd4000000  // ~30 ms @ 133 MHz
) (
    input  wire        clk,            // sdram_ctrl_clk (133.12 MHz)
    input  wire        rst_n,          // core POR (async crossing)

    // ---- control ----
    input  wire        start,          // 1-cycle pulse (idle only)
    input  wire        order_prodos,   // FALLBACK order (DO since 0.4.8-r2);
                                       // the detect pre-pass overrides it to
                                       // ProDOS when the loaded file starts
                                       // with the standard ProDOS boot
                                       // signature 01 38 B0 03 (a DOS-order
                                       // file can never contain it at word
                                       // 0: its bytes 2..3 hold the second
                                       // half of boot block 1, never the
                                       // signature tail). No signature ->
                                       // the slot choice stands (required
                                       // for custom-format disks like
                                       // MiniReplay that carry no ProDOS
                                       // boot blocks).
    input  wire [23:0] src_base,       // word base of the staged raw source
    input  wire [23:0] dst_base,       // word base of the WOZ output
    input  wire        abort_req,      // level: cancel (new generation)
    output wire        busy,
    output reg         done,           // 1-cycle pulse: fully drained
    output reg         aborted,        // 1-cycle pulse: cancelled
    output reg         fault,          // 1-cycle pulse: write stall
    output reg  [2:0]  fault_code,     // sticky: 1 = write stall/timeout
    output reg  [5:0]  dbg_track,      // progress: track being converted
    output reg  [2:0]  dbg_detect,     // detect outcome:
                                       // 0=n/a 1=no evidence (DOS default)
                                       // 2=boot sig only (default stands)
                                       // 3=VDH-at-0x400 ProDOS 4=VDH-at-DOS-offsets (DOS confirmed)
    output wire [3:0]  dbg_state,      // 2026-11-28 serial diag: current ps
                                       // (0=IDLE 6=DETECT 1=PREFIX 2=TSTART
                                       //  3=STREAM 4=PAD 5=CRC) - REVERT

    // ---- word-port read client (level protocol) ----
    output wire        cv_rd_req,
    output wire [23:0] cv_rd_addr,
    input  wire        cv_rd_done,
    input  wire [31:0] cv_rd_data,

    // ---- word-port write client (pulse protocol, sswr shape) ----
    output wire        cv_wr_req,      // 1-cycle pulse while port idle
    output wire [23:0] cv_wr_addr,     // stable payload registers
    output wire [31:0] cv_wr_data,
    input  wire        cv_wr_done,     // 1-cycle: the in-flight op completed
    input  wire        cv_wr_busy,     // port busy with ANY op (pulse gate)
    input  wire        port_wr_idle    // no read armed + SDRAM ready (pulse gate)
);

    // ==================================================================
    // reflected CRC32, BYTE-SERIAL engine (8 XOR steps per cycle).
    // Rev A computed crc32_word (4 bytes = 32 serial XOR stages) as one
    // combinational path into the crc register - Quartus round 1 measured
    // the 133 MHz domain at -3.373 ns setup with this as a critical path.
    // The engine below spreads one word over 4 cycles; commits are spaced
    // by full write ops (>=15 cycles), so the pipeline never collides, and
    // P_CRC additionally waits for crc_busy to drop.
    // ==================================================================
    function [31:0] crc32_byte;
        input [31:0] c;
        input [7:0]  b;
        integer k;
        reg [31:0] x;
        begin
            x = c ^ {24'd0, b};
            for (k = 0; k < 8; k = k + 1)
                x = (x >> 1) ^ (x[0] ? 32'hEDB88320 : 32'd0);
            crc32_byte = x;
        end
    endfunction

    reg        crc_init;      // FSM pulse: reinitialize (new job)
    reg        crc_go;        // FSM pulse: absorb crc_word (one commit)
    reg [31:0] crc_word;      // FSM payload (stable with crc_go)
    reg [31:0] crc;           // running CRC (engine-owned)
    reg [31:0] crc_wreg;      // word under absorption
    reg [2:0]  crc_cnt;       // 0 = idle, 1..4 = byte step
    wire       crc_busy = (crc_cnt != 3'd0);
    wire [7:0] crc_bsel = (crc_cnt == 3'd1) ? crc_wreg[31:24] :
                          (crc_cnt == 3'd2) ? crc_wreg[23:16] :
                          (crc_cnt == 3'd3) ? crc_wreg[15:8]  :
                                              crc_wreg[7:0];
    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            crc      <= 32'hFFFFFFFF;
            crc_wreg <= 32'd0;
            crc_cnt  <= 3'd0;
        end else if (crc_init) begin
            crc     <= 32'hFFFFFFFF;
            crc_cnt <= 3'd0;
        end else if (crc_go) begin
            crc_wreg <= crc_word;
            crc_cnt  <= 3'd1;
        end else if (crc_cnt != 3'd0) begin
            crc     <= crc32_byte(crc, crc_bsel);
            crc_cnt <= (crc_cnt == 3'd4) ? 3'd0 : (crc_cnt + 3'd1);
        end
    end

    // ==================================================================
    // prefix word generator (pure function of the word index 0..383;
    // byte-exact with the host oracle, quirks included)
    // ==================================================================
    function [31:0] prefix_word;
        input [23:0] w;
        reg [7:0] t;        // quarter-track / directory index helpers
        reg [7:0] b0, b1, b2, b3;
        reg [15:0] blk;
        reg [23:0] ew;
        begin
            // initialize every local (Quartus 10776: unassigned-on-some-path
            // function variables warn as latch behavior)
            prefix_word = 32'd0;
            t  = 8'd0;
            b0 = 8'd0; b1 = 8'd0; b2 = 8'd0; b3 = 8'd0;
            blk = 16'd0;
            ew  = 24'd0;
            case (w)
            24'd0:  prefix_word = 32'h574F5A32;   // 'WOZ2'
            24'd1:  prefix_word = 32'hFF0A0D0A;
            24'd2:  prefix_word = 32'h00000000;   // CRC placeholder
            24'd3:  prefix_word = 32'h494E464F;   // 'INFO'
            24'd4:  prefix_word = 32'h3C000000;   // len 60 (LE)
            24'd5:  prefix_word = 32'h02010100;   // ver2, 5.25", WP, !sync
            24'd6:  prefix_word = 32'h01506F63;   // cleaned | 'Poc'
            24'd7:  prefix_word = 32'h6B657420;   // 'ket '
            24'd8:  prefix_word = 32'h44534B20;   // 'DSK '
            24'd9:  prefix_word = 32'h70726F74;   // 'prot'
            24'd10: prefix_word = 32'h6F747970;   // 'otyp'
            24'd11: prefix_word = 32'h65202020;   // 'e'+3 spaces
            24'd12: prefix_word = 32'h20202020;
            24'd13: prefix_word = 32'h20202020;   // padEnd(32) -> byte 56
            24'd14: prefix_word = 32'h20010020;   // pad sp, sides=1, boot=0, timing=32
            24'd16: prefix_word = 32'h0D000000;   // oracle quirk: out[64]=blocks
            24'd20: prefix_word = 32'h544D4150;   // 'TMAP'
            24'd21: prefix_word = 32'hA0000000;   // len 160 (LE)
            24'd62: prefix_word = 32'h54524B53;   // 'TRKS'
            24'd63: prefix_word = 32'h00930300;   // len 234240 (LE bytes 00 93 03 00)
            default: begin
                if (w >= 24'd22 && w < 24'd62) begin
                    // TMAP word j = w-22 covers quarter entries 4j..4j+3:
                    // lane0 = 4j   -> t = j        (j <= 34 else 0xFF)
                    // lane1 = 4j+1 -> t = j        (j <= 34 else 0xFF)
                    // lane2 = 4j+2 -> 0xFF         (never mapped)
                    // lane3 = 4j+3 -> t = j+1      (j+1 <= 34 else 0xFF)
                    t  = w[7:0] - 8'd22;
                    b0 = (t <= 8'd34) ? t : 8'hFF;
                    b1 = (t <= 8'd34) ? t : 8'hFF;
                    b2 = 8'hFF;
                    b3 = (t < 8'd34) ? (t + 8'd1) : 8'hFF;
                    prefix_word = {b0, b1, b2, b3};
                end else if (w >= 24'd64 && w < 24'd154) begin
                    // TRKS directory entry e = (w-64)/2, e = 0..44.
                    // Entry bytes (oracle writeUInt16LE x3):
                    //   b0,b1 = start block 3+13e (LE)  b2,b3 = blocks 13
                    //   b4,b5 = 0                        b6,b7 = 50688 (LE)
                    // even word = {blk_lo, blk_hi, 0D, 00}
                    // odd  word = {00, 00, C6, 00} = 0x00C60000
                    // Entries 35..44 are all-zero (the oracle only writes
                    // tracks 0..34).
                    ew = (w - 24'd64) >> 1;
                    t  = ew[7:0];
                    if (t <= 8'd34) begin
                        // blk = 3 + 13*t as shift-add (13 = 8+4+1): a '*' 
                        // here inferred a DSP block (round 1: DSP 29 -> 30)
                        blk = 16'd3 + {5'd0, t, 3'b000} + {6'd0, t, 2'b00}
                              + {8'd0, t};
                        if (w[0] == 1'b0)
                            prefix_word = {blk[7:0], blk[15:8], 8'h0D, 8'h00};
                        else
                            prefix_word = 32'h00C60000;
                    end
                end
                // else: zeros (INFO tail 15/17..19, directory 154..383)
            end
            endcase
        end
    endfunction

    // ==================================================================
    // state
    // ==================================================================
    localparam [3:0] P_IDLE   = 4'd0;
    localparam [3:0] P_DETECT = 4'd6;   // ProDOS boot-signature pre-pass
    localparam [3:0] P_PREFIX = 4'd1;   // words 0..383
    localparam [3:0] P_TSTART = 4'd2;   // encoder kick -> first byte
    localparam [3:0] P_STREAM = 4'd3;   // pack bytes + write data words
    localparam [3:0] P_PAD    = 4'd4;   // 80 zero words per track
    localparam [3:0] P_CRC    = 4'd5;   // patch word 2

    reg [3:0]  ps;
    reg [23:0] widx;          // per-phase word counter
    reg [5:0]  trk;           // current track 0..34
    reg [23:0] trk_base;      // dst word address of the current track block
    reg [23:0] src_base_l;    // latched raw-source word base
    reg [23:0] dst_base_l;    // latched output word base
    reg        ord_l;         // latched order select
    reg [1:0]  pack_n;        // bytes packed into pack_w (0..3)
    reg [31:0] pack_w;        // word under assembly (byte0 at [31:24])
    reg        enc_done_l;    // sticky encoder-done (until track end)
    reg        last_commit;   // the committed write is the phase's last
    reg        prefix_fin;    // set when the FINAL prefix word commits

    // ---- write engine (sswr pulse discipline) ----
    reg        wr_pend;       // a word is committed, awaiting completion
    reg [23:0] wr_addr_r;     // held payload
    reg [31:0] wr_data_r;
    reg        wr_inflight;   // pulse cycle(s): issued, awaiting done
    reg        wr_pulse_d;
    reg [11:0] wr_watch;      // lost-pulse watchdog (idle cycles)
    reg [3:0]  wr_retry;

    reg        enc_start;
    reg [5:0]  enc_track;
    reg [23:0] enc_src_base;  // absolute track source base = src + 1024*t
    wire       enc_busy, enc_done;
    wire       enc_src_req_i;
    wire [23:0] enc_src_addr;
    reg [23:0] det_to;        // detect-read timeout counter
    wire       enc_out_valid;
    wire [7:0] enc_out_byte;
    reg        enc_out_ready;

    // ---- read client mux: the detect pre-pass and the encoder share the
    // cv_rd level port; they are never active simultaneously (detect runs
    // before the first encoder kick, encoder src_req is 0 otherwise).
    reg         det_req;
    reg [2:0]   det_step;     // 0..4 word reads, 5 = decide
    reg [31:0]  det_w0;       // word 0 (boot signature candidate)
    reg [31:0]  det_vh_po;    // word 257: ProDOS-order VDH top (0x404)
    reg [31:0]  det_vl_po;    // word 264: ProDOS-order VDH entry-len (0x420)
    reg [31:0]  det_vh_do;    // word 705: DOS-order VDH top (0xB04)
    reg [31:0]  det_vl1_do;   // word 712: DOS-order VDH entry-len (0xB20)
    reg         det_done_l;   // detect complete (decision latched)

    // VDH validity (expert heuristic, corpus-tuned): storage-type byte
    // $Fx with x in 1..15, volume-name first char A-Z, entry length $27.
    // Checked at BOTH order permutations of ProDOS block 2. Block 2 =
    // ProDOS logical sectors 4,5 = PHYSICAL sectors 8,10 (PRO[8]=4,
    // PRO[10]=5); the whole 44-byte VDH header lives in logical sector 4
    // (block bytes 0..255) = physical sector 8 alone:
    //   ProDOS-order file: contiguous at 0x400 (storage 0x404, entry len
    //                      0x423)
    //   DOS-order file:    physical 8 -> DOS[8] = file sector 11 -> 0xB00
    //                      (storage 0xB04, entry len 0xB23) - synthetically
    //                      verified against a standard VDH layout.
    wire [7:0] po_st = det_vh_po[31:24];
    wire [7:0] po_nm = det_vh_po[23:16];
    wire       vdh_po_ok = (po_st[7:4] == 4'hF) && (po_st[3:0] >= 4'd1) &&
                           (po_nm >= 8'h41) &&
                           (po_nm <= 8'h5A) && (det_vl_po[7:0] == 8'h27);
    wire [7:0] do_st = det_vh_do[31:24];
    wire [7:0] do_nm = det_vh_do[23:16];
    wire       vdh_do_ok = (do_st[7:4] == 4'hF) && (do_st[3:0] >= 4'd1) &&
                           (do_nm >= 8'h41) &&
                           (do_nm <= 8'h5A) && (det_vl1_do[7:0] == 8'h27);
    wire       sig_po    = (det_w0 == 32'h0138B003);

    // detect word schedule (word offsets from src_base):
    //   word 0   = 0x000 boot signature
    //   word 257 = 0x404 PO-order VDH storage/name
    //   word 264 = 0x420 PO-order VDH entry length (byte 0x423 = lane 3)
    //   word 705 = 0xB04 DO-order VDH storage/name
    //   word 712 = 0xB20 DO-order VDH entry length (byte 0xB23 = lane 3)
    reg [23:0] det_addr;
    always @(*) begin
        case (det_step)
        3'd0:    det_addr = src_base_l;
        3'd1:    det_addr = src_base_l + 24'd257;   // 0x404
        3'd2:    det_addr = src_base_l + 24'd264;   // 0x420
        3'd3:    det_addr = src_base_l + 24'd705;   // 0xB04
        3'd4:    det_addr = src_base_l + 24'd712;   // 0xB20
        default: det_addr = src_base_l;
        endcase
    end

    assign cv_rd_req  = det_req || enc_src_req_i;
    assign cv_rd_addr = det_req ? det_addr : enc_src_addr;
    assign busy       = (ps != P_IDLE);
    assign dbg_state  = ps;

    // 1-cycle write pulse while inflight (sswr shape)
    assign cv_wr_req  = wr_inflight && !wr_pulse_d;
    assign cv_wr_addr = wr_addr_r;
    assign cv_wr_data = wr_data_r;

    // byte accepted into the packer (P_STREAM only, no write committed)
    wire enc_fire = enc_out_valid && enc_out_ready && (ps == P_STREAM);

    // composed word when the 4th byte lands
    reg [31:0] pack_full;
    always @(*) begin
        case (pack_n)
        2'd0:    pack_full = {enc_out_byte, pack_w[23:0]};
        2'd1:    pack_full = {pack_w[31:24], enc_out_byte, pack_w[15:0]};
        2'd2:    pack_full = {pack_w[31:16], enc_out_byte, pack_w[7:0]};
        default: pack_full = {pack_w[31:8], enc_out_byte};
        endcase
    end

    localparam [23:0] PREFIX_LAST = PREFIX_WORDS[23:0] - 24'd1;

    // ==================================================================
    // write pulse engine (separate block; owns wr_inflight/watch/retry/
    // pulse_d ONLY - the FSM owns wr_pend/payload). Modeled on
    // savestate_slot.v's sswr client: arm when the port is fully idle and
    // no read is armed; a pulse lost to a mask window is re-armed after a
    // 64-idle-cycle watchdog (idempotent payload); 15 lost re-pulses =
    // sticky fault (handled in the FSM via wr_stall).
    // ==================================================================
    reg wr_stall;   // sticky: the write engine gave up (FSM consumes)
    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            wr_inflight <= 1'b0;
            wr_pulse_d  <= 1'b0;
            wr_watch    <= 12'd0;
            wr_retry    <= 4'd0;
            wr_stall    <= 1'b0;
        end else begin
            wr_pulse_d <= wr_inflight;
            if (abort_req || start) begin
                // generation cancel / fresh job: clear the sticky give-up so
                // the next conversion can run
                wr_inflight <= 1'b0;
                wr_watch    <= 12'd0;
                wr_retry    <= 4'd0;
                wr_stall    <= 1'b0;
            end else if (cv_wr_done) begin
                wr_inflight <= 1'b0;
                wr_watch    <= 12'd0;
                wr_retry    <= 4'd0;
            end else if (wr_pend) begin
                if (wr_inflight) begin
                    // while the port runs our op, cv_wr_busy is high; only
                    // IDLE cycles with no done count toward a lost pulse
                    if (!cv_wr_busy) begin
                        if (wr_watch == 12'd64) begin
                            wr_inflight <= 1'b0;   // re-arm next idle cycle
                            wr_watch    <= 12'd0;
                            if (wr_retry == 4'd15)
                                wr_stall <= 1'b1;  // sticky; FSM faults out
                            else
                                wr_retry <= wr_retry + 4'd1;
                        end else
                            wr_watch <= wr_watch + 12'd1;
                    end
                end else if (!cv_wr_busy && port_wr_idle) begin
                    wr_inflight <= 1'b1;           // pulse next cycle
                    wr_watch    <= 12'd0;
                end
            end else begin
                wr_inflight <= 1'b0;
                wr_watch    <= 12'd0;
                wr_retry    <= 4'd0;
            end
        end
    end

    // ==================================================================
    // main FSM
    // ==================================================================
    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            done      <= 1'b0;
            aborted   <= 1'b0;
            fault     <= 1'b0;
            enc_start <= 1'b0;
            ps            <= P_IDLE;
            wr_pend       <= 1'b0;
            enc_out_ready <= 1'b0;
            enc_done_l    <= 1'b0;
            fault_code    <= 3'd0;
            dbg_track     <= 6'd0;
            dbg_detect    <= 3'd0;
            det_req       <= 1'b0;
            det_done_l    <= 1'b0;
            det_step      <= 3'd0;
            det_to        <= 24'd0;
            det_w0        <= 32'd0;
            det_vh_po     <= 32'd0;
            det_vl_po     <= 32'd0;
            det_vh_do     <= 32'd0;
            det_vl1_do    <= 32'd0;
            crc_init      <= 1'b0;
            crc_go        <= 1'b0;
            crc_word      <= 32'd0;
            widx          <= 24'd0;
            trk           <= 6'd0;
            trk_base      <= 24'd0;
            src_base_l    <= 24'd0;
            dst_base_l    <= 24'd0;
            ord_l         <= 1'b0;
            pack_n        <= 2'd0;
            pack_w        <= 32'd0;
            wr_addr_r     <= 24'd0;
            wr_data_r     <= 32'd0;
            last_commit   <= 1'b0;
            prefix_fin    <= 1'b0;
            enc_track     <= 6'd0;
            enc_src_base  <= 24'd0;
        end else begin
            // one-cycle pulse defaults (INSIDE the clocked branch: Quartus
            // 10818/10237 - defaults before the async-reset test execute on
            // the reset edge too and block register inference)
            done      <= 1'b0;
            aborted   <= 1'b0;
            fault     <= 1'b0;
            enc_start <= 1'b0;
            crc_init  <= 1'b0;
            crc_go    <= 1'b0;
            if (abort_req && (ps != P_IDLE)) begin
            // quiet cancel: the caller invalidates by generation; any
            // in-flight write completes harmlessly inside the aborted
            // output region (never touches the source or other clients).
            wr_pend       <= 1'b0;
            enc_out_ready <= 1'b0;
            det_req       <= 1'b0;
            det_done_l    <= 1'b0;
            ps            <= P_IDLE;
            aborted       <= 1'b1;
        end else if (wr_stall && (ps != P_IDLE)) begin
            // write engine gave up: bounded observable failure (wr_stall is
            // cleared by the next start/abort in the engine block)
            fault      <= 1'b1;
            fault_code <= 3'd1;
            wr_pend    <= 1'b0;
            ps         <= P_IDLE;
        end else begin
            case (ps)
            // ==========================================================
            P_IDLE: begin
                wr_pend       <= 1'b0;
                enc_out_ready <= 1'b0;
                if (start) begin
                    widx       <= 24'd0;
                    trk        <= 6'd0;
                    crc_init   <= 1'b1;
                    pack_n     <= 2'd0;
                    pack_w     <= 32'd0;
                    enc_done_l <= 1'b0;
                    prefix_fin <= 1'b0;
                    src_base_l <= src_base;
                    dst_base_l <= dst_base;
                    ord_l      <= order_prodos;   // fallback until detected
                    det_req    <= 1'b0;
                    det_done_l <= 1'b0;
                    det_step   <= 3'd0;
                    det_to     <= 24'd0;
                    trk_base   <= dst_base + (24'd3 << 7);   // block 3
                    ps         <= P_DETECT;
                end
            end

            // ==========================================================
            // P_DETECT: read source word 0 and check for the standard
            // ProDOS boot-block signature (bytes 01 38 B0 03). Found ->
            // VDH directory evidence decides the order (2026-12-05: the
            // ProDOS boot signature CANNOT - the boot block sits at file
            // block 0 in BOTH order permutations, so a DOS-ordered ProDOS
            // image carries the same word-0 signature; the old sig-first
            // priority broke ID2/MousePaint. See
            // docs/TASK_prodos_dsk_import_findings_2026-12-05). Not found
            // -> keep the slot's order (custom-format disks like MiniReplay
            // carry no ProDOS boot blocks; the explicit slot choice is the
            // only remaining authority).
            P_DETECT: begin
                if (det_step == 3'd5) begin
                    // decide: priority VDH@DO > VDH@PO > default.
                    // Default keeps ord_l = the order_prodos input (storage
                    // now always drives DO: single merged raw slot, owner
                    // accepted the no-evidence .po cost 2026-11-29; see
                    // PLAN_RAW_SLOT_UNIFY_2026-11-29).
                    if (vdh_do_ok) begin
                        ord_l      <= 1'b0;
                        dbg_detect <= 3'd4;
                    end else if (vdh_po_ok) begin
                        ord_l      <= 1'b1;
                        dbg_detect <= 3'd3;
                    end else begin
                        dbg_detect <= sig_po ? 3'd2 : 3'd1;  // default stands
                    end
                    det_done_l <= 1'b1;       // diagnostics sticky
                    ps         <= P_PREFIX;
                end else if (det_req) begin
                    if (cv_rd_done) begin
                        det_req <= 1'b0;
                        case (det_step)
                        3'd0: det_w0     <= cv_rd_data;
                        3'd1: det_vh_po  <= cv_rd_data;
                        3'd2: det_vl_po  <= cv_rd_data;
                        3'd3: det_vh_do  <= cv_rd_data;
                        default: det_vl1_do <= cv_rd_data;
                        endcase
                        det_step <= det_step + 3'd1;
                    end else if (det_to == WRITE_TIMEOUT) begin
                        // bounded observable failure: source unreadable
                        fault      <= 1'b1;
                        fault_code <= 3'd2;         // 2 = detect read timeout
                        det_req    <= 1'b0;
                        ps         <= P_IDLE;
                    end else
                        det_to <= det_to + 24'd1;
                end else begin
                    det_req <= 1'b1;               // arm this step's read
                    det_to  <= 24'd0;
                end
            end

            // ==========================================================
            P_PREFIX: begin
                if (!wr_pend) begin
                    // commit word widx to the write engine
                    wr_addr_r <= dst_base_l + widx;
                    wr_data_r <= prefix_word(widx);
                    wr_pend   <= 1'b1;
                    if (widx >= 24'd3) begin
                        crc_go   <= 1'b1;
                        crc_word <= prefix_word(widx);
                    end
                    if (widx == PREFIX_LAST) begin
                        prefix_fin <= 1'b1;
                        widx       <= 24'd0;
                    end else
                        widx <= widx + 24'd1;
                end else if (cv_wr_done) begin
                    wr_pend <= 1'b0;
                    if (prefix_fin) begin
                        // prefix complete: kick the encoder for track 0
                        prefix_fin   <= 1'b0;
                        enc_track    <= 6'd0;
                        enc_src_base <= src_base_l;
                        enc_start    <= 1'b1;
                        enc_done_l   <= 1'b0;
                        dbg_track    <= 6'd0;
                        pack_n       <= 2'd0;
                        trk_base     <= dst_base_l + (24'd3 << 7);
                        ps           <= P_TSTART;
                    end
                end
            end

            // ==========================================================
            P_TSTART: begin
                // encoder was kicked on entry; wait for its first output
                // byte (the encoder spends ~64 source reads first), then
                // arm the byte accept. Track the encoder's done pulse here
                // too (a stalled consumer can hold the first byte until
                // the encoder finished the whole track).
                if (enc_done)
                    enc_done_l <= 1'b1;
                if (enc_out_valid) begin
                    enc_out_ready <= 1'b1;
                    ps            <= P_STREAM;
                end
            end

            // ==========================================================
            P_STREAM: begin
                // sticky the encoder's done pulse wherever it lands
                if (enc_done)
                    enc_done_l <= 1'b1;

                if (wr_pend) begin
                    // write committed/in flight: stall the encoder
                    enc_out_ready <= 1'b0;
                    if (cv_wr_done) begin
                        wr_pend <= 1'b0;
                        if (enc_done_l) begin
                            // all 6336 bytes written (whole words): pad
                            widx <= 24'd0;
                            ps   <= P_PAD;
                        end
                        // else: bytes resume next cycle (free branch re-arms
                        // enc_out_ready)
                    end
                end else begin
                    // free: accept encoder bytes
                    if (enc_done_l && !enc_out_valid) begin
                        enc_out_ready <= 1'b0;
                        widx <= 24'd0;
                        ps   <= P_PAD;
                    end else begin
                        enc_out_ready <= 1'b1;
                        if (enc_fire && (pack_n == 2'd3)) begin
                            // 4th byte: word complete -> commit the write
                            pack_n    <= 2'd0;
                            pack_w    <= 32'd0;
                            wr_addr_r <= trk_base + widx;
                            wr_data_r <= pack_full;
                            crc_go    <= 1'b1;
                            crc_word  <= pack_full;
                            widx      <= widx + 24'd1;
                            wr_pend   <= 1'b1;
                            // stall the encoder IMMEDIATELY (this cycle's
                            // NBA): ready must not stay high into the
                            // committed-write cycle, or the encoder advances
                            // on a byte the packer ignores (dropped byte)
                            enc_out_ready <= 1'b0;
                        end else if (enc_fire) begin
                            pack_w <= pack_full;
                            pack_n <= pack_n + 2'd1;
                        end
                    end
                end
            end

            // ==========================================================
            P_PAD: begin
                // 80 zero words (320 pad bytes) at trk_base + 1584..1663
                if (!wr_pend) begin
                    wr_addr_r <= trk_base + 24'd1584 + widx;
                    wr_data_r <= 32'd0;
                    crc_go    <= 1'b1;
                    crc_word  <= 32'd0;
                    wr_pend   <= 1'b1;
                    last_commit <= (widx == 24'd79);
                    if (widx == 24'd79)
                        widx <= 24'd0;
                    else
                        widx <= widx + 24'd1;
                end else if (cv_wr_done) begin
                    wr_pend <= 1'b0;
                    if (last_commit) begin
                        last_commit <= 1'b0;
                        if (trk == 6'd34) begin
                            ps <= P_CRC;
                        end else begin
                            trk          <= trk + 6'd1;
                            trk_base     <= trk_base + (24'd13 << 7);
                            enc_track    <= trk + 6'd1;
                            enc_src_base <= src_base_l +
                                            (({18'd0, trk} << 10) + 24'd1024);
                            enc_start    <= 1'b1;
                            enc_done_l   <= 1'b0;
                            dbg_track    <= trk + 6'd1;
                            pack_n       <= 2'd0;
                            ps           <= P_TSTART;
                        end
                    end
                end
            end

            // ==========================================================
            P_CRC: begin
                // patch word 2 with the finalized CRC (little-endian:
                // byte8 = crc[7:0] at [31:24]). done fires only on THIS
                // write's completion (the drain includes the patch). The
                // arm waits for the byte-serial CRC engine to finish the
                // last committed word (4 cycles; the preceding write op is
                // far longer, so this never actually stalls).
                if (!wr_pend && !crc_busy) begin
                    wr_addr_r <= dst_base_l + 24'd2;
                    wr_data_r <= {~crc[7:0], ~crc[15:8], ~crc[23:16], ~crc[31:24]};
                    wr_pend   <= 1'b1;
                end else if (cv_wr_done) begin
                    wr_pend <= 1'b0;
                    done    <= 1'b1;
                    ps      <= P_IDLE;
                end
            end

            default: ps <= P_IDLE;
            endcase
            end
        end
    end

    // ==================================================================
    // track encoder instance
    // ==================================================================
    dsk_track_encode enc0 (
        .clk          ( clk ),
        .rst_n        ( rst_n ),
        .start        ( enc_start ),
        .track        ( enc_track ),
        .order_prodos ( ord_l ),
        .src_base     ( enc_src_base ),
        .busy         ( enc_busy ),
        .done         ( enc_done ),
        .src_req      ( enc_src_req_i ),
        .src_addr     ( enc_src_addr ),
        .src_done     ( cv_rd_done ),
        .src_data     ( cv_rd_data ),
        .out_valid    ( enc_out_valid ),
        .out_byte     ( enc_out_byte ),
        .out_ready    ( enc_out_ready )
    );

endmodule
