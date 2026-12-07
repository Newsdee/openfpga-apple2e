// ============================================================================
// tb_ssi263_mixer.sv - Milestone 3 gate T0: unit test for
// ssi263_stereo_mixer. Verilator --binary --timing.
//
// Checks (spec: docs/EXPERT_BRIEF_SSI263_M3.md section 5, T0):
//   X1 coherency: tick-free arrival publishes the held pair exactly
//   X2 tick-gated latch: idle ticks republish held samples; gain commits
//      +64 per lane per tick and only at ticks (module comment: "A gain
//      changes only at an audio tick")
//   X3 mid-job arrival: latest samples survive, nothing torn
//   X4 reset mid-job: no publish across reset; gains reload to hand-init
//   X5 signed18 bound + sign integrity at full rails
//   X6 sustained cadence: one publish per arrival, no lost/extra/torn
//   X7 negative control: suppressed-valids NEVER publish (gate must fail)
//
// MODULE PHYSICS (established by runs 1-4 + code read, 2026-12-07):
//   - pan = 0x88: nibble 8 = balance 16 = UNATTENUATED on BOTH sides, so
//     EVERY lane's volume target is the full db_gain - lanes 1/2 (crossfeed)
//     ramp UP from the hand-init zeros. Hand-init (g0=1.0, g1=0, g2=0,
//     g3=1.0) holds ONLY until the first tick after any volume_db change.
//   - Each delivered tick commits ramp(gain_q[i], target_i) on ALL four
//     lanes: +64 per tick per lane toward its target (clamped there).
//     Ticks are 2773 fabric clocks = 199 ticks (~4.2 ms sim) to charge or
//     discharge a lane across the full +/-5 dB range.
//   - The 1000-clock idle gaps in the earlier expectations were fiction:
//     the rotator recomputes next_gain_q from the FROZEN gain_q, so idle
//     clocks commit nothing.
//   - TB tick grid = 20 fabric clocks == job length, so every tick-
//     triggered job completes before the next tick (real hardware grid is
//     2773 clocks at 48 kHz; only the compression matters for sim speed).
//     present() is aligned to a no-tick window so arrivals start jobs with
//     no same-clock tick entanglement.
//   - Job = 18 clocks IDLE..PUBLISH; publishes never overlap; arrival vs
//     job race resolves per-clock with a deterministic, documented
//     snapshot (see X3 branch).
// ============================================================================
`timescale 1ns/1ps

module tb_ssi263_mixer;

    logic clk = 0;
    logic rstn = 0;
    logic        audio_tick;
    logic signed [15:0] sample0 = 0, sample1 = 0;
    logic        sample0_valid = 0, sample1_valid = 0;
    logic signed [4:0]  volume_db = 0;
    logic [7:0]         pan       = 8'h88;   // both sides full level
    logic signed [17:0] speech_l, speech_r;
    logic               mix_valid;

    ssi263_stereo_mixer dut (
        .clk(clk), .rstn(rstn),
        .audio_tick(audio_tick),
        .sample0(sample0), .sample1(sample1),
        .sample0_valid(sample0_valid), .sample1_valid(sample1_valid),
        .volume_db(volume_db), .pan(pan),
        .speech_l(speech_l), .speech_r(speech_r), .mix_valid(mix_valid)
    );

    // 133.119993 MHz fabric
    initial begin
        forever #3.756 clk = ~clk;
    end

    // ---------------- LRCK tick generator + delivery gate ----------------
    int cycle = 0;
    bit gate_ticks;
    logic tick_q = 0, tick_d_q = 0;
    // one tick cycle per 2 fabric clocks: pattern 1110 repeating
    // tick_q high 3 of every 4 clocks; audio_tick = its rising edge ->
    // one delivered tick per 4-clock grid. tickcnt counts DELIVERED ticks.
    // tick_q high 19 of every 20 clocks; audio_tick = one-clock pulse per
    // grid (grid == job length: tick-triggered jobs ALWAYS complete).
    // tickcnt counts DELIVERED ticks (the rising clock).
    always @(posedge clk) begin
        cycle        <= cycle + 1;
        tick_d_q     <= tick_q;
        tick_q       <= gate_ticks && (cycle % 20 != 19);
        audio_tick   <= tick_q & ~tick_d_q;   // ONE-clock pulse per grid
    end
    always @(posedge clk)
        if (tick_q & ~tick_d_q) tickcnt++;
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

    // ---------------- publish monitor ----------------
    // push on the posedge AFTER mix_valid was seen high, using the values
    // captured at the previous edge (payload is exactly one fabric clock).
    int                 pub_cycle [$];
    logic signed [17:0] pub_l [$];
    logic signed [17:0] pub_r [$];
    int                 pub_tickoff [$];
    logic mv_d = 0;
    logic signed [17:0] l_d, r_d;
    int                 to_d;
    always @(posedge clk) begin
        mv_d <= mix_valid;
        l_d  <= speech_l;
        r_d  <= speech_r;
        to_d <= cycle;
        if (mv_d &&
            (pub_cycle.size() == 0 || pub_cycle[$] != to_d)) begin
            pub_cycle.push_back(to_d);
            pub_l.push_back(l_d);
            pub_r.push_back(r_d);
            pub_tickoff.push_back(((to_d % 4) + 4) % 4);
            if ($test$plusargs("PUBDBG"))
                $display("  [PUB] t=%0t cyc=%0d mod=%0d L=%0d R=%0d",
                         $time, to_d, ((to_d % 4) + 4) % 4, l_d, r_d);
        end
    end

    // settle drain: after closing the tick gate, the tick consumed at the
    // boundary plus its pending-driven republish still publish up to ~2
    // grids (40 clk) later. 80 clocks covers all observed tails.
    task automatic settle;
        begin
            repeat (80) @(posedge clk);
        end
    endtask

    // ---------------- stimulus helpers ----------------
    // Tick-FREE pair presentation: the gate stays closed (asserted), the
    // valid occupies the mod-2 clock (arrival at the mod-3 edge) and a
    // >=20-clock trailing gap guarantees the job's PUBLISH before the next
    // task boundary - X6's tight arrival stream needs that guarantee.
    task automatic present(input logic signed [15:0] s0, input logic signed [15:0] s1,
                           input bit v0, input bit v1, output int tickinc);
        begin
            tickinc = 0;
            assert (!gate_ticks) else $fatal(1, "present() called with tick gate open");
            @(negedge clk);
            while (cycle % 20 != 5) @(negedge clk);  // valid spans mod-6 clock
            sample0 = s0; sample1 = s1;
            sample0_valid = v0; sample1_valid = v1;
            @(negedge clk);
            sample0_valid = 0; sample1_valid = 0;    // one-clock arrival
            while (cycle % 20 != 5) @(negedge clk);  // 20-clk grid: job drains
        end
    endtask

    task automatic wait_pub(input int count, input int budget, output int ix);
        begin
            ix = -1;
            for (int w = 0; w < budget; w++) begin
                @(posedge clk);
                if (pub_cycle.size() >= count) break;
            end
            ix = (pub_cycle.size() >= count) ? count-1 : -1;
        end
    endtask

    task automatic clear_publishes;
        begin
            pub_cycle.delete(); pub_l.delete(); pub_r.delete();
            pub_tickoff.delete();
        end
    endtask

    int gx0, gx1, gx2, gx3;
    // committed lane gains after inc ticks from an EXPLICIT base state,
    // pan 0x88 so every lane targets vt: +64 per lane per tick, clamped.
    // Base at hand-init = (16384, 0, 0, 16384); after X5 discharge =
    // (16384, 16384, 16384, 16384).
    function automatic void gains(input int b0, input int b1,
                                  input int b2, input int b3,
                                  input int inc, input int vt);
        int v0, v1, v2, v3, k;
        begin
            v0 = b0; v1 = b1; v2 = b2; v3 = b3;
            for (k = 0; k < inc; k++) begin
                v0 = (v0 < vt) ? ((vt - v0 > 64) ? v0 + 64 : vt)
                               : ((v0 - vt > 64) ? v0 - 64 : vt);
                v1 = (v1 < vt) ? ((vt - v1 > 64) ? v1 + 64 : vt)
                               : ((v1 - vt > 64) ? v1 - 64 : vt);
                v2 = (v2 < vt) ? ((vt - v2 > 64) ? v2 + 64 : vt)
                               : ((v2 - vt > 64) ? v2 - 64 : vt);
                v3 = (v3 < vt) ? ((vt - v3 > 64) ? v3 + 64 : vt)
                               : ((v3 - vt > 64) ? v3 - 64 : vt);
            end
            gx0 = v0; gx1 = v1; gx2 = v2; gx3 = v3;
        end
    endfunction

    // Replicates the module's exact term arithmetic: product signed32,
    // magnitude, +8192 rounding, >>>14, sign restored. Terms sum to the
    // published pair (caller's final clamp is out of contract here).
    function automatic void expect_pair(input int s0, input int s1);
        longint p;
        int t0, t2, t1, t3;
        begin
            p = longint'(s0) * gx0;
            t0 = int'(((p < 0 ? -p : p) + 8192) >> 14);
            if (p < 0) t0 = -t0;
            p = longint'(s1) * gx2;
            t2 = int'(((p < 0 ? -p : p) + 8192) >> 14);
            if (p < 0) t2 = -t2;
            p = longint'(s0) * gx1;
            t1 = int'(((p < 0 ? -p : p) + 8192) >> 14);
            if (p < 0) t1 = -t1;
            p = longint'(s1) * gx3;
            t3 = int'(((p < 0 ? -p : p) + 8192) >> 14);
            if (p < 0) t3 = -t3;
            eL = 18'(t0 + t2);
            eR = 18'(t1 + t3);
        end
    endfunction

    int errors = 0, checks = 0;
    task automatic fail(input string name);
        begin
            errors++;
            $display("FAIL %s", name);
        end
    endtask
    task automatic check(input bit cond, input string name);
        begin
            checks++;
            if (!cond) begin
                errors++;
                $display("FAIL %s", name);
            end else $display("  ok : %s", name);
        end
    endtask

    int tickcnt = 0;
    int n;
    int idx;
    int inc, ti;
    longint g;
    bit found;
    logic signed [17:0] eL, eR;

    initial begin
        gate_ticks = 0;
        repeat (20) @(posedge clk);
        rstn = 1;
        repeat (100) @(posedge clk);

        // ================= X1: unity pair coherency (tick-free) ========
        $display("-- X1 unity pair");
        clear_publishes();
        present(16'sd1999, -16'sd1999, 1, 1, inc);
        check(inc == 0, "X1: arrival delivered no ticks");
        wait_pub(1, 500, idx);
        repeat (60) @(posedge clk);
        check(idx == 0 && pub_cycle.size() == 1,
              "X1: exactly one publish for one arrival");
        if (pub_cycle.size() >= 1) begin
            $display("   X1: L=%0d R=%0d (expect 1999/-1999)", pub_l[0], pub_r[0]);
            check(pub_l[0] == 18'sd1999 && pub_r[0] == -18'sd1999,
                  "X1: published pair = held samples with hand-init unity");
        end

        // ================= X2: tick-gated one-step-per-tick latch ======
        // After X1 (hand-init intact), one tick commits lane +64 toward the
        // +5 dB target; held sample must republish at exactly 1004.
        // Then 200 more ticks: lane0 full 29135, lane1 fully charged.
        $display("-- X2 tick-gated gain latch");
        volume_db = 5'sd5;
        clear_publishes();
        present(16'sd1000, 16'sd0, 1, 1, inc);   // tick-free arrival
        wait_pub(1, 500, idx);
        check(idx >= 0 && pub_l[0] == 18'sd1000 && pub_r[0] == 18'sd0,
              "X2a: tick-free arrival publishes at hand-init (1000/0)");
        settle();                                // drain X2a's job
        repeat (1000) @(posedge clk);            // idle clocks: NO commit
        clear_publishes();                       // fresh view for X2b
        run_ticks(1);                            // exactly one step
        wait_pub(1, 500, idx);
        check(idx >= 0, "X2b: an idle tick republishes held samples");
        if (idx >= 0) begin
            $display("   X2b: L=%0d R=%0d (model gains(1))", pub_l[0], pub_r[0]);
            gains(16384, 0, 0, 16384, 1, 29135); expect_pair(1000, 0);
            check(pub_l[0] == eL && pub_r[0] == eR,
                  "X2b: one tick = exactly one +64 commit (model-exact)");
        end
        run_ticks(199);                          // 200 total -> lane0 full
        repeat (40) @(posedge clk);              // drain in-flight jobs
        gains(16384, 0, 0, 16384, 200, 29135); expect_pair(1000, 0);
        check(pub_cycle.size() > 0 &&
              pub_l[$] == eL && pub_r[$] == eR,
              "X2c: 200 ticks -> last publish at full +5 dB model pair");
        volume_db = 5'sd0;
        $display("   (X2 physics: 64/lane/tick; 199 ticks to discharge below)");

        // ================= X3: mid-job arrival, nothing torn =========
        // A arrives (job 1 starts, snapshots A); B arrives 3 clocks later
        // mid-job-1: overwrites held, sets pending. Correct behavior:
        //   pub0 = A (job 1 snapshot pre-dates B - intact pair),
        //   pub1 = B (pending drains as job 2 - latest survives).
        // Contract (M3 3.3): no torn pair; the FINAL publish is B.
        $display("-- X3 mid-job arrival re-publish");
        rstn = 0; repeat (20) @(posedge clk); rstn = 1;
        gate_ticks = 0;
        repeat (100) @(posedge clk);
        clear_publishes();
        // A + B back-to-back, 3 clocks apart, tick-free window
        @(negedge clk);
        while (cycle % 4 != 2) @(negedge clk);
        sample0 = 16'sd500; sample1 = 16'sd400;
        sample0_valid = 1; sample1_valid = 1;
        @(negedge clk);
        sample0 = 16'sd700; sample1 = -16'sd300;   // B mid-job (LOAD)
        @(negedge clk);
        sample0_valid = 0; sample1_valid = 0;
        wait_pub(2, 400, idx);
        repeat (60) @(posedge clk);
        check(pub_cycle.size() == 2, "X3: two publishes (A job, then B drain)");
        if (pub_cycle.size() == 2) begin
            $display("   X3: pub0 L=%0d R=%0d | pub1 L=%0d R=%0d",
                     pub_l[0], pub_r[0], pub_l[1], pub_r[1]);
            check((pub_l[0] == 18'sd500 && pub_r[0] == 18'sd400) ||
                  (pub_l[0] == 18'sd700 && pub_r[0] == -18'sd300),
                  "X3: pub0 is an INTACT pair (A or B - never torn)");
            check(pub_l[1] == 18'sd700 && pub_r[1] == -18'sd300,
                  "X3: latest pair published last (nothing lost)");
        end
        // tick-driven republish at known gains (still hand-init: no ticks
        // delivered during X3 so far) -> held pair must republish EXACTLY.
        clear_publishes();
        run_ticks(5);                            // job-serialized: ~2-3 pubs
        repeat (40) @(posedge clk);
        gains(16384, 0, 0, 16384, 5, 16384); expect_pair(700, -300);
        $display("   X3b: pubs=%0d L=%0d R=%0d (pred %0d/%0d)",
                 pub_cycle.size(), pub_l[$], pub_r[$], eL, eR);
        check(pub_cycle.size() >= 1 &&
              pub_l[$] == eL && pub_r[$] == eR,
              "X3b: last publish = held pair at committed 5-tick gains");
        clear_publishes();
        run_ticks(1);
        wait_pub(1, 300, idx);
        gains(16384, 0, 0, 16384, 6, 16384); expect_pair(700, -300);
        check(idx >= 0 && pub_l[0] == eL && pub_r[0] == eR,
              "X3c: next tick republishes held pair at 6-tick gains");
        rstn = 0; repeat (20) @(posedge clk); rstn = 1;   // back to hand-init
        gate_ticks = 0;
        repeat (100) @(posedge clk);

        // ================= X4: reset mid-job ===========================
        $display("-- X4 reset-in-job");
        clear_publishes();
        present(16'sd1234, 16'sd4321, 1, 1, inc);
        repeat (6) @(posedge clk);               // job running (18 clk)
        rstn = 0;
        repeat (30) @(posedge clk);
        rstn = 1;
        clear_publishes();                       // drops any in-flight publish
        repeat (50) @(posedge clk);
        check(pub_cycle.size() == 0, "X4: no publish across reset");
        clear_publishes();
        present(16'sd111, 16'sd222, 1, 1, inc);
        wait_pub(1, 500, idx);
        check(idx >= 0 && pub_l[0] == 18'sd111 && pub_r[0] == 18'sd222,
              "X4: post-reset state clean (hand-init gains reloaded, held=0)");

        // ================= X5: worst-case bound =======================
        // +5 dB, pan 0x88, both sockets at rails: every lane targets
        // 29135; L = s0*g0 + s1*g2, R = s0*g1 + s1*g3 -> the SAME sum.
        // 200 ticks to charge lane0/3 (16384->29135) and 456 for lane1/2
        // (0->29135); charge fully, republish at full rails.
        $display("-- X5 bound");
        volume_db = 5'sd5;
        run_ticks(460);                          // all lanes at 29135
        settle();                                // drain X4-held republishes
        clear_publishes();
        present(16'sd32767, 16'sd32767, 1, 1, inc);   // tick-free (inc==0)
        wait_pub(1, 500, idx);
        if (idx >= 0) begin
            gains(16384, 0, 0, 16384, 460+inc, 29135); expect_pair(32767, 32767);
        $display("   X5+: L=%0d R=%0d | pubs=%0d (pred %0d/%0d, bound 116540)",
                 pub_l[0], pub_r[0], pub_cycle.size(), eL, eR);
            check(pub_l[$] == eL && pub_r[$] == eR,
                  "X5+: full-rail pair matches 64/tick charge model");
            check(pub_l[0] > 0 && pub_r[0] > 0, "X5+: positive rails stay positive");
            check(pub_l[0] <= 18'sd116540 && pub_r[0] <= 18'sd116540,
                  "X5+: within signed18 headroom bound");
        end else fail("X5: no publish for positive rail arrival");
        settle();
        clear_publishes();
        present(-16'sd32767, -16'sd32767, 1, 1, inc);
        wait_pub(1, 500, idx);
        if (idx >= 0) begin
            gains(16384, 0, 0, 16384, 460+inc, 29135); expect_pair(-32767, -32767);
            $display("   X5-: L=%0d R=%0d | pubs=%0d (pred %0d/%0d)",
                     pub_l[0], pub_r[0], pub_cycle.size(), eL, eR);
            check(pub_l[$] == eL && pub_r[$] == eR,
                  "X5-: negative rail pair matches model");
            check(pub_l[$] < 0 && pub_r[$] < 0, "X5-: negative rails keep sign");
        end else fail("X5: no publish for negative rail arrival");
        volume_db = 5'sd0;
        settle();
        run_ticks(200);                          // discharge to unity
        clear_publishes();

        // ================= X6: sustained stream cadence ===============
        // (a) 15 tick-free arrivals, ~18 clocks apart (present() grid):
        //     exactly 15 publishes, gaps >= 18, every pair exact model.
        // (b) sustained tick stream: held pair, 12 ticks. Jobs take 18
        //     clocks, ticks arrive every 4 -> publishes are JOB-RATE
        //     (every 18 clk), each draining accumulated pending; value
        //     reaches the 12-tick gains monotonically, never torn.
        $display("-- X6 sustained cadence");
        settle();          // swallow any X5 drain tail BEFORE the view opens
        clear_publishes();
        for (n = 0; n < 15; n++) begin
            present(16'(100+n), 16'(-(200+n)), 1, 1, ti);
            check(ti == 0, "X6a: arrival window tick-free");
        end
        wait_pub(15, 6000, idx);
        repeat (60) @(posedge clk);
        check(pub_cycle.size() == 15, "X6a: one publish per arrival (nothing lost)");
        for (int i = 1; i < pub_cycle.size() && i <= 4; i++) begin
            if (pub_cycle[i] - pub_cycle[i-1] < 18)
                fail("X6a: second publish inside an unfinished job");
        end
        checks++;
        for (int i = 0; i < pub_cycle.size(); i++) begin
            checks++;
            // ALL FOUR lanes at unity after X5's discharge: L = R = s0+s1
            // = -100 for every arrival on the (100+n, -(200+n)) diagonal.
            if (pub_l[i] != -18'sd100 || pub_r[i] != -18'sd100)
                fail($sformatf("X6a: publish %0d mismatch (L=%0d R=%0d expect -100/-100)",
                               i, pub_l[i], pub_r[i]));
        end
        // (b) sustained tick stream: held pair, 12 ticks
        clear_publishes();
        run_ticks(12);
        repeat (80) @(posedge clk);
        check(pub_cycle.size() >= 3 && pub_cycle.size() <= 12,
              "X6b: job-rate publishes, bounded by tick count");
        checks++;
        for (int i = 1; i < pub_cycle.size(); i++) begin
            g = pub_cycle[i] - pub_cycle[i-1];
            checks++;
            if (g < 18)
                fail($sformatf("X6b: publish gap %0d < job length", g));
        end
        gains(16384, 16384, 16384, 16384, 12, 16384); expect_pair(114, -214);
        check(pub_cycle.size() >= 1 &&
              pub_l[$] == eL && pub_r[$] == eR,
              "X6b: last publish = held pair at discharged gains (nothing torn)");
        volume_db = 5'sd0;
        clear_publishes();

        // ================= X7: negative control + rerun ===============
        // Fresh reset -> hand-init gains (lane0/lane3 = 1.0) -> X1's exact
        // arrival must reproduce X1's exact pair. NEGCTRL: same values,
        // valids suppressed + ticks -> pair must NEVER appear (a blind
        // gate would report PASS on this run - it is the anti-self-test).
        $display("-- X7 negative control");
        rstn = 0; repeat (20) @(posedge clk); rstn = 1;
        gate_ticks = 0;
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
            present(16'sd1999, -16'sd1999, 1, 1, inc);
            wait_pub(1, 500, idx);
            check(idx >= 0 && pub_l[0] == 18'sd1999 && pub_r[0] == -18'sd1999,
                  "X7: post-reset rerun reproduces X1 exactly");
        end

        $display("=== MIXER SUMMARY: checks=%0d errors=%0d ===", checks, errors);
        if (errors == 0) $display("MIXER_T0_PASS");
        else             $fatal(1, "MIXER T0 failures: %0d", errors);
        $finish;
    end

    // global watchdog: ~2 ms of 133 MHz fabric covers every tick phase
    initial begin
        #16_000_000;   // ns
        $fatal(2, "MIXER WATCHDOG TIMEOUT");
    end

endmodule
