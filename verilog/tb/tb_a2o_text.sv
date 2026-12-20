// tb_a2o_text.sv - Milestone D: a2o_text_cache against the REAL a2o_loader.
// DMAs fixtures into the loader, then checks the cached page name, command
// keys, label lengths and label bytes the renderer will consume. Validates
// the byte-port read timing (address -> 1-cycle BRAM -> latch) end to end.
// Build+run: verilog/tb/run_tb_a2o_text.sh (CWD = repo root).
`timescale 1ns/1ps
module tb_a2o_text;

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
	wire [2:0]  pg_idx_r;   // loader's registered descriptor index
	wire [6:0]  cmd_idx = 7'd0;
	wire [6:0]  cmd_key;
	wire [11:0] cmd_off;
	wire [4:0]  cmd_len;
	wire [10:0] byte_addr;
	wire [7:0]  byte_q;
	wire        byte_busy;
	wire        pub_toggle;

	a2o_loader dut (
		.clk_74a(clk_74a), .bridge_wr(bridge_wr), .bridge_addr(bridge_addr),
		.bridge_wr_data(bridge_wr_data), .slot_size(slot_size),
		.clk_m(clk_m), .reset_m(reset_m),
		.profile_valid(profile_valid), .page_count(page_count),
		.reject_reason(reject_reason), .pg_idx(pg_idx),
		.pg_start(pg_start), .pg_len(pg_len), .pg_count(pg_count), .pg_idx_r(pg_idx_r),
		.cmd_idx(cmd_idx), .cmd_key(cmd_key), .cmd_off(cmd_off), .cmd_len(cmd_len),
		.byte_addr(byte_addr), .byte_q(byte_q), .byte_busy(byte_busy),
		.pub_toggle(pub_toggle)
	);

	wire        cache_valid;
	wire [4:0]  name_len;
	wire [127:0] name_b;
	wire [3:0]  cmd_count;
	wire [95:0]  cmd_key_b;
	wire [95:0]  cmd_key2_b;
	wire [47:0]  cmd_klen_b;
	wire [767:0] cmd_keyseq_b;
	wire [59:0]  cmd_len_b;
	wire [1535:0] cmd_lbl_b;

	a2o_text_cache cache (
		.clk(clk_m), .reset(reset_m), .profile_valid(profile_valid),
		.byte_busy(byte_busy), .pub_toggle(pub_toggle), .page_idx(pg_idx), .pg_start(pg_start),
		.pg_idx_r(pg_idx_r),
		.byte_q(byte_q), .byte_addr(byte_addr), .cache_valid(cache_valid),
		.name_len(name_len), .name_b(name_b), .cmd_count(cmd_count),
		.cmd_key_b(cmd_key_b), .cmd_key2_b(cmd_key2_b), .cmd_klen_b(cmd_klen_b),
		.cmd_keyseq_b(cmd_keyseq_b),
		.cmd_len_b(cmd_len_b), .cmd_lbl_b(cmd_lbl_b)
	);

	`include "a2o_vec/expected.svh"

	int nfail = 0, ncheck = 0;
	task automatic chk(input bit cond, input string what);
		ncheck++;
		if (!cond) begin nfail++; $display("TB: FAIL %s (t=%0t)", what, $time); end
	endtask

	reg [7:0] img [0:2047];   // 11-bit pg_start indexing; files loaded here are <=239 B
	int img_len = 0;
	task automatic load_hex(input string path, input int n);
		for (int i = 0; i <= 2047; i++) img[i] = 8'hAA;
		$readmemh(path, img);
		img_len = n;
	endtask

	task automatic dma(input int n);
		int nw = (n + 3) / 4;
		for (int w = 0; w < nw; w++) begin
			@(negedge clk_74a);
			bridge_wr = 1'b1;
			bridge_addr = 32'h01F2_0000 + 32'(w * 4);
			bridge_wr_data = {img[4*w], img[4*w+1], img[4*w+2], img[4*w+3]};
			@(negedge clk_74a);
			bridge_wr = 1'b0;
		end
	endtask

	task automatic set_size(input int n);
		@(negedge clk_74a); slot_size = 32'(n);
	endtask

	task automatic settle(input int n);
		repeat (n) @(posedge clk_m); #1;
	endtask

	task automatic load_ok(input string path, input int n, input int sl = 2000);
		load_hex(path, n);
		set_size(n);
		dma(n);
		settle(sl);
		chk(profile_valid == 1, {$sformatf("profile valid after %s", path)});
	endtask

	// cache page p and verify name + commands against img / expected.svh
	task automatic check_page(input int p, input int key_base,
		input int npg, input string tag);
		int nl, nc, coff, kbase, klen, ll;
		pg_idx = 3'(p);
		settle(600);                       // allow refetch (~100 bytes x 2 cyc)
		chk(cache_valid == 1, {tag, " cache_valid"});
		// page name from the raw image at pg_start
		nl = img[pg_start];
		chk(name_len == 5'(nl), {tag, " name_len"});
		for (int i = 0; i < nl; i++)
			chk(name_b[i*8 +: 8] == img[pg_start + 1 + i],
				{$sformatf("%s name[%0d]", tag, i)});
		nc = img[pg_start + 1 + nl];
		chk(cmd_count == 4'(nc), {tag, " cmd_count"});
		coff = pg_start + 2 + nl;
		for (int c = 0; c < nc; c++) begin
			// command record: klen(1) + K key bytes + label_len(1) + label.
			// v2: K=1..2 (key2 NUL-padded when K=1). v3: K=0..8 - a K=0
			// cell carries no key byte and caches zero key bytes; a legal
			// NUL as key2 (K=2) reads back as zero like any other key2.
			// Key i lives at img[coff+1+i]; the old key2 check read
			// img[coff+klen], which equals coff+2 only while K<=2 - fixed
			// to coff+2 so the K=3..8 fixtures check the real second key.
			klen = img[coff];
			ll = img[coff + 1 + klen];
			chk(cmd_klen_b[c*4 +: 4] == 4'(klen),
				{$sformatf("%s klen[%0d]", tag, c)});
			chk(cmd_key_b[c*8 +: 8] ==
				(klen > 0 ? img[coff+1][6:0] : 8'd0),
				{$sformatf("%s key[%0d]", tag, c)});
			chk(cmd_key2_b[c*8 +: 8] ==
				(klen > 1 ? img[coff + 2][6:0] : 8'd0),
				{$sformatf("%s key2[%0d]", tag, c)});
			// M4b: the full sequence is stored - every live key byte reads
			// back from cmd_keyseq_b and every slot >= klen is zeroed.
			for (int i = 0; i < 8; i++)
				chk(cmd_keyseq_b[c*64 + i*8 +: 8] ==
				    (i < klen ? img[coff + 1 + i][6:0] : 8'd0),
				    {$sformatf("%s keyseq[%0d][%0d]", tag, c, i)});
			chk(cmd_len_b[c*5 +: 5] == 5'(ll),
				{$sformatf("%s len[%0d]", tag, c)});
			for (int j = 0; j < ll; j++)
				chk(cmd_lbl_b[c*128 + j*8 +: 8] == img[coff + 2 + klen + j],
					{$sformatf("%s lbl[%0d][%0d]", tag, c, j)});
			coff = coff + 2 + klen + ll;
		end
	endtask

	initial begin
		settle(20);
		reset_m = 0;
		settle(20);

		// Dungeon: 1 page, 6 commands
		load_ok("verilog/tb/a2o_vec/dungeon.hex", 88);
		check_page(0, 0, 1, "DUNGEON");

		// Ultima1: 4 pages, 21 commands (cumulative key base per page)
		load_ok("verilog/tb/a2o_vec/ultima1.hex", 239);
		check_page(0, 0,  4, "ULTIMA1 p0");
		check_page(1, 6,  4, "ULTIMA1 p1");
		check_page(2, 12, 4, "ULTIMA1 p2");
		check_page(3, 17, 4, "ULTIMA1 p3");
		// back to page 0 (refetch on page change)
		check_page(0, 0,  4, "ULTIMA1 p0 again");

		// Regr: page1 = 2 commands, page2 = 9 commands (v2)
		load_ok("verilog/tb/a2o_vec/regr.hex", 109);
		check_page(0, 0, 2, "REGR p0 (2 cmds)");
		check_page(1, 2, 2, "REGR p1 (9 cmds)");

		// K2: two-key command (2026-12-01): walk stays aligned (label after
		// BOTH key bytes), key2 lands in cmd_key2_b
		load_ok("verilog/tb/a2o_vec/klen2ok.hex", 13);
		check_page(0, 0, 1, "KLEN2OK");

		// v3 M3: version-conditional rules + K=0 display-only records. The
		// cache reads klen back per cell; a K=0 cell caches zero key bytes.
		load_ok("verilog/tb/a2o_vec/v3mix.hex", 41);
		check_page(0, 0, 1, "V3MIX");
		load_ok("verilog/tb/a2o_vec/v3disp.hex", 64);
		check_page(0, 0, 1, "V3DISP");
		// v3 K=3..8 (M4a loader accept + M4b full-sequence storage): the
		// 3-key record and the 8-key repeat literal both store every key byte
		// (check_page verifies the live keys AND the zeroed tail slots).
		load_ok("verilog/tb/a2o_vec/v3klen3.hex", 14);
		check_page(0, 0, 1, "V3KLEN3");
		load_ok("verilog/tb/a2o_vec/v3seq8.hex", 23);
		check_page(0, 0, 1, "V3SEQ8");
		// >512 B v3 page (a v2 file of this size would be rejected):
		// 3 pages x 9 two-key commands
		load_ok("verilog/tb/a2o_vec/v3big.hex", 598);
		check_page(0, 0, 3, "V3BIG p0");
		check_page(1, 9, 3, "V3BIG p1");
		// 8-page max-size v3 profile (1588 B): generous settle for the walk
		load_ok("verilog/tb/a2o_vec/v3max.hex", 1588, 6000);
		check_page(0, 0, 8, "V3MAX p0");
		check_page(7, 63, 8, "V3MAX p7");
		// M5: 12-command pages exercise cache cells 9..11 (the new slots beyond
		// the old 9-cell cache). maxcnt = 8 pages x 12 single-key commands;
		// check_page walks page 0 and page 7 against the raw image.
		load_ok("verilog/tb/a2o_vec/maxcnt.hex", 412, 6000);
		check_page(0, 0, 8, "MAXCNT p0 (12 cmds)");
		check_page(7, 84, 8, "MAXCNT p7");

		if (nfail == 0)
			$display("TB: A2O-TEXT PASS (nfail=%0d checks=%0d)", nfail, ncheck);
		else
			$display("TB: A2O-TEXT FAIL (nfail=%0d checks=%0d)", nfail, ncheck);
		$finish;
	end

	initial begin
		#20_000_000;
		$display("TB: A2O-TEXT FAIL (watchdog)");
		$finish;
	end

endmodule