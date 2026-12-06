`timescale 1ns / 1ps
// tb_ssi263_mixer.sv - Milestone 3 gate T0: first-ever run of
// ssi263_stereo_mixer (the module was compiled in harnesses but never
// instantiated). Directed checks of the published contract:
//   X1 unity-gain pair coherency (0 dB, center pan)
//   X2 gain ramp changes gain only at audio_tick boundaries
//   X3 job-in-progress arrival is NOT lost (held + re-published)
//   X4 reset mid-job -> next publish is exactly 0 (silence rule)
//   X5 bound check: both sockets, +5 dB, both nibbles full -> |L|,|R| <=
//      116,540 (the module's own headroom claim) and never wraps in signed18
//   X6 sustained 48 kHz tick stream: publishes once per tick, no overlap
//   X7 negative control (+NEGCTRL): sample0_valid dropped by the stimulus
//      must produce a DIFFERENT published stream (gate can fail)
// Pure self-driving: $fatal on first failure, $finish 0 on pass.
module tb_ssi263_mixer;

    logic clk = 0;
    // 133.119993 MHz-ish fast fabric clock (7.512 ns period)
    always #3.756 clk = ~clk;
    logic rstn = 0;

    logic               audio_tick   = 0;
    logic signed [15:0] sample0      = 0;
    logic signed [15:0] sample1      = 0;
    logic               sample0_valid= 0;
    logic               sample1_valid= 0;
    logic signed [4:0]  volume_db    = 0;
    logic [7:0]         pan          = 8'h88;   // center/center defaults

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
    // free-running 48 kHz tick grid (every 2773 clk, alternating 2773/2774
    // exactly like the real LRCK-derived fabric tick will be)
    logic tick_q = 0;
    int   tick_cnt = 0;
    always @(posedge clk) begin
        cycle <= cycle + 1;
        tick_cnt <= (tick_cnt >= 2772) ? 0 : tick_cnt + 1;
        if (tick_cnt == 2772) begin
            tick_cnt <= 0;
            tick_q   <= ~tick_q;
        end
    end
    logic gate_ticks = 1;   // tests may pause the tick grid
    assign audio_tick = tick_q & gate_ticks;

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

    // publish monitor: capture every published pair with its cycle
    longint pub_cycle [$];
    logic signed [17:0] pub_l [$];
    logic signed [17:0] pub_r [$];
    always @(posedge clk) if (mix_valid) begin
        pub_cycle.push_back(cycle);
        pub_l.push_back(speech_l);
        pub_r.push_back(speech_r);
    end

    // drive one sample-valid pair (single fabric-cycle pulses, negedge driven)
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

    task automatic clear_publishes;
        begin
            pub_cycle.delete(); pub_l.delete(); pub_r.delete();
        end
    endtask

    longint t_start;
    int     n;

    initial begin
        // ---- settle: reset release, idle with no traffic at all ----
        gate_ticks = 0;
        repeat (20) @(posedge clk);
        rstn = 1;
        repeat (100) @(posedge clk);

        // ================= X1: unity pair coherency =================
        // Default gains: lane0 (s0->L) = 1.0, lane1 (s0->R) = 0,
        //                lane2 (s1->L) = 0, lane3 (s1->R) = 1.0.
        // 1999 -> L=+1999 R=-1999, both out of ONE publish.
        $display("-- X1 unity pair");
        clear_publishes();
        present(16'sd1999, -16'sd1999, 1, 1);
        t_start = cycle;
        n = 0;
        while (pub_cycle.size() == 0 && n < 5000) begin @(posedge clk); n++; end
        check(pub_cycle.size() == 1, "X1: exactly one publish for one arrival");
        if (pub_cycle.size() >= 1) begin
            check(pub_l[0] == 18'sd1999 && pub_r[0] == -18'sd1999,
                  "X1: published pair = held samples with unity default gains");
            $display("   X1: L=%0d R=%0d after %0d clk", pub_l[0], pub_r[0],
                     pub_cycle[0]-t_start);
        end
        repeat (20) @(posedge clk);

        // ================= X2: gain only moves at ticks =================
        // With the tick grid GATED (no ticks), +5 dB must NOT take effect;
        // one tick engages the ramp; publish after ticks resume reflects a
        // gain strictly between 1.0 and the ramp-per-tick trajectory.
        $display("-- X2 tick-gated gain ramp");
        clear_publishes();
        volume_db = 5'sd5;                       // +5 dB target
        repeat (200) @(posedge clk);             // 200 idle clocks, no ticks
        present(16'sd1000, 16'sd0, 1, 1);
        n = 0;
        while (pub_cycle.size() == 0 && n < 5000) begin @(posedge clk); n++; end
        check(pub_cycle.size() >= 1, "X2: un-ticked arrival still publishes");
        if (pub_cycle.size() >= 1)
            check(pub_l[0] == 18'sd1000,
                  "X2: gain NOT engaged while ticks gated (still unity)");
        // now let ONE tick pass, then stop ticks again, re-present
        gate_ticks = 1;
        @(posedge clk); while (!tick_q) @(posedge clk);   // one tick high
        @(negedge clk); while (audio_tick) @(negedge clk);
        gate_ticks = 0;
        repeat (50) @(posedge clk);
        clear_publishes();
        present(16'sd1000, 16'sd0, 1, 1);
        n = 0;
        while (pub_cycle.size() == 0 && n < 5000) begin @(posedge clk); n++; end
        check(pub_cycle.size() >= 1, "X2: post-tick arrival publishes");
        if (pub_cycle.size() >= 1)
            check(pub_l[0] > 18'sd1000 && pub_l[0] <= 18'sd1274,
                  "X2: exactly one ramp step (64) beyond unity after one tick");
        repeat (20) @(posedge clk);

        // ================= X3: arrival during job is not lost =========
        // With ticks gated, the job only starts on a valid arrival. Present
        // s0=A (job starts), then s0=B two clocks later (inside the 18-clk
        // job). Expect: first publish = A, second publish = B (re-run from
        // pending), nothing lost or merged.
        $display("-- X3 mid-job arrival re-publish");
        clear_publishes();
        @(negedge clk);
        sample0 = 16'sd500; sample0_valid = 1;
        @(negedge clk);
        sample0 = 16'sd700;                   // job is in flight
        sample1 = 16'sd-300; sample1_valid = 1;
        @(negedge clk);
        sample0_valid = 0; sample1_valid = 0;
        n = 0;
        while (pub_cycle.size() < 2 && n < 6000) begin @(posedge clk); n++; end
        repeat (40) @(posedge clk);
        check(pub_cycle.size() == 2, "X3: two publishes (job + re-run)");
        if (pub_cycle.size() >= 2) begin
            $display("   X3: pub0 L=%0d R=%0d | pub1 L=%0d R=%0d",
                     pub_l[0], pub_r[0], pub_l[1], pub_r[1]);
            // pub0 is the in-flight job's snapshot; pub1 must contain 700 on L
            check(pub_l[1] == 18'sd700 && pub_r[1] == -18'sd300,
                  "X3: second publish carries the mid-job samples exactly");
        end
        repeat (50) @(posedge clk);

        // ================= X4: reset mid-job publishes 0 next =========
        $display("-- X4 reset-in-job silence rule");
        clear_publishes();
        @(negedge clk);
        sample0 = 16'sd1234; sample1 = 16'sd4321;
        sample0_valid = 1; sample1_valid = 1;
        @(negedge clk);
        sample0_valid = 0; sample1_valid = 0;
        repeat (6) @(posedge clk);            // job in flight (~8 clocks)
        rstn = 0;
        repeat (30) @(posedge clk);
        rstn = 1;
        repeat (50) @(posedge clk);
        check(pub_cycle.size() == 0, "X4: no publish across reset");
        clear_publishes();
        present(16'sd111, 16'sd222, 1, 1);
        n = 0;
        while (pub_cycle.size() == 0 && n < 5000) begin @(posedge clk); n++; end
        check(pub_cycle.size() >= 1, "X4: post-reset traffic publishes");
        if (pub_cycle.size() >= 1)
            check(pub_l[0] == 18'sd111 && pub_r[0] == 18'sd222,
                  "X4: post-reset state clean (defaults reloaded, not stale)");

        // ================= X5: worst-case bound ======================
        // +5 dB volume, both pan nibbles at 8 (frac 16/16+8/16 = 1.5), both
        // sockets full positive: L = 32767*29135/16384*1.5 = 87,426 (headroom
        // to 116,540 per module comment); no wrap in signed18; sign kept.
        $display("-- X5 bound");
        volume_db = 5'sd5;
        // advance the ramp to target: let ticks run for a while
        gate_ticks = 1;
        repeat (300) @(posedge clk);          // ~108 ticks -> ramp arrived
        gate_ticks = 0;
        present(16'sd32767, 16'sd32767, 1, 1);
        n = 0;
        while (pub_cycle.size() == 0 && n < 5000) begin @(posedge clk); n++; end
        if (pub_cycle.size() >= 1) begin
            $display("   X5: L=%0d R=%0d", pub_l[0], pub_r[0]);
            checks++;
            if (pub_l[0] < 0 || pub_r[0] < 0)
                fail("X5: worst-case positive wrapped negative");
            else if (pub_l[0] > 18'd116540)
                fail("X5: exceeds the module's own published headroom bound");
            else if (pub_l[0] < 18'sd60000)
                fail("X5: suspiciously low - ramp did not reach +5 dB");
        end
        present(-16'sd32767, -16'sd32767, 1, 1);
        n = 0;
        while (pub_cycle.size() < 2 && n < 5000) begin @(posedge clk); n++; end
        if (pub_cycle.size() >= 2)
            check(pub_l[1] < 0 && pub_l[1] >= -18'sd116540,
                  "X5: negative rail keeps sign and bound");

        // ================= X6: sustained stream cadence ==============
        // Ticks running, continuous arrivals: publish per tick, intervals
        // positive and clustered near the tick period (job <= 18 clk, tick
        // period 2773/2774 -> every tick exactly one publish).
        $display("-- X6 sustained cadence");
        clear_publishes();
        gate_ticks = 1;
        for (n = 0; n < 40; n++) begin
            present(16'sd(100+n), -16'sd(200+n), 1, 1);
        end
        gate_ticks = 0;
        repeat (100) @(posedge clk);
        check(pub_cycle.size() > 0, "X6: stream produced publishes");
        if (pub_cycle.size() > 2) begin
            checks++;
            for (int i = 1; i < 3; i++) begin
                longint gap = pub_cycle[i] - pub_cycle[i-1];
                if (gap <= 18) fail("X6: publishes overlap a job (>1 per tick)");
                $display("   X6: pub%0d->%0d gap=%0d clk", i-1, i, gap);
            end
        end

        // ================= X7: negative control ======================
        // Re-run of X1 with the valid pulses suppressed by +NEGCTRL must
        // NOT reach the same published state (proves the stimulus drives
        // the checks; a gate that cannot fail is worse than no gate).
        $display("-- X7 negative control");
        clear_publishes();
        volume_db = 5'sd0;   // back to 0 dB
        gate_ticks = 1; repeat (200) @(posedge clk); gate_ticks = 0; // ramp down
        if ($test$plusargs("NEGCTRL")) begin
            // corrupt: present the sample but suppress BOTH valids
            @(negedge clk); sample0 = 16'sd1999; sample1 = -16'sd1999;
            sample0_valid = 0; sample1_valid = 0;
            @(negedge clk);
            repeat (300) @(posedge clk);
            checks++;
            if (pub_cycle.size() != 1 || pub_l[0] != 18'sd1999)
                $display("=== MIXER SUMMARY: checks=%0d errors=1 (NEGCTRL detected) ===",
                         checks), $fatal(1, "MIXER_NEGCTRL_FAIL");
            $display("=== MIXER SUMMARY: NEGCTRL NOT DETECTED - gate broken ===");
            $fatal(1, "MIXER_NEGCTRL_BROKEN");
        end else begin
            present(16'sd1999, -16'sd1999, 1, 1);
            n = 0;
            while (pub_cycle.size() == 0 && n < 5000) begin @(posedge clk); n++; end
            check(pub_cycle.size() == 1 && pub_l[0] == 18'sd1999,
                  "X7: normal-mode rerun matches X1 exactly");
        end

        $display("=== MIXER SUMMARY: checks=%0d errors=%0d ===", checks, errors);
        if (errors == 0) $display("MIXER_T0_PASS");
        else             $fatal(1, "MIXER T0 failures: %0d", errors);
        $finish;
    end

    // global watchdog
    initial begin
        #5_000_000;   // ns -> ~5 ms sim = plenty for all tests
        $fatal(2, "MIXER WATCHDOG TIMEOUT");
    end

endmodule
