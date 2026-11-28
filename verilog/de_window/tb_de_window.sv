// tb_de_window.sv - focused clock-level audit of apf_stream_video's DE window
// (E3 red/green artifact for docs/EXPERT_BRIEF_VIDEO_GHOST_STATIC_2026-11-23).
//
// Drives the module with a machine-like waveform (351 blank + 560 active,
// 4-line "frame": lines 0,1 visible / lines 2,3 VBL) and checks, per visible
// machine line (finalized at the next hbl fall, when its DE tail has closed):
//   len    : exactly ONE DE run; length == 560, or 560-S when the NEXT line
//            is VBL (the module's vbl gate kills the S-clock tail there -
//            by design, blanking content).
//   start  : DE start (active-index coords, 0 = first active clock) == S.
//   hs     : exactly one 1-clock HS per line, DE not high at the HS clock.
//   rgb    : RGB == 0 on every DE-low clock.
// S matrix {0,1,6,15} x gate {text (S applies), HGR (S forced 0 by the
// module's own latch: mode=0 -> window must equal de_active for every S)}.
//
// Build: see run.sh (Verilator --binary, no ROMs, no CWD constraint).

`timescale 1ns/1ps

module tb_de_window;

    reg         clk = 1'b0;
    reg         reset = 1'b0;
    wire [23:0] rgb_in = {8'hA5, 16'hBEEF};   // non-zero: any leak is visible
    reg         hbl;
    reg         vbl;
    reg  [3:0]  text_hshift;
    reg         text_hshift_mode;
    wire [23:0] video_rgb;
    wire        video_de, video_hs, video_vs, video_skip;

    always #5 clk = ~clk;   // sim speed only; module is clock-agnostic

    apf_stream_video #( .DEC2X(0) ) dut (
        .clk(clk), .reset(reset),
        .rgb_in(rgb_in), .hbl(hbl), .vbl(vbl),
        .text_hshift(text_hshift), .text_hshift_mode(text_hshift_mode),
        .video_rgb(video_rgb), .video_de(video_de),
        .video_hs(video_hs), .video_vs(video_vs), .video_skip(video_skip)
    );

    // ------------------------------------------------------------------
    // stimulus: 4-line "frame": lines 0,1 visible (vbl=0), 2,3 VBL (vbl=1).
    // Per line: 351 blank + 560 active (machine shape; exact count only
    // matters for the 351 >> S tail margin).
    // ------------------------------------------------------------------
    reg  [1:0] line;
    reg  [10:0] hcnt;
    always @(posedge clk) begin
        if (reset) begin
            line <= 2'd0;
            hcnt <= 11'd0;
        end else begin
            if (hcnt == 11'd910) begin
                hcnt <= 11'd0;
                line <= (line == 2'd3) ? 2'd0 : line + 2'd1;
            end else
                hcnt <= hcnt + 11'd1;
        end
    end
    assign hbl = (hcnt < 11'd351);
    assign vbl = (line >= 2'd2);

    // ------------------------------------------------------------------
    // audit. Active-index coordinates: hpos = 0 at the first active clock
    // (the hbl-fall clock itself), 1..559 over the rest of the active,
    // 560+ during HBL. The DE window of line J spans [S, S+560) in these
    // coordinates, i.e. mostly line J with the S-clock tail in line J+1's
    // HBL - fully closed by line J+1's hbl fall, where we finalize.
    // ------------------------------------------------------------------
    reg        de_r;
    reg [9:0]  de_len, de_start;
    reg        de_seen, de_extra, de_at_hs, rgb_bad;
    reg [2:0]  hs_cnt;
    reg [9:0]  hpos;
    reg        hbl_r, vbl_line;   // vbl_line = vbl of the line being audited
    reg        started;           // first hbl fall passed (skip partial window)
    reg [9:0]  audited, viol;

    always @(posedge clk) begin
        if (reset) begin
            de_r <= 1'b0; de_len <= 10'd0; de_seen <= 1'b0; de_extra <= 1'b0;
            de_at_hs <= 1'b0; rgb_bad <= 1'b0; hs_cnt <= 3'd0;
            hpos <= 10'd0; hbl_r <= 1'b0; vbl_line <= 1'b0; started <= 1'b0;
            audited <= 10'd0; viol <= 10'd0;
        end else begin
            // active index
            if (hbl_r && !hbl) begin
                hpos     <= 10'd0;   // this clock is active index 0
                vbl_line <= vbl;     // vbl of the line starting now
            end else if (!hbl && hpos < 10'd560)
                hpos <= hpos + 10'd1;

            // DE tracking
            if (video_de && !de_r) begin
                if (de_seen) de_extra <= 1'b1;
                de_seen  <= 1'b1;
                de_start <= hpos;
                de_len   <= 10'd1;
            end else if (video_de)
                de_len <= de_len + 10'd1;
            de_r <= video_de;

            // HS
            if (video_hs) begin
                de_at_hs <= video_de;
                hs_cnt   <= hs_cnt + 3'd1;
            end
            if (!video_de && video_rgb != 24'h0)
                rgb_bad <= 1'b1;

            // ---- finalize at every hbl fall: the window [this fall, next
            // fall) fully contains the previous line's DE (incl. its S-clock
            // tail in the previous HBL). Reset stats UNCONDITIONALLY (even
            // across VBL lines - otherwise HS/DE accumulate over the VBL
            // span); audit only when the audited line was visible.
            if (hbl_r && !hbl) begin
                if (started && vbl_line == 1'b0) begin
                    // expected values for the line we just saw (its mode/S are
                    // the CURRENT constants - the config is per-run, not per-line)
                    begin : fin
                        reg [3:0] s_eff;
                        reg [9:0] exp_len, exp_start;
                        s_eff     = text_hshift_mode ? text_hshift : 4'd0;
                        exp_start = s_eff;
                        // tail killed when the NEXT line (the one starting now) is VBL
                        exp_len   = vbl ? (10'd560 - s_eff) : 10'd560;
                        if (de_len != exp_len)
                            $display("VIOL len    S=%0d: got %0d exp %0d", s_eff, de_len, exp_len);
                        if (de_start != exp_start)
                            $display("VIOL start  S=%0d: got %0d exp %0d", s_eff, de_start, exp_start);
                        if (de_extra)
                            $display("VIOL extra  S=%0d: TWO DE RUNS (line split!)", s_eff);
                        if (hs_cnt != 3'd1)
                            $display("VIOL hs     S=%0d: hs_cnt=%0d exp 1", s_eff, hs_cnt);
                        if (de_at_hs)
                            $display("VIOL deat   S=%0d: DE high at HS clock", s_eff);
                        if (rgb_bad)
                            $display("VIOL rgb    S=%0d: RGB!=0 outside DE", s_eff);
                        audited <= audited + 10'd1;
                        if (de_len != exp_len || de_start != exp_start || de_extra ||
                            hs_cnt != 3'd1 || de_at_hs || rgb_bad)
                            viol <= viol + 10'd1;
                    end
                end
                de_len <= 10'd0; de_seen <= 1'b0; de_extra <= 1'b0;
                hs_cnt <= 3'd0; rgb_bad <= 1'b0; de_at_hs <= 1'b0;
                started <= 1'b1;
            end
            hbl_r <= hbl;
        end
    end

    // ------------------------------------------------------------------
    // run matrix
    // ------------------------------------------------------------------
    localparam [3:0] SVAL [0:3] = '{4'd0, 4'd1, 4'd6, 4'd15};

    initial begin
        text_hshift = 4'd0;
        text_hshift_mode = 1'b0;
        repeat (20) @(posedge clk);
        $display("TB_DE_WINDOW: S matrix {0,1,6,15} x gate {text,hgr}");
        for (int si = 0; si < 4; si = si + 1) begin
            for (int gi = 0; gi < 2; gi = gi + 1) begin
                text_hshift      <= SVAL[si];
                text_hshift_mode <= (gi == 0);      // gi0=text, gi1=hgr
                reset <= 1'b1;
                repeat (20) @(posedge clk);
                reset <= 1'b0;
                repeat (6000) @(posedge clk);       // ~7 frames
                $display("CFG S=%0d %s: audited=%0d viol=%0d %s",
                         SVAL[si], gi == 0 ? "text" : "hgr",
                         audited, viol,
                         (viol == 10'd0 && audited > 10'd0) ? "PASS" : "FAIL");
            end
        end
        $display("TB_DE_WINDOW: done");
        $finish;
    end

endmodule
