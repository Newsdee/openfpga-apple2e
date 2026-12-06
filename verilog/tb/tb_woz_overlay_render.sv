// tb_woz_overlay_render.sv - render-check for woz_status_overlay
// Drives a machine-shape raster (560 active + 100 blank, 196 counted rows),
// feeds known debug values, captures the two-line window (rows 148..167)
// into PBM files and prints the line regions as ASCII so the glyphs are
// visible in stdout.
//
// 2026-12-05: extended for the sticky-flag line (line 2). Two phases:
//   A: all-quiet inputs -> line 2 must render all-DIM (0x606060)
//   B: all 8 fault conditions applied -> all flags latch -> line 2 all-WHITE
// HZ is overridden (14318) so the 1/3/10 s flag thresholds become 1/3/10
// "simulation microseconds" and the phase-B waits stay short.
`timescale 1ns/1ns
module tb_woz_overlay_render;
    reg clk = 0, reset = 1;
    reg hbl, vbl;
    reg [23:0] rgb_in  = 24'h000000;
    wire [23:0] rgb_out;

    // stimulus (machine domain)
    reg [7:0]  trk_req   = 8'h0A;
    reg [7:0]  trk_cach  = 8'h0A;
    reg [3:0]  ctrl_state = 4'd3;
    reg [5:0]  blk_cnt   = 6'd12;
    reg [23:0] cpu_reads = 24'h123456;
    reg        motor     = 1'b0;
    reg        active    = 1'b0;

    woz_status_overlay #(
        .WOZ_DBG(1'b1),
        .ROW0(150),
        .X0(4),
        .HZ(28'd14318)
    ) dut (
        .clk(clk), .reset(reset),
        .rgb_in(rgb_in), .hbl(hbl), .vbl(vbl),
        .rgb_out(rgb_out),
        .trk_req(trk_req), .trk_cach(trk_cach),
        .ctrl_state(ctrl_state), .blk_cnt(blk_cnt),
        .cpu_reads(cpu_reads),
        .motor(motor), .active(active)
    );

    always #35 clk = ~clk;   // ~14.3 MHz

    // raster: 560 active + 100 blank per line; row counts HBL rises while
    // !vbl, freezes at 191 (same convention as the overlays under test).
    reg [9:0] col;
    reg [8:0] row;
    always @(*) begin
        hbl = (col >= 10'd560);
        vbl = (row >= 9'd192);
    end
    initial begin
        col = 0; row = 0; reset = 1;
        repeat (10) @(negedge clk);
        reset = 0;
        forever begin
            @(negedge clk);
            if (col == 10'd659) begin
                col = 0;
                row = (row >= 9'd196) ? 9'd0 : row + 9'd1;
            end else begin
                col = col + 1;
            end
        end
    end

    // ---- capture, keyed on the DUT's OWN row/col (the TB's row/col are
    //      phase-shifted from the DUT's; keying on the DUT removes the
    //      offset). Window: rows 148..167 (20 rows: line 1 at 150..156,
    //      line 2 at 159..165 plus margin). PBM value: 1 = white pixel,
    //      0 = anything else (dim asserted separately on known pixels).
    integer fA, fB;
    reg [559:0] pxline;
    wire [7:0] drow = dut.gen_wovl.row;
    wire [9:0] dcol = dut.gen_wovl.col;
    reg  [7:0] drow_d = 0;
    integer linesA, linesB;
    reg captureA, captureB;
    initial begin
        fA = $fopen("woz_ovl_render_A.pbm");
        $fwrite(fA, "P1 560 20 ");
        fB = $fopen("woz_ovl_render_B.pbm");
        $fwrite(fB, "P1 560 20 ");
        linesA = 0; linesB = 0;
        captureA = 1; captureB = 0;
    end
    // ascii region dump (X0..X0+209 = 35 chars)
    task dump_row(input [11:0] which);
        integer b;
        begin
            if (which == 0) begin
                $fwrite(fA, "A ");
                for (b = 0; b < 210; b = b + 1)
                    $fwrite(fA, "%c", pxline[10'(4 + b)] ? 8'h23 : 8'h2e);
                $fwrite(fA, "\n");
            end else begin
                $fwrite(fB, "B ");
                for (b = 0; b < 210; b = b + 1)
                    $fwrite(fB, "%c", pxline[10'(4 + b)] ? 8'h23 : 8'h2e);
                $fwrite(fB, "\n");
            end
        end
    endtask
    always @(posedge clk) begin
        if (!reset && !hbl && drow >= 8'd148 && drow <= 8'd167
            && dcol != 10'd0)
            pxline[dcol] <= (rgb_out == 24'hFFFFFF);
        if (hbl && !vbl && drow_d >= 8'd148 && drow_d <= 8'd167 && drow_d != drow) begin
            if (captureA && linesA < 20) begin
                for (integer b = 0; b < 560; b = b + 1)
                    $fwrite(fA, "%d", pxline[b]);
                $fwrite(fA, " ");
                dump_row(0);
                linesA = linesA + 1;
            end
            if (captureB && linesB < 20) begin
                for (integer b = 0; b < 560; b = b + 1)
                    $fwrite(fB, "%d", pxline[b]);
                $fwrite(fB, " ");
                dump_row(1);
                linesB = linesB + 1;
            end
        end
        drow_d <= drow;
    end

    // ---- exact-pixel color asserts:
    //   line 2, slot 0 (X) center pixel: row 162 (ROW1+3), col X0+2 = 6
    //     (X glyph row 3 = 00100 -> ccol 2). Phase A: DIM 0x606060.
    //     Phase B: WHITE 0xFFFFFF.
    //   line 1, 'T' top-left pixel: row 150, col X0 = 4 (T row0 = 11111).
    //     Both phases: WHITE.
    reg [23:0] pxX_a, pxX_b, pxT_a, pxT_b;
    reg        sX_a, sX_b, sT_a, sT_b;
    always @(posedge clk) begin
        if (!reset) begin
            if (!hbl && drow == 8'd162 && dcol == 10'd6) begin
                if (captureA && !sX_a) begin sX_a <= 1'b1; pxX_a <= rgb_out; end
                if (captureB && !sX_b) begin sX_b <= 1'b1; pxX_b <= rgb_out; end
            end
            if (!hbl && drow == 8'd150 && dcol == 10'd4) begin
                if (captureA && !sT_a) begin sT_a <= 1'b1; pxT_a <= rgb_out; end
                if (captureB && !sT_b) begin sT_b <= 1'b1; pxT_b <= rgb_out; end
            end
        end
    end

    // ---- phase control
    initial begin
        // Phase A: all quiet -> nothing may latch. Run ~2.2 frames so any
        // near-threshold counter could have fired (L needs 42954 ticks ~=
        // 0.33 frame; give it room) while the window captures one frame.
        wait (linesA == 20);
        $fclose(fA);
        captureA = 0;

        // Phase B: arm K first (S=4 held > 1 s), then the full fault set.
        ctrl_state = 4'd4;
        repeat (20000) @(posedge clk);          // > TH_LK1 (14318)
        trk_req    = 8'd35;                      // X: >= TMAX; L: != trk_cach
        ctrl_state = 4'd5;                       // E, 5 now; D after TH_RD10
        blk_cnt    = 6'd0;                       // E: empty track
        motor      = 1'b1;                       // M after TH_M10
        active     = 1'b1;                       // F: A high while R frozen
        // cpu_reads stays constant -> no r_chg -> cnt_frz runs
        repeat (200000) @(posedge clk);         // > TH_FRZ/TH_RD10/TH_M10
        fbits_check;
        captureB = 1;
        wait (linesB == 20);
        $fclose(fB);

        // ---- verdicts
        begin : check
            integer fails;
            fails = 0;
            if (!sX_a || !sX_b || !sT_a || !sT_b) begin
                $display("FAIL: pixel not sampled (X_a=%b X_b=%b T_a=%b T_b=%b)",
                         sX_a, sX_b, sT_a, sT_b);
                fails = fails + 1;
            end
            if (pxX_a !== 24'h606060) begin
                $display("FAIL: phase A flag pixel not DIM: %h", pxX_a); fails = fails + 1;
            end
            if (pxX_b !== 24'hFFFFFF) begin
                $display("FAIL: phase B flag pixel not WHITE: %h", pxX_b); fails = fails + 1;
            end
            if (pxT_a !== 24'hFFFFFF) begin
                $display("FAIL: phase A line-1 pixel not WHITE: %h", pxT_a); fails = fails + 1;
            end
            if (pxT_b !== 24'hFFFFFF) begin
                $display("FAIL: phase B line-1 pixel not WHITE: %h", pxT_b); fails = fails + 1;
            end
            if (fails == 0) $display("WOZ-OVL-RENDER PASS (line 2: 8 flags, dim/white verified)");
            else            $display("WOZ-OVL-RENDER FAIL (%0d)", fails);
        end
        $finish;
    end

    // latched-flag check (called after phase-B dwell): all 8 must be set
    task fbits_check;
        begin
            if ({dut.gen_wovl.f_x, dut.gen_wovl.f_l, dut.gen_wovl.f_f,
                 dut.gen_wovl.f_k, dut.gen_wovl.f_d, dut.gen_wovl.f_m,
                 dut.gen_wovl.f_e, dut.gen_wovl.f_5} !== 8'hFF)
                $display("FAIL: flags not all latched: X=%b L=%b F=%b K=%b D=%b M=%b E=%b 5=%b",
                         dut.gen_wovl.f_x, dut.gen_wovl.f_l, dut.gen_wovl.f_f,
                         dut.gen_wovl.f_k, dut.gen_wovl.f_d, dut.gen_wovl.f_m,
                         dut.gen_wovl.f_e, dut.gen_wovl.f_5);
            else
                $display("FLAGS-ALL-LATCHED OK");
        end
    endtask

endmodule
