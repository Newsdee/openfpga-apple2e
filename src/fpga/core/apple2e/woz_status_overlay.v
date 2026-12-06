//
// woz_status_overlay.v - minimal WOZ drive status line (standalone, portable)
//
// TWO lines, bottom-left of the screen (machine raster):
//   line 1 (ROW0):    T=hh C=hh S=h B=hh R=hhhhhh M=h A=h    (live values)
//   line 2 (ROW0+9):  X L F K D M E 5                        (sticky flags)
//
// Live fields:
//   T = track the Disk II ROM is requesting (drive 0 track register)
//   C = track cached/loaded in the WOZ controller's track RAM
//   S = WOZ controller FSM state (0=init 1=detect 2=scan 3=IDLE
//       4=SEEK_LOOKUP 5=READ_TRACK 6=SAVE_TRACK)
//   B = blocks-1 of the loaded track (WOZ SD_BLK_CNT0)
//   R = CPU data-port reads since reset, hex, saturating at 0xFFFFFF
//   M = D1_MOTOR_ON,  A = D1_ACTIVE (selected-drive motor incl. holdover)
//
// Reading line 1 while a disk image fails to load:
//   T != C            -> the ROM is asking for a track the controller has
//                        not (yet) loaded
//   S stuck at 4/5    -> seek lookup / track load never completes
//   C == T, R frozen  -> track loaded but the CPU never reads (or the
//                        IWM never streams bytes back)
//   C == T, R running -> reads flow; the failure is inside the data (or
//                        downstream of the disk)
//
// Sticky flags (line 2, 2026-12-05 "screenshot at end of failed load"):
// a live snapshot can only report what is true NOW; a 56-second stall is
// already over by the time the game prints its error. Each flag latches
// PERMANENTLY (cleared only by machine reset) when its condition holds, so
// one screenshot at the end of the (failed) load reports everything that
// happened during the load. Lit (white) = latched, dim gray = not seen.
//   X  TMAX : T >= TMAX (track request out of disk range; TMAX default 35)
//   L  LDST : T != C held for >= 3 s (requested track never loads)
//   F  FRZA : R frozen >= 10 s AND A (drive active) was high during the
//             window (CPU stopped reading the data port while the drive
//             was selected - the observed 56 s freeze signature)
//   K  LK1  : S = 4 (SEEK_LOOKUP) held for >= 1 s (lookup stuck)
//   D  RD10 : S = 5 (READ_TRACK) held for >= 10 s (track load stuck)
//   M  M10  : M (motor on) held for >= 10 s (motor stuck on)
//   E  EMPTY: S = 5 with B = 0, ever (an empty/ghost track load)
//   5  R5   : S = 5 ever (positive evidence: a track read ever happened;
//             NOT lit after a failed load => the controller never entered
//             track-read state at all)
//
// All flag logic is LOCAL to this module (driven by the fields the overlay
// already receives - no additional core taps, deliberately, after the
// 2026-12-05 D-field placement-instability incident: any delta here stays
// in the display domain, off the data path).
//
// PORTABILITY (MiSTer port, 2026-12-04): this module has no Pocket-specific
// dependencies. The host top wires the debug fields from its own Disk II /
// WOZ path; the machine-domain 5x7 raster counting below assumes the same
// blanking shape as the Pocket machine (HBL = wide blanking interval, VBL
// per vertical cycle) - re-target ROW0/X0 (and, if the host raster differs,
// the counters) for the host video chain. On a core WITHOUT a WOZ
// controller (e.g. MiSTer's standard Disk II) tie trk_cach/ctrl_state to 0
// and blk_cnt to the track's block count if available; T/R/M/A carry the
// cross-core comparison value.
//
// GATING: WOZ_DBG=0 (shipping) -> rgb_out = rgb_in, a pure pass-through; the
// fitter elides the whole tree. WOZ_DBG=1 -> the lines are ALWAYS on (no
// boot window - the diagnostics target mid-game failures, not boot).
//
// DOMAIN: machine clock (14.318 MHz on the Pocket; the same clock family on
// MiSTer). hbl/vbl are the blanking of the pixels arriving on rgb_in
// (edge-based row counting: HBL is a wide blanking interval, not a pulse -
// same proven pattern as sdram_status_overlay.v / the OSK overlay).
//
// RASTER: line 1 at ROW0..ROW0+6 (default 150..156), line 2 at ROW0+9..ROW0+15
// (159..165; both rows clear of the existing overlays, which use rows 0-4,
// 8-31, 65-95, 104-110), 35 / 32 chars at X0 (default 4), 6 px pitch
// (5 px glyph + 1 px gap). Line 1 white; line 2 white when latched,
// 0x606060 (dim) when not yet latched.

