// =============================================================================
// versus_score_overlay.v - Versus Phase 2b: per-pane score display layer.
//
// Expert review review_OWNO66L2ZEA7Z6PF2MB5LVTYBP (APPROVED 2026-12-22),
// decision P2-4: a STANDALONE layer, NOT an extension of diag overlay v2 -
// the entire diag machinery lives inside `ifdef VERSUS_DIAG_IN
// (versus_core_top.v) which no build sets. The vbl-anchored line counter
// (own copy of the dline pattern) and the pane-local x (dpl, from sbs_widx)
// live in versus_core_top; THIS module is pure combinational (no clock or
// reset ports): scan position + score data in, zone/px out for the
// mono_src mux. Instantiated twice (pane A / pane B), gated
// VERSUS_SCORE && VERSUS_SBS in versus_core_top.
//
// Layout per pane (280 px wide, 192-line geometry), inside the P2-4 budget
// rows 19-26 (clear of the diag rows 1-17 if both defines were ever on):
//   - Score band: rows 19-25 (7-line 5x7 font), 8 glyph cells at 6-px
//     pitch starting at x=224 (cells 224-229 ... 266-271; glyph 5 px +
//     1 px gap - the woz_status_overlay.v cell convention, :309-329).
//     The band box blanks the base video whenever the layer is enabled
//     (score-band look; diag-zone precedent).
//   - Winner/leader marker: solid 8x8 square at x=8-15, rows 19-26, drawn
//     only while this pane's machine leads (its box does NOT blank the
//     base when off). INTERIM semantics: live leader = strictly higher
//     normalized score (comparator in versus_core_top); Phase 3 supersedes
//     with the match-end winner latch.
//
// Digit display order (format contract - see the versus_score_tap.v header):
//   - format 0/1/2 (binary LE/BE via double-dabble, packed BCD): digits
//     is standard BCD, digit k = nibble k, k=0 = ones. Displayed
//     left-to-right MSB-first with leading-zero suppression; an all-zero
//     score shows '0' in the last cell.
//   - format 3 (ASCII): glyphs cap0..cap3 = nibbles 0..3 left-to-right
//     (contract: cap0 = leftmost character), cells 4-7 blank, no
//     suppression. Bytes are expected '0'-'9'; other input renders its
//     [3:0] (nibbles > 9 fall through the gf() default = blank).
//
// Font: gf() digits 0-9 copied verbatim from woz_status_overlay.v:111-120
// (same 35-bit convention: {row0..row6}, row0 = MSB, bit 4 = leftmost).
// Letters can be added there-from when Phase 3 wants WIN/LOSE text.
// =============================================================================

