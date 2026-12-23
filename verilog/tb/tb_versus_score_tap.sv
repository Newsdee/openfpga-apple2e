// tb_versus_score_tap.sv - Phase 2a unit verification for versus_score_tap.v
// (expert review review_OWNO66L2ZEA7Z6PF2MB5LVTYBP, P2-7 unit-TB spec).
//
// Two independent DUTs, no machine boot:
//   u_cfg - versus_score_cfg: synthetic bridge writes on the 74a domain;
//           verifies the Game Profile latch + value-change toggle, the
//           Match Reset mr_last edge semantics (press-only AND per-frame
//           RMW models, P2-1b), the toggle-strobe CDC sampling (P2-2), and
//           the bring-up LUT (P2-6 fixtures).
//   u_tap - versus_score_tap: cfg fields driven directly; verifies all four
//           formats (LE/BE double-dabble, packed BCD, ASCII), the 4-byte
//           window edges, aux qualification, the cfg_en gate, multi-cycle
//           and ADJACENT-cycle we windows (the level-qualification robustness
//           case an edge-only tap would miss), kick-restart convergence, and
//           every clear path (match_reset / new_load / machine reset).
//
// Timing: clk_74a period 10 ns, clk_machine period 70 ns (real ratio is
// 13.468/69.84 ~ 1:5.2; 1:7 is equivalent stress for the 3FF path). TB
// drives on negedges; DUT registers update on posedges; pulse counters
// sample on negedge (settled values, no NBA race).
//
// The runner enforces the SCORE TAP UNIT PASS marker (explicit failure,
// owner requirement) plus a simulation watchdog.
`timescale 1ns/1ps

module tb_versus_score_tap;

    reg clk_74a;
    reg clk_machine;
    initial begin clk_74a = 1'b0;    forever #5  clk_74a = ~clk_74a;    end
    initial begin clk_machine = 1'b0; forever #35 clk_machine = ~clk_machine; end

    // ---------------- bridge drive (74a domain) ----------------
    reg         bridge_wr;
    reg  [31:0] bridge_addr;
    reg  [31:0] bridge_wr_data;

    // ---------------- cfg module outputs ----------------
    wire        cfg_en_m;
    wire [15:0] cfg_addr_m;
    wire        cfg_aux_m;
    wire [1:0]  format_m;
    wire        match_reset_m;

    versus_score_cfg u_cfg (
        .clk_74a        (clk_74a),
        .clk_machine    (clk_machine),
        .bridge_wr      (bridge_wr),
        .bridge_addr    (bridge_addr),
        .bridge_wr_data (bridge_wr_data),
        .cfg_en_m       (cfg_en_m),
        .cfg_addr_m     (cfg_addr_m),
        .cfg_aux_m      (cfg_aux_m),
        .format_m       (format_m),
        .match_reset_m  (match_reset_m)
    );

    // ---------------- tap direct drive ----------------
    reg         tap_reset;
    reg         tap_we;
    reg  [15:0] tap_addr;
    reg  [7:0]  tap_di;
    reg         tap_aux;
    reg         tap_en;
    reg  [15:0] tap_cfg_addr;
    reg         tap_cfg_aux;
    reg  [1:0]  tap_format;
    reg         tap_match_reset;
    reg         tap_new_load;

    wire [31:0] digits;
    wire [31:0] sval;
    wire        supd;
    wire [15:0] tcount;

    versus_score_tap u_tap (
        .clk          (clk_machine),
        .reset        (tap_reset),
        .we           (tap_we),
        .addr         (tap_addr),
        .di           (tap_di),
        .aux          (tap_aux),
        .cfg_en       (tap_en),
        .cfg_addr     (tap_cfg_addr),
        .cfg_aux      (tap_cfg_aux),
        .format       (tap_format),
        .match_reset  (tap_match_reset),
        .new_load     (tap_new_load),
        .score_digits (digits),
        .score_val    (sval),
        .score_update (supd),
        .tap_count    (tcount)
    );

    // ---------------- pulse counters (negedge = settled) ----------------
    integer mr_cnt;
    integer upd_cnt;
    always @(negedge clk_machine) begin
        if (match_reset_m) mr_cnt  = mr_cnt  + 1;
        if (supd)          upd_cnt = upd_cnt + 1;
    end

    // ---------------- bookkeeping ----------------
    integer fails;
    integer checks;

    task automatic chk(input bit ok, input string name);
        begin
            checks = checks + 1;
            if (!ok) begin
                fails = fails + 1;
                $display("FAIL: %s", name);
            end else begin
                $display("ok:   %s", name);
            end
        end
    endtask

    task automatic wait_m(input integer n);
        begin
            repeat (n) @(posedge clk_machine);
        end
    endtask

    // bridge write, pocket_boot pattern (drive on negedge 74a)
    task automatic cfg_write(input [31:0] a, input [31:0] d);
        begin
            @(negedge clk_74a);
            bridge_wr      = 1'b1;
            bridge_addr    = a;
            bridge_wr_data = d;
            @(negedge clk_74a);
            bridge_wr      = 1'b0;
        end
    endtask

    // single-machine-cycle we pulse + gap negedges
    task automatic ram_wr(input [15:0] a, input [7:0] d,
                          input aux_v, input integer gap);
        begin
            @(negedge clk_machine);
            tap_we   = 1'b1;
            tap_addr = a;
            tap_di   = d;
            tap_aux  = aux_v;
            @(negedge clk_machine);
            tap_we   = 1'b0;
            tap_aux  = 1'b0;
            repeat (gap) @(negedge clk_machine);
        end
    endtask

    // we held high across `cycles` posedges (one multi-cycle write window)
    task automatic ram_hold(input [15:0] a, input [7:0] d, input integer cycles);
        begin
            @(negedge clk_machine);
            tap_we   = 1'b1;
            tap_addr = a;
            tap_di   = d;
            tap_aux  = 1'b0;
            repeat (cycles) @(negedge clk_machine);
            tap_we   = 1'b0;
        end
    endtask

    // single-machine-clock match_reset pulse into the tap
    task automatic mr_pulse;
        begin
            @(negedge clk_machine);
            tap_match_reset = 1'b1;
            @(negedge clk_machine);
            tap_match_reset = 1'b0;
        end
    endtask

    // tap cfg: LE-fixture window ($0300, main RAM) with the given format
    task automatic cfg_set(input [1:0] fmt);
        begin
            tap_en       = 1'b1;
            tap_cfg_addr = 16'h0300;
            tap_cfg_aux  = 1'b0;
            tap_format   = fmt;
        end
    endtask

    // ---------------- watchdog ----------------
    initial begin
        #20000000;   // 20 ms sim time >> expected ~100 us
        $display("SCORE TAP UNIT FAIL watchdog (simulation hung)");
        $finish;
    end

    // ---------------- main ----------------
    initial begin : main
        integer i, mr_before, mr_storm, upd_before;

        bridge_wr      = 1'b0;
        bridge_addr    = 32'd0;
        bridge_wr_data = 32'd0;
        tap_reset      = 1'b0;
        tap_we         = 1'b0;
        tap_addr       = 16'd0;
        tap_di         = 8'd0;
        tap_aux        = 1'b0;
        tap_en         = 1'b0;
        tap_cfg_addr   = 16'h0300;
        tap_cfg_aux    = 1'b0;
        tap_format     = 2'd0;
        tap_match_reset = 1'b0;
        tap_new_load   = 1'b0;
        mr_cnt  = 0;
        upd_cnt = 0;
        fails   = 0;
        checks  = 0;

        wait_m(20);

        // ================= CFG module =================
        // C1: profile 1 -> LE fixture at $0300, main RAM
        cfg_write(32'h01F0002C, 32'd1);
        wait_m(80);
        chk(cfg_en_m === 1'b1 && cfg_addr_m === 16'h0300 &&
            format_m === 2'd0 && cfg_aux_m === 1'b0,
            "C1 profile=1 -> LE fixture $0300 aux=0");

        // C2: LUT sweep (formats + Off + defaults)
        cfg_write(32'h01F0002C, 32'd2); wait_m(80);
        chk(format_m === 2'd1 && cfg_en_m === 1'b1, "C2a profile=2 -> BE");
        cfg_write(32'h01F0002C, 32'd3); wait_m(80);
        chk(format_m === 2'd2, "C2b profile=3 -> packed BCD");
        cfg_write(32'h01F0002C, 32'd4); wait_m(80);
        chk(format_m === 2'd3, "C2c profile=4 -> ASCII");
        cfg_write(32'h01F0002C, 32'd0); wait_m(80);
        chk(cfg_en_m === 1'b0, "C2d profile=0 -> Off");
        cfg_write(32'h01F0002C, 32'd7); wait_m(80);
        chk(cfg_en_m === 1'b0, "C2e profile=7 -> default Off");
        cfg_write(32'h01F0002C, 32'd15); wait_m(80);
        chk(cfg_en_m === 1'b0, "C2f profile=15 -> default Off");

        // C3: Match Reset mr_last edge semantics (P2-1b)
        mr_before = mr_cnt;
        cfg_write(32'h01F00030, 32'd1); wait_m(80);
        chk(mr_cnt == mr_before + 1, "C3a first data[0]=1 -> exactly one pulse");
        cfg_write(32'h01F00030, 32'd1); wait_m(80);
        chk(mr_cnt == mr_before + 1, "C3b identical rewrite (RMW model) -> no extra pulse");
        cfg_write(32'h01F00030, 32'd0); wait_m(80);
        chk(mr_cnt == mr_before + 1, "C3c write 0 -> re-arm, no pulse");
        cfg_write(32'h01F00030, 32'd1); wait_m(80);
        chk(mr_cnt == mr_before + 2, "C3d write 1 after 0 -> pulse again");

        // C4: per-frame RMW storm - eight consecutive 1-rewrites, zero edges
        mr_storm = mr_cnt;
        for (i = 0; i < 8; i = i + 1) begin
            cfg_write(32'h01F00030, 32'd1);
            wait_m(50);
        end
        chk(mr_cnt == mr_storm, "C4 per-frame 1-rewrite storm -> zero extra pulses");
        cfg_write(32'h01F00030, 32'd0); wait_m(40);
        cfg_write(32'h01F00030, 32'd1); wait_m(80);
        chk(mr_cnt == mr_storm + 1, "C4b re-arm after storm -> single pulse");

        // C5: value-change toggle idempotence
        cfg_write(32'h01F0002C, 32'd1); wait_m(80);
        cfg_write(32'h01F0002C, 32'd1); wait_m(80);
        chk(format_m === 2'd0 && cfg_en_m === 1'b1,
            "C5 same-value rewrite -> stable LE sample");

        // ================= TAP module =================
        // T1: unsigned LE, 1234567 = 0x12D687 -> BCD 0x01234567
        mr_pulse; wait_m(4);
        cfg_set(2'd0);
        upd_before = upd_cnt;
        ram_wr(16'h0300, 8'h87, 1'b0, 4);
        ram_wr(16'h0301, 8'hD6, 1'b0, 4);
        ram_wr(16'h0302, 8'h12, 1'b0, 4);
        ram_wr(16'h0303, 8'h00, 1'b0, 4);
        wait_m(100);
        chk(digits === 32'h01234567, "T1a LE 1234567 -> digits 0x01234567");
        chk(sval === 32'h0012D687,   "T1b LE score_val = 0x0012D687");
        chk(tcount === 16'd4,        "T1c tap_count = 4");
        chk(upd_cnt == upd_before + 1, "T1d exactly one score_update per burst");

        // T2: unsigned BE (MSB first)
        mr_pulse; wait_m(4);
        cfg_set(2'd1);
        ram_wr(16'h0300, 8'h00, 1'b0, 4);
        ram_wr(16'h0301, 8'h12, 1'b0, 4);
        ram_wr(16'h0302, 8'hD6, 1'b0, 4);
        ram_wr(16'h0303, 8'h87, 1'b0, 4);
        wait_m(100);
        chk(digits === 32'h01234567 && sval === 32'h0012D687,
            "T2 BE 1234567 -> digits + val");

        // T3: packed BCD, 12345678 (cap0 = first byte = low digit pair)
        mr_pulse; wait_m(4);
        cfg_set(2'd2);
        ram_wr(16'h0300, 8'h78, 1'b0, 4);
        ram_wr(16'h0301, 8'h56, 1'b0, 4);
        ram_wr(16'h0302, 8'h34, 1'b0, 4);
        ram_wr(16'h0303, 8'h12, 1'b0, 4);
        wait_m(100);
        chk(digits === 32'h12345678, "T3 packed BCD 12345678 -> digits");
        chk(sval === 32'd0,          "T3b BCD format leaves score_val = 0");

        // T4: ASCII digits '1'..'4'
        mr_pulse; wait_m(4);
        cfg_set(2'd3);
        ram_wr(16'h0300, 8'h31, 1'b0, 4);
        ram_wr(16'h0301, 8'h32, 1'b0, 4);
        ram_wr(16'h0302, 8'h33, 1'b0, 4);
        ram_wr(16'h0303, 8'h34, 1'b0, 4);
        wait_m(100);
        chk(digits === 32'h00004321, "T4 ASCII '1234' -> digits 0x00004321");

        // T5: window edges - out-of-window writes rejected, in-window kept
        mr_pulse; wait_m(4);
        cfg_set(2'd0);
        ram_wr(16'h02FC, 8'hAA, 1'b0, 4);
        ram_wr(16'h02FF, 8'hBB, 1'b0, 4);
        ram_wr(16'h0304, 8'hCC, 1'b0, 4);
        wait_m(20);
        chk(tcount === 16'd0 && digits === 32'd0,
            "T5 out-of-window writes ($02FC/$02FF/$0304) rejected");
        ram_wr(16'h0300, 8'h87, 1'b0, 4);
        ram_wr(16'h0301, 8'hD6, 1'b0, 4);
        ram_wr(16'h0302, 8'h12, 1'b0, 4);
        ram_wr(16'h0303, 8'h00, 1'b0, 4);
        wait_m(100);
        chk(digits === 32'h01234567 && tcount === 16'd4,
            "T5b in-window writes captured after rejects");

        // T6: aux qualification (LC-write share of the observation point)
        mr_pulse; wait_m(4);
        cfg_set(2'd0);
        tap_cfg_aux = 1'b1;                        // window in the AUX bank
        ram_wr(16'h0300, 8'h87, 1'b0, 4);          // MAIN write -> rejected
        wait_m(10);
        chk(tcount === 16'd0, "T6a aux mismatch (main write vs aux window) rejected");
        ram_wr(16'h0300, 8'h87, 1'b1, 4);          // AUX write -> accepted
        wait_m(10);
        chk(tcount === 16'd1, "T6b aux match accepted");
        tap_cfg_aux = 1'b0;
        ram_wr(16'h0301, 8'hD6, 1'b1, 4);          // aux write vs main window
        wait_m(10);
        chk(tcount === 16'd1, "T6c aux mismatch (aux write vs main window) rejected");

        // T7a/b: multi-cycle we window - idempotent capture, one count
        mr_pulse; wait_m(4);
        cfg_set(2'd0);
        ram_hold(16'h0300, 8'h87, 4);
        wait_m(10);
        chk(tcount === 16'd1, "T7a multi-cycle we counts one write");
        ram_wr(16'h0301, 8'hD6, 1'b0, 4);
        ram_wr(16'h0302, 8'h12, 1'b0, 4);
        ram_wr(16'h0303, 8'h00, 1'b0, 4);
        wait_m(100);
        chk(digits === 32'h01234567, "T7b multi-cycle we capture is idempotent");

        // T7c/d: ADJACENT-cycle burst - we held high across the boundary
        // while addr/di change. An edge-only qualification (the brief's
        // original §5.1 expression) would MISS writes 2..4; level capture
        // takes each on its own cycle.
        mr_pulse; wait_m(4);
        cfg_set(2'd0);
        @(negedge clk_machine);
        tap_we   = 1'b1;
        tap_addr = 16'h0300;
        tap_di   = 8'h87;
        tap_aux  = 1'b0;
        @(negedge clk_machine);                    // posedge: cap0 <= 87
        tap_addr = 16'h0301;
        tap_di   = 8'hD6;
        @(negedge clk_machine);                    // posedge: cap1 <= D6
        tap_addr = 16'h0302;
        tap_di   = 8'h12;
        @(negedge clk_machine);                    // posedge: cap2 <= 12
        tap_addr = 16'h0303;
        tap_di   = 8'h00;
        @(negedge clk_machine);                    // posedge: cap3 <= 00
        tap_we   = 1'b0;
        wait_m(100);
        chk(digits === 32'h01234567,
            "T7c adjacent-cycle burst fully captured (level qualification)");
        chk(tcount === 16'd1,
            "T7d held-we burst counts one edge (documented debug semantics)");

        // T8: cfg_en gate
        mr_pulse; wait_m(4);
        cfg_set(2'd0);
        tap_en = 1'b0;
        ram_wr(16'h0300, 8'h87, 1'b0, 4);
        ram_wr(16'h0301, 8'hD6, 1'b0, 4);
        wait_m(20);
        chk(tcount === 16'd0 && digits === 32'd0, "T8 cfg_en=0 rejects everything");
        tap_en = 1'b1;
        ram_wr(16'h0300, 8'h87, 1'b0, 4);
        wait_m(10);
        chk(tcount === 16'd1, "T8b cfg_en=1 re-arms");

        // T9: clear paths
        mr_pulse; wait_m(4);
        cfg_set(2'd0);
        ram_wr(16'h0300, 8'h87, 1'b0, 4);
        ram_wr(16'h0301, 8'hD6, 1'b0, 4);
        mr_pulse; wait_m(10);
        chk(tcount === 16'd0 && digits === 32'd0, "T9a match_reset clears cap + decode");
        ram_wr(16'h0300, 8'h87, 1'b0, 4);
        tap_new_load = 1'b1;
        ram_wr(16'h0301, 8'hD6, 1'b0, 4);          // write during new_load
        wait_m(10);
        tap_new_load = 1'b0;
        chk(tcount === 16'd0 && digits === 32'd0, "T9b new_load level clears + blocks");
        ram_wr(16'h0300, 8'h11, 1'b0, 4);
        wait_m(10);
        chk(tcount === 16'd1, "T9c new_load deassert -> captures resume");
        mr_pulse; wait_m(4);
        ram_wr(16'h0300, 8'h22, 1'b0, 4);
        tap_reset = 1'b1;
        wait_m(4);
        tap_reset = 1'b0;
        chk(tcount === 16'd0 && digits === 32'd0, "T9d machine reset clears");

        // T10: kick-restart convergence with tight (2-cycle-gap) writes
        mr_pulse; wait_m(4);
        cfg_set(2'd0);
        ram_wr(16'h0300, 8'h87, 1'b0, 2);
        ram_wr(16'h0301, 8'hD6, 1'b0, 2);
        ram_wr(16'h0302, 8'h12, 1'b0, 2);
        ram_wr(16'h0303, 8'h00, 1'b0, 2);
        wait_m(120);
        chk(digits === 32'h01234567, "T10 restart-on-tap converges to final value");

        // ================= summary =================
        $display("");
        if (fails == 0)
            $display("SCORE TAP UNIT PASS checks=%0d", checks);
        else
            $display("SCORE TAP UNIT FAIL fails=%0d checks=%0d", fails, checks);
        $finish;
    end

endmodule