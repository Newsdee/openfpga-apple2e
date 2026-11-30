//
// tb_joy_swap.sv - STEP 1 of docs/PLAN_JOYSTICK_RELATIVE_MODES_2026-11-30.md
//
// Proves the "Swap paddle X/Y" routing by measuring GUEST-VISIBLE PDL0/PDL1
// pulse lengths through the real pdl_timer, for swap off and swap on.
//
// Why a glue replica instead of the full top: the swap mux is three continuous
// assignments plus one port connection inside apf_stream_video_top.v.  The only
// harness that elaborates that file is tb_pocket_boot, whose PDL_STROBE comes
// from real guest $C07x reads - data-dependent timing, so no deterministic
// length.  Here BOTH pdl_timer instances are the real module, and pdl_timer.v
// is untouched by step 1: the "oracle" instance is literally the pre-edit
// wiring (pdl_timer fed the pre-swap pair), the candidate is the same module
// behind the new mux.  That makes this a real differential test rather than a
// tautology - the oracle pins the candidate against pre-edit behaviour, and the
// documented donor formula pins the oracle.
//
// Covered plan gates:
//   "Right lengthens PDL0 normally and PDL1 when swapped; Down lengthens PDL1
//    normally and PDL0 when swapped.  The untouched channel stays centered."
//   "the two guest pulse lengths must exchange exactly"
//   "Check endpoints including Y=-128, X override and release, and swap toggled
//    at a nonzero position"
//   "Apply it to both Absolute and all Relative modes" (Absolute + held-position
//    relative values are exercised here; the D-pad/analog merge is upstream of
//    the mux and unchanged)
//
// Donor formula (pdl_timer.v, independently verified by tb_paddle_gameport):
//   reload = 2800 + 22 * signed(byte);  <0 -> 0,  >=5590 -> 5650
//   8'h00 -> 2800   8'h7F -> 5594->5650   8'h80 -> 0   8'h81 -> 6
//   8'h02 -> 2844   8'h03 -> 2866         8'h09 -> 2998
// The absolute count is sampled one tick after the reload edge, so the formula
// check carries a small tolerance (same style as tb_paddle_gameport's +/-3);
// the OFF-BY-EXACT comparisons below are the load-bearing assertions.
//
`timescale 1ns/10ps
module tb_joy_swap;

    localparam integer TOL     = 4;        // formula sanity tolerance (tick alignment)
    localparam integer WINDOW  = 6100;     // > 5650 so a max-length window is covered

    reg         clk  = 1'b0;
    reg         tick;
    reg         pdl_strobe = 1'b0;

    // ------------------------------------------------------------------
    // Candidate inputs (raw, pre-glue) + a replica of the top's routing
    // ------------------------------------------------------------------
    reg  [7:0]  x_raw, y_raw;              // joy_an out of joystick_input
    reg         centre_ovr = 1'b0;         // face-X centre override (joy[6] & joy_enable)
    reg         swap       = 1'b0;         // "Swap paddle X/Y" menu bit

    // ---- REPLICA: verbatim from src/fpga/core/apple2e/apf_stream_video_top.v ----
    wire [15:0] joy_an_eff = centre_ovr ? 16'h0000 : {x_raw, y_raw};
    wire [7:0]  joy_y_pdl  = (joy_an_eff[7:0] == 8'h80) ? 8'h7F
                                                        : (~joy_an_eff[7:0] + 8'h01);
    wire [15:0] joy_an_pdl   = {joy_an_eff[15:8], joy_y_pdl};
    wire [15:0] joy_an_route = swap ? {joy_an_pdl[7:0], joy_an_pdl[15:8]} : joy_an_pdl;
    // ---------------------------------------------------------------------------

    wire cd0, cd1, od0, od1;

    pdl_timer u_dut (                      // what the guest sees now (behind the mux)
        .clk(clk), .tick(tick), .pdl_strobe(pdl_strobe),
        .joy_an(joy_an_route), .joyx(cd0), .joyy(cd1)
    );
    pdl_timer u_oracle (                   // pre-edit wiring: fed the pre-swap pair
        .clk(clk), .tick(tick), .pdl_strobe(pdl_strobe),
        .joy_an(joy_an_pdl), .joyx(od0), .joyy(od1)
    );

    always #5 clk = ~clk;
    reg [1:0] tickcnt = 2'd0;
    always @(posedge clk) tickcnt <= tickcnt + 2'd1;
    assign tick = (tickcnt == 2'd1);       // 4-phase tick (one clk high per four)

    integer fails = 0;

    // Strobe overlapping a tick rising edge (same task as tb_paddle_gameport).
    task automatic strobe_aligned;
        begin
            wait (tickcnt == 2'd3);
            @(posedge clk);
            pdl_strobe = 1'b1;
            repeat (3) @(posedge clk);
            pdl_strobe = 1'b0;
        end
    endtask

    // Count high ticks on all four channels in ONE arm.  Module-scope wire refs
    // are deliberate: a task input port snapshots the value at call time (LRM)
    // and never sees a transition.
    integer n_d0, n_d1, n_o0, n_o1;
    integer r1_d0, r1_d1;             // stash for the repeatability cases
    task automatic count_all;
        integer i;
        begin
            n_d0 = 0; n_d1 = 0; n_o0 = 0; n_o1 = 0;
            @(negedge clk);
            for (i = 0; i < WINDOW; i = i + 1) begin
                @(posedge tick);
                if (cd0 === 1'b1) n_d0 = n_d0 + 1;
                if (cd1 === 1'b1) n_d1 = n_d1 + 1;
                if (od0 === 1'b1) n_o0 = n_o0 + 1;
                if (od1 === 1'b1) n_o1 = n_o1 + 1;
            end
        end
    endtask

    task automatic settle;
        integer i;
        begin
            for (i = 0; i < WINDOW + 30; i = i + 1) @(posedge tick);
        end
    endtask

    task automatic ck_exact(input integer got, input integer exp, input [1023:0] msg);
        begin
            if (got !== exp) begin
                fails = fails + 1;
                $display("F %0s: got %0d want exactly %0d", msg, got, exp);
            end
        end
    endtask

    task automatic ck_range(input integer got, input integer lo, input integer hi,
                            input [1023:0] msg);
        begin
            if (got < lo || got > hi) begin
                fails = fails + 1;
                $display("F %0s: got %0d want %0d..%0d", msg, got, lo, hi);
            end
        end
    endtask

    // reload value the formula predicts for a paddle byte (before sampling skew)
    function integer formula(input [7:0] b);
        integer v;
        begin
            v = 2800 + 22 * $signed(b);
            if (v < 0)         v = 0;
            else if (v >= 5590) v = 5650;
            formula = v;
        end
    endfunction

    // One case: apply inputs, arm once, measure, assert.
    //   exp_y_pdl: the byte the Y axis must occupy after the polarity fix
    //   d0/d1 expected as FORMULA values; the exchange assertions are exact.
    task automatic run_case(input [255:0] name,
                            input [7:0] xr, input [7:0] yr, input sw,
                            input integer exp_pdl_x, input integer exp_pdl_y,
                            input integer require_distinct);
        integer f_x, f_y;
        begin
            x_raw = xr;  y_raw = yr;  swap = sw;
            strobe_aligned;
            count_all;
            settle;

            $display("   %0s | xr=%02x yr=%02x swap=%0b | cand PDL0=%0d PDL1=%0d | oracle PDL0=%0d PDL1=%0d",
                     name, xr, yr, sw, n_d0, n_d1, n_o0, n_o1);

            // 0. EXACT byte assertion - the strongest check here: with swap off the
            //    pair reaching pdl_timer must be bit-identical to the pre-edit pair;
            //    with swap on the two bytes must be transposed and nothing else.
            if (sw === 1'b0) begin
                ck_exact(joy_an_route, joy_an_pdl, {name, ": swap OFF must route identical bytes"});
            end else begin
                ck_exact(joy_an_route, {joy_an_pdl[7:0], joy_an_pdl[15:8]},
                         {name, ": swap ON must route exactly the transposed bytes"});
            end

            // 1. oracle == documented donor formula (pins pdl_timer behaviour)
            ck_range(n_o0, exp_pdl_x - TOL, exp_pdl_x + TOL, {name, ": oracle PDL0 vs formula"});
            ck_range(n_o1, exp_pdl_y - TOL, exp_pdl_y + TOL, {name, ": oracle PDL1 vs formula"});

            // 2. the load-bearing differential: candidate vs oracle
            if (sw === 1'b0) begin
                ck_exact(n_d0, n_o0, {name, ": swap OFF PDL0 must equal pre-edit"});
                ck_exact(n_d1, n_o1, {name, ": swap OFF PDL1 must equal pre-edit"});
            end else begin
                ck_exact(n_d0, n_o1, {name, ": swap ON  PDL0 must carry PDL1's window"});
                ck_exact(n_d1, n_o0, {name, ": swap ON  PDL1 must carry PDL0's window"});
            end

            // 3. guard against a vacuous pass: the two windows must differ
            if (require_distinct) begin
                if (n_o0 === n_o1) begin
                    fails = fails + 1;
                    $display("F %0s: both windows equal (%0d) - the exchange assertion is vacuous", name, n_o0);
                end
                f_x = 0; f_y = 0;
            end
        end
    endtask

    initial begin : main
        x_raw = 8'h00;  y_raw = 8'h00;  swap = 1'b0;
        repeat (8) @(posedge clk);

        // ==================================================================
        // A. Baseline: swap OFF must be byte-for-byte the pre-edit routing,
        //    and the absolute-mode endpoints must follow the formula.
        // ==================================================================
        $display("A: swap OFF == pre-edit routing; formula endpoints");
        run_case("A1 both centred",        8'h00, 8'h00, 1'b0, 2800, 2800, 0);
        run_case("A2 Right X=+127",        8'h7F, 8'h00, 1'b0, 5650, 2800, 1);
        run_case("A3 Down Y=-127",         8'h00, 8'h81, 1'b0, 2800, 5650, 1);
        run_case("A4 Up Y=+127 (short)",   8'h00, 8'h7F, 1'b0, 2800, 6,    1);
        run_case("A5 Y end-stop 8'h80",    8'h00, 8'h80, 1'b0, 2800, 5650, 1);
        run_case("A6 X hard stop 8'h80",   8'h80, 8'h00, 1'b0, 0,    2800, 1);
        run_case("A7 X=-127 (short)",      8'h81, 8'h00, 1'b0, 6,    2800, 1);

        // ==================================================================
        // B. Swap ON transposes the GUEST channels: the window that was on
        //    PDL0 must appear on PDL1 with the identical tick count.
        //    (Right lengthens PDL1, Down lengthens PDL0.)
        // ==================================================================
        $display("B: swap ON exchanges the two guest windows exactly");
        run_case("B1 Right -> PDL1",       8'h7F, 8'h00, 1'b1, 5650, 2800, 1);
        run_case("B2 Down  -> PDL0",       8'h00, 8'h81, 1'b1, 2800, 5650, 1);
        run_case("B3 Up    -> PDL0 short", 8'h00, 8'h7F, 1'b1, 2800, 6,    1);
        run_case("B4 distinct pair",       8'h7F, 8'h02, 1'b1, 5650, 2756, 1);
        run_case("B5 Left  -> PDL1 short", 8'h81, 8'h00, 1'b1, 6,    2800, 1);
        run_case("B6 hard stop -> PDL1",   8'h80, 8'h00, 1'b1, 0,    2800, 1);

        // ==================================================================
        // C. The untouched channel stays centred while the other moves, in
        //    both swap states (i.e. the transpose moves one axis, it does
        //    not smear a deflection across both).
        // ==================================================================
        $display("C: untouched channel stays centred");
        run_case("C1 Y centred, X moved",  8'h7F, 8'h00, 1'b1, 5650, 2800, 1);
        run_case("C2 X centred, Y moved",  8'h00, 8'h02, 1'b1, 2800, 2756, 1);

        // ==================================================================
        // D. The mux sits AFTER the centre override and AFTER the Y
        //    polarity/end-stop fix: with the override active both channels
        //    read centre even when the raw bytes are deflected, and the
        //    remapped end-stop value travels with its own axis.
        // ==================================================================
        $display("D: override and end-stop fix stay upstream of the transpose");
        centre_ovr = 1'b1;
        run_case("D1 override, swap ON",   8'h7F, 8'h02, 1'b1, 2800, 2800, 0);
        run_case("D2 override, swap OFF",  8'h7F, 8'h02, 1'b0, 2800, 2800, 0);
        centre_ovr = 1'b0;
        run_case("D3 Y end-stop travels",  8'h00, 8'h80, 1'b1, 2800, 5650, 1);
        run_case("D4 both end-stops",      8'h80, 8'h80, 1'b1, 0,    5650, 1);

        // ==================================================================
        // E. Relative mode: the accumulator holds a position; the swap must
        //    route that same held byte, never alter it (the plan's "Relative
        //    holds its last paddle position" contract on either channel).
        // ==================================================================
        $display("E: held relative position routes unchanged");
        run_case("E1 held pair, swap OFF", 8'h03, 8'h09, 1'b0, 2866, 2602, 1);
        run_case("E2 held pair, swap ON",  8'h03, 8'h09, 1'b1, 2866, 2602, 1);
        run_case("E3 held negatives",      8'hFD, 8'hF9, 1'b1, 2734, 2954, 1);

        // ==================================================================
        // F. Repeatable: identical repeated writes must not drift.  Run the
        //    same case twice in each swap state and require identical counts.
        // ==================================================================
        $display("F: identical inputs are repeatable");
        // NOTE: count_all() writes n_o0/n_o1 as well, so the stash must live in
        // its own variables - reusing n_o* silently compared pass-2 oracle against
        // pass-2 candidate instead of pass-1 against pass-2.
        x_raw = 8'h7F; y_raw = 8'h02; swap = 1'b1;
        strobe_aligned; count_all; settle;
        r1_d0 = n_d0; r1_d1 = n_d1;             // stash first pass
        x_raw = 8'h7F; y_raw = 8'h02; swap = 1'b1;
        strobe_aligned; count_all; settle;
        $display("   F1 repeat swap ON: pass1 PDL0=%0d PDL1=%0d -> pass2 PDL0=%0d PDL1=%0d",
                 r1_d0, r1_d1, n_d0, n_d1);
        ck_exact(n_d0, r1_d0, "F1 repeat pass PDL0 must match");
        ck_exact(n_d1, r1_d1, "F1 repeat pass PDL1 must match");

        x_raw = 8'h7F; y_raw = 8'h02; swap = 1'b0;
        strobe_aligned; count_all; settle;
        r1_d0 = n_d0; r1_d1 = n_d1;
        x_raw = 8'h7F; y_raw = 8'h02; swap = 1'b0;
        strobe_aligned; count_all; settle;
        $display("   F2 repeat swap OFF: pass1 PDL0=%0d PDL1=%0d -> pass2 PDL0=%0d PDL1=%0d",
                 r1_d0, r1_d1, n_d0, n_d1);
        ck_exact(n_d0, r1_d0, "F2 repeat pass PDL0 must match");
        ck_exact(n_d1, r1_d1, "F2 repeat pass PDL1 must match");

        if (fails == 0)
            $display("JOY SWAP PASS: swap OFF identical to pre-edit (A); swap ON exchanges PDL0/PDL1 windows exactly (B,C); override+end-stop upstream of the mux (D); held positions routed unchanged (E); repeatable (F)");
        else
            $fatal(1, "JOY SWAP FAIL: %0d errors", fails);
        $finish;
    end

    initial begin
        #200_000_000;
        $fatal(1, "JOY SWAP FAIL: watchdog (sim time)");
    end

endmodule
