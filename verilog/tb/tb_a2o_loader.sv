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
// M2 (2048-B storage): exact511 accept (partial DMA tail word); v2 size-limit
// rejects at 1023/1024/1025; full-window 2048 capture; 2049 capacity reject;
// short transfer + recovery.
// M3/M4 (v3 format): version-conditional size rule, K=0 display-only and
// K=3..8 paced-literal accepts (T25/T26), 8-key walk + descriptor check (T27).
// M5 (2026-12-20, MAX_CMDS 12): 10/12-command page accepts (T3c), the
// 13-command reject and the 8x12 maxcnt descriptor table (T4).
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
    wire [10:0] pg_start;
    wire [11:0] pg_len;
    wire [3:0]  pg_count;
    wire [2:0]  pg_idx_r;   // loader's registered descriptor index (port sweep)
    reg  [6:0]  cmd_idx = 7'd0;
    wire [6:0]  cmd_key;
    wire [6:0]  cmd_key2;
    wire [11:0] cmd_off;
    wire [4:0]  cmd_len;
    reg  [10:0] byte_addr = 11'd0;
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
    reg [7:0] img [0:2051];   // dma(2049) tail word reads img[2048..2051]
    int img_len = 0;

    task automatic load_hex(input string path, input int n);
        for (int i = 0; i <= 2051; i++) img[i] = 8'hAA;
        $readmemh(path, img);
        img_len = n;
    endtask

    // host DMA: ceil(n/4) big-endian words, padding 0xAA in the tail word
    task automatic dma(input int n);
        dma_words((n + 3) / 4);
    endtask

    // host DMA of exactly nw words from img (short-transfer tests)
    task automatic dma_words(input int nw);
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
            byte_addr = 11'(i);
            @(posedge clk_m);
            #1;
            chk(byte_q == img[i],
                $sformatf("byte[%0d]=%02x expected %02x", i, byte_q, img[i]));
        end
    endtask

    task automatic check_desc(
        input int np, nc,
        input logic [10:0] egs[],
        input logic [11:0] egl[],
        input logic [3:0] egc[],
        input logic [6:0] ek[],
        input logic [11:0] eo[],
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
        chk(pg_start == 11'd4 && pg_len == 12'd8 && pg_count == 4'd1,
            "golden page descriptor");
        @(negedge clk_m); cmd_idx = 7'd0;
        @(posedge clk_m); #1;
        chk(cmd_key == 7'h4B && cmd_off == 12'd10 && cmd_len == 5'd2,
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
        // T3c M5 command-count bounds (MAX_CMDS 12): 10- and 12-command
        // pages ACCEPT; hand-computed descriptors. Page "C10"/"C12":
        // nlen=3 at offset 4, name at 5..7, count byte at 8, command j =
        // klen/key/llen/label at 9+4j / 10+4j / 11+4j / 12+4j (key 'a'+j,
        // label 'A'+j). The 13-command reject is in the malformed batch.
        load_ok("verilog/tb/a2o_vec/cnt10.hex", 49);
        chk(page_count == 4'd1, "cnt10 page_count");
        @(negedge clk_m); pg_idx = 3'd0;
        @(posedge clk_m); #1;
        chk(pg_start == 11'd4 && pg_len == 12'd45 && pg_count == 4'd10,
            "cnt10 page descriptor");
        @(negedge clk_m); cmd_idx = 7'd0;
        @(posedge clk_m); #1;
        chk(cmd_key == 7'h61 && cmd_off == 12'd12 && cmd_len == 5'd1 &&
            cmd_key2 == 7'd0, "cnt10 cmd0");
        @(negedge clk_m); cmd_idx = 7'd9;
        @(posedge clk_m); #1;
        chk(cmd_key == 7'h6a && cmd_off == 12'd48 && cmd_len == 5'd1,
            "cnt10 cmd9 (last of 10)");
        readback(49);
        $display("TB: T3c cnt10 accept done");

        load_ok("verilog/tb/a2o_vec/cnt12.hex", 57);
        chk(page_count == 4'd1, "cnt12 page_count");
        @(negedge clk_m); pg_idx = 3'd0;
        @(posedge clk_m); #1;
        chk(pg_start == 11'd4 && pg_len == 12'd53 && pg_count == 4'd12,
            "cnt12 page descriptor");
        @(negedge clk_m); cmd_idx = 7'd0;
        @(posedge clk_m); #1;
        chk(cmd_key == 7'h61 && cmd_off == 12'd12 && cmd_len == 5'd1 &&
            cmd_key2 == 7'd0, "cnt12 cmd0");
        @(negedge clk_m); cmd_idx = 7'd11;
        @(posedge clk_m); #1;
        chk(cmd_key == 7'h6c && cmd_off == 12'd56 && cmd_len == 5'd1,
            "cnt12 cmd11 (last of 12)");
        readback(57);
        $display("TB: T3c cnt12 accept done");

        // T4 max counts (8 x 12 cmds = 96 commands, M5) / T5 max strings / T6 exactly 512
        load_ok("verilog/tb/a2o_vec/maxcnt.hex", 412);
        check_desc(MAXCNT_NP, MAXCNT_NC, MAXCNT_PGS, MAXCNT_PGL, MAXCNT_PGC,
                   MAXCNT_KEY, MAXCNT_OFF, MAXCNT_LEN);
        readback(412);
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

        // T6b 513 bytes: v2 format limit (512 packed). The version byte
        // rejects before the walk - RJ_SIZE, not the trailing-'Z' RJ_JUNK.
        load_hex("verilog/tb/a2o_vec/exact513.hex", 513);
        set_size(513);
        dma(513);
        settle();
        chk(profile_valid == 1'b1, "513 kept previous profile");
        chk(page_count == 4'd3, "513 previous page count intact");
        chk(reject_reason == 3'd6, "513 rejected RJ_SIZE (v2 512-B limit)");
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
        load_reject("verilog/tb/a2o_vec/cnt13.hex",    12, 3'd2);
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
        chk(cmd_off == 12'd11 && cmd_len == 5'd2, "T18 two-key label descriptor");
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

        // ---- M2 (2026-12-19): 2048-byte storage boundaries ----
        // T20 exact511: accepted; 511 % 4 = 3 -> partial DMA tail word
        load_ok("verilog/tb/a2o_vec/exact511.hex", 511);
        check_desc(EXACT511_NP, EXACT511_NC, EXACT511_PGS, EXACT511_PGL,
                   EXACT511_PGC, EXACT511_KEY, EXACT511_OFF, EXACT511_LEN);
        readback(511);
        $display("TB: T20 exact511 done");

        // T21 v2 size limit above 512: golden header + 0xAA filler. The
        // version byte rejects before the walk (RJ_SIZE; without the size
        // rule these would be RJ_JUNK/RJ_TRUNC).
        for (int s = 1023; s <= 1025; s++) begin
            load_hex("verilog/tb/a2o_vec/golden.hex", 12);
            set_size(s);
            dma(s);
            settle();
            chk(profile_valid == 1'b1, $sformatf("%0d kept previous profile", s));
            chk(reject_reason == 3'd6, $sformatf("%0d rejected RJ_SIZE", s));
        end
        $display("TB: T21 v2 size limit 1023-1025 done");

        // T22 capacity: slot_size 2048 = the full window. All 512 words
        // (up to the highest physical address 0x01F207FC) are captured;
        // completion proves the top word was counted. The v2 rule then
        // rejects (2048 > 512).
        load_hex("verilog/tb/a2o_vec/golden.hex", 12);
        set_size(2048);
        dma(2048);
        settle();
        chk(profile_valid == 1'b1, "2048 kept previous profile");
        chk(reject_reason == 3'd6, "2048 rejected RJ_SIZE");
        $display("TB: T22 capacity 2048 done");

        // T23 capacity overflow: slot_size 2049. The window covers only
        // 512 words; the request freezes req_over and is rejected at
        // service time - no walk, no wrap (a wrapped length would reject
        // RJ_TRUNC/RJ_MAGIC instead of RJ_SIZE).
        load_hex("verilog/tb/a2o_vec/golden.hex", 12);
        set_size(2049);
        dma(2049);
        settle();
        chk(profile_valid == 1'b1, "2049 kept previous profile");
        chk(reject_reason == 3'd6, "2049 rejected RJ_SIZE (capacity)");
        $display("TB: T23 capacity 2049 done");

        // T24 short transfer: slot_size says 88 but only 10 of the 22
        // words arrive -> completion never fires, nothing publishes. A
        // subsequent full DMA of the same file completes and publishes.
        set_size(0);
        wait_valid(1'b0, 200);
        load_hex("verilog/tb/a2o_vec/dungeon.hex", 88);
        set_size(88);
        dma_words(10);
        settle();
        chk(profile_valid == 1'b0, "short transfer published nothing");
        dma(88);
        wait_valid(1'b1, 500);
        settle();
        chk(reject_reason == 3'd0, "full DMA after short transfer is clean");
        readback(88);
        $display("TB: T24 short transfer done");

        // ---- M3 (2026-12-19): format v3 - K=0..2, version-conditional rules ----
        // T25 v3 accepts. The version byte is the only header difference;
        // K=0 (display-only) carries no key byte and the descriptor zeroes
        // cmd_key/cmd_key2; a legal NUL as key2 (v3-only) reads back 0.
        load_ok("verilog/tb/a2o_vec/v3golden.hex", 12);
        @(negedge clk_m); pg_idx = 3'd0;
        @(posedge clk_m); #1;
        chk(pg_start == 11'd4 && pg_len == 12'd8 && pg_count == 4'd1,
            "T25 v3golden page descriptor");
        @(negedge clk_m); cmd_idx = 7'd0;
        @(posedge clk_m); #1;
        chk(cmd_key == 7'h4B && cmd_off == 12'd10 && cmd_len == 5'd2,
            "T25 v3golden command descriptor");
        readback(12);

        load_ok("verilog/tb/a2o_vec/v3mix.hex", 41);
        @(negedge clk_m); pg_idx = 3'd0;
        @(posedge clk_m); #1;
        chk(pg_start == 11'd4 && pg_len == 12'd37 && pg_count == 4'd3,
            "T25 v3mix page descriptor");
        @(negedge clk_m); cmd_idx = 7'd0;
        @(posedge clk_m); #1;
        chk(cmd_key == 7'd0 && cmd_key2 == 7'd0 && cmd_off == 12'd11 && cmd_len == 5'd9,
            "T25 v3mix K=0 descriptor (zeroed key, label only)");
        @(negedge clk_m); cmd_idx = 7'd1;
        @(posedge clk_m); #1;
        chk(cmd_key == 7'h4B && cmd_key2 == 7'd0 && cmd_off == 12'd23 && cmd_len == 5'd12,
            "T25 v3mix K=1 descriptor");
        @(negedge clk_m); cmd_idx = 7'd2;
        @(posedge clk_m); #1;
        chk(cmd_key == 7'h54 && cmd_key2 == 7'd0 && cmd_off == 12'd39 && cmd_len == 5'd2,
            "T25 v3mix K=2 with NUL key2 descriptor");

        load_ok("verilog/tb/a2o_vec/v3disp.hex", 64);
        @(negedge clk_m); pg_idx = 3'd0;
        @(posedge clk_m); #1;
        chk(pg_start == 11'd4 && pg_len == 12'd60 && pg_count == 4'd9,
            "T25 v3disp page descriptor");
        for (int j = 0; j < 9; j++) begin
            @(negedge clk_m); cmd_idx = 7'(j);
            @(posedge clk_m); #1;
            chk(cmd_key == 7'd0 && cmd_key2 == 7'd0 &&
                cmd_off == 12'(12 + 6*j) && cmd_len == 5'd4,
                $sformatf("T25 v3disp K=0 descriptor %0d", j));
        end

        // >512 B v3 page: the 512 limit is version-conditional (v2 rejects).
        load_ok("verilog/tb/a2o_vec/v3big.hex", 598);
        @(negedge clk_m); pg_idx = 3'd2;
        @(posedge clk_m); #1;
        chk(pg_start == 11'd400 && pg_len == 12'd198 && pg_count == 4'd9,
            "T25 v3big page2 descriptor (>512 B profile)");
        @(negedge clk_m); cmd_idx = 7'd26;
        @(posedge clk_m); #1;
        chk(cmd_key == 7'h49 && cmd_key2 == 7'h69 && cmd_off == 12'd582 && cmd_len == 5'd16,
            "T25 v3big last command descriptor");

        // 8-page max-size v3 profile (1588 B = largest legal K<=2 structure).
        // Eject first: the 1588-byte walk outlives settle(), and a stale
        // profile_valid would make wait_valid return before the publish.
        set_size(0);
        wait_valid(1'b0, 200);
        load_hex("verilog/tb/a2o_vec/v3max.hex", 1588);
        set_size(1588);
        dma(1588);
        wait_valid(1'b1, 500);
        settle();
        chk(page_count == 4'd8, "T25 v3max page_count");
        @(negedge clk_m); pg_idx = 3'd7;
        @(posedge clk_m); #1;
        chk(pg_start == 11'd1390 && pg_len == 12'd198 && pg_count == 4'd9,
            "T25 v3max page7 descriptor");
        $display("TB: T25 v3 accepts done");

        // T26 v3 rejects. K>8 is a bounds error; a foreign version byte is
        // a magic error; trailing bytes are RJ_JUNK - capacity (2048) is not
        // permission. K=3..8 are ACCEPTS in v3 (M4 paced dispatch), checked
        // here; only v2 keeps RJ_UNSUPPORTED for 3..8.
        load_ok("verilog/tb/a2o_vec/v3klen3.hex", 14);
        @(negedge clk_m); pg_idx = 3'd0;
        @(posedge clk_m); #1;
        chk(pg_start == 11'd4 && pg_len == 12'd10 && pg_count == 4'd1,
            "T26 v3 K=3 accepted, page descriptor");
        @(negedge clk_m); cmd_idx = 7'd0;
        @(posedge clk_m); #1;
        chk(cmd_key == 7'h41 && cmd_key2 == 7'h42 && cmd_off == 12'd12 && cmd_len == 5'd2,
            "T26 v3 K=3 descriptor keeps the first two keys");
        load_reject("verilog/tb/a2o_vec/v3klen9.hex",   20, 3'd2);
        load_reject("verilog/tb/a2o_vec/v3badver.hex",  12, 3'd1);
        load_reject("verilog/tb/a2o_vec/v3junk.hex",    13, 3'd5);
        load_reject("verilog/tb/a2o_vec/v3junkmax.hex", 1620, 3'd5);
        $display("TB: T26 v3 rejects done");

        // T27 v3seq8 (M4b/M4c fixture): 8-key literal with repeats
        // ("ABRACADA") + 4-byte label ("Seq8"). The walk must consume all
        // 8 key bytes - a 2-key walk would read the label length from byte
        // 12 ('R' = 82 > 16) and reject RJ_BOUNDS. The descriptor keeps
        // only the first two keys; the label offset lands after all K keys.
        load_ok("verilog/tb/a2o_vec/v3seq8.hex", 23);
        @(negedge clk_m); pg_idx = 3'd0;
        @(posedge clk_m); #1;
        chk(pg_start == 11'd4 && pg_len == 12'd19 && pg_count == 4'd1,
            "T27 v3seq8 page descriptor (8-key walk)");
        @(negedge clk_m); cmd_idx = 7'd0;
        @(posedge clk_m); #1;
        chk(cmd_key == 7'h41 && cmd_key2 == 7'h42 && cmd_off == 12'd19 && cmd_len == 5'd4,
            "T27 v3seq8 descriptor: first two keys, label off 19 len 4");
        readback(23);
        $display("TB: T27 v3seq8 done");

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