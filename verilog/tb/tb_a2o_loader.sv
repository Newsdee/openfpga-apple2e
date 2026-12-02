//
// tb_a2o_loader.sv - Gate B: .a2o loader/validator unit test
//
// Pure self-driving TB (verilator --binary --timing). Fake host DMAs
// packed files into the 0x01F20000 window big-endian, drives the polled
// slot size, and checks the published descriptors + byte readback against
// the a2o_pack reference model (vectors: tools/gen_a2o_vectors.py).
//
// Coverage: golden 11-byte file; Dungeon/Ultima fixtures; max counts and
// max strings; exactly 512/513; malformed magic/version/counts/lengths/
// printability/keys; truncation at several boundaries; trailing junk;
// same-size replacement; eject; replacement while validation busy;
// guest-reset survival; request issued during reset.
//
// Build+run: verilog/tb/run_tb_a2o_loader.sh (CWD = repo root).
//
`timescale 1ns/1ps
module tb_a2o_loader;

    // clocks: 74.25 MHz bridge, 14.318 MHz machine
    reg clk_74a = 1'b0;
    reg clk_m   = 1'b0;
    initial forever #6.734  clk_74a = ~clk_74a;
    initial forever #34.922 clk_m   = ~clk_m;

    reg         bridge_wr = 1'b0;
    reg  [31:0] bridge_addr = 32'd0;
    reg  [31:0] bridge_wr_data = 32'd0;
    reg  [31:0] slot_size = 32'd0;
    reg         reset_m = 1'b1;

    wire        profile_valid;
    wire [3:0]  page_count;
    wire [2:0]  reject_reason;
    reg  [2:0]  pg_idx = 3'd0;
    wire [9:0]  pg_start, pg_len;
    wire [3:0]  pg_count;
    wire [2:0]  pg_idx_r;   // loader's registered descriptor index (port sweep)
    reg  [6:0]  cmd_idx = 7'd0;
    wire [6:0]  cmd_key;
    wire [6:0]  cmd_key2;
    wire [9:0]  cmd_off;
    wire [4:0]  cmd_len;
    reg  [8:0]  byte_addr = 9'd0;
    wire [7:0]  byte_q;
    wire        byte_busy;
    wire        pub_toggle;

    a2o_loader dut (.*);

    `include "a2o_vec/expected.svh"

    int nfail = 0;
    int ncheck = 0;
    task automatic chk(input bit cond, input string what);
        ncheck++;
        if (!cond) begin
            nfail++;
            $display("TB: FAIL %s (t=%0t)", what, $time);
        end
    endtask

    // file image under test
    reg [7:0] img [0:512];
    int img_len = 0;

    task automatic load_hex(input string path, input int n);
        for (int i = 0; i <= 512; i++) img[i] = 8'hAA;
        $readmemh(path, img);
        img_len = n;
    endtask

    // host DMA: ceil(n/4) big-endian words, padding 0xAA in the tail word
    task automatic dma(input int n);
        int nw = (n + 3) / 4;
        for (int w = 0; w < nw; w++) begin
            @(negedge clk_74a);
            bridge_wr      = 1'b1;
            bridge_addr    = 32'h01F2_0000 + 32'(w * 4);
            bridge_wr_data = {img[4*w], img[4*w+1], img[4*w+2], img[4*w+3]};
            @(negedge clk_74a);
            bridge_wr      = 1'b0;
        end
    endtask

    task automatic set_size(input int n);
        @(negedge clk_74a);
        slot_size = 32'(n);
    endtask

    task automatic wait_valid(input bit expect_v, input int timeout_us);
        int t = 0;
        while (profile_valid != expect_v && t < timeout_us * 1000) begin
            @(posedge clk_m);
            t += 70;
        end
        chk(profile_valid == expect_v,
            $sformatf("profile_valid=%0b expected %0b", profile_valid, expect_v));
    endtask

    // let any in-flight validation settle (worst case 512 bytes ~ 75 us)
    task automatic settle;
        repeat (2000) @(posedge clk_m);
    endtask

    task automatic readback(input int n);
        for (int i = 0; i < n; i++) begin
            @(negedge clk_m);
            byte_addr = 9'(i);
            @(posedge clk_m);
            #1;
            chk(byte_q == img[i],
                $sformatf("byte[%0d]=%02x expected %02x", i, byte_q, img[i]));
        end
    endtask

    task automatic check_desc(
        input int np, nc,
        input logic [9:0] egs[], egl[],
        input logic [3:0] egc[],
        input logic [6:0] ek[],
        input logic [9:0] eo[],
        input logic [4:0] el[]
    );
        chk(page_count == 4'(np), $sformatf("page_count=%0d exp %0d", page_count, np));
        for (int p = 0; p < np; p++) begin
            @(negedge clk_m); pg_idx = 3'(p);
            @(posedge clk_m); #1;
            chk(pg_start == egs[p], $sformatf("pg%0d start=%0d exp %0d", p, pg_start, egs[p]));
            chk(pg_len   == egl[p], $sformatf("pg%0d len=%0d exp %0d", p, pg_len, egl[p]));
            chk(pg_count == egc[p], $sformatf("pg%0d count=%0d exp %0d", p, pg_count, egc[p]));
        end
        for (int c = 0; c < nc; c++) begin
            @(negedge clk_m); cmd_idx = 7'(c);
            @(posedge clk_m); #1;
            chk(cmd_key == ek[c], $sformatf("cmd%0d key=%02x exp %02x", c, cmd_key, ek[c]));
            chk(cmd_off == eo[c], $sformatf("cmd%0d off=%0d exp %0d", c, cmd_off, eo[c]));
            chk(cmd_len == el[c], $sformatf("cmd%0d len=%0d exp %0d", c, cmd_len, el[c]));
        end
    endtask

    // load a file and expect acceptance
    task automatic load_ok(input string path, input int n);
        load_hex(path, n);
        set_size(n);
        dma(n);
        wait_valid(1'b1, 500);
        settle();
    endtask

    // load a malformed file; the previously published profile must survive
    task automatic load_reject(input string path, input int n, input logic [2:0] reason);
        load_hex(path, n);
        set_size(n);
        dma(n);
        settle();
        chk(profile_valid == 1'b1, "reject kept previous profile valid");
        chk(reject_reason == reason,
            $sformatf("reject_reason=%0d exp %0d", reject_reason, reason));
    endtask

    initial begin
        repeat (10) @(posedge clk_m);
        reset_m = 1'b0;
        repeat (5) @(posedge clk_m);

        // T1 golden 12-byte file (v2)
        load_hex("verilog/tb/a2o_vec/golden.hex", 12);
        set_size(12);
        dma(12);
        wait_valid(1'b1, 500);
        settle();
        chk(page_count == 4'd1, "golden page_count");
        @(negedge clk_m); pg_idx = 3'd0;
        @(posedge clk_m); #1;
        chk(pg_start == 10'd4 && pg_len == 10'd8 && pg_count == 4'd1,
            "golden page descriptor");
        @(negedge clk_m); cmd_idx = 7'd0;
        @(posedge clk_m); #1;
        chk(cmd_key == 7'h4B && cmd_off == 10'd10 && cmd_len == 5'd2,
            "golden command descriptor");
        chk(cmd_key2 == 7'd0, "golden single-key cmd has cmd_key2 == 0");
        readback(12);
        $display("TB: T1 golden done");

        // T2/T3 fixtures with full descriptor expectations
        load_ok("verilog/tb/a2o_vec/dungeon.hex", 88);
        check_desc(DUNGEON_NP, DUNGEON_NC, DUNGEON_PGS, DUNGEON_PGL, DUNGEON_PGC,
                   DUNGEON_KEY, DUNGEON_OFF, DUNGEON_LEN);
        readback(88);
        $display("TB: T2 dungeon done");

        load_ok("verilog/tb/a2o_vec/ultima1.hex", 239);
        check_desc(ULTIMA1_NP, ULTIMA1_NC, ULTIMA1_PGS, ULTIMA1_PGL, ULTIMA1_PGC,
                   ULTIMA1_KEY, ULTIMA1_OFF, ULTIMA1_LEN);
        readback(239);
        $display("TB: T3 ultima1 done");

        // T3b regression: page1 = 2 commands, page2 = 9 distinct commands.
        // Verifies the consecutive-descriptor layout (page2 starts at the
        // offset AFTER page1's 2 commands, not at a fixed stride) and the
        // per-page command count (2 then 9).
        load_ok("verilog/tb/a2o_vec/regr.hex", 109);
        check_desc(REGR_NP, REGR_NC, REGR_PGS, REGR_PGL, REGR_PGC,
                   REGR_KEY, REGR_OFF, REGR_LEN);
        readback(109);
        $display("TB: T3b regr (2+9 cmds) done");

        // T4 max counts / T5 max strings / T6 exactly 512
        load_ok("verilog/tb/a2o_vec/maxcnt.hex", 316);
        check_desc(MAXCNT_NP, MAXCNT_NC, MAXCNT_PGS, MAXCNT_PGL, MAXCNT_PGC,
                   MAXCNT_KEY, MAXCNT_OFF, MAXCNT_LEN);
        readback(316);
        $display("TB: T4 maxcnt done");

        load_ok("verilog/tb/a2o_vec/maxstr.hex", 456);
        check_desc(MAXSTR_NP, MAXSTR_NC, MAXSTR_PGS, MAXSTR_PGL, MAXSTR_PGC,
                   MAXSTR_KEY, MAXSTR_OFF, MAXSTR_LEN);
        readback(456);
        $display("TB: T5 maxstr done");

        load_ok("verilog/tb/a2o_vec/exact512.hex", 512);
        check_desc(EXACT512_NP, EXACT512_NC, EXACT512_PGS, EXACT512_PGL, EXACT512_PGC,
                   EXACT512_KEY, EXACT512_OFF, EXACT512_LEN);
        readback(512);
        $display("TB: T6 exact512 done");

        // T6b 513 bytes: never accepted (size above the slot maximum)
        load_hex("verilog/tb/a2o_vec/exact513.hex", 513);
        set_size(513);
        dma(513);
        settle();
        chk(profile_valid == 1'b1, "513 kept previous profile");
        chk(page_count == 4'd3, "513 previous page count intact");
        $display("TB: T6b exact513 done");

        // T7..T12 malformed files: previous profile (exact512) must survive
        set_size(512); dma(512); wait_valid(1'b1, 500); settle();
        load_reject("verilog/tb/a2o_vec/badmagic.hex", 12, 3'd1);
        load_reject("verilog/tb/a2o_vec/badver.hex",   12, 3'd1);
        load_reject("verilog/tb/a2o_vec/pages0.hex",   12, 3'd1);
        load_reject("verilog/tb/a2o_vec/pages9.hex",   12, 3'd1);
        load_reject("verilog/tb/a2o_vec/nlen0.hex",    12, 3'd2);
        load_reject("verilog/tb/a2o_vec/nlen17.hex",   12, 3'd2);
        load_reject("verilog/tb/a2o_vec/cnt0.hex",     12, 3'd2);
        load_reject("verilog/tb/a2o_vec/cnt10.hex",    12, 3'd2);
        load_reject("verilog/tb/a2o_vec/klen0.hex",    12, 3'd2);
        load_reject("verilog/tb/a2o_vec/klen9.hex",    12, 3'd2);
        // key_len 2 is legal (two-key commands, see klen2ok/T18). This
        // fixture's two key bytes (0x4B then 0x02) are now LEGAL, so the
        // reject moves to the label_len that follows (0x55 out of range).
        load_reject("verilog/tb/a2o_vec/klen2.hex",    12, 3'd2);
        load_reject("verilog/tb/a2o_vec/klen3.hex",    13, 3'd7);
        load_reject("verilog/tb/a2o_vec/klen8.hex",    12, 3'd7);
        load_reject("verilog/tb/a2o_vec/llen0.hex",    12, 3'd2);
        load_reject("verilog/tb/a2o_vec/llen17.hex",   12, 3'd2);
        load_reject("verilog/tb/a2o_vec/badname.hex",  12, 3'd3);
        load_reject("verilog/tb/a2o_vec/badlabel.hex", 12, 3'd3);
        load_reject("verilog/tb/a2o_vec/keyhigh.hex",  12, 3'd3);
        // keyctrl (0x01) moved to T19: control codes are legal keys now.
        load_reject("verilog/tb/a2o_vec/trunc10.hex",  10, 3'd4);
        load_reject("verilog/tb/a2o_vec/trunc4.hex",    4, 3'd4);
        load_reject("verilog/tb/a2o_vec/truncmid.hex", 40, 3'd4);
        load_reject("verilog/tb/a2o_vec/junk.hex",     13, 3'd5);
        // published bytes still the exact512 image
        load_hex("verilog/tb/a2o_vec/exact512.hex", 512);
        readback(512);
        $display("TB: T7-T12 rejects done");

        // T13 same-size replacement (88 -> 88, one label byte differs)
        load_ok("verilog/tb/a2o_vec/repl_a.hex", 88);
        readback(88);
        load_hex("verilog/tb/a2o_vec/repl_b.hex", 88);
        set_size(88);
        dma(88);
        settle();
        chk(profile_valid && reject_reason == 3'd0, "same-size replacement accepted");
        readback(88);
        $display("TB: T13 same-size replacement done");

        // T14 eject then reload
        set_size(0);
        wait_valid(1'b0, 200);
        set_size(88);
        dma(88);
        wait_valid(1'b1, 500);
        readback(88);
        $display("TB: T14 eject/reload done");

        // T15 replacement while validation busy: golden request in flight,
        // then a full dungeon DMA into the other bank; dungeon must win.
        load_hex("verilog/tb/a2o_vec/golden.hex", 12);
        set_size(12);
        dma(12);
        load_hex("verilog/tb/a2o_vec/dungeon.hex", 88);
        set_size(88);
        dma(88);
        settle();
        chk(profile_valid && page_count == 4'd1, "busy replacement valid");
        readback(88);
        check_desc(DUNGEON_NP, DUNGEON_NC, DUNGEON_PGS, DUNGEON_PGL, DUNGEON_PGC,
                   DUNGEON_KEY, DUNGEON_OFF, DUNGEON_LEN);
        $display("TB: T15 busy replacement done");

        // T16 guest reset survives a mounted profile
        reset_m = 1'b1;
        repeat (20) @(posedge clk_m);
        reset_m = 1'b0;
        repeat (20) @(posedge clk_m);
        chk(profile_valid == 1'b1, "profile survives guest reset");
        readback(88);
        $display("TB: T16 reset survival done");

        // T17 request issued while machine in reset is serviced after release
        set_size(0);
        wait_valid(1'b0, 200);
        reset_m = 1'b1;
        repeat (10) @(posedge clk_m);
        load_hex("verilog/tb/a2o_vec/golden.hex", 12);
        set_size(12);
        dma(12);
        settle();
        reset_m = 1'b0;
        wait_valid(1'b1, 500);
        readback(12);
        $display("TB: T17 reset-window request done");

        // T18 two-key command (2026-12-01): key_len 2 is accepted; both
        // keys land in the descriptors (cmd_key / cmd_key2)
        load_hex("verilog/tb/a2o_vec/klen2ok.hex", 13);
        set_size(13);
        dma(13);
        settle();
        chk(profile_valid && reject_reason == 3'd0, "T18 two-key profile accepted");
        @(negedge clk_m); pg_idx = 3'd0;
        @(posedge clk_m); #1;
        chk(pg_count == 4'd1, "T18 two-key page descriptor");
        @(negedge clk_m); cmd_idx = 7'd0;
        @(posedge clk_m); #1;
        chk(cmd_key == 7'h54 && cmd_key2 == 7'h42,
            "T18 two-key command descriptors (T then B)");
        chk(cmd_off == 10'd11 && cmd_len == 5'd2, "T18 two-key label descriptor");
        readback(13);
        $display("TB: T18 two-key accept done");

        // T19 Ctrl keys (2026-12-02): the 32 control codes 0x00-0x1F are
        // legal keys (an IIe Ctrl+<key> produces exactly these bytes);
        // 0x00 (NUL) is legal as the FIRST key only (key2==0 marks "no
        // second key"); 0x7F remains outside the key space.
        load_ok("verilog/tb/a2o_vec/keyctrl.hex", 12);
        @(negedge clk_m); pg_idx = 3'd0;
        @(posedge clk_m); #1;
        @(negedge clk_m); cmd_idx = 7'd0;
        @(posedge clk_m); #1;
        chk(cmd_key == 7'h01 && cmd_key2 == 7'd0, "T19 Ctrl+A descriptor (0x01)");
        readback(12);
        load_ok("verilog/tb/a2o_vec/keynul.hex", 12);
        @(negedge clk_m); cmd_idx = 7'd0;
        @(posedge clk_m); #1;
        chk(cmd_key == 7'h00, "T19 NUL legal as first key (0x00)");
        readback(12);
        load_reject("verilog/tb/a2o_vec/key2nul.hex", 13, 3'd3); // NUL as key2
        load_reject("verilog/tb/a2o_vec/keydel.hex",  12, 3'd3); // 0x7F (DEL)
        $display("TB: T19 Ctrl keys done");

        $display("TB: A2O-LOADER %s (nfail=%0d checks=%0d)",
                 nfail == 0 ? "PASS" : "FAIL", nfail, ncheck);
        if (nfail == 0) $display("TB: A2O-LOADER PASS");
        $finish;
    end

    // watchdog
    initial begin
        #50_000_000;
        $display("TB: A2O-LOADER FAIL (watchdog)");
        $finish;
    end

endmodule