module versus_score_overlay (
    input  wire [8:0]  sline,   // vbl-anchored display line (0-191)
    input  wire [8:0]  dpl,     // pane-local x (0-279)
    input  wire [31:0] digits,  // score digit word (layout per format)
    input  wire [1:0]  format,  // 0/1/2 = BCD MSB-first; 3 = ASCII cap0-first
    input  wire        en,      // layer enabled for this pane
    input  wire        leader,  // this pane's machine currently leads
    output wire        zone,    // 1 => base video blanked here (band / marker box)
    output wire        px       // 1 => white pixel
);

    // ------------------------------------------------------------------
    // 5x7 font, digits 0-9 (verbatim copy of the woz_status_overlay.v
    // convention; gf index = digit value, default = blank).
    // ------------------------------------------------------------------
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
                default: gf = 35'd0;
            endcase
        end
    endfunction

    // ------------------------------------------------------------------
    // Score band geometry: rows 19-25, cells at 6-px pitch from x=224.
    // ------------------------------------------------------------------
    localparam [8:0] BAND_ROW0 = 9'd19;   // glyph rows 19-25 (7 lines)
    localparam [8:0] CELL_X0   = 9'd224;  // 8 cells x 6 px = 224..271
    wire       band_row = (sline >= BAND_ROW0) && (sline <= 9'd25);
    wire       cell_sel = (dpl >= CELL_X0) && (dpl < 9'd272);
    // row offset within the band: exact in-window (0..6); 5-bit modular
    // difference, out-of-window garbage masked by band_row (the
    // woz_status_overlay grow pattern).
    wire [4:0] grow = sline[4:0] - BAND_ROW0[4:0];
    // cell index + column within the 6-px pitch (dx valid only when cell)
    wire [8:0] dx   = dpl - CELL_X0;
    wire [2:0] cidx = (dx < 9'd6)  ? 3'd0 : (dx < 9'd12) ? 3'd1 :
                      (dx < 9'd18) ? 3'd2 : (dx < 9'd24) ? 3'd3 :
                      (dx < 9'd30) ? 3'd4 : (dx < 9'd36) ? 3'd5 :
                      (dx < 9'd42) ? 3'd6 :               3'd7;
    wire [5:0] six  = 6'd6 * {3'b0, cidx};
    wire [5:0] ccol = dx[5:0] - six;          // 0..4 glyph, 5 = gap
    // ------------------------------------------------------------------
    // Per-cell digit selection (format contract above).
    // ------------------------------------------------------------------
    wire [3:0] d0 = digits[3:0],   d1 = digits[7:4],   d2 = digits[11:8],  d3 = digits[15:12];
    wire [3:0] d4 = digits[19:16], d5 = digits[23:20], d6 = digits[27:24], d7 = digits[31:28];
    wire       all_zero = (digits == 32'd0);
    // highest non-zero nibble index (BCD formats only; all_zero forces the
    // last-cell '0' display via the sel_draw expression below).
    wire [2:0] hi_nz = (d7 != 4'd0) ? 3'd7 : (d6 != 4'd0) ? 3'd6 :
                       (d5 != 4'd0) ? 3'd5 : (d4 != 4'd0) ? 3'd4 :
                       (d3 != 4'd0) ? 3'd3 : (d2 != 4'd0) ? 3'd2 :
                       (d1 != 4'd0) ? 3'd1 : 3'd0;
    wire       is_ascii = (format == 2'd3);
    // BCD cell k shows digit (7-k) when (7-k) <= hi_nz; all-zero shows '0'
    // in cell 7 only. ASCII cells 0-3 show nibbles 0-3 as-is.
    wire [3:0] sel_d = is_ascii
        ? ((cidx == 3'd0) ? d0 : (cidx == 3'd1) ? d1 :
           (cidx == 3'd2) ? d2 : (cidx == 3'd3) ? d3 : 4'd0)
        : ((cidx == 3'd0) ? d7 : (cidx == 3'd1) ? d6 :
           (cidx == 3'd2) ? d5 : (cidx == 3'd3) ? d4 :
           (cidx == 3'd4) ? d3 : (cidx == 3'd5) ? d2 :
           (cidx == 3'd6) ? d1 : d0);
    wire       sel_draw = is_ascii
        ? (cidx < 3'd4)
        : (all_zero ? (cidx == 3'd7) : ((3'd7 - cidx) <= hi_nz));
    // ------------------------------------------------------------------
    // Glyph bitmap lookup: row = grow (0..6 top..bottom), column = ccol
    // (0..4 left..right). gf bit index = (6-grow)*5 + (4-ccol)
    // (row0 = bits[34:30], bit 4 = leftmost).
    // ------------------------------------------------------------------
    wire [34:0] sel_gf = gf({1'b0, sel_d});
    wire [5:0]  rowbase = (grow == 5'd0) ? 6'd30 : (grow == 5'd1) ? 6'd25 :
                          (grow == 5'd2) ? 6'd20 : (grow == 5'd3) ? 6'd15 :
                          (grow == 5'd4) ? 6'd10 : (grow == 5'd5) ? 6'd5  : 6'd0;
    wire [5:0]  gidx  = rowbase + (6'd4 - {3'b0, ccol[2:0]});
    wire        glyph_px = cell_sel && band_row && (ccol < 6'd5) && sel_draw &&
                           sel_gf[gidx];
    // ------------------------------------------------------------------
    // Winner/leader marker: solid 8x8 square, x=8-15, rows 19-26.
    // ------------------------------------------------------------------
    wire       mk_box = (dpl >= 9'd8) && (dpl < 9'd16) &&
                        (sline >= 9'd19) && (sline <= 9'd26);
    wire       marker_px = leader && mk_box;
    // ------------------------------------------------------------------
    // Outputs. en=0 => full passthrough (no zone, no pixels). The band box
    // blanks the base whenever enabled; the marker box blanks only while
    // lit (leader off => game video shows through).
    // ------------------------------------------------------------------
    assign zone = en && ((band_row && cell_sel) || (leader && mk_box));
    assign px   = en && (glyph_px || marker_px);

endmodule