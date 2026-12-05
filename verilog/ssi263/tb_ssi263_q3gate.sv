`timescale 1ns / 1ps

// Milestone 1 - live Q3 gate (docs/SSI263_DUALSOCKET_HARNESS_BRIEF.md v2).
//
// Instantiates the PRODUCTION timing_generator (CLK_14M = the shipping
// 14.311905 MHz machine clock) and the PRODUCTION ssi263_xck_ce (133.119993 MHz
// fabric, q3_raw = the generator's Q3). Measures one full frame and reports the
// Q3 interval/dwell histograms in BOTH clock domains, the input-rise vs
// emitted-enable counts, and the minimum emitted-enable spacing.
//
// MEASUREMENT RULES (learned the hard way - see NOTE at the bottom):
//   1. Every tapped signal is a top-level net in this TB (tg's Q3 output port,
//      xck's xck_ce output port). No hierarchical reference into DUT internals.
//   2. All state lives in module-scope variables; there are NO block-scoped
//      variables with initializers inside a process.
//   3. Counters are driven by always @(negedge ...) blocks, not a delay loop,
//      so a frozen or mis-stepped iteration space cannot masquerade as data.
//      Negedge sampling gives half-cycle setup margin on the asynchronous Q3
//      and reads the posedge-registered xck_ce while it is stable.
//   4. Every quality check is gated to the post-drain window, because the
//      first qualified edge after reset carries the startup transient.
//
// Prediction under test (expert's independent equation cross-check, stated in
// MACHINE clocks): repeating interval 912; rising-edge spacing 129 x 7 plus one
// x 9; high dwell 4; low dwell 3 normally and 5 once per repeat.
// At 14.311905 MHz / 133.119993 MHz (ratio 9.3012) that maps to fabric clocks:
// rise spacing ~65.1 (7 mc) and ~83.7 (9 mc); high dwell ~37.2; low dwell
// ~27.9 (3 mc) / ~46.5 (5 mc). The exceptional interval is LONGER, not shorter,
// so the minimum spacing is set by the nominal 7-clock interval.
//
// Pass = Q3GATE_PASS: every in-window machine-clock gap/dwell equals the
// predicted value, the 9-clock and 5-clock exceptions occur equally often,
// min emitted-enable spacing >= 62 fabric clocks, no Q3 rise is lost, and every
// fabric-domain spacing sits inside the +-1-cycle quantisation band predicted
// for its machine-clock value.
//
// NOTE - the bug this file replaced (commit 65a1d31 harness, docs/HANDOVER_SSI263.md
// section 3): the measurement ran in an `initial` + `@(posedge clk)` loop and
// computed each gap with `longint g = clk_cycle - last_rise;` inside a nested
// begin/end. A variable declared in an unnamed procedural block is STATIC, so
// that initializer executes once at time 0; g then reads 0-(-1)=1 forever. The
// event COUNTS stayed correct (so the DUT looked fine) while every gap/dwell
// histogram collapsed into bin 1 and min_enable_gap reported 1. Verilator
// 5.050 --binary --timing does not re-evaluate it; the same expression with
// `automatic longint g = ...` histograms 65 correctly. The frozen-hierarchical-
// reference theory in the handover was NOT the cause - the internal-reg tap was
// removed anyway, since a top-level net is the correct thing to measure.
//
// SCOPE / CAVEAT (does not invalidate this gate): the measured cadence is the
// production next-state loop (machine/timing_generator.v:90-94). Q3_PRE reads
// only AX/RAS_N/PHI0/CLK_7M/Q3, and RAS_N_PRE is forced low whenever Q3 is
// high (~Q3 is not in that term), so H0 and COLOR_REF - which enter only
// through RAS_N_PRE's (~RAS_N & ... & H0 & PHI0) terms - can affect when RAS_N
// RISES (hence the Q3 low period) but can never shorten a high Q3. The
// measured H0/COLOR_REF behaviour therefore matters, and it agrees exactly with
// the expert's independent equation solve (period 7 with one 9, high 4, low 3
// with one 5), so the tie-offs used here reproduce production cadence.
// What this harness does NOT check: the video-side outputs (HBLANK/VBLANK/
// GR1/GR2/SEGA-C/VIDEO_ADDRESS are connected to named nets but unobserved) and
// the RAS_N savestate load path (ss_wdata[19], ss_wren) - both are Milestone 2
// work. H (reg [6:0], line 63) and V (reg [8:0], line 64) free-run from
// RASRISE1 and do not form a representative raster here.
module tb_ssi263_q3gate;
    // Shipping frequencies: machine 14.311905 MHz, fabric 133.119993 MHz
    // (ratio 9.30117). Half-periods are numeric literals because a real-valued
    // delay expression in a forever clock generator makes Verilator 5.050
    // --binary --timing abort with %Error-DIDNOTCONVERGE.
    localparam real MACH_HALF_NS   = 34.936;    // 1e9 / (2*14311905)
    localparam real FABRIC_HALF_NS = 3.7560;    // 1e9 / (2*133119993)

    localparam int DRAIN_FABRIC = 4000;                       // 2FF + filter + countdown
    localparam int DRAIN_MACH   = 500;                        // >= DRAIN_FABRIC/9.30117

    // One full frame of production timing = 238500 machine clocks;
    // 238500 * 9.30117 = 2218329 fabric clocks.
    localparam int     MACHINE_CYCLES_PER_FRAME = 238500;
    localparam longint MEASURE_CYCLES          = 2218329;

    localparam int NB = 200;                 // histogram bins (clocks, per domain)

    logic CLK_14M = 0;
    logic clk = 0;
    logic rstn = 0;
    logic Q3, xck_ce;

    // Async clock generators at the exact shipping frequencies.
    initial begin CLK_14M = 0; forever #(MACH_HALF_NS)   CLK_14M = ~CLK_14M; end
    initial begin clk     = 0; forever #(FABRIC_HALF_NS) clk     = ~clk;     end

    // Production timing generator (CLK_14M domain). Video inputs tied low.
    // Unused outputs connect to named nets so they are observed, not dangling.
    logic [9:0]  ss_addr  = 10'd0;
    logic [63:0] ss_wdata = 64'd0;
    logic [63:0] ss_rdata;
    logic VID7M, RAS_N, CAS_N, AX, PHI0, COLOR_REF, PHI0_EN_R, PHI0_EN_F;
    logic [15:0] VIDEO_ADDRESS;
    logic SEGA, SEGB, SEGC, GR1, GR2, HBLANK, VBLANK, WNDW_N, LDPS_N;
    timing_generator tg (
        .CLK_14M(CLK_14M), .PALMODE(1'b0),
        .TEXT_MODE(1'b0), .PAGE2(1'b0), .HIRES_MODE(1'b0), .MIXED_MODE(1'b0),
        .COL80(1'b0), .STORE80(1'b0), .DHIRES_MODE(1'b0), .VID7(1'b0),
        .ss_addr(ss_addr), .ss_wdata(ss_wdata), .ss_wren(1'b0), .machine_ce(1'b1),
        .VID7M(VID7M), .Q3(Q3), .RAS_N(RAS_N), .CAS_N(CAS_N), .AX(AX),
        .PHI0(PHI0), .COLOR_REF(COLOR_REF), .PHI0_EN_R(PHI0_EN_R),
        .PHI0_EN_F(PHI0_EN_F), .VIDEO_ADDRESS(VIDEO_ADDRESS),
        .SEGA(SEGA), .SEGB(SEGB), .SEGC(SEGC), .GR1(GR1), .GR2(GR2),
        .HBLANK(HBLANK), .VBLANK(VBLANK), .WNDW_N(WNDW_N), .LDPS_N(LDPS_N),
        .ss_rdata(ss_rdata)
    );

    // Production XCK converter (fabric domain).
    ssi263_xck_ce xck (.clk(clk), .rstn(rstn), .q3_raw(Q3),
        .standalone(1'b0), .phi0(1'b0), .xck_ce(xck_ce));

    // ---------------------------------------------------------------------
    // Machine-domain tap: Q3 sampled mid-machine-clock.
    // ---------------------------------------------------------------------
    longint m_cycle = 0, m_rises = 0;
    int     m_q3_prev = 0;
    int     m_hi = 0, m_lo = 0, m_period = 0;
    longint hist_m_per[NB], hist_m_hi[NB], hist_m_lo[NB];
    longint m_per7 = 0, m_per9 = 0, m_per_other = 0;
    longint m_hi4 = 0, m_hi_other = 0;
    longint m_lo3 = 0, m_lo5 = 0, m_lo_other = 0;
    longint m_pre = 0;                       // events inside the drain window

    always @(negedge CLK_14M) begin
        m_cycle++;
        m_period++;
        if (Q3 && !m_q3_prev) begin
            if (m_cycle <= DRAIN_MACH) begin
                m_pre++;
            end else begin
                if (m_period < NB) hist_m_per[m_period]++;
                if (m_period == 7)      m_per7++;
                else if (m_period == 9) m_per9++;
                else                    m_per_other++;
                if (m_hi < NB) hist_m_hi[m_hi]++;
                if (m_hi == 4) m_hi4++; else m_hi_other++;
            end
            m_rises++;
            m_hi = 0;
            m_period = 0;
        end else if (!Q3 && m_q3_prev) begin
            if (m_cycle > DRAIN_MACH) begin
                if (m_lo < NB) hist_m_lo[m_lo]++;
                if (m_lo == 3)      m_lo3++;
                else if (m_lo == 5) m_lo5++;
                else                m_lo_other++;
            end
            m_lo = 0;
        end
        if (Q3) m_hi++; else m_lo++;
        m_q3_prev = Q3;
    end

    // ---------------------------------------------------------------------
    // Fabric-domain tap: receiver-domain spacing of Q3 edges and enables.
    // The +-1 bands are the machine-clock prediction quantised to fabric clocks.
    // ---------------------------------------------------------------------
    longint f_cycle = 0, f_rises = 0, f_falls = 0, e_count = 0, e_total = 0;
    int     f_q3_prev = 0;
    longint f_last_rise = -1, f_last_fall = -1, f_last_enable = -1;
    longint min_enable_gap = 1000000, max_enable_gap = 0;
    longint hist_f_rise[NB], hist_f_hi[NB], hist_f_lo[NB], hist_e[NB];
    longint f_per7 = 0, f_per9 = 0, f_rise_other = 0;
    longint f_hi4 = 0, f_lo3 = 0, f_lo5 = 0, f_dwell_other = 0;
    longint e_bad = 0, e_pre = 0;
    longint d_rise, d_hi, d_lo, d_en;

    always @(negedge clk) begin
        f_cycle++;
        if (Q3 && !f_q3_prev) begin
            if (f_last_rise >= 0 && f_cycle > DRAIN_FABRIC) begin
                d_rise = f_cycle - f_last_rise;
                if (d_rise < NB) hist_f_rise[d_rise]++;
                // 7 mc = 65.106, 9 mc = 83.711 fabric clocks
                if (d_rise >= 64 && d_rise <= 67)      f_per7++;
                else if (d_rise >= 82 && d_rise <= 85) f_per9++;
                else                                  f_rise_other++;
            end
            if (f_last_fall >= 0 && f_cycle > DRAIN_FABRIC) begin
                d_lo = f_cycle - f_last_fall;
                if (d_lo < NB) hist_f_lo[d_lo]++;
                // low 3 mc = 27.90, 5 mc = 46.51
                if (d_lo >= 26 && d_lo <= 30)      f_lo3++;
                else if (d_lo >= 45 && d_lo <= 48) f_lo5++;
                else                              f_dwell_other++;
            end
            f_last_rise = f_cycle;
            f_rises++;
        end
        if (!Q3 && f_q3_prev) begin
            if (f_last_rise >= 0 && f_cycle > DRAIN_FABRIC) begin
                d_hi = f_cycle - f_last_rise;
                if (d_hi < NB) hist_f_hi[d_hi]++;
                // high 4 mc = 37.20
                if (d_hi >= 36 && d_hi <= 39) f_hi4++;
                else                          f_dwell_other++;
            end
            f_last_fall = f_cycle;
            f_falls++;
        end
        f_q3_prev = Q3;
        if (xck_ce) begin
            e_total++;
            if (f_last_enable >= 0) begin
                if (f_cycle <= DRAIN_FABRIC) begin
                    e_pre++;
                end else begin
                    // Output contract: every emitted-enable gap >= 62 fabric
                    // clocks (MIN_SPACING_MINUS_ONE+1). The band histogram shows
                    // whether any rise was deferred past its nominal slot.
                    d_en = f_cycle - f_last_enable;
                    if (d_en < NB) hist_e[d_en]++;
                    if (d_en < min_enable_gap) min_enable_gap = d_en;
                    if (d_en > max_enable_gap) max_enable_gap = d_en;
                    if (d_en < 62) e_bad++;
                end
                e_count++;
            end
            f_last_enable = f_cycle;
        end
    end

    initial begin
        for (int b = 0; b < NB; b++) begin
            hist_m_per[b] = 0; hist_m_hi[b] = 0; hist_m_lo[b] = 0;
            hist_f_rise[b] = 0; hist_f_hi[b] = 0; hist_f_lo[b] = 0; hist_e[b] = 0;
        end
        // Release reset first, so the whole DRAIN_FABRIC settle window really
        // belongs to the converter (2FF + 8-sample filter + spacing countdown).
        rstn = 0;
        repeat (20) @(negedge clk);
        rstn = 1;
        repeat (DRAIN_FABRIC) @(negedge clk);
        repeat (MEASURE_CYCLES) @(negedge clk);

        $display("Q3GATE_REPORT fabric=133.119993 MHz  machine=14.311905 MHz  ratio=9.30117");
        $display("  window: %0d fabric cycles (~%0d machine clocks = one frame)",
                 MEASURE_CYCLES, 238500);
        $display("  measured: machine posedges=%0d  fabric posedges=%0d  ratio=%.4f",
                 m_cycle, f_cycle, f_cycle*1.0/m_cycle);
        $display("  Q3 rises machine-tap=%0d  fabric-tap=%0d  xck_ce enables=%0d (gaps sampled=%0d, pre-drain=%0d)",
                 m_rises, f_rises, e_total, e_count, e_pre);
        $display("  -- machine-clock domain (direct comparison with the prediction table) --");
        $write("   rise period (mc) :");
        for (int b = 0; b < NB; b++) if (hist_m_per[b]) $write(" %0d:%0d", b, hist_m_per[b]);
        $display("");
        $write("   HIGH dwell (mc)  :");
        for (int b = 0; b < NB; b++) if (hist_m_hi[b]) $write(" %0d:%0d", b, hist_m_hi[b]);
        $display("");
        $write("   LOW dwell (mc)   :");
        for (int b = 0; b < NB; b++) if (hist_m_lo[b]) $write(" %0d:%0d", b, hist_m_lo[b]);
        $display("");
        $display("   period 7mc=%0d  9mc=%0d  other=%0d   (9/(7+9)=%.5f, predicted 1/130=%.5f)",
                 m_per7, m_per9, m_per_other, m_per9*1.0/(m_per7+m_per9), 1.0/130.0);
        $display("   HIGH==4mc:%0d other:%0d | LOW 3mc:%0d 5mc:%0d other:%0d   (expect low5 == period9)",
                 m_hi4, m_hi_other, m_lo3, m_lo5, m_lo_other);
        $display("   in-drain machine rises ignored=%0d", m_pre);
        $display("  -- fabric-clock domain --");
        $write("   rise spacing     :");
        for (int b = 0; b < NB; b++) if (hist_f_rise[b]) $write(" %0d:%0d", b, hist_f_rise[b]);
        $display("");
        $write("   HIGH dwell       :");
        for (int b = 0; b < NB; b++) if (hist_f_hi[b]) $write(" %0d:%0d", b, hist_f_hi[b]);
        $display("");
        $write("   LOW dwell        :");
        for (int b = 0; b < NB; b++) if (hist_f_lo[b]) $write(" %0d:%0d", b, hist_f_lo[b]);
        $display("");
        $write("   xck_ce spacing   :");
        for (int b = 0; b < NB; b++) if (hist_e[b]) $write(" %0d:%0d", b, hist_e[b]);
        $display("");
        $display("   rise spacing 7mc-band=%0d 9mc-band=%0d other=%0d", f_per7, f_per9, f_rise_other);
        $display("   dwell  high37-band=%0d low28-band=%0d low47-band=%0d other=%0d",
                 f_hi4, f_lo3, f_lo5, f_dwell_other);
        $display("   min_enable_gap=%0d (must be >= 62)  max_enable_gap=%0d  violations=%0d",
                 min_enable_gap, max_enable_gap, e_bad);

        if (min_enable_gap >= 62 && e_bad == 0 &&
            m_per_other == 0 && m_hi_other == 0 && m_lo_other == 0 &&
            m_per9 > 0 && m_lo5 == m_per9 &&
            f_rises == m_rises && f_rise_other == 0 && f_dwell_other == 0 &&
            (e_total == f_rises || e_total == f_rises - 1) && m_rises > 0)
            $display("Q3GATE_PASS min_enable_gap=%0d rises=%0d enables=%0d  7mc:%0d 9mc:%0d high4:%0d low3:%0d low5:%0d",
                     min_enable_gap, m_rises, e_total, m_per7, m_per9, m_hi4, m_lo3, m_lo5);
        else
            $display("Q3GATE_FAIL min=%0d e_bad=%0d m_other=%0d/%0d/%0d m_per9=%0d m_lo5=%0d rises=%0d fabric_rises=%0d enables=%0d f_other=%0d f_dwell_other=%0d",
                     min_enable_gap, e_bad, m_per_other, m_hi_other, m_lo_other,
                     m_per9, m_lo5, m_rises, f_rises, e_total, f_rise_other, f_dwell_other);
        $finish;
    end
endmodule