`timescale 1ns/10ps
module woz_status_overlay (
    input  wire        clk,
    input  wire        reset,        // active high
    input  wire [23:0] rgb_in,
    input  wire        hbl,
    input  wire        vbl,
    output wire [23:0] rgb_out,

    // ---- WOZ debug fields (machine domain; host top taps) ----
    input  wire [7:0]  trk_req,      // T: requested track
    input  wire [7:0]  trk_cach,     // C: cached/loaded track
    input  wire [3:0]  ctrl_state,   // S: WOZ controller FSM state
    input  wire [5:0]  blk_cnt,      // B: blocks-1 for the loaded track
    input  wire [23:0] cpu_reads,    // R: CPU data-port reads (saturating)
    input  wire        motor,        // M: D1_MOTOR_ON
    input  wire        active        // A: D1_ACTIVE
);

    parameter WOZ_DBG = 1'b0;
    parameter integer ROW0 = 150;    // top row of line 1 (line 2 = ROW0+9)
    parameter integer X0   = 4;      // left edge, pixels
    parameter [7:0] TMAX   = 8'd35;  // first INVALID track (Winnie disk 1 = 35 tracks, 0..34)
    parameter [27:0] HZ     = 28'd14_318_000;  // machine clock (ticks/s); flag thresholds derive from it - TBs override for fast threshold tests

    generate
    if (WOZ_DBG) begin : gen_wovl

        // ---- 5x7 font: gf = {row0..row6}; row0 = MSB; bit 4 = leftmost.
        //      Glyph numbering is the SAME convention as
        //      sdram_status_overlay.v (0-9 = digits, 11='A'..16='F', ...)
        //      so the two overlays stay visually consistent.
        function [34:0] gf;
            input [4:0] g;
            begin
                case (g)
                    5'd0  : gf = 35'b00111_01001_01010_01100_01001_01001_00111; // 0
                    5'd1  : gf = 35'b00100_01100_00100_00100_00100_00100_01110; // 1
                    5'd2  : gf = 35'b01110_10001_00010_00100_01000_10000_01111; // 2
                    5'd3  : gf = 35'b01110_10001_00001_00010_00001_10001_01110; // 3
                    5'd4  : gf = 35'b00010_00110_01010_10010_01111_00010_00010; // 4
                    5'd5  : gf = 35'b11111_10000_11110_00000_00001_10001_01110; // 5
                    5'd6  : gf = 35'b00110_01000_10000_11100_10001_10001_01110; // 6
                    5'd7  : gf = 35'b11111_00001_00010_00100_01000_01000_01000; // 7
                    5'd8  : gf = 35'b01110_10001_10001_01110_10001_10001_01110; // 8
                    5'd9  : gf = 35'b01110_10001_10001_01111_00001_00010_01100; // 9
                    5'd11 : gf = 35'b01110_10001_10001_01110_10001_10001_10001; // A
                    5'd12 : gf = 35'b11100_10010_10010_11100_10010_10010_11100; // B
                    5'd13 : gf = 35'b01110_10001_10000_10000_10000_10001_01110; // C
                    5'd15 : gf = 35'b11111_10000_11100_10000_10000_10000_11111; // E
                    5'd16 : gf = 35'b11111_10000_11100_10000_10000_10000_10000; // F
                    5'd19 : gf = 35'b11100_10001_10001_11100_10010_10010_11110; // R
                    5'd23 : gf = 35'b11111_00100_00100_00100_00100_00100_00100; // T
                    5'd24 : gf = 35'b01111_10000_10000_01110_00001_00001_11110; // S
                    5'd25 : gf = 35'b00000_00000_01110_00000_01110_00000_00000; // =
                    5'd26 : gf = 35'd0;                                          // ' '
                    5'd28 : gf = 35'b00100_01100_10010_10001_10001_10001_10001; // M
                    // 2026-12-05: flag glyphs (line 2). MSB = LEFTMOST pixel
                    // (same convention as the digits above - the first draft
                    // had the rows LSB-first and rendered mirrored).
                    5'd27 : gf = 35'b10001_01010_00100_00100_00100_01010_10001; // X
                    5'd29 : gf = 35'b10000_10000_10000_10000_10000_10000_11111; // L
                    5'd30 : gf = 35'b10001_10010_10100_11000_10100_10010_10001; // K
                    5'd31 : gf = 35'b11100_10010_10010_10010_10010_10010_11100; // D
                    default: gf = 35'd0;
                endcase
            end
        endfunction

        localparam [4:0] GL_T   = 5'd23;
        localparam [4:0] GL_EQ  = 5'd25;
        localparam [4:0] GL_C   = 5'd13;
        localparam [4:0] GL_S   = 5'd24;
        localparam [4:0] GL_B   = 5'd12;
        localparam [4:0] GL_R   = 5'd19;
        localparam [4:0] GL_M   = 5'd28;
        localparam [4:0] GL_A   = 5'd11;
        localparam [4:0] GL_SP  = 5'd26;
        localparam [4:0] GL_0   = 5'd0;
        localparam [4:0] GL_1   = 5'd1;
        // line-2 flag glyphs
        localparam [4:0] FL_X   = 5'd27;   // out-of-range track request
        localparam [4:0] FL_L   = 5'd29;   // T!=C held 3 s
        localparam [4:0] FL_F   = 5'd16;   // R frozen 10 s w/ A (glyph F)
        localparam [4:0] FL_K   = 5'd30;   // S=4 held 1 s
        localparam [4:0] FL_D   = 5'd31;   // S=5 held 10 s
        localparam [4:0] FL_M   = 5'd28;   // motor on 10 s (glyph M)
        localparam [4:0] FL_E   = 5'd15;   // S=5 with B=0 (glyph E)
        localparam [4:0] FL_5   = 5'd5;    // S=5 ever (glyph 5)

        // Hex nibble -> glyph (same 5-bit trick as sdram_status_overlay:
        // 'F' (15 -> 16) must not wrap to glyph 0).
        function [4:0] hexg;
            input [3:0] n;
            begin
                hexg = (n < 4'd10) ? {1'b0, n} : ({1'b0, n} + 5'd1);
            end
        endfunction

        // ---- line 1 layout (35 chars):
        //  0:T 1:= 2:h 3:h 4:sp  5:C 6:= 7:h 8:h 9:sp  10:S 11:= 12:h 13:sp
        //  14:B 15:= 16:h 17:h 18:sp  19:R 20:= 21:h 22:h 23:h 24:h 25:h 26:h
        //  27:sp  28:M 29:= 30:h 31:sp  32:A 33:= 34:h
        wire [4:0] gid1 [0:34];
        assign gid1[0]  = GL_T;   assign gid1[1]  = GL_EQ;
        assign gid1[2]  = hexg(trk_req[7:4]);
        assign gid1[3]  = hexg(trk_req[3:0]);
        assign gid1[4]  = GL_SP;
        assign gid1[5]  = GL_C;   assign gid1[6]  = GL_EQ;
        assign gid1[7]  = hexg(trk_cach[7:4]);
        assign gid1[8]  = hexg(trk_cach[3:0]);
        assign gid1[9]  = GL_SP;
        assign gid1[10] = GL_S;   assign gid1[11] = GL_EQ;
        assign gid1[12] = hexg(ctrl_state);
        assign gid1[13] = GL_SP;
        assign gid1[14] = GL_B;   assign gid1[15] = GL_EQ;
        assign gid1[16] = hexg({2'b0, blk_cnt[5:4]});
        assign gid1[17] = hexg({2'b0, blk_cnt[3:0]});
        assign gid1[18] = GL_SP;
        assign gid1[19] = GL_R;   assign gid1[20] = GL_EQ;
        assign gid1[21] = hexg(cpu_reads[23:20]);
        assign gid1[22] = hexg(cpu_reads[19:16]);
        assign gid1[23] = hexg(cpu_reads[15:12]);
        assign gid1[24] = hexg(cpu_reads[11:8]);
        assign gid1[25] = hexg(cpu_reads[7:4]);
        assign gid1[26] = hexg(cpu_reads[3:0]);
        assign gid1[27] = GL_SP;
        assign gid1[28] = GL_M;   assign gid1[29] = GL_EQ;
        assign gid1[30] = motor ? GL_1 : GL_0;
        assign gid1[31] = GL_SP;
        assign gid1[32] = GL_A;   assign gid1[33] = GL_EQ;
        assign gid1[34] = active ? GL_1 : GL_0;

        // ---- sticky flag state machine (machine domain).
        //      Thresholds in machine-clock ticks, derived from HZ.
        localparam [27:0] TH_LDST = 3*HZ;    // 42_954_000  (T!=C 3 s)
        localparam [27:0] TH_FRZ  = 10*HZ;   // 143_180_000 (R frozen 10 s)
        localparam [27:0] TH_LK1  = 1*HZ;    // (S=4 held 1 s)
        localparam [27:0] TH_RD10 = 10*HZ;   // (S=5 held 10 s)
        localparam [27:0] TH_M10  = 10*HZ;   // (motor on 10 s)

        reg  f_x, f_l, f_f, f_k, f_d, f_m, f_e, f_5;   // latched flags
        reg  [27:0] cnt_ldst, cnt_frz, cnt_lk1, cnt_rd10, cnt_m10;
        reg  [23:0] r_prev;                            // previous R (change detect)
        reg  a_in_frz;                                 // A was high during the R-frozen window
        wire r_chg = (cpu_reads != r_prev);

        always @(posedge clk or posedge reset) begin
            if (reset) begin
                f_x <= 1'b0; f_l <= 1'b0; f_f <= 1'b0; f_k <= 1'b0;
                f_d <= 1'b0; f_m <= 1'b0; f_e <= 1'b0; f_5 <= 1'b0;
                cnt_ldst <= 28'd0; cnt_frz <= 28'd0; cnt_lk1 <= 28'd0;
                cnt_rd10 <= 28'd0; cnt_m10 <= 28'd0;
                r_prev   <= 24'd0;
                a_in_frz <= 1'b0;
            end else begin
                // held-condition counters: run while the condition is true,
                // clear on false; cap at the threshold (sticky latch below).
                if (trk_req != trk_cach)
                    cnt_ldst <= (cnt_ldst == TH_LDST) ? cnt_ldst : cnt_ldst + 28'd1;
                else
                    cnt_ldst <= 28'd0;

                if (r_chg) begin
                    cnt_frz  <= 28'd0;
                    a_in_frz <= 1'b0;
                end else begin
                    cnt_frz  <= (cnt_frz == TH_FRZ) ? cnt_frz : cnt_frz + 28'd1;
                    a_in_frz <= a_in_frz | active;
                end

                if (ctrl_state == 4'd4)
                    cnt_lk1 <= (cnt_lk1 == TH_LK1) ? cnt_lk1 : cnt_lk1 + 28'd1;
                else
                    cnt_lk1 <= 28'd0;

                if (ctrl_state == 4'd5) begin
                    cnt_rd10 <= (cnt_rd10 == TH_RD10) ? cnt_rd10 : cnt_rd10 + 28'd1;
                    f_e <= f_e | (blk_cnt == 6'd0);   // EMPTY: empty/ghost track load
                    f_5 <= 1'b1;                      // R5: track-read ever happened
                end else
                    cnt_rd10 <= 28'd0;

                if (motor)
                    cnt_m10 <= (cnt_m10 == TH_M10) ? cnt_m10 : cnt_m10 + 28'd1;
                else
                    cnt_m10 <= 28'd0;

                // event latches
                f_x <= f_x | (trk_req >= TMAX);
                // threshold latches
                f_l <= f_l | (cnt_ldst == TH_LDST);
                f_f <= f_f | (cnt_frz == TH_FRZ) & a_in_frz;
                f_k <= f_k | (cnt_lk1 == TH_LK1);
                f_d <= f_d | (cnt_rd10 == TH_RD10);
                f_m <= f_m | (cnt_m10 == TH_M10);

                r_prev <= cpu_reads;
            end
        end

        // ---- raster counters: EDGE-based (HBL is a wide blanking
        //      interval; count rows on HBL rises while !vbl, freeze at 191;
        //      col = active-sample index, reset by hbl/vbl fall).
        reg  hbl_d, vbl_r;
        reg  [9:0] col;
        reg  [7:0] row;
        wire hbl_rise = ~hbl_d & hbl;
        wire vbl_fall = vbl_r & ~vbl;
        localparam integer ROW1 = ROW0 + 9;    // top row of line 2

        always @(posedge clk or posedge reset) begin
            if (reset) begin
                hbl_d <= 1'b1;
                vbl_r <= 1'b1;
                col   <= 10'd0;
                row   <= 8'd0;
            end else begin
                hbl_d <= hbl;
                vbl_r <= vbl;
                if (vbl_fall) begin
                    col <= 10'd0;
                    row <= 8'd0;
                end else begin
                    if (hbl) col <= 10'd0;
                    else     col <= col + 10'd1;
                    if (!vbl && hbl_rise && row != 8'd191)
                        row <= row + 8'd1;
                end
            end
        end

        // ---- per-pixel geometry ----
        wire [11:0] pxw   = col - X0;             // signed width: pixel within the line
        wire [9:0] px     = pxw[9:0];
        wire [5:0] ch     = px / 10'd6;          // char index (pitch 6)
        wire [9:0] rem    = px - ch * 10'd6;      // 0..5 within the pitch
        wire [2:0] ccol   = rem[2:0];            // pixel within the glyph
        wire in_win1 = (row >= ROW0) && (row < ROW0 + 7)
                     && (ch <= 6'd34) && (rem < 10'd5);
        wire in_win2 = (row >= ROW1) && (row < ROW1 + 7)
                     && (ch <= 6'd31) && (rem < 10'd5);
        wire in_win  = in_win1 | in_win2;
        // row offset within each line: exact in-window (row >= ROWn there);
        // out-of-window the subtraction is meaningless but masked by in_win.
        localparam [7:0] ROW0L = ROW0[7:0];
        localparam [7:0] ROW1L = ROW1[7:0];
        // 5-bit mod-32 difference: exact in-window (row-ROWn in 0..6);
        // out-of-window garbage is masked by in_win below.
        wire [4:0] grow1 = row[4:0] - ROW0L[4:0];
        wire [4:0] grow2 = row[4:0] - ROW1L[4:0];
        wire [4:0] grow = in_win2 ? grow2 : grow1;

        // ---- line 2: sticky flags. 8 slots x 4 chars = 32 chars; the flag
        //      glyph sits at char 4*i, the rest of the slot is blank.
        //  slot0: X  TMAX  slot1: L  LDST  slot2: F  FRZA  slot3: K  LK1
        //  slot4: D  RD10  slot5: M  M10   slot6: E  EMPTY slot7: 5  R5
        reg [4:0] fg;
        always @(*)
            case (ch[4:2])
                3'd0  : fg = FL_X;
                3'd1  : fg = FL_L;
                3'd2  : fg = FL_F;
                3'd3  : fg = FL_K;
                3'd4  : fg = FL_D;
                3'd5  : fg = FL_M;
                3'd6  : fg = FL_E;
                3'd7  : fg = FL_5;
                default: fg = FL_5;
            endcase
        wire [4:0] gid2 = (ch[1:0] == 2'd0) ? fg : GL_SP;
        // latched flag for the current slot (bit i = slot i):
        wire [7:0] fbits_r = {f_5, f_e, f_m, f_d, f_k, f_f, f_l, f_x};
        wire        slot_lit = fbits_r[ch[4:2]];

        // Index with the FULL 6-bit ch (in_win bounds ch to 31/34): ch[4:0]
        // would wrap chars 32-34 back to the start and misprint the tail.
        wire [4:0] gid_sel = in_win2 ? gid2 : gid1[ch];
        wire [34:0] gl     = gf(gid_sel);
        // Font convention: row0 (top) lives in the MSB group and the
        // group MSB is the LEFTMOST pixel - so top-left is bit 34 and
        // bottom-right is bit 0.
        // 2026-12-04: index the bit directly (gl[bitidx]). The earlier
        // "gl >> bitidx" inside "&&" is a NONZERO test (reduction-OR) in
        // Verilog - true while ANY bit above bitidx is set - which lit
        // whole rows (the "bars" on hardware).
        wire [5:0] bitidx  = (6'd6 - {1'b0, grow}) * 6'd5
                                + (4'd4 - {1'b0, ccol});
        // line 1: always white. line 2: white when the slot's flag is
        // latched, dim gray (0x606060) when not yet seen.
        wire [23:0] px_col = in_win2 ? (slot_lit ? 24'hFFFFFF : 24'h606060)
                                     : 24'hFFFFFF;
        wire        px_on  = in_win && gl[bitidx];  // 6-bit index: 0..34 in-window

        assign rgb_out = px_on ? px_col : rgb_in;

    end else begin : gen_wovl_off
        assign rgb_out = rgb_in;
    end
    endgenerate

endmodule
