// tb_dsk_storage.sv - storage-level integration gate for the DSK->WOZ
// import path (PLAN_DSK_WOZ_IMPORT_2026-11-27 §5.1)
//
// Instantiates the SHIPPED sdram_storage (with the dsk_woz_conv converter,
// extended word owner, store/fetch/verifier stack) against the behavioral
// DRAM model, exactly as apf_stream_video_top wires it, and runs:
//
//   A  boot: init_done rises after SDRAM init
//   B  RAW DOS-order load (slot id 5, size 143360): 0082 -> 35840 bridge
//      word writes at 0x00040000 (the raw slot's data.json address = word
//      65536) -> 008F -> drain -> CONVERT -> single fresh OK result with
//      size 234496 (exactly one res_valid rise for the generation)
//   C  fetch bounds: LBA 0 (WOZ2 header), LBA 457 (the LAST output sector
//      - must be served, not faulted: the fetcher accepts the converted
//      size, not the raw source's 279), LBA 458 faults (beyond EOF).
//      Sector bytes compared against the host golden.
//   D  bad size: 0082(id 6, size 143361) -> FAIL(IN) result, no conversion
//   E  native WOZ slot (id 1) still verifies + publishes its own size
//      (regression: the raw path never reduces the native limit)
//   F  merged raw slot (id 5) + DETECTION override: a DOS-layout source
//      carrying the ProDOS boot signature converts with the ProDOS table
//      (golden = marker_woz_forced)
//   G  legacy slot 6 (removed from data.json 0.4.8-r2): a no-evidence
//      ProDOS-layout source converts with the DOS DEFAULT table, exactly
//      like slot 5 (golden = marker_woz_poasdos)
//
// Golden files: tools/dsk2woz/out/marker_{src,src_prodos,src_forced,woz,
// woz_forced,woz_poasdos}.hex (host oracle). Run from the REPO ROOT
// (readmemh paths are CWD-relative).
`timescale 1ns/1ps
module tb_dsk_storage;

    parameter real PHASE = 3.756;   // chip_clk phase vs ctrl_clk, ns

    // ---- DUT ----
    reg         clk_74a;
    reg         path_rst;
    reg         bridge_wr;
    reg  [31:0] bridge_addr;
    reg  [31:0] bridge_wr_data;
    wire        init_done, load_drained, store_busy, store_timeout;
    wire [23:0] words_received, words_committed;
    wire        fifo_overflow;
    wire [8:0]  fifo_high_water;
    reg  [31:0] diag_addr;
    reg         diag_rd;
    wire [31:0] diag_rd_data;
    reg         diag_wr;
    reg  [3:0]  diag_wr_sel;
    reg         ds_req;
    reg  [15:0] ds_req_id;
    reg  [31:0] ds_req_size;
    reg         ds_allc;
    reg         clk_mach;
    reg         rst_n_mach;
    wire        ver_done, ver_ok, ver_stuck;
    wire [31:0] ver_crc32, ver_first_word, ver_last_word;
    wire [15:0] ver_words_readout;
    wire [127:0] fp_first_m, fp_last_m, fp_w_m;
    wire [31:0] n_bytes_m;
    wire        store_timeout_m, fifo_overflow_m;
    wire        res_valid_m;
    wire [1:0]  res_code_m, res_fail_m;
    wire [31:0] res_crc_m, res_nbytes_m;
    wire        new_load_m;
    wire [2:0]  stage_m;
    // M1 sector service (fetch path)
    reg         fetch_req;
    reg  [15:0] fetch_lba;
    wire        fetch_busy, sector_ready;
    wire [15:0] sector_lba;
    reg  [8:0]  sector_byte_addr;
    wire [7:0]  sector_byte_data;
    reg         sector_done;
    wire        fetch_fault;
    reg         ctrl_clk, chip_clk, clk90;
    wire [12:0] dram_a;
    wire [1:0]  dram_ba;
    wire [15:0] dram_dq;
    wire [1:0]  dram_dqm;
    wire        dram_clk, dram_cke, dram_ras_n, dram_cas_n, dram_we_n;
    wire [15:0] dbg_ss_state;
    wire [7:0]  dbg_so_state;

    sdram_storage dut (
        .clk_74a(clk_74a), .sdram_path_rst(path_rst),
        .bridge_wr(bridge_wr), .bridge_addr(bridge_addr),
        .bridge_wr_data(bridge_wr_data),
        .init_done(init_done), .load_drained(load_drained),
        .store_busy(store_busy), .store_timeout(store_timeout),
        .words_received(words_received), .words_committed(words_committed),
        .fifo_overflow(fifo_overflow), .fifo_high_water(fifo_high_water),
        .diag_addr(diag_addr), .diag_rd(diag_rd), .diag_rd_data(diag_rd_data),
        .diag_wr(diag_wr), .diag_wr_sel(diag_wr_sel),
        .ds_requestwrite(ds_req), .ds_requestwrite_id(ds_req_id),
        .ds_requestwrite_size(ds_req_size), .ds_allcomplete(ds_allc),
        .timeout_override(32'd0),
        .clk_mach(clk_mach), .rst_n_mach(rst_n_mach),
        .ver_done(ver_done), .ver_ok(ver_ok), .ver_stuck(ver_stuck),
        .ver_crc32(ver_crc32), .ver_first_word(ver_first_word),
        .ver_last_word(ver_last_word), .ver_words_readout(ver_words_readout),
        .fp_first_m(fp_first_m), .fp_last_m(fp_last_m), .fp_w_m(fp_w_m),
        .n_bytes_m(n_bytes_m), .store_timeout_m(store_timeout_m),
        .fifo_overflow_m(fifo_overflow_m),
        .fetch_req(fetch_req), .fetch_lba(fetch_lba),
        .fetch_busy(fetch_busy), .sector_ready(sector_ready),
        .sector_lba(sector_lba), .sector_byte_addr(sector_byte_addr),
        .sector_byte_data(sector_byte_data), .sector_done(sector_done),
        .fetch_fault(fetch_fault),
        .res_valid_m(res_valid_m), .res_code_m(res_code_m),
        .res_fail_m(res_fail_m), .res_crc_m(res_crc_m),
        .res_nbytes_m(res_nbytes_m),
        .new_load_m(new_load_m), .stage_m(stage_m),
        .ctrl_clk(ctrl_clk), .chip_clk(chip_clk), .clk_90(clk90),
        .dram_a(dram_a), .dram_ba(dram_ba), .dram_dq(dram_dq),
        .dram_dqm(dram_dqm), .dram_clk(dram_clk), .dram_cke(dram_cke),
        .dram_ras_n(dram_ras_n), .dram_cas_n(dram_cas_n), .dram_we_n(dram_we_n),
        .ssrd_req(1'b0), .ssrd_addr(24'd0), .ssrd_done(), .ssrd_data(),
        .sswr_req(1'b0), .sswr_addr(24'd0), .sswr_data(32'd0),
        .sswr_done(), .sswr_busy(),
        .hr_req(1'b0), .hr_addr(24'd0), .hr_done(), .hr_data(),
        .hwr_req(1'b0), .hwr_addr(24'd0), .hwr_data(32'd0),
        .hwr_done(), .hwr_busy(),
        .port_wr_idle(),
        .dbg_ss_state(dbg_ss_state),
        .dbg_so_state(dbg_so_state)
    );

    // ---- behavioral DRAM model ----
    reg por_done = 1'b0;
    reg fault_halt = 1'b0;
    tb_dram_model m0 (
        .clk(dram_clk), .cke(dram_cke), .ras(dram_ras_n),
        .cas(dram_cas_n), .we(dram_we_n), .por_done(por_done),
        .ba(dram_ba), .a(dram_a), .dq(dram_dq), .dqm(dram_dqm),
        .fault_halt(fault_halt)
    );

    // ---- clocks (board power-up sequence, as tb_top_storage) ----
    localparam real P74  = 13.468;
    localparam real PM   = 69.844;
    localparam real PC   = 3.756;
    always begin clk_74a = 1'b0; #4000; forever #(P74/2.0) clk_74a = ~clk_74a; end
    always begin clk_mach = 1'b0; #4000; forever #(PM/2.0) clk_mach = ~clk_mach; end
    always begin ctrl_clk = 1'b0; #4000; forever #(PC/2.0) ctrl_clk = ~ctrl_clk; end
    always begin chip_clk = 1'b0; #4000; #PHASE; forever #(PC/2.0) chip_clk = ~chip_clk; end
    always begin clk90 = 1'b0; #4000; #(PHASE + PC/2.0); forever #(PC/2.0) clk90 = ~clk90; end
    initial begin #1000; por_done = 1'b1; end

    // ---- watchdog ----
    initial begin
        #(400_000_000);   // 400 ms sim
        $fatal(1, "WATCHDOG: 400 ms deadline exceeded");
    end

    // ---- progress monitor (debug) ----
    integer mon_cnt = 0;
    reg done_d = 1'b0, ab_d = 1'b0, ft_d = 1'b0;
    // watch the F-window word 0/3 writes: count conv word-0 captures;
    // from the 2nd (test F) trace fetcher + op activity for a window.
    reg [1:0] w0_count = 2'd0;
    reg       w0_seen_d = 1'b0;
    reg       f_trace = 1'b0;
    real      f_t0 = 0;
    always @(posedge ctrl_clk) begin
        if (dut.owner0.wcap_valid && (dut.owner0.wcap_client == 4'd9) &&
            (dut.owner0.wcap_addr == 24'd0) && !w0_seen_d) begin
            w0_count = w0_count + 2'd1;
            if (w0_count == 2'd2) begin
                f_trace = 1'b1;
                f_t0    = $time;
            end
        end
        w0_seen_d <= dut.owner0.wcap_valid && (dut.owner0.wcap_addr == 24'd0);

        if (f_trace && ($time < f_t0 + 1000000.0)) begin
            if (dut.cv_wr_req_c)
                $display("CVPULSE t=%0t addr=%0d data=%08x idle=%b busy=%b infl=%0d",
                         $time, dut.cv_wr_addr_c, dut.cv_wr_data_c,
                         dut.port_wr_idle, dut.cv_wr_busy_c, dut.owner0.inflight);
            if (dut.cv_wr_done_c)
                $display("CVDONE t=%0t infl=%0d wcapv=%b wcapaddr=%0d",
                         $time, dut.owner0.inflight, dut.owner0.wcap_valid,
                         dut.owner0.wcap_addr);
            if (dut.fc_req_eff != fc_req_d)
                $display("FCEDGE t=%0t eff=%b fetch_req=%b fc_req_w=%b vreq=%b st=%0d pend=%b req_s=%b%b done_lvl=%b",
                         $time, dut.fc_req_eff, dut.fetch_req, dut.fc_req_w,
                         dut.vreq_s[1], dut.fetch0.st, dut.fetch0.pend,
                         dut.fetch0.req_s[1], dut.fetch0.req_s[0],
                         dut.owner0.fc_done_lvl);
            fc_req_d <= dut.fc_req_eff;
            if (dut.owner0.fc_done_lvl != fcdone_d)
                $display("FCDONE t=%0t lvl=%b",
                         $time, dut.owner0.fc_done_lvl);
            fcdone_d <= dut.owner0.fc_done_lvl;
            if (dut.ov_fc_word_valid != fcwrv_d)
                $display("FCRDV t=%0t word_rd_valid=%b infl=%0d grant=%0d",
                         $time, dut.ov_fc_word_valid, dut.owner0.inflight, dut.owner0.rd_grant);
            fcwrv_d <= dut.ov_fc_word_valid;
        end
    end
    reg fc_req_d = 1'b0;
    reg fcdone_d = 1'b0;
    reg fcwrv_d = 1'b0;
    always @(posedge ctrl_clk) begin
        done_d <= dut.conv_done_c;
        ab_d   <= dut.conv_aborted_c;
        ft_d   <= dut.conv_fault_c;
        if (dut.conv_done_c && !done_d)
            $display("EVT t=%0t conv DONE pulse (tg now %b)", $time, dut.conv_done_tg_c);
        if (dut.conv_aborted_c && !ab_d)
            $display("EVT t=%0t conv ABORTED pulse (abort_req=%b)", $time, dut.conv_abort_c);
        if (dut.conv_fault_c && !ft_d)
            $display("EVT t=%0t conv FAULT pulse code=%0d", $time, dut.conv0.fault_code);
        if (mon_cnt % 2000000 == 0)   // ~every 270 us of 74a time
            $display("MON t=%0t co_st=%0d conv_ps=%0d trk=%0d widx=%0d busy=%b faultcode=%0d donetg=%b dtgs=%b snap=%b abort=%b to=%0d",
                     $time, dut.co_st, dut.conv0.ps, dut.conv0.dbg_track, dut.conv0.widx,
                     dut.conv_busy_c, dut.conv0.fault_code,
                     dut.conv_done_tg_c, dut.cvdtg_s[1], dut.cvdtg_snap,
                     dut.conv_abort_c, dut.conv_to_74);
        mon_cnt = mon_cnt + 1;
    end

    // ---- helpers (tb_top_storage shapes) ----
    task bridge_write(input [31:0] addr, input [31:0] data);
    begin
        @(negedge clk_74a);
        bridge_wr      = 1'b1;
        bridge_addr    = addr;
        bridge_wr_data = data;
        @(negedge clk_74a);
        bridge_wr      = 1'b0;
        repeat (7) @(posedge clk_74a);
    end
    endtask

    task ds_0082(input [15:0] id, input [31:0] size);
    begin
        @(negedge clk_74a);
        ds_req_id   = id;
        ds_req_size = size;
        ds_req      = 1'b1;
        @(negedge clk_74a);
        @(negedge clk_74a);
        ds_req      = 1'b0;
    end
    endtask

    // trace every res_valid_m transition + wait_result entry/exit
    reg rvm_d = 1'b0;
    always @(posedge clk_mach) begin
        rvm_d <= res_valid_m;
        if (res_valid_m != rvm_d)
            $display("RESV t=%0t res_valid_m -> %b (code=%0d nbytes=%0d rises=%0d)",
                     $time, res_valid_m, res_code_m, res_nbytes_m, res_rises);
    end

    integer wr_seq = 0;
    task wait_result(output [1:0] code, output [1:0] fail, output [31:0] nbytes);
    begin : wr
        integer guard;
        integer rises0;
        guard = 0;
        rises0 = res_rises;
        wr_seq = wr_seq + 1;
        $display("WAITR[%0d] enter t=%0t valid=%b rises0=%0d", wr_seq, $time, res_valid_m, rises0);
        // step off a currently-high valid (stale result)
        while (res_valid_m) begin
            @(posedge clk_mach);
            guard = guard + 1;
            if (guard > 4_000_000) begin
                $display("FAIL: res_valid_m stuck high"); $fatal(1);
            end
        end
        guard = 0;
        forever begin
            @(posedge clk_mach);
            guard = guard + 1;
            if (res_valid_m && (res_rises != rises0)) begin
                code   = res_code_m;
                fail   = res_fail_m;
                nbytes = res_nbytes_m;
                $display("WAITR[%0d] return t=%0t code=%0d nbytes=%0d rises=%0d",
                         wr_seq, $time, code, nbytes, res_rises);
                disable wr;
            end
            if (guard > 40_000_000) begin
                $display("FAIL: result timeout (2.8 s machine time)");
                $fatal(1);
            end
        end
    end
    endtask

    // fetch one sector through the M1 service and compare vs golden words
    reg [31:0] golden [0:58623];
    task fetch_check(input [15:0] lba);
    begin : fc
        integer i;
        integer dbg_bad;
        reg [7:0] exp_b;
        reg [31:0] gw;
        dbg_bad = 0;
        @(negedge clk_mach);
        fetch_lba = lba;
        fetch_req = 1'b1;
        // wait ready
        i = 0;
        while (!(sector_ready && sector_lba == lba)) begin
            @(posedge clk_mach);
            i = i + 1;
            if (fetch_fault) begin
                $display("FAIL: fetch_fault on lba %0d", lba); $fatal(1);
            end
            if (i > 200000) begin
                $display("FAIL: sector_ready timeout lba %0d", lba); $fatal(1);
            end
        end
        for (i = 0; i < 512; i = i + 1) begin
            @(negedge clk_mach);
            sector_byte_addr = i[8:0];
            #1;                      // let the combinational byte read settle
            gw  = golden[lba * 128 + (i / 4)];
            case (i % 4)
            0: exp_b = gw[31:24];
            1: exp_b = gw[23:16];
            2: exp_b = gw[15:8];
            default: exp_b = gw[7:0];
            endcase
            if (sector_byte_data !== exp_b) begin
                if (dbg_bad < 12)
                    $display("FAILDBG: lba %0d byte %0d got %02x expected %02x (golden word %08x)",
                             lba, i, sector_byte_data, exp_b, gw);
                dbg_bad = dbg_bad + 1;
            end
        end
        if (dbg_bad > 0) begin
            $display("FAIL: lba %0d: %0d bad bytes", lba, dbg_bad);
            $fatal(1);
        end
        @(negedge clk_mach);
        sector_done = 1'b1;
        @(negedge clk_mach);
        sector_done = 1'b0;
        fetch_req   = 1'b0;
        @(posedge clk_mach);
    end
    endtask

    task fetch_expect_fault(input [15:0] lba);
    begin : ff
        integer i;
        @(negedge clk_mach);
        fetch_lba = lba;
        fetch_req = 1'b1;
        i = 0;
        forever begin
            @(posedge clk_mach);
            i = i + 1;
            if (fetch_fault) begin
                @(negedge clk_mach);
                fetch_req = 1'b0;
                disable ff;
            end
            if (sector_ready) begin
                $display("FAIL: lba %0d served but is beyond EOF", lba);
                $fatal(1);
            end
            if (i > 200000) begin
                $display("FAIL: no fault for lba %0d", lba); $fatal(1);
            end
        end
    end
    endtask

    // ---- golden source images ----
    reg [31:0] src_dos [0:35839];
    reg [31:0] src_po  [0:35839];
    reg [31:0] src_forced [0:35839];
    reg [1:0]  r_code, r_fail;
    reg [31:0] r_nbytes;
    integer i;

    // count res_valid_m rising edges (exactly-one-result gate); reg + NBA
    // so the test sequence never samples a mid-update integer
    reg rv_d = 1'b0;
    reg [7:0] res_rises = 8'd0;
    always @(posedge clk_mach) begin
        rv_d <= res_valid_m;
        if (res_valid_m && !rv_d)
            res_rises <= res_rises + 8'd1;
    end

    initial begin
        path_rst   = 1'b1;
        bridge_wr  = 1'b0;
        bridge_addr= 32'd0;
        bridge_wr_data = 32'd0;
        diag_addr  = 32'd0;
        diag_rd    = 1'b0;
        diag_wr    = 1'b0;
        diag_wr_sel= 4'd0;
        ds_req     = 1'b0;
        ds_req_id  = 16'd0;
        ds_req_size= 32'd0;
        ds_allc    = 1'b0;
        rst_n_mach = 1'b0;
        fetch_req  = 1'b0;
        fetch_lba  = 16'd0;
        sector_byte_addr = 9'd0;
        sector_done = 1'b0;

        $readmemh("tools/dsk2woz/out/marker_woz.hex", golden);
        $readmemh("tools/dsk2woz/out/marker_src.hex", src_dos);
        $readmemh("tools/dsk2woz/out/marker_src_prodos.hex", src_po);
        $readmemh("tools/dsk2woz/out/marker_src_forced.hex", src_forced);

        #5000;
        path_rst   = 1'b0;
        rst_n_mach = 1'b1;

        // ---- A: boot ----
        begin : a_boot
            integer g; g = 0;
            while (!init_done) begin
                @(posedge clk_74a); g = g + 1;
                if (g > 2_000_000) begin $display("FAIL A: no init_done"); $fatal(1); end
            end
        end
        $display("A: boot complete, init_done");

        // ---- B: raw DOS-order load (slot 5) ----
        ds_0082(16'd5, 32'd143360);
        for (i = 0; i < 35840; i = i + 1)
            bridge_write(32'h00040000 + (i * 4), src_dos[i]);
        @(negedge clk_74a);
        ds_allc = 1'b1;
        @(negedge clk_74a);
        @(negedge clk_74a);
        ds_allc = 1'b0;
        wait_result(r_code, r_fail, r_nbytes);
        repeat (2) @(posedge clk_mach);   // let the NBA rise counter settle
        if (r_code !== 2'd0 || r_nbytes !== 32'd234496) begin
            $display("FAIL B: code=%0d fail=%0d nbytes=%0d (expected OK/234496)",
                     r_code, r_fail, r_nbytes);
            $fatal(1);
        end
        if (res_rises != 1) begin
            $display("FAIL B: %0d result rises (expected exactly 1)", res_rises);
            $fatal(1);
        end
        $display("B: raw DOS load converted; OK result, size 234496, exactly one rise (res_rises=%0d t=%0t)", res_rises, $time);

        // ---- C: fetch bounds + golden compare ----
        fetch_check(16'd0);       // WOZ2 header sector
        fetch_check(16'd457);     // LAST output sector (beyond raw LBA 279)
        fetch_check(16'd300);     // mid-image (would be OOB for the raw size)
        fetch_expect_fault(16'd458);
        $display("C: fetch LBA 0/300/457 golden-exact; LBA 458 faults");

        // ---- D: bad raw size -> FAIL(IN), no conversion ----
        // NOTE: like the pre-existing >SDRAM_CAP immediate-fail path, a
        // bad-size generation re-latches res_valid while it is already
        // HIGH (no fresh rise). The mount controller never sees a new OK
        // rise, so the drive stays absent (the proactive new_load_m eject
        // already fired at 0082). Poll the machine-domain result LEVEL for
        // the bad generation's signature instead of waiting for a rise.
        ds_0082(16'd6, 32'd143361);
        @(negedge clk_74a);
        ds_allc = 1'b1;
        @(negedge clk_74a);
        @(negedge clk_74a);
        ds_allc = 1'b0;
        begin : d_wait
            integer g; g = 0;
            while (!(res_valid_m && res_nbytes_m == 32'd143361)) begin
                @(posedge clk_mach); g = g + 1;
                if (g > 4_000_000) begin
                    $display("FAIL D: bad-size result never published"); $fatal(1);
                end
            end
        end
        if (res_code_m !== 2'd1 || res_fail_m !== 2'd3) begin
            $display("FAIL D: code=%0d fail=%0d (expected FAIL/IN)", res_code_m, res_fail_m);
            $fatal(1);
        end
        $display("D: bad raw size rejected FAIL(IN), no mount");

        // ---- E: native WOZ slot still works (512-byte pattern image) ----
        ds_0082(16'd1, 32'd512);
        for (i = 0; i < 128; i = i + 1)
            bridge_write(i * 4, {8'hA5, i[7:0], 8'd0, i[7:0]});
        @(negedge clk_74a);
        ds_allc = 1'b1;
        @(negedge clk_74a);
        @(negedge clk_74a);
        ds_allc = 1'b0;
        wait_result(r_code, r_fail, r_nbytes);
        if (r_code !== 2'd0 || r_nbytes !== 32'd512) begin
            $display("FAIL E: code=%0d fail=%0d nbytes=%0d (expected OK/512)",
                     r_code, r_fail, r_nbytes);
            $fatal(1);
        end
        $display("E: native WOZ slot verified OK/512 (res_rises=%0d t=%0t)", res_rises, $time);

        // ---- F: merged raw slot (id 5) + DETECTION override: a DOS-layout
        // source carrying the ProDOS boot signature must convert with the
        // ProDOS table (golden = marker_woz_forced) ----
        ds_0082(16'd5, 32'd143360);
        for (i = 0; i < 35840; i = i + 1)
            bridge_write(32'h00040000 + (i * 4), src_forced[i]);
        @(negedge clk_74a);
        ds_allc = 1'b1;
        @(negedge clk_74a);
        @(negedge clk_74a);
        ds_allc = 1'b0;
        wait_result(r_code, r_fail, r_nbytes);
        if (r_code !== 2'd0 || r_nbytes !== 32'd234496) begin
            $display("FAIL F: code=%0d fail=%0d nbytes=%0d (expected OK/234496)",
                     r_code, r_fail, r_nbytes);
            $fatal(1);
        end
        $readmemh("tools/dsk2woz/out/marker_woz_forced.hex", golden);
        fetch_check(16'd0);
        fetch_check(16'd457);
        $display("F: merged slot + boot-sig detection forced ProDOS (res_rises=%0d t=%0t)", res_rises, $time);

        // ---- G: legacy slot 6 (removed from data.json 0.4.8-r2): a
        // remembered slot-6 replay must behave EXACTLY like slot 5 -
        // the no-evidence source converts with the DOS default table
        // (golden = marker_woz_poasdos) ----
        ds_0082(16'd6, 32'd143360);
        for (i = 0; i < 35840; i = i + 1)
            bridge_write(32'h00040000 + (i * 4), src_po[i]);
        @(negedge clk_74a);
        ds_allc = 1'b1;
        @(negedge clk_74a);
        @(negedge clk_74a);
        ds_allc = 1'b0;
        wait_result(r_code, r_fail, r_nbytes);
        if (r_code !== 2'd0 || r_nbytes !== 32'd234496) begin
            $display("FAIL G: code=%0d fail=%0d nbytes=%0d (expected OK/234496)",
                     r_code, r_fail, r_nbytes);
            $fatal(1);
        end
        $readmemh("tools/dsk2woz/out/marker_woz_poasdos.hex", golden);
        fetch_check(16'd0);
        fetch_check(16'd457);
        $display("G: legacy slot 6 behaves as slot 5 (DO default) golden-exact (res_rises=%0d t=%0t)", res_rises, $time);

        $display("DSK STORAGE INTEGRATION: ALL CHECKS PASSED");
        $finish;
    end

endmodule
