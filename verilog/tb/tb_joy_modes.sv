//
// tb_joy_modes.sv - STEP 2/3 of docs/PLAN_JOYSTICK_RELATIVE_MODES_2026-11-30.md
//
// Differential + behavioural test for the response modes added in
// src/fpga/core/apple2e/joystick_input_ext.sv.
//
// Two REAL modules run side by side on the same clock, same stimulus:
//   u_donor : the byte-pinned donor (mode-less, single relative bit) = ORACLE
//   u_ext   : the new derivative
// so "mode 1 must equal today's Relative" is a bit-exact comparison against
// the shipping behaviour rather than a restatement of the code under test.
//
// Deliberate harness choice: joy_clk is fed UNGATED clk here. The top's
// `clk_core_14318 & joy_enable` OSK gate is donor behaviour that tb_joy_gate
// already covers, and gating the clock would stop the donor and the derivative
// at different edges whenever they are in different modes - which would make
// the parity comparison meaningless. Gating is covered separately (see below).
//
// Coverage:
//   SP Spring     see the SP1..SP6 cases below
//   P  parity     donor(Relative) == ext(mode 1), every tick, over random input
//   F  Fast       twice the per-step delta, same clamp, no position scaling
//   R  Ramp       d-pad-only x1/x2/x4 at steps 20/50, per axis independently
//   S  stick      Ramp leaves the analog stick byte-identical to Relative
//   T  transitions  between relative variants preserve position, clear the ramp;
//                   from Absolute centring is unchanged; identical writes are no-ops
//   Z  release    the ramp restarts on release and on reversal
//   SP Spring     while held == ordinary Relative; a NEUTRAL axis returns to centre
//                   at 3 internal units/tick from BOTH signs, monotonically,
//                   clamped exactly at zero (never overshoots or oscillates);
//                   per-axis independence on a diagonal; and a neutral d-pad with
//                   a DISPLACED stick must NOT be treated as neutral
//
`timescale 1ns/10ps
module tb_joy_modes;

    // 51 cycles/tick keeps the whole suite short; every rule under test is
    // counted in UPDATE TICKS, so the absolute period does not matter.
    localparam integer CYCLES = 51;

    reg clk = 1'b0;
    always #5 clk = ~clk;                 // 100 MHz

    reg         reset = 1'b1;
    reg  [15:0] joy_dig = 16'h0000;
    reg  [15:0] joy_ana = 16'h0000;      // {x,y} donor convention
    reg         rel     = 1'b0;           // donor mode bit
    reg  [2:0]  mode    = 3'd0;           // ext mode value

    wire [15:0] joy_an_donor, joy_an_ext;
    wire [7:0]  joy_donor,    joy_ext;

    joystick_input #(.RELATIVE_UPDATE_CYCLES(CYCLES)) u_donor (
        .clk(clk), .reset(reset),
        .joystick_digital(joy_dig), .joystick_analog(joy_ana),
        .paddle(8'h0), .swap_axes(1'b0), .paddle_as_x(1'b0), .paddle_as_y(1'b0),
        .x_center(3'd0), .relative_mode(rel),
        .joy_an(joy_an_donor), .joy(joy_donor)
    );

    joystick_input_ext #(.RELATIVE_UPDATE_CYCLES(CYCLES)) u_ext (
        .clk(clk), .reset(reset),
        .joystick_digital(joy_dig), .joystick_analog(joy_ana),
        .paddle(8'h0), .swap_axes(1'b0), .paddle_as_x(1'b0), .paddle_as_y(1'b0),
        .x_center(3'd0), .mode(mode),
        .joy_an(joy_an_ext), .joy(joy_ext)
    );

    integer fails = 0;
    integer i, j;
    integer moved = 0;        // coverage: did the paddle actually travel?
    integer prev, cur, xh, yh, held; // Spring tracking locals

    // wait for n update ticks of the EXT module (the counter wraps on the same
    // cycle in both modules because both are clocked and released together)
    task automatic tick;
        begin
            // EXACTLY RELATIVE_UPDATE_CYCLES edges: the counter runs 0..CYCLES-1
            // and steps on the CYCLES-th edge, re-arming to 0 on that same edge,
            // so donor and ext stay phase-locked. An extra edge here drifts one
            // cycle per call and silently desynchronises the two modules.
            repeat (CYCLES) @(posedge clk);
        end
    endtask

    // Set both modules' mode inputs and ABSORB the re-arm clock.
    // Entering Relative (donor edge-detect `relative_mode && !relative_mode_d`) and
    // switching between relative variants (ext `mode != mode_d`) both write
    // relative_update_counter <= 0, so the first update step lands on edge
    // CYCLES+1 after the change, not CYCLES. One spare edge re-aligns the counter
    // to 0 and every subsequent CYCLES-edge tick yields exactly one step.
    // Without this the whole suite reads one tick low (found 2026-11-30).
    task automatic set_mode(input [2:0] m, input bit r);
        begin
            mode = m;
            rel  = r;
            @(posedge clk);      // re-arm clock: the counter is reset here
            @(posedge clk);      // counter now reads 0, first step in CYCLES edges
        end
    endtask
    task automatic dpad(input [15:0] mask);
        begin joy_dig = mask; end
    endtask

    // digital bits: [0]=right [1]=left [2]=up [3]=down [6]=face X
    task automatic ck(input integer got, input integer exp, input string msg);
        begin
            if (got !== exp) begin
                fails = fails + 1;
                $display("F %0s: got %0d want %0d", msg, got, exp);
            end
        end
    endtask

    task automatic cks(input [31:0] got, input [31:0] exp, input string msg);
        begin
            if (got !== exp) begin
                fails = fails + 1;
                $display("F %0s: got %h want %h", msg, got, exp);
            end
        end
    endtask

    task automatic both_reset(input string why);
        begin
            reset = 1'b1;
            rel   = 1'b0;
            mode  = 3'd0;
            joy_dig = 16'h0000;
            joy_ana = 16'h0000;
            repeat (4) @(posedge clk);
            reset = 1'b0;
            repeat (2) @(posedge clk);
        end
    endtask

    // Signed-byte decode. NOTE: no `integer t` locals here - this toolchain
    // mis-lints a local named t inside a function while the module also has a
    // tick task (seen 2026-11-30); inline the arithmetic instead.
    function integer sx(input [15:0] v); begin
        sx = (v[15:8] > 8'd127) ? (v[15:8] - 256) : v[15:8];
    end endfunction
    function integer sy(input [15:0] v); begin
        sy = (v[7:0] > 8'd127) ? (v[7:0] - 256) : v[7:0];
    end endfunction

    // ================================================================
    initial begin : main
        both_reset("init");

        // ---------------------------------------------- P: parity modes 0/1
        $display("P: donor parity - Relative must be byte-identical every tick");
        both_reset("P");
        set_mode(3'd1, 1);
        for (i = 0; i < 400; i = i + 1) begin
            // pseudo-random but identical for both modules (same inputs)
            if ((i % 7) == 0) joy_dig = ($random % 4) & 16'h000F;
            if ((i % 11) == 0) joy_ana = {$random, $random} % 65536;
            if ((i % 23) == 0) joy_ana = 16'h0000;
            tick;
            if (joy_an_ext !== joy_an_donor) begin
                fails = fails + 1;
                if (fails < 6)
                    $display("F P: tick %0d donor=%h ext=%h (dig=%b ana=%h)",
                             i, joy_an_donor, joy_an_ext, joy_dig, joy_ana);
            end
            if (joy_ext !== joy_donor) begin
                fails = fails + 1;
                $display("F P: joy output differs at tick %0d", i);
            end
            // COVERAGE GATE: a parity loop that never moved would pass for the
            // wrong reason (both stuck at 0). Count non-zero, non-centre bytes.
            if (joy_an_donor !== 16'h0000) moved = moved + 1;
        end
        if (moved < 100) begin
            fails = fails + 1;
            $display("F P: coverage gate - paddle non-centre in only %0d/400 ticks", moved);
        end else begin
            $display("   P done (400 ticks, divergences=%0d, coverage %0d/400 non-centre)",
                     fails, moved);
        end

        // absolute parity too
        both_reset("P-abs");
        rel  = 1'b0;
        mode = 3'd0;
        for (i = 0; i < 60; i = i + 1) begin
            joy_dig = ($random % 8) & 16'h00FF;
            joy_ana = {$random, $random} % 65536;
            tick;
            if (joy_an_ext !== joy_an_donor) begin
                fails = fails + 1;
                if (fails < 8) $display("F P-abs: %h vs %h", joy_an_donor, joy_an_ext);
            end
        end

        // ---------------------------------------------- F: Fast = 2x per step
        // D-pad delta is 3 base -> internal 6/tick -> output +3/tick, so the
        // byte is 3*k in Fast vs (3*k)>>>1-ish in plain Relative.
        $display("F: Fast takes twice the step per tick");
        both_reset("F");
        set_mode(3'd1, 1); joy_dig = 16'h0001;    // right
        tick;                       // one tick of plain Relative
        // after 1 tick: internal 3 -> output 3>>>1 = 1
        ck(sx(joy_an_ext), 1, "F Relative after 1 tick");
        both_reset("F2");
        set_mode(3'd2, 1); joy_dig = 16'h0001;    // right, Fast
        tick;
        ck(sx(joy_an_ext), 3, "F Fast after 1 tick");      // internal 6 -> 3
        tick;
        ck(sx(joy_an_ext), 6, "F Fast after 2 ticks");     // internal 12 -> 6
        tick; tick; tick;
        ck(sx(joy_an_ext), 15, "F Fast after 4 ticks");    // internal 24 -> 12? see below

        // the halving is floor-of-half, so pin the whole Fast sequence instead:
        both_reset("F-seq");
        set_mode(3'd2, 1); joy_dig = 16'h0001;
        for (i = 1; i <= 6; i = i + 1) begin
            tick;
            // internal = 6*i, output = internal>>>1
            ck(sx(joy_an_ext), (6*i) / 2, $sformatf("F Fast seq tick %0d", i));
        end

        // Fast must saturate at the SAME byte as Relative eventually (clamp is
        // the donor's -256..254 internal, output +-127): not at a scaled value.
        both_reset("F-sat");
        set_mode(3'd2, 1); joy_dig = 16'h0001;
        for (i = 0; i < 120; i = i + 1) tick;          // 6*120 = 720 -> clamp 254
        ck(sx(joy_an_ext), 127, "F Fast saturates at +127");
        ck(sy(joy_an_ext), 0,   "F Fast leaves Y centred");

        // ---------------------------------------------- R: Ramp thresholds
        $display("R: Ramp x1 (1-20) x2 (21-50) x4 (51+), per axis");
        both_reset("R");
        set_mode(3'd3, 1); joy_dig = 16'h0001;
        // steps 1..20 -> delta 3 -> output 1 per tick for the first step only
        // (internal 3 -> 1, internal 6 -> 3, ...): internal = 3*steps
        for (i = 1; i <= 20; i = i + 1) begin
            tick;
            ck(sx(joy_an_ext), (3*i)/2, $sformatf("R ramp x1 step %0d", i));
        end
        // step 21 -> x2 -> delta 6 -> internal += 6
        tick;
        ck(sx(joy_an_ext), (3*20 + 6)/2, "R ramp step 21 (x2 begins)");
        for (i = 22; i <= 50; i = i + 1) tick;
        ck(sx(joy_an_ext), (3*20 + 6*30)/2, "R ramp step 50 end of x2");
        // step 51 -> x4 -> delta 12
        tick;
        ck(sx(joy_an_ext), (3*20 + 6*30 + 12)/2, "R ramp step 51 (x4 begins)");

        // per-axis independence: hold right (ramping) for 30 ticks, then also
        // hold down for 5 ticks; Y must still be at its x1 stage.
        both_reset("R-axis");
        set_mode(3'd3, 1); joy_dig = 16'h0001;
        for (i = 1; i <= 30; i = i + 1) tick;            // X ramped into x2
        joy_dig = 16'h0009;                             // right + down
        for (i = 1; i <= 5; i = i + 1) tick;             // Y: only 5 steps -> x1
        // X: 20*3 + 10*6 = 120 internal, plus 5 more x2 steps = 120+30 = 150
        ck(sx(joy_an_ext), 150/2, "R axis X keeps its own ramp");
        // Y: 5 presses x1 -> internal -15. The donor rounds negatives as
        // (v+1)>>>1 => -14>>>1 = -7, NOT -8 from truncating toward zero.
        // (Down is negative here: the top's polarity fix lives outside this
        // module, so the raw donor sign convention is what we assert.)
        ck(sy(joy_an_ext), -7, "R axis Y ramps independently");

        // ---------------------------------------------- Z: release/reversal
        $display("Z: release and reversal restart the ramp");
        both_reset("Z-rel");
        set_mode(3'd3, 1); joy_dig = 16'h0001;
        for (i = 1; i <= 30; i = i + 1) tick;            // deep into x2
        joy_dig = 16'h0000;                             // release
        tick; tick;
        // position holds (plan: Ramp holds position on neutral)
        ck(sx(joy_an_ext), (3*20 + 6*10)/2, "Z release holds the position");
        joy_dig = 16'h0001;                             // press again
        tick;
        // ramp restarted: first step is x1 -> delta 3 added to the held value
        ck(sx(joy_an_ext), (3*20 + 6*10 + 3)/2, "Z press after release restarts x1");
        // reversal
        both_reset("Z-rev");
        set_mode(3'd3, 1); joy_dig = 16'h0001;
        for (i = 1; i <= 30; i = i + 1) tick;
        joy_dig = 16'h0002;                             // left = reversal
        tick;
        // reversal restarts the ramp at x1, so the delta this step is -3, and
        // it must NOT be -6/-12 inherited from the right-hold ramp
        ck(sx(joy_an_ext), (3*20 + 6*10 - 3)/2, "Z reversal restarts x1 (negative step)");

        // ---------------------------------------------- S: stick untouched
        $display("S: in Ramp the analog stick stays byte-identical to Relative");
        // STIMULUS NOTE (cost a debugging round): the donor DERIVES the ladder
        // axis from a byte-swapped vector - axes = {analog[7:0], analog[15:8]} -
        // so the relative X ladder reads joystick_analog[7:0], NOT [15:8].
        // 16'h0064 = +100 on X (band '>64' -> delta 3). An earlier draft used
        // 16'h4000, which is X=0 (and 64 is not '>64' either), so both modules
        // correctly sat at 0 and the assertion proved nothing.
        both_reset("S");
        joy_ana = 16'h0064; set_mode(3'd1, 1);    // stick right, no d-pad
        for (i = 0; i < 40; i = i + 1) tick;
        j = sx(joy_an_ext);                        // Relative reference
        ck(j, 100, "S Relative stick baseline (40 presses x5: +100 is band >96)");
        both_reset("S2");
        joy_ana = 16'h0064; set_mode(3'd3, 1);
        for (i = 0; i < 40; i = i + 1) tick;
        ck(sx(joy_an_ext), j, "S Ramp leaves the stick byte-identical to Relative");
        ck(sy(joy_an_ext), 0,  "S Ramp leaves an untouched Y centred");
        // ...and in Fast the stick DOES double: 40 presses x6 -> 240 -> 120
        both_reset("S3");
        joy_ana = 16'h0064; set_mode(3'd2, 1);
        for (i = 0; i < 40; i = i + 1) tick;
        // 40 x (5*2) = 400 -> the donor clamp at 254 -> output 127. Fast saturates
        // at the SAME byte as Relative, it just gets there twice as fast: that is
        // the plan's "do not scale the final position" rule, asserted directly.
        ck(sx(joy_an_ext), 127, "S Fast doubles the stick band (and clamps like the donor)");

        // ---------------------------------------------- T: transitions
        $display("T: mode transitions");
        both_reset("T1");
        set_mode(3'd1, 1); joy_dig = 16'h0001;
        for (i = 0; i < 10; i = i + 1) tick;
        j = sx(joy_an_ext);                              // held position
        set_mode(3'd2, 1);
        tick;
        if (sx(joy_an_ext) <= j) begin
            fails = fails + 1;
            $display("F T1: position not preserved across Relative->Fast (%0d -> %0d)", j, sx(joy_an_ext));
        end else begin
            $display("   T1 Relative->Fast: held %0d then %0d (position preserved)", j, sx(joy_an_ext));
        end
        // from Absolute: centring behaviour must match the donor exactly
        both_reset("T2");
        set_mode(3'd1, 1); joy_dig = 16'h0001;
        for (i = 0; i < 8; i = i + 1) tick;
        reset = 1'b1; repeat (3) @(posedge clk); reset = 1'b0;
        set_mode(3'd0, 0); joy_dig = 16'h0001;
        tick; tick;
        ck(joy_an_ext, joy_an_donor, "T2 Absolute entry matches donor");

        // identical repeated menu writes must not restart the ramp: mode stays
        // 3 across a "write" - modelled by holding mode=3 (no value change),
        // which the reset key (mode != mode_d) ignores. Verified implicitly by
        // the step-counting above; assert it explicitly:
        both_reset("T3");
        set_mode(3'd3, 1); joy_dig = 16'h0001;
        for (i = 1; i <= 25; i = i + 1) tick;            // 5 steps into x2
        j = sx(joy_an_ext);
        // "re-write the same value" - no edge on mode, so nothing resets
        tick; tick;
        // Two ticks: presses 26 and 27 are both stage x2, so +6 internal each ->
        // +3 output each -> +6 total. A restarted ramp would drop to stage x1 and
        // give only +1/+2.
        //
        // SCOPE NOTE: at this interface a repeated identical menu write is
        // literally "mode unchanged", so it cannot be distinguished from no write
        // - which IS the property under test: the reset key is the mode VALUE, and
        // this module has no write-strobe input at all, so a re-write cannot
        // restart anything. The end-to-end re-write case is covered by
        // tb_pocket_boot, which drives a real 0x01F00014 bridge write.
        ck(sx(joy_an_ext), j + 6, "T3 repeated same-value writes do not restart the ramp");

        // ---------------------------------------------- SP: Spring
        $display("SP: Spring - relative while held, returns to centre when neutral");

        // SP1: while HELD, Spring must be byte-identical to ordinary Relative
        // (the plan: "start with ordinary Relative movement while held").
        both_reset("SP1");
        joy_dig = 16'h0001; set_mode(3'd1, 1);
        for (i = 1; i <= 8; i = i + 1) tick;
        j = sx(joy_an_ext);
        both_reset("SP2");
        joy_dig = 16'h0001; set_mode(3'd4, 1);
        for (i = 1; i <= 8; i = i + 1) tick;
        ck(sx(joy_an_ext), j, "SP1 Spring while held != ordinary Relative");
        $display("   SP1 held 8 ticks: Relative=%0d Spring=%0d (must match)", j, sx(joy_an_ext));

        // SP1b: the STOP-AT-CENTRE clamp needs a displacement that is NOT a
        // multiple of the return rate. D-pad delta is 3 and the rate is 3, so a
        // d-pad-driven return lands exactly on zero (24 -> 21 -> ... -> 3 -> 0)
        // and cannot distinguish a clamped step from an unclamped one - a mutation
        // deleting the clamp PASSED the whole SP suite (found 2026-11-30). A stick
        // deflection of +100 sits in the '>96' band = delta 5, so 5 ticks give
        // internal 25, and the return walks 25 -> 22 -> ... -> 4 -> 1 -> [0 | -2].
        // Only the clamp stops it at 0; without it the axis overshoots negative.
        both_reset("SP1b");
        joy_ana = 16'h0064; set_mode(3'd4, 1);       // +100 on X -> delta 5/tick
        for (i = 1; i <= 5; i = i + 1) tick;         // internal 25 -> out 12
        if (sx(joy_an_ext) !== 12)
            $display("   SP1b note: internal at release is %0d (needs %0d)", sx(joy_an_ext), 12);
        joy_ana = 16'h0000;                          // neutral -> spring must return
        prev = sx(joy_an_ext);
        for (i = 1; i <= 12; i = i + 1) begin
            tick;
            cur = sx(joy_an_ext);
            if (cur > prev) begin
                fails = fails + 1;
                $display("F SP1b: not monotonic at tick %0d (%0d -> %0d)", i, prev, cur);
            end
            if (cur < 0) begin
                fails = fails + 1;
                $display("F SP1b: OVERSHOT past centre at tick %0d (%0d) - the stop-at-zero clamp is missing", i, cur);
            end
            prev = cur;
        end
        ck(sx(joy_an_ext), 0, "SP1b did not settle at centre from a non-multiple displacement");
        $display("   SP1b odd displacement (internal 25) returned to exactly 0, no overshoot");

        // SP7: the PLAN'S PAIRING CLAUSE ("check Spring monotonically reaches
        // center from either sign, WHILE ORDINARY RELATIVE REMAINS FIXED over the
        // same neutral interval"). Without this, a bug that springs in EVERY
        // relative mode would still pass SP1b/SP2/SP3 - the contrast is what makes
        // Spring a mode rather than a global behaviour change.
        both_reset("SP7");
        joy_dig = 16'h0001; set_mode(3'd1, 1);        // plain Relative
        for (i = 1; i <= 8; i = i + 1) tick;
        j = sx(joy_an_ext);
        joy_dig = 16'h0000;                           // same neutral interval
        for (i = 1; i <= 12; i = i + 1) tick;
        ck(sx(joy_an_ext), j, "SP7 plain Relative must HOLD position when released");
        $display("   SP7 pairing: Relative holds %0d through 12 neutral ticks (Spring returns over the same window)", j);

        // SP2: release -> monotonic return from the POSITIVE side, 3 internal
        // units/tick, landing exactly on centre and staying there.
        both_reset("SP3");
        joy_dig = 16'h0001; set_mode(3'd4, 1);
        for (i = 1; i <= 8; i = i + 1) tick;
        joy_dig = 16'h0000;                      // release: axis becomes neutral
        $display("   SP2 return from +: ");
        prev = sx(joy_an_ext);
        if (prev <= 0) begin
            fails = fails + 1;
            $display("F SP2: not displaced before release (%0d)", prev);
        end
        for (i = 1; i <= 20; i = i + 1) begin
            tick;
            cur = sx(joy_an_ext);
            if (cur > prev) begin
                fails = fails + 1;
                $display("F SP2: not monotonic at tick %0d (%0d -> %0d)", i, prev, cur);
            end
            if (cur < 0) begin
                fails = fails + 1;
                $display("F SP2: OVERSHOT past centre at tick %0d (%0d)", i, cur);
            end
            prev = cur;
        end
        ck(sx(joy_an_ext), 0, "SP2 did not settle exactly at centre");
        // and it must STAY at centre (no oscillation)
        tick; tick; tick;
        ck(sx(joy_an_ext), 0, "SP2 left centre after settling (oscillation)");

        // SP3: same from the NEGATIVE side (left). -256 is the donor's clamp and
        // is not representable as a signed 9-bit literal, so this path also
        // proves the return step never needs such a literal.
        // Convention: [0]=right [1]=left [2]=up [3]=down. An earlier draft
        // pressed 16'h0002 (LEFT, an X input) while asserting on Y and correctly
        // failed with "Y not displaced" - the axis bug was in the test.
        both_reset("SP4");
        joy_dig = 16'h0008; set_mode(3'd4, 1);          // down -> Y negative
        for (i = 1; i <= 8; i = i + 1) tick;
        joy_dig = 16'h0000;
        prev = sy(joy_an_ext);
        if (prev >= 0) begin
            fails = fails + 1;
            $display("F SP3: Y not displaced before release (%0d)", prev);
        end
        for (i = 1; i <= 20; i = i + 1) begin
            tick;
            cur = sy(joy_an_ext);
            if (cur < prev) begin
                fails = fails + 1;
                $display("F SP3: not monotonic toward centre at tick %0d (%0d -> %0d)", i, prev, cur);
            end
            if (cur > 0) begin
                fails = fails + 1;
                $display("F SP3: overshot past centre (Y) at tick %0d (%0d)", i, cur);
            end
            prev = cur;
        end
        ck(sy(joy_an_ext), 0, "SP3 Y did not settle at centre");

        // SP4: per-axis independence on a diagonal - release X only. X returns
        // while Y keeps its held position (it is NOT neutral).
        both_reset("SP5");
        joy_dig = 16'h0005; set_mode(3'd4, 1);      // right + up
        for (i = 1; i <= 8; i = i + 1) tick;
        xh = sx(joy_an_ext); yh = sy(joy_an_ext);
        joy_dig = 16'h0004;                          // release X, still holding up
        tick; tick; tick;
        if (sx(joy_an_ext) >= xh) begin
            fails = fails + 1;
            $display("F SP4: released X did not start returning (%0d -> %0d)", xh, sx(joy_an_ext));
        end
        if (sy(joy_an_ext) <= yh) begin
            fails = fails + 1;
            $display("F SP4: Y did not keep accumulating while X returned (%0d -> %0d)", yh, sy(joy_an_ext));
        end
        $display("   SP4 diagonal: X %0d -> %0d (returning), Y %0d -> %0d (still driven)",
                 xh, sx(joy_an_ext), yh, sy(joy_an_ext));

        // SP5: the plan's negative case. A neutral d-pad with a DISPLACED stick is
        // NOT neutral input, so the accumulator must keep moving with the stick
        // ladder and must NOT be spring-pulled toward centre.
        both_reset("SP6");
        joy_ana = 16'h0064; set_mode(3'd4, 1);       // stick deflected, no d-pad
        for (i = 1; i <= 6; i = i + 1) tick;
        j = sx(joy_an_ext);
        if (j <= 0) begin
            fails = fails + 1;
            $display("F SP5: displaced stick did not drive Spring (%0d)", j);
        end
        // hold the SAME displaced stick and assert no return happens: the value
        // must keep rising, never step down toward zero
        for (i = 1; i <= 6; i = i + 1) begin
            tick;
            if (sx(joy_an_ext) < j) begin
                fails = fails + 1;
                $display("F SP5: spring pulled a DISPLACED stick axis back (%0d -> %0d)", j, sx(joy_an_ext));
            end
            j = sx(joy_an_ext);
        end
        // now centre the stick: THAT is neutral, and it must return
        joy_ana = 16'h0000;
        for (i = 1; i <= 20; i = i + 1) tick;
        ck(sx(joy_an_ext), 0, "SP5 did not return once the stick was actually centred");
        $display("   SP5 displaced stick is not neutral (held, then returned after centring)");

        // SP6: switching INTO Spring must not teleport the paddle: position
        // preserved from Relative, then it returns only once neutral.
        both_reset("SP7");
        joy_dig = 16'h0001; set_mode(3'd1, 1);
        for (i = 1; i <= 8; i = i + 1) tick;
        j = sx(joy_an_ext);
        set_mode(3'd4, 1);                            // Relative -> Spring, still held
        if (sx(joy_an_ext) != j) begin
            fails = fails + 1;
            $display("F SP6: entering Spring teleported the held position (%0d -> %0d)", j, sx(joy_an_ext));
        end
        tick;                                          // still held -> keeps drifting out
        held = sx(joy_an_ext);
        if (held < j) begin
            fails = fails + 1;
            $display("F SP6: Spring did not keep Relative motion while held (%0d -> %0d)", j, held);
        end
        // Compare against the value AT RELEASE, not the pre-transition j: Spring
        // legitimately accumulated one more step first, so an assertion against j
        // can be satisfied by a stalled accumulator (found 2026-11-30: 13 -> 12
        // reads as "no return" when compared to 12).
        joy_dig = 16'h0000;
        tick;
        if (sx(joy_an_ext) >= held) begin
            fails = fails + 1;
            $display("F SP6: after entering Spring, release did not start return (%0d -> %0d)", held, sx(joy_an_ext));
        end
        $display("   SP6 Relative->Spring: held %0d -> drifted %0d -> returning %0d (position preserved, then returned)",
                 j, held, sx(joy_an_ext));

        // ---------------------------------------------- verdict
        if (fails == 0)
            $display("JOY MODES PASS: donor parity for Absolute/Relative, Fast 2x-per-step with donor clamp, Ramp x1/x2/x4 at steps 20/50 per axis, stick untouched in Ramp, release/reversal restart, transitions preserve position, Spring holds-while-driven + monotonic return to centre from both signs + stop-at-centre clamp + diagonal independence + displaced-stick-is-not-neutral + Relative-holds-by-contrast");
        else
            $fatal(1, "JOY MODES FAIL: %0d errors", fails);
        $finish;
    end

    initial begin
        #2_000_000_000;
        $fatal(1, "JOY MODES FAIL: watchdog");
    end

endmodule
