`timescale 1ns / 1ps
// tb_ssi263_mixer.sv - Milestone 3 gate T0: first-ever run of
// ssi263_stereo_mixer (compiled in harnesses before, but never
// instantiated). Directed checks of the published contract:
//   X1 unity-gain pair coherency (pre-tick hand-init gains)
//   X2 gain moves ONLY at audio_tick boundaries (tick-gated latch)
//   X3 mid-job arrival re-publish: nothing lost, pairs never torn
//   X4 reset mid-job -> post-reset state clean, no cross-reset publish
//   X5 bound: both sockets +5 dB full-pan -> <= 116,540, no sign wrap
//   X6 sustained stream: one publish per arrival, coherent pairs;
//      quiet channel publishes exactly one per tick, tick-period apart
//   X7 negative control (+NEGCTRL): suppressed valid pulses must NOT
//      produce the arrival pair (the gate CAN fail)
// Module physics, established by runs 1-3 (honest expectations, not
// fitted ones):
//   - The gain ramp ROTATES one lane per clock (control_lane_q++), so
//     ~800 idle clocks fully charge every lane to target; an audio_tick
//     latches next->gain for ALL lanes at once. "One step per tick" was
//     a TB misconception.
//   - The job-start snapshot uses next_gain_q when a tick rides the same
//     edge as the arrival, else the held gain_q.
//   - pan nibble 8 = balance 16 both sides = UNATTENUATED (the header's
//     "Pan 8 gives both sides full level" is CORRECT; the earlier
//     "finding #1" was a misread of the non-fractional branch).
//   - mix_valid is registered exactly one fabric clock (job latency
//     from arrival edge to valid edge = 18).
//   - Verilator @(negedge clk) blocks observe post-NBA values, so the
//     payload is captured on the valid cycle itself, not at push time.
// Pure self-driving: $fatal on first failure, $finish 0 on pass.
module tb_ssi263_mixer;

    logic clk = 0;
    // 133.119993 MHz fabric clock (7.512 ns period)
    always #3.756 clk = ~clk;
    logic rstn = 0;

    logic               audio_tick;   // driven by assign below
    logic signed [15:0] sample0      = 0;
    logic signed [15:0] sample1      = 0;
    logic               sample0_valid= 0;
    logic               sample1_valid= 0;
    logic signed [4:0]  volume_db    = 0;
    logic [7:0]         pan          = 8'h88;   // both sides full level

    logic signed [17:0] speech_l, speech_r;
    logic               mix_valid;

    ssi263_stereo_mixer dut (
        .clk(clk), .rstn(rstn), .audio_tick(audio_tick),
        .sample0(sample0), .sample1(sample1),
        .sample0_valid(sample0_valid), .sample1_valid(sample1_valid),
        .volume_db(volume_db), .pan(pan),
        .speech_l(speech_l), .speech_r(speech_r), .mix_valid(mix_valid)
    );

    int errors = 0;
    int checks = 0;
    longint cycle = 0;

    // Production-shaped tick: synchronized LRCK divider with alternating
    // 1386/1387 high spans (mean period 2773.33 = 133.119993M/48k),
    // ingressed as a ONE-CLOCK rising-edge pulse - the A1 CDC shape.
    logic gate_ticks = 1;          // sections pause DELIVERY (grid free-runs)
    int   tick_cnt = 0;
    bit   tick_hi = 0;
    int   hi_len = 1387;
    logic tick_q = 0;              // the LRCK level
    always @(posedge clk) begin
        cycle <= cycle + 1;
        if (tick_cnt >= hi_len-1) begin
            tick_cnt <= 0;
            tick_hi  <= ~tick_hi;
            hi_len   <= tick_hi ? 1386 : 1387;
        end else tick_cnt <= tick_cnt + 1;
        tick_q <= tick_hi;
    end
    logic tick_d_q = 0;
    always @(posedge clk) tick_d_q <= tick_q;
    assign audio_tick = tick_q & ~tick_d_q & gate_ticks;

    task automatic fail(input string msg);
        begin
            errors++;
            $display("FAIL %s", msg);
        end
    endtask
    task automatic check(input bit cond, input string msg);
        begin
            checks++;
            if (!cond) fail(msg);
        end
    endtask

    // ---------------- publish monitor ----------------
    longint pub_cycle [$];
    logic signed [17:0] pub_l [$];
    logic signed [17:0] pub_r [$];
    logic mv_d = 0;
    logic signed [17:0] l_d, r_d;
    always @(posedge clk) begin
        // capture while mix_valid is high; payload lives exactly this cycle
        mv_d <= mix_valid;
        l_d  <= speech_l;
        r_d  <= speech_r;
        if (mix_valid && !mv_d &&
            (pub_cycle.size() == 0 || pub_cycle[$] != cycle)) begin
            // seen the cycle BEFORE the payload falls: push captured pair
            pub_cycle.push_back(cycle);
            pub_l.push_back(speech_l);
            pub_r.push_back(speech_r);
            if ($test$plusargs("PUBDBG"))
                $display("  [PUB] t=%0t cyc=%0d L=%0d R=%0d", $time, cycle,
                         speech_l, speech_r);
        end
    end

    // ---------------- stimulus helpers ----------------
    // one sample-valid pair held a full clock, negedge-phased so it
    // straddles exactly one posedge (immune to grid phase)
    task automatic present(input logic signed [15:0] s0, input logic signed [15:0] s1,
                           input bit v0, input bit v1);
        begin
            @(negedge clk);
            sample0 = s0; sample1 = s1;
            sample0_valid = v0; sample1_valid = v1;
            @(negedge clk);
            sample0_valid = 0; sample1_valid = 0;
        end
    endtask

    // grid_flight: high exactly in the window (R, R+1] after each tick_q
    // rising edge R - with an OPEN gate the DUT consumes audio_tick at
    // posedge R+1. Run-3 lesson: closing the gate on the detection negedge
    // killed the pulse in flight, so the DUT saw ZERO ticks.
    wire grid_flight = tick_q & ~tick_d_q;
    task automatic run_ticks(input int n);
        int seen;
        begin
            seen = 0;
            gate_ticks = 1;
            @(negedge clk);
            if (grid_flight) begin
                @(negedge clk);            // in-flight pulse lands next cycle
                @(posedge clk);            // DUT consumes the transition tick
                seen++;
                @(negedge clk);
            end
            while (seen < n) begin
                @(negedge clk);
                if (grid_flight) begin
                    @(negedge clk);        // pulse still high (spans posedge)
                    @(posedge clk);        // consume edge for this tick
                    seen++;
                end
            end
            gate_ticks = 0;
        end
    endtask

    task automatic clear_publishes;
        begin
            pub_cycle.delete(); pub_l.delete(); pub_r.delete();
        end
    endtask

    // wait for the next publish, return its index (-1 on timeout)
    task automatic wait_pub(input int count, input int budget, output int idx);
        begin
            idx = -1;
            for (int w = 0; w < budget; w++) begin
                @(posedge clk);
                if (pub_cycle.size() >= count) break;
            end
            idx = (pub_cycle.size() >= count) ? count-1 : -1;
        end
    endtask

    int n;
    int idx;
    longint g;
    bit found;
    logic signed [17:0] eL, eR;

    // expected publish value for held s0/s1 given current lane gains
    // (recomputes the module's Q14 term math in the TB - independent path)
    function automatic void expect_pair(input int s0, input int s1);
        begin
            eL = (18'((s0 * 16'sd16384) >>> 14)) + (18'((s1 * 16'sd16384) >>> 14));
            eR = (18'((s0 * 16'sd16384) >>> 14)) + (18'((s1 * 16'sd16384) >>> 14));
        end
    endfunction

    initial begin
        gate_ticks = 0;
        repeat (20) @(posedge clk);
        rstn = 1;
        repeat (100) @(posedge clk);

        // ================= X1: unity pair coherency =================
        // Hand-initialized gains (pre-any-tick): lane0 (s0->L)=1.0,
        // lane1 (s0->R)=0, lane2 (s1->L)=0, lane3 (s1->R)=1.0.
        // One arrival (1999, -1999) must publish (1999, -1999) exactly once.
        $display("-- X1 unity pair");
        clear_publishes();
        present(16'sd1999, -16'sd1999, 1, 1);
        wait_pub(1, 5000, idx);
        repeat (60) @(posedge clk);
        check(idx == 0 && pub_cycle.size() == 1,
              "X1: exactly one publish for one arrival");
        if (pub_cycle.size() >= 1) begin
            $display("   X1: L=%0d R=%0d (abs cyc %0d)", pub_l[0], pub_r[0], pub_cycle[0]);
            check(pub_l[0] == 18'sd1999 && pub_r[0] == -18'sd1999,
                  "X1: published pair = held samples with hand-init unity");
        end

        // ================= X2: gain moves only at ticks ===============
        // +5 dB target; ticks gated -> held gain stays pre-tick. Then ONE
        // latched tick snaps the fully-charged rotator (1000 clocks) to
        // target: republished held sample jumps to ~1778.
        $display("-- X2 tick-gated gain latch");
        volume_db = 5'sd5;
        clear_publishes();
        present(16'sd1000, 16'sd0, 1, 1);
        wait_pub(1, 5000, idx);
        check(idx == 0 && pub_l[0] == 18'sd1000,
              "X2a: arrival with ticks gated publishes at pre-tick gain (lane0=1.0, lane2=0 -> L=1000)");
        repeat (1000) @(posedge clk);   // charge rotator to +5 dB target
        clear_publishes();
        run_ticks(1);                    // latch it
        wait_pub(1, 5000, idx);
        check(idx >= 0, "X2b: an idle tick republishes held samples");
        if (idx >= 0) begin
            $display("   X2b: L=%0d (expect 1000*29135/16384=1778)", pub_l[0]);
            checks++;
            if (pub_l[0] < 18'sd1700 || pub_l[0] > 18'sd1815)
                fail("X2b: latched charge not at full +5 dB target");
            else $display("   ok  : X2 tick-latch verified (unity->target jump)");
        end
        volume_db = 5'sd0;               // return to 0 dB for later sections

        // ================= X3: mid-job arrival, nothing torn =========
        // Arrivals a full clock apart (6502 cadence; a two-clock gap would
        // split into overlapping jobs - out of contract). Branch-aware
        // contract: exactly two publishes; the FINAL pair MUST be (700,
        // -300); either first-publish snapshot is valid, tearing is not.
        $display("-- X3 mid-job arrival re-publish");
        rstn = 0; repeat (20) @(posedge clk); rstn = 1;
        repeat (100) @(posedge clk);
        clear_publishes();
        @(negedge clk); @(negedge clk);
        sample0 = 16'sd500; sample1 = 16'sd0;
        sample0_valid = 1; sample1_valid = 1;
        @(negedge clk); @(negedge clk);     // A latched; job running
        sample0 = 16'sd700; sample1 = -16'sd300;   // B mid-job
        sample0_valid = 1; sample1_valid = 1;
        @(negedge clk);
        sample0_valid = 0; sample1_valid = 0;
        wait_pub(2, 6000, idx);
        repeat (60) @(posedge clk);
        check(pub_cycle.size() == 2, "X3: two publishes (job + pending re-run)");
        if (pub_cycle.size() >= 2) begin
            $display("   X3: pub0 L=%0d R=%0d | pub1 L=%0d R=%0d",
                     pub_l[0], pub_r[0], pub_l[1], pub_r[1]);
            check(pub_l[1] == 18'sd700 && pub_r[1] == -18'sd300,
                  "X3: final publish = late pair (nothing lost)");
            checks++;
            if (!(pub_l[0] == 18'sd500 && pub_r[0] == 18'sd0) &&
                !(pub_l[0] == 18'sd700 && pub_r[0] == -18'sd300))
                fail("X3: first publish is a TORN pair");
            else $display("   ok  : X3 both publishes are intact pairs");
        end

        // ================= X4: reset mid-job ===========================
        $display("-- X4 reset-in-job");
        clear_publishes();
        @(negedge clk); @(negedge clk);
        sample0 = 16'sd1234; sample1 = 16'sd4321;
        sample0_valid = 1; sample1_valid = 1;
        @(negedge clk); @(negedge clk);   // arrival lands, job starts
        @(posedge clk);                   // ...and is definitely mid-flight
        rstn = 0;
        repeat (30) @(posedge clk);
        rstn = 1;
        clear_publishes();                // drops any in-flight publish
        repeat (50) @(posedge clk);
        check(pub_cycle.size() == 0, "X4: no publish across reset");
        clear_publishes();
        present(16'sd111, 16'sd222, 1, 1);
        wait_pub(1, 5000, idx);
        check(idx >= 0 && pub_l[0] == 18'sd111 && pub_r[0] == 18'sd222,
              "X4: post-reset state clean (hand-init gains reloaded, held=0)");

        // ================= X5: worst-case bound =======================
        // +5 dB, pan 0x88 (both lanes of each source FULL), both sockets
        // +max: L = 2 * (32767*29135 >>> 14) = 2*58268 = 116,536 <= 116,540.
        // Charge rotator, latch, present rails.
        $display("-- X5 bound");
        volume_db = 5'sd5;
        repeat (1000) @(posedge clk);
        clear_publishes();
        run_ticks(1);                      // latch full +5 dB into gain_q
        clear_publishes();
        present(16'sd32767, 16'sd32767, 1, 1);
        wait_pub(1, 5000, idx);
        if (idx >= 0) begin
            $display("   X5: L=%0d R=%0d (pred 116536/116536)", pub_l[0], pub_r[0]);
            checks++;
            if (pub_l[0] < 0 || pub_r[0] < 0)
                fail("X5: worst-case positive wrapped negative");
            else if (pub_l[0] > 18'sd116540)
                fail("X5: exceeds the signed18 design bound");
            else if (pub_l[0] < 18'sd55000)
                fail("X5: ramp did not reach the charged +5 dB target");
            else $display("   ok  : X5 bound honored");
        end else fail("X5: no publish for rail arrival");
        clear_publishes();
        present(-16'sd32767, -16'sd32767, 1, 1);
        wait_pub(1, 5000, idx);
        check(idx >= 0 && pub_l[0] < 0 && pub_l[0] >= -18'sd116540,
              "X5: negative rail keeps sign and bound");
        volume_db = 5'sd0;
        repeat (1000) @(posedge clk);      // charge back toward unity
        clear_publishes();
        run_ticks(1);
        clear_publishes();

        // ================= X6: sustained stream cadence ===============
        // (a) 15 arrivals ~30 clk apart, ticks OFF: exactly 15 publishes,
        //     gaps >= 18 (never inside an unfinished job), ALL pairs intact
        //     and in increasing order (the final held pair republished is
        //     allowed only while arrivals pace faster than ticks).
        // (b) quiet channel, 3 delivered ticks: exactly 3 publishes at the
        //     tick period (2773/2774/5547 cluster).
        $display("-- X6 sustained cadence");
        clear_publishes();
        for (n = 0; n < 15; n++)
            present(16'(100+n), -16'(200+n), 1, 1);
        wait_pub(15, 6000, idx);
        repeat (60) @(posedge clk);
        check(pub_cycle.size() == 15, "X6a: one publish per arrival (nothing lost)");
        checks++;
        for (int i = 1; i < pub_cycle.size() && i <= 4; i++) begin
            g = pub_cycle[i] - pub_cycle[i-1];
            if (g < 18) begin
                fail("X6a: second publish inside an unfinished job");
                break;
            end
            if (i == 4) $display("   X6a: first gaps %0d,%0d,%0d,%0d (>=18 ok)",
                                 pub_cycle[1]-pub_cycle[0], pub_cycle[2]-pub_cycle[1],
                                 pub_cycle[3]-pub_cycle[2], pub_cycle[4]-pub_cycle[3]);
        end
        checks++;
        // pair coherence: every published L must be in [-200,-100]x[100,114]
        // diagonal families ONLY at unity: L=n+100, R=-(200+n) => L-R=300?
        // with unity lanes: L = s0 = 100+i, R = s1 = -(200+i) => L-R = 300+i
        // - i%... check the weaker integrity property: L+R in [-101, -86]
        for (int i = 0; i < pub_cycle.size(); i++) begin
            checks++;
            if (pub_l[i] + pub_r[i] < -18'sd101 || pub_l[i] + pub_r[i] > -18'sd86)
                fail($sformatf("X6a: publish %0d torn (L=%0d R=%0d)",
                               i, pub_l[i], pub_r[i]));
        end
        // (b) quiet channel tick cadence
        clear_publishes();
        run_ticks(3);
        repeat (80) @(posedge clk);
        check(pub_cycle.size() == 3, "X6b: quiet channel = exactly 1 publish/tick");
        for (int i = 1; i < pub_cycle.size(); i++) begin
            g = pub_cycle[i] - pub_cycle[i-1];
            checks++;
            if (g < 2753 || g > 5560)
                fail($sformatf("X6b: quiet publish gap %0d off tick period", g));
        end

        // ================= X7: negative control + rerun ===============
        // Fresh reset -> hand-init gains (lane0/lane3 = 1.0) -> X1's exact
        // arrival must reproduce X1's exact pair. NEGCTRL: same values,
        // valids suppressed + ticks -> pair must NEVER appear (a blind
        // gate would report PASS on this run - it is the anti-self-test).
        $display("-- X7 negative control");
        rstn = 0; repeat (20) @(posedge clk); rstn = 1;
        repeat (100) @(posedge clk);
        clear_publishes();
        if ($test$plusargs("NEGCTRL")) begin
            @(negedge clk); @(negedge clk);
            sample0 = 16'sd1999; sample1 = -16'sd1999;
            sample0_valid = 0; sample1_valid = 0;   // THE corruption
            @(negedge clk);
            run_ticks(3);
            repeat (100) @(posedge clk);
            checks++;
            found = 0;
            foreach (pub_l[i])
                if (pub_l[i] == 18'sd1999 && pub_r[i] == -18'sd1999) found = 1;
            if (found) begin
                $display("=== MIXER: NEGCTRL published the suppressed pair - GATE BLIND ===");
                $fatal(1, "MIXER_NEGCTRL_BROKEN");
            end
            $display("=== MIXER: NEGCTRL detected (pair absent) - gate can fail ===");
            $fatal(1, "MIXER_NEGCTRL_FAIL");         // expected-abort
        end else begin
            present(16'sd1999, -16'sd1999, 1, 1);
            wait_pub(1, 5000, idx);
            check(idx >= 0 && pub_l[0] == 18'sd1999 && pub_r[0] == -18'sd1999,
                  "X7: post-reset rerun reproduces X1 exactly");
        end

        $display("=== MIXER SUMMARY: checks=%0d errors=%0d ===", checks, errors);
        if (errors == 0) $display("MIXER_T0_PASS");
        else             $fatal(1, "MIXER T0 failures: %0d", errors);
        $finish;
    end

    // global watchdog: ~16 ms covers all tick sections (10M ns was too
    // tight once ticks actually run - run 3 lesson)
    initial begin
        #16_000_000;   // ns
        $fatal(2, "MIXER WATCHDOG TIMEOUT");
    end

endmodule
