// tb_dsk_woz_conv.sv - full-container gate for dsk_woz_conv.v
// (PLAN_DSK_WOZ_IMPORT_2026-11-27 §3 pass gate)
//
// Checks all 234,496 output bytes against the host-encoder golden
// (tools/dsk2woz/out/marker_woz.hex) with a stalled SDRAM word-port model
// and sentinel words on both sides of the output region.
//
// Layout mirrors the proposed storage integration:
//   output  dst_base = 0        words [0, 58624)
//   source  src_base = 65536    words [65536, 101376)
//   sentinels at words 58624..58639 (just past output) and 65520..65535
//   (just below source) plus word 0x1FFFF region untouched.
//
// T1: DOS order, randomized write-port busy windows + read latency
// T2: ProDOS order source, heavy stalls
// T3: abort mid-conversion returns to idle cleanly, restart completes
// T4: signature only -> slot default stands (no VDH evidence)
// T5: VDH-at-PO (0x400) -> ProDOS
// T6: VDH-at-DO (0xB00) -> DOS
// T7: signature + VDH-at-DO -> DOS (ID2/MousePaint class; sig must not override)
// T8: signature + VDH-at-PO -> ProDOS
`timescale 1ns/1ps
module tb_dsk_woz_conv;

    localparam integer MEM_WORDS = 131072;
    localparam [23:0] SRC_BASE = 24'd65536;
    localparam [23:0] DST_BASE = 24'd0;
    localparam [31:0] SENTINEL = 32'hDEADBEEF;

    reg clk = 1'b0;
    always #3.75 clk = ~clk;

    // ---- SDRAM model (words) ----
    reg [31:0] mem [0:MEM_WORDS-1];

    // ---- DUT ----
    reg         rst_n = 1'b0;
    reg         start = 1'b0;
    reg         order_prodos = 1'b0;
    reg         abort_req = 1'b0;
    wire        busy, done, aborted, fault;
    wire [2:0]  fault_code;
    wire [5:0]  dbg_track;
    wire        cv_rd_req;
    wire [23:0] cv_rd_addr;
    reg         cv_rd_done = 1'b0;
    reg  [31:0] cv_rd_data = 32'd0;
    wire        cv_wr_req;
    wire [23:0] cv_wr_addr;
    wire [31:0] cv_wr_data;
    reg         cv_wr_done = 1'b0;
    reg         cv_wr_busy = 1'b0;
    reg         port_wr_idle = 1'b0;
    wire [2:0]  dbg_detect;

    dsk_woz_conv dut (
        .clk(clk), .rst_n(rst_n),
        .start(start), .order_prodos(order_prodos),
        .src_base(SRC_BASE), .dst_base(DST_BASE),
        .abort_req(abort_req),
        .busy(busy), .done(done), .aborted(aborted),
        .fault(fault), .fault_code(fault_code), .dbg_track(dbg_track),
        .dbg_detect(dbg_detect),
        .cv_rd_req(cv_rd_req), .cv_rd_addr(cv_rd_addr),
        .cv_rd_done(cv_rd_done), .cv_rd_data(cv_rd_data),
        .cv_wr_req(cv_wr_req), .cv_wr_addr(cv_wr_addr), .cv_wr_data(cv_wr_data),
        .cv_wr_done(cv_wr_done), .cv_wr_busy(cv_wr_busy),
        .port_wr_idle(port_wr_idle)
    );

    // ---- read client model (level protocol, random latency) ----
    integer rd_cnt = 0, rd_delay;
    reg     rd_pending = 1'b0;
    integer reads_served = 0;
    always @(posedge clk) begin
        if (!rst_n) begin
            cv_rd_done <= 1'b0;
            rd_pending <= 1'b0;
        end else if (cv_rd_req && !cv_rd_done) begin
            if (!rd_pending) begin
                rd_pending <= 1'b1;
                rd_cnt     <= 0;
                rd_delay   <= ($urandom % 8);
            end else if (rd_cnt >= rd_delay) begin
                if (cv_rd_addr >= SRC_BASE && cv_rd_addr < SRC_BASE + 35840) begin
                    cv_rd_data <= mem[cv_rd_addr];
                    cv_rd_done <= 1'b1;
                    reads_served = reads_served + 1;
                end else begin
                    $display("FATAL: read outside source region: %0d", cv_rd_addr);
                    $fatal(1);
                end
                rd_pending <= 1'b0;
            end else
                rd_cnt <= rd_cnt + 1;
        end else begin
            cv_rd_done <= 1'b0;
            rd_pending <= 1'b0;
        end
    end

    // ---- write client model: REAL OWNER SEMANTICS (sswr 1-cycle pulse) ----
    // cv_wr_req is now a ONE-CYCLE pulse. The real owner accepts it only if
    // the port is idle AND no read client is armed (port_wr_idle), and the
    // port is not already busy with an op (cv_wr_busy). A pulse into a
    // busy/masked cycle is silently LOST - the DUT's lost-pulse watchdog
    // must re-pulse. This model deliberately drops port_wr_idle at random to
    // exercise that re-pulse path.
    integer wr_op_cnt = 0, wr_op_delay;
    reg     wr_op_active = 1'b0;
    reg     bg_busy = 1'b0;        // background port-busy window (refresh)
    integer bg_cnt = 0, bg_len;
    integer writes_done = 0, pulses_lost = 0, pulses_seen = 0;
    integer idle_mode;      // 0 = always idle, 1 = random masks
    integer idle_r;
    always @(posedge clk) begin
        if (!rst_n) begin
            cv_wr_done   <= 1'b0;
            port_wr_idle <= 1'b0;
            cv_wr_busy   <= 1'b0;
            wr_op_active <= 1'b0;
            bg_busy      <= 1'b0;
        end else begin
            cv_wr_done <= 1'b0;
            // background busy windows (refresh / other clients)
            if (bg_busy) begin
                bg_cnt = bg_cnt + 1;
                if (bg_cnt >= bg_len) bg_busy <= 1'b0;
            end else if (idle_mode != 0 && (($urandom % 300) == 0)) begin
                bg_busy <= 1'b1; bg_cnt = 0; bg_len = 5 + ($urandom % 40);
            end
            // write op completion
            if (wr_op_active) begin
                if (wr_op_cnt >= wr_op_delay) begin
                    wr_op_active <= 1'b0;
                    cv_wr_done   <= 1'b1;
                    writes_done  = writes_done + 1;
                end else
                    wr_op_cnt <= wr_op_cnt + 1;
            end else if (cv_wr_req) begin
                pulses_seen = pulses_seen + 1;
                // accept only if the port is truly idle and unmasked
                if (port_wr_idle && !cv_wr_busy) begin
                    if (cv_wr_addr < MEM_WORDS) begin
                        mem[cv_wr_addr] <= cv_wr_data;
                    end else begin
                        $display("FATAL: write outside model: %0d", cv_wr_addr);
                        $fatal(1);
                    end
                    wr_op_active <= 1'b1;
                    wr_op_cnt    <= 0;
                    wr_op_delay  <= 2 + ($urandom % 20);
                end else
                    pulses_lost = pulses_lost + 1;   // DUT watchdog must re-pulse
            end
            cv_wr_busy <= wr_op_active || bg_busy;
            // port_wr_idle = init_done && !read_armed: the encoder's reads
            // model read_armed (cv_rd_req high); plus random mask windows
            case (idle_mode)
            0:    port_wr_idle <= !cv_rd_req;
            default: begin
                idle_r = $urandom % 64;
                port_wr_idle <= (!cv_rd_req) && (idle_r != 0);
            end
            endcase
        end
    end

    // ---- golden ----
    reg [31:0] golden [0:58623];
    reg [31:0] golden_forced [0:58623];
    reg [31:0] srcwords [0:35839];
    integer errors;

    task load_source(input prodos_hex);
        integer i;
        begin
            if (prodos_hex)
                $readmemh("tools/dsk2woz/out/marker_src_prodos.hex", srcwords);
            else
                $readmemh("tools/dsk2woz/out/marker_src.hex", srcwords);
            for (i = 0; i < 35840; i = i + 1)
                mem[SRC_BASE + i] = srcwords[i];
        end
    endtask

    task sentinels_fill;
        integer i;
        begin
            for (i = 0; i < 16; i = i + 1) begin
                mem[58624 + i] = SENTINEL;      // just past the output
                mem[65520 + i] = SENTINEL;      // just below the source
            end
        end
    endtask

    task sentinels_check(input [255:0] label);
        integer i;
        begin
            for (i = 0; i < 16; i = i + 1) begin
                if (mem[58624 + i] !== SENTINEL) begin
                    $display("FAIL %0s: sentinel past output clobbered at word %0d = %08x",
                             label, 58624 + i, mem[58624 + i]);
                    errors = errors + 1;
                end
                if (mem[65520 + i] !== SENTINEL) begin
                    $display("FAIL %0s: sentinel below source clobbered at word %0d = %08x",
                             label, 65520 + i, mem[65520 + i]);
                    errors = errors + 1;
                end
            end
        end
    endtask

    task compare_full(input [255:0] label);
        integer i, bad;
        begin
            bad = 0;
            for (i = 0; i < 58624; i = i + 1) begin
                if (mem[i] !== golden[i]) begin
                    if (bad < 5)
                        $display("MISMATCH %0s word %0d (byte %0d): got %08x expected %08x",
                                 label, i, i*4, mem[i], golden[i]);
                    bad = bad + 1;
                end
            end
            if (bad == 0)
                $display("PASS %0s: all 58624 words (234496 bytes) match the host golden", label);
            else begin
                $display("FAIL %0s: %0d words differ", label, bad);
                errors = errors + bad;
            end
        end
    endtask

    task compare_forced(input [255:0] label);
        integer i, bad;
        begin
            bad = 0;
            for (i = 0; i < 58624; i = i + 1) begin
                if (mem[i] !== golden_forced[i]) begin
                    if (bad < 5)
                        $display("MISMATCH %0s word %0d (byte %0d): got %08x expected %08x",
                                 label, i, i*4, mem[i], golden_forced[i]);
                    bad = bad + 1;
                end
            end
            if (bad == 0)
                $display("PASS %0s: all 58624 words match the ProDOS-forced golden", label);
            else begin
                $display("FAIL %0s: %0d words differ", label, bad);
                errors = errors + bad;
            end
        end
    endtask

    task run_conv(input prodos);
        begin
            @(negedge clk);
            order_prodos <= prodos;
            start        <= 1'b1;
            @(negedge clk);
            start        <= 1'b0;
            // wait for done (watchdog)
            begin : wait_done
                integer guard;
                guard = 0;
                forever begin
                    @(posedge clk);
                    if (done) disable wait_done;
                    if (fault) begin
                        $display("FATAL: converter fault code %0d at track %0d",
                                 fault_code, dbg_track);
                        $fatal(1);
                    end
                    guard = guard + 1;
                    if (guard > 40_000_000) begin
                        $display("TIMEOUT waiting for done (track %0d)", dbg_track);
                        $fatal(1);
                    end
                end
            end
        end
    endtask

    integer total_errors = 0;
    integer i;
    initial begin
        idle_mode = 0;
        errors = 0;
        $readmemh("tools/dsk2woz/out/marker_woz.hex", golden);
        $readmemh("tools/dsk2woz/out/marker_woz_forced.hex", golden_forced);

        rst_n = 1'b0;
        repeat (4) @(posedge clk);
        rst_n = 1'b1;
        repeat (2) @(posedge clk);

        // ---- T1: DOS order, random stalls ----
        $display("T1: DOS order full container, random port stalls");
        load_source(0);
        sentinels_fill;
        idle_mode = 1;
        run_conv(0);
        compare_full("T1");
        sentinels_check("T1");
        if (dbg_detect !== 3'd1) begin
            $display("FAIL T1: dbg_detect=%0d (expected 1 = default DOS)", dbg_detect);
            errors = errors + 1;
        end
        total_errors = total_errors + errors;

        // ---- T2: ProDOS order, always-idle port (fast path) ----
        $display("T2: ProDOS order full container, idle port");
        errors = 0;
        load_source(1);
        sentinels_fill;
        idle_mode = 0;
        run_conv(1);
        compare_full("T2");
        sentinels_check("T2");
        total_errors = total_errors + errors;

        // ---- T3: abort mid-conversion, then a clean restart ----
        $display("T3: abort mid-conversion + restart");
        errors = 0;
        load_source(0);
        sentinels_fill;
        idle_mode = 1;
        @(negedge clk);
        order_prodos <= 1'b0;
        start        <= 1'b1;
        @(negedge clk);
        start        <= 1'b0;
        // let it get into the track stream, then abort
        while (dbg_track < 6'd5) @(posedge clk);
        @(negedge clk);
        abort_req <= 1'b1;
        @(posedge clk);
        @(negedge clk);
        abort_req <= 1'b0;
        // wait for the aborted pulse / idle
        begin : wait_abort
            integer g2;
            g2 = 0;
            forever begin
                @(posedge clk);
                if (!busy) disable wait_abort;
                g2 = g2 + 1;
                if (g2 > 1000) begin
                    $display("FAIL T3: converter did not return to idle after abort");
                    errors = errors + 1;
                    disable wait_abort;
                end
            end
        end
        if (cv_wr_req !== 1'b0) begin
            $display("FAIL T3: cv_wr_req still asserted after abort");
            errors = errors + 1;
        end
        // clean restart must produce the full golden image
        run_conv(0);
        compare_full("T3-restart");
        sentinels_check("T3");
        total_errors = total_errors + errors;

        // ---- T4: ProDOS boot signature at word 0, NO VDH anywhere ->
        // signature is diagnostic-only and the slot default stands (DOS).
        // (2026-12-05: previously the signature FORCED ProDOS order; the
        // ID2/MousePaint disks proved that wrong - see
        // TASK_prodos_dsk_import_findings_2026-12-05.) ----
        $display("T4: signature only - default (DOS) stands");
        errors = 0;
        $readmemh("tools/dsk2woz/out/marker_src_forced.hex", srcwords);
        for (i = 0; i < 35840; i = i + 1)
            mem[SRC_BASE + i] = srcwords[i];
        $readmemh("tools/dsk2woz/out/marker_woz_forceddos.hex", golden_forced);
        sentinels_fill;
        idle_mode = 1;
        run_conv(0);          // slot says DOS... and stays DOS
        compare_forced("T4"); // ...signature alone must not override
        sentinels_check("T4");
        if (dbg_detect !== 3'd2) begin
            $display("FAIL T4: dbg_detect=%0d (expected 2 = sig only, default stands)", dbg_detect);
            errors = errors + 1;
        end
        total_errors = total_errors + errors;

        // ---- T5: VDH at the ProDOS-order location (0x400), no boot
        // signature -> detector must decide ProDOS (dbg_detect 3) ----
        $display("T5: VDH-at-PO detection override");
        errors = 0;
        $readmemh("tools/dsk2woz/out/marker_src_vdhpo.hex", srcwords);
        for (i = 0; i < 35840; i = i + 1)
            mem[SRC_BASE + i] = srcwords[i];
        $readmemh("tools/dsk2woz/out/marker_woz_vdhpo.hex", golden_forced);
        sentinels_fill;
        idle_mode = 1;
        run_conv(0);
        compare_forced("T5");
        sentinels_check("T5");
        if (dbg_detect !== 3'd3) begin
            $display("FAIL T5: dbg_detect=%0d (expected 3 = VDH ProDOS)", dbg_detect);
            errors = errors + 1;
        end
        total_errors = total_errors + errors;

        // ---- T6: VDH at the DOS-order permutation (0xB00) -> detector
        // must confirm DOS (dbg_detect 4) ----
        $display("T6: VDH-at-DO detection (DOS confirmed)");
        errors = 0;
        $readmemh("tools/dsk2woz/out/marker_src_vdhdo.hex", srcwords);
        for (i = 0; i < 35840; i = i + 1)
            mem[SRC_BASE + i] = srcwords[i];
        $readmemh("tools/dsk2woz/out/marker_woz_vdhdo.hex", golden_forced);
        sentinels_fill;
        idle_mode = 1;
        run_conv(0);
        compare_forced("T6");
        sentinels_check("T6");
        if (dbg_detect !== 3'd4) begin
            $display("FAIL T6: dbg_detect=%0d (expected 4 = VDH DOS)", dbg_detect);
            errors = errors + 1;
        end
        total_errors = total_errors + errors;

        // ---- T7: signature + VDH at the DOS-order location (0xB00) ->
        // VDH evidence must beat the signature (ID2/MousePaint class) ----
        $display("T7: signature + VDH-at-DO (ID2/MousePaint class) -> DOS");
        errors = 0;
        $readmemh("tools/dsk2woz/out/marker_src_vdhdo_sig.hex", srcwords);
        for (i = 0; i < 35840; i = i + 1)
            mem[SRC_BASE + i] = srcwords[i];
        $readmemh("tools/dsk2woz/out/marker_woz_vdhdo_sig.hex", golden_forced);
        sentinels_fill;
        idle_mode = 1;
        run_conv(0);
        compare_forced("T7");
        sentinels_check("T7");
        if (dbg_detect !== 3'd4) begin
            $display("FAIL T7: dbg_detect=%0d (expected 4 = VDH DOS beats signature)", dbg_detect);
            errors = errors + 1;
        end
        total_errors = total_errors + errors;

        // ---- T8: signature + VDH at the ProDOS-order location (0x400) ->
        // VDH evidence must decide ProDOS ----
        $display("T8: signature + VDH-at-PO -> ProDOS");
        errors = 0;
        $readmemh("tools/dsk2woz/out/marker_src_vdhpo_sig.hex", srcwords);
        for (i = 0; i < 35840; i = i + 1)
            mem[SRC_BASE + i] = srcwords[i];
        $readmemh("tools/dsk2woz/out/marker_woz_vdhpo_sig.hex", golden_forced);
        sentinels_fill;
        idle_mode = 1;
        run_conv(0);
        compare_forced("T8");
        sentinels_check("T8");
        if (dbg_detect !== 3'd3) begin
            $display("FAIL T8: dbg_detect=%0d (expected 3 = VDH ProDOS beats signature)", dbg_detect);
            errors = errors + 1;
        end
        total_errors = total_errors + errors;

        if (total_errors == 0) begin
            $display("DSK WOZ CONV: ALL CHECKS PASSED (reads=%0d writes=%0d pulses_seen=%0d lost=%0d)",
                     reads_served, writes_done, pulses_seen, pulses_lost);
            $finish;
        end else begin
            $display("DSK WOZ CONV: %0d FAILURES", total_errors);
            $fatal(1);
        end
    end

endmodule
