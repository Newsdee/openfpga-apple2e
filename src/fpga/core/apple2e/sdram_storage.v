//
// sdram_storage.v - the SDRAM image-storage path (M0 rework, Units 1-4)
//
//   host (clk_74a) --bridge word write--> slot_fifo --(CDC)--> disk_store
//     --word port (ctrl domain)--> io_sdram_pocket --> 64MiB DRAM
//   disk_verifier (machine domain) reads the image back through the same
//   word port (level handshakes; M0 protocol: load phase and verify
//   phase never overlap - M1 adds the machine fetcher under arbitration).
//
// Clocks (all inputs; the top provides them from the mp2 PLL):
//   clk_74a      74.25 MHz  host/bridge domain (FIFO write side, config)
//   ctrl_clk    133.12 MHz  io_sdram controller domain
//   chip_clk    133.12 MHz  SDRAM chip clock (180 deg vs ctrl)
//   clk_90      133.12 MHz  (unused, kept for the Pocket controller)
//   clk_mach    14.318 MHz  machine domain (verifier)
//
// Reset: sdram_path_rst (active-HIGH, from core power/PLL-por in the
// host domain) resets FIFO/store/verifier. A MACHINE reset must NOT be
// routed in here - the resident image survives host resets.
//
// Host protocol:
//   1. wait status_setup_done (top: machine PLL lock AND boot_done);
//   2. write the image: bridge word writes to the 64MiB window
//      (bridge_addr[31:26]==0; word address = bridge_addr[25:2]);
//   3. read flags until load_drained;
//   4. write cfg: n_bytes (0xF9000004), then start (0xF9000024[0]);
//   5. read flags until verifier_done; compare crc/first/last against
//      PC-computed fixture values.
//
`timescale 1ns/10ps
module sdram_storage (
    // ---- host domain ----
    input  wire        clk_74a,
    input  wire        sdram_path_rst,      // active-high, core POR
    input  wire        bridge_wr,
    input  wire [31:0] bridge_addr,
    input  wire [31:0] bridge_wr_data,
    output wire        init_done,           // boot_done (synced to 74.25)
    output wire        load_drained,
    output wire        store_busy,
    output wire        store_timeout,
    output wire [23:0] words_received,
    output wire [23:0] words_committed,
    output wire        fifo_overflow,       // native 74.25
    output wire [8:0]  fifo_high_water,     // native 74.25
    input  wire [31:0] diag_addr,           // 0xF9xxxxxx offset (top routes)
    input  wire        diag_rd,
    output reg  [31:0] diag_rd_data,
    input  wire        diag_wr,             // top pre-decoded 0xF9 writes
    input  wire [3:0]  diag_wr_sel,         // 4=n_bytes, 9=start
    // ---- APF data-slot handshake (core_bridge_cmd; already on clk_74a) ----
    input  wire        ds_requestwrite,     // 0082 pulse (1-2 cycles)
    input  wire [15:0] ds_requestwrite_id,  // slot id from 0082
    input  wire [31:0] ds_requestwrite_size,// exact file size (bytes)
    input  wire        ds_allcomplete,      // 008F level (cleared by next 0082)
    input  wire [31:0] timeout_override,    // verifier test hook (top ties 32'd0)
    // ---- machine domain ----
    input  wire        clk_mach,
    input  wire        rst_n_mach,          // = ~sdram_path_rst
    output wire        ver_done,
    output wire        ver_ok,
    output wire        ver_stuck,
    output wire [31:0] ver_crc32,
    output wire [31:0] ver_first_word,
    output wire [31:0] ver_last_word,
    output wire [15:0] ver_words_readout,
    // ---- image fingerprint (machine domain, for the on-screen overlay;
    //      see disk_verifier.v header for the byte/window semantics) ----
    output wire [127:0] fp_first_m,      // file bytes [0:15]
    output wire [127:0] fp_last_m,       // file bytes [n-16:n-1]
    output wire [127:0] fp_w_m,          // {w0,w1,w2,w3} 64 KB window CRC32s
    output wire [31:0] n_bytes_m,           // config in machine domain
    output wire        store_timeout_m,     // for the on-screen overlay
    output wire        fifo_overflow_m,     // for the on-screen overlay

    // ---- M1 sector service (WOZ engine transport) ----
    // Machine-domain ports for the Unit-3 emitter; the top wires them
    // to the WOZ engine's block transport (Unit 5).
    input  wire        fetch_req,
    input  wire [15:0] fetch_lba,           // 512-byte sector number
    output wire        fetch_busy,
    output wire        sector_ready,
    output wire [15:0] sector_lba,      // lba of the published window (stale-window guard)
    input  wire [8:0]  sector_byte_addr,
    output wire [7:0]  sector_byte_data,
    input  wire        sector_done,
    output wire        fetch_fault,
    // ---- load/verify coordinator result (machine domain, for overlay) ----
    output wire        res_valid_m,         // result latched (rising edge -> show)
    output wire [1:0]  res_code_m,          // 0=OK, 1=FAIL, 2=NOFILE
    output wire [1:0]  res_fail_m,          // subcode: 0=ST(uck), 1=OV, 2=TO, 3=IN
    output wire [31:0] res_crc_m,
    output wire [31:0] res_nbytes_m,
    output wire        new_load_m,          // 1-mach-cycle pulse: a new 0082
                                            // generation started (proactive
                                            // unmount so the engine stops
                                            // scanning the old image during
                                            // the new load, freeing the port)
    output wire [2:0]  stage_m,             // furthest stage 0..6 (overlay marker)
    // ---- SDRAM clocks + pads ----
    input  wire        ctrl_clk,
    input  wire        chip_clk,
    input  wire        clk_90,
    output wire [12:0] dram_a,
    output wire [1:0]  dram_ba,
    inout  wire [15:0] dram_dq,
    output wire [1:0]  dram_dqm,
    output wire        dram_clk,
    output wire        dram_cke,
    output wire        dram_ras_n,
    output wire        dram_cas_n,
    output wire        dram_we_n,
    // ---- W1 savestate clients (ctrl domain): routed to owner0 ----
    // The savestate slot (mach/ctrl) and the host bridge (74a/ctrl) reach the
    // SDRAM word port through the owner, same as the store clients. The top
    // wires slot ssrd/sswr -> here -> owner0 ssrd/sswr, and bridge hr/hwr ->
    // here -> owner0 hr/hwr. port_wr_idle is the owner's write-issue gate
    // (high when SDRAM is initialized and no read level is armed); the top
    // fans it to both the slot and the bridge (their pulse gates).
    input  wire         ssrd_req,
    input  wire [23:0]  ssrd_addr,
    output wire         ssrd_done,
    output wire [31:0]  ssrd_data,
    input  wire         sswr_req,
    input  wire [23:0]  sswr_addr,
    input  wire [31:0]  sswr_data,
    output wire         sswr_done,
    output wire         sswr_busy,
    input  wire         hr_req,
    input  wire [23:0]  hr_addr,
    output wire         hr_done,
    output wire [31:0]  hr_data,
    input  wire         hwr_req,
    input  wire [23:0]  hwr_addr,
    input  wire [31:0]  hwr_data,
    output wire         hwr_done,
    output wire         hwr_busy,
    output wire         port_wr_idle,
    // 2026-11-16 savestate SSD/SSX serial debug (REVERT for shipping):
    // port/owner state word for the tracer's SSX line (all ctrl domain).
    output wire [15:0]  dbg_ss_state
    // 2026-11-19 SSH/SO diagnostic (DEVKEY_DIAG build): per-client request
    // levels + port busy + sector-fetch engine state, all ctrl domain,
    // crossed once to 74a in the existing ssd_snap spare bits. The SSY
    // line already covers the machine side; this covers the shared
    // host->machine word port for the 2026-11-19 WOZ+HDV co-failure.
    , output wire [7:0]  dbg_so_state
    // 2026-11-28 DSK serial diagnostic (DEVKEY_DIAG build, REVERT for
    // shipping): raw-load pipeline snapshot for the devkey_uart DSK line.
    // 2026-11-29 expert-review rework: the old layout was useless for the
    // exact test it was added for (gen_words[23:16] is zero for the whole
    // 35,840-word DSK transfer; sticky since-reset flags; live conv nibbles
    // sampled ~250 ms apart while a conversion takes ~215 ms). Now w0/w1
    // are PER-GENERATION (cleared on each 0082) and frozen where needed:
    //   w0 [31:0]: [2:0] co_st [3] raw_gen [4] prodos_gen [6:5] res_code
    //              [8:7] res_fail [9] res_valid [13:10] stg[3:0]
    //              [17:14] {cv_to,cv_fault,cv_done,cv_started}_g
    //              [20:18] raw_id_g (0 none 1 WOZ 5 raw 6 raw-legacy 7 other)
    //              [27:21] declared size[22:16] (0x23 = 0x23000 = 143,360 B)
    //              [28] off_drop_g (a FIFO-full write was dropped)
    //              [29] out_range_g (accepted write outside scratch words
    //               [65536,131072)) [31:30] cv_term (0 none 1 done 2 fault 3 TO)
    //   w1 [63:32]: [47:32] acc_words[15:0] (writes ACCEPTED by a non-full
    //                FIFO; a clean DSK = 35840 = 0x8C00)
    //              [55:48] acc_first[7:0] word addr[20:13] (expect 8 = 0x40000)
    //              [63:56] acc_last[7:0]  word addr[20:13] (expect 25 = 0x62FFC)
    //   w2 [95:64]: machine-domain mount events (top-level):
    //              [2:0] mc_state [3] zero-size EJECT rise seen [4] nonzero
    //              MOUNT rise seen [5] LBA-0 fetch seen [6] LBA-0 while
    //              nonzero-mounted [9:7] eject rises [12:10] mount rises
    //              [15:13] LBA-0 fetches [17:16] last rise class
    //              [26:20] last mount size[22:16] (expect 0x39 = 234,496 B)
    // The old sticky seen_* since-reset flags and gen_words[23:16] are gone
    // (stg[] per-generation stages replace them; gen_words stays INTERNAL
    // for the coordinator's completion gates). Full 64-bit map consumed by
    // devkey_uart (DSK line, 3 hex words) + the top's w2 machine-events.
    , output wire [95:0] dbg_dsk
);

    // Image-fingerprint diagnostics fan-out (M1): the top-level FP_DIAG
    // parameter enables the disk_verifier window CRCs/head-tail latches
    // here; the top passes the same value to the status overlay's SHOW_FP
    // (which draws rows 65..95). Shipping builds keep both 0 - the
    // diagnostic is one parameter away for the next hardware-load mystery.
    parameter FP_EN = 1'b0;

    // ==================================================================
    // host -> FIFO (74.25 MHz)
    // 64MiB window per the basicassets reference mapping:
    // bridge_addr[31:26]==0, word address = bridge_addr[25:2] -> full chip.
    // ==================================================================
    wire fifo_wr_en = bridge_wr && (bridge_addr[31:26] == 5'b0);

    wire        fifo_full;
    wire        fifo_empty, fifo_rd_valid;
    wire        fifo_rd_en;
    wire [23:0] fifo_rd_addr;
    wire [31:0] fifo_rd_data;

    // Note (Quartus Warning 276027): the slot_fifo is inferred as a dual-clock
    // RAM, so the read-during-write behavior is formally undefined. It is
    // structurally safe here: the FIFO's own full/empty signalling keeps the
    // write pointer from lapping the read pointer (no write-when-full /
    // read-when-empty), so a same-address same-cycle read+write never occurs.
    // Kept visible (not suppressed) as a guard if the FIFO gating ever changes.
    // Hardened 2026-12-02 (placement lottery): the 00:27 Sound-Mix build's
    // reflow lost the WOZ/DSK load margin - the host streams faster than the
    // store drains and a full FIFO DROPS writes (no backpressure), so the
    // 4MB WOZ / 143KB DSK loads failed readback-verify while 16-byte .a2k
    // and small .a2o loads (under the old 256-word absorption) kept working.
    // 512 doubles burst absorption (AW lookup already covers 512; do NOT
    // use 1024 - it has no AW entry and would silently degrade to 64).
    slot_fifo #(.DEPTH(512)) sf0 (
        .wr_clk    ( clk_74a ),
        .rst       ( sdram_path_rst ),
        .wr_en     ( fifo_wr_en ),
        .wr_addr   ( bridge_addr[25:2] ),
        .wr_data   ( bridge_wr_data ),
        .overflow_clr( ovf_clr_74 ),
        .full      ( fifo_full ),
        .overflow  ( fifo_overflow ),
        .high_water( fifo_high_water ),
        .rd_clk    ( ctrl_clk ),
        .empty     ( fifo_empty ),
        .rd_en     ( fifo_rd_en ),
        .rd_valid  ( fifo_rd_valid ),
        .rd_addr   ( fifo_rd_addr ),
        .rd_data   ( fifo_rd_data )
    );

    // ==================================================================
    // store owner (ctrl domain)
    // ==================================================================
    wire        sdram_init_done;   // io_sdram_pocket.boot_done
    wire        sw_word_wr, sw_word_done;
    wire [23:0] sw_word_addr;
    wire [31:0] sw_word_data;
    wire        store_busy_i, load_drained_i, store_timeout_i;
    wire [23:0] words_received_i, words_committed_i;

    // TIMEOUT_CYCLES 16384 (was 4096): per-word-op watchdog, hardened
    // 2026-12-02 with the FIFO depth - a placement that lengthens any
    // store path must not flip a valid load to FAIL (same lottery as
    // above; 16384 fits the 16-bit timeout_cnt).
    disk_store #(.TIMEOUT_CYCLES(16384)) dst0 (
        .clk              ( ctrl_clk ),
        .rst_n            ( ~sdram_path_rst ),
        .fifo_empty       ( fifo_empty ),
        .fifo_rd_en       ( fifo_rd_en ),
        .fifo_rd_valid    ( fifo_rd_valid ),
        .fifo_rd_addr     ( fifo_rd_addr ),
        .fifo_rd_data     ( fifo_rd_data ),
        .word_wr          ( sw_word_wr ),
        .word_addr        ( sw_word_addr ),
        .word_data        ( sw_word_data ),
        .word_busy        ( ov_st_busy ),
        .word_done        ( ov_st_done ),
        .init_done        ( sdram_init_done ),
        .store_busy       ( store_busy_i ),
        .load_drained     ( load_drained_i ),
        .words_received   ( words_received_i ),
        .words_committed  ( words_committed_i ),
        .timeout          ( store_timeout_i ),
        .timeout_clr      ( to_clr_c )
    );

    // Per-generation fault scoping (coordinator, below): on each new 0082
    // the sticky FIFO-overflow flag is cleared in its own (write = clk_74a)
    // domain, and the store's sticky timeout latch via a 2FF level into
    // the (faster) ctrl domain. Each load generation reports only its own
    // faults; the slot is reloadable, so stale flags must not poison the
    // next result.
    wire       ovf_clr_74 = ds0082;   // 1-2 cycle pulse, write domain
    reg  [1:0] toclr_s;
    wire       to_clr_c;             // ctrl-domain level (~1-3 cycles)
    always @(posedge ctrl_clk)
        toclr_s <= {toclr_s[0], ds0082};
    assign to_clr_c = toclr_s[1];

    // ==================================================================
    // word-port read shim (verifier <-> owner, levels only)
    // ==================================================================
    wire        v_req;
    wire [23:0] v_req_addr;

    reg  [1:0] vreq_s;
    reg  [23:0] var_s;
    always @(posedge ctrl_clk) begin
        vreq_s <= {vreq_s[0], v_req};
        var_s  <= v_req_addr;     // stable while v_req is high
    end

    // The M0 req_kind address mux is replaced by the explicit word-port
    // OWNER: it latches each accepted request's {client, address, length,
    // generation} and routes read data only to the latched owner (expert
    // M1 review: the convention serializer was not a general arbiter).
    // M1 serialization: load (store) -> verify -> mounted fetch.
    wire        ov_st_busy, ov_st_done, ov_vr_done, ov_fc_active, ov_fc_done;
    wire        ov_word_rd, ov_word_wr, ov_word_busy, ov_word_done, ov_word_rd_valid;
    wire        ov_word_op_start;   // 2026-11-16: port op-start pulse -> owner attribution
    // 2026-11-16 SSD/SSX taps (REVERT for shipping)
    wire [5:0] dbg_port_state;
    wire       dbg_port_wr_q, dbg_port_rd_q;
    wire [3:0] dbg_owner_inflight;
    // SSD/SSX state word (REVERT for shipping):
    //   [5:0] port FSM state   [6] port wr queue   [7] port rd queue
    //   [10:8] owner in-flight client (low 3 bits; the CV codes 8/9 lose
    //   their MSB in this REVERT-marked tap)  [11] port_wr_idle
    //   [12] owner word_wr level  [13] owner word_rd level  [15:14] spare
    assign dbg_ss_state = {2'b0, ov_word_rd, ov_word_wr, port_wr_idle,
                           dbg_owner_inflight[2:0], dbg_port_rd_q, dbg_port_wr_q,
                           dbg_port_state};
    wire [23:0] ov_word_addr, ov_fc_addr;
    wire [31:0] ov_word_data, ov_word_q, ov_vr_data, ov_fc_data;
    wire [7:0]  ov_fc_gen, ov_fc_done_len, ov_fc_done_gen;
    wire        ov_fc_word_valid;
    wire        fc_req_w;
    wire [23:0] fc_addr_w;
    wire [7:0]  fc_gen_w;
    // one read client at a time: the fetcher level is masked while the
    // verifier level is high (the M0 invariant that kept the port's
    // single queue unambiguous, now explicit)
    wire fc_req_eff = fc_req_w && !vreq_s[1];
    // 2026-11-19 SO diagnostic word (see port comment). A frozen word with
    // fc_req asserted + fetch_busy clear names a fetch request the sector
    // engine never serviced; ssrd/sswr/hr/hwr levels show a client holding
    // the port while the transport waits.
    assign dbg_so_state = {fc_req_eff, ov_word_busy, fetch_busy, sector_ready,
                           ssrd_req, sswr_req, hr_req, hwr_req};

    // image generation + live size: 74.25 -> ctrl (133.12) crossings.
    // A torn multi-bit sync only ever looks like a different generation
    // (worst case: one in-flight sector is discarded a cycle early - the
    // safe direction).
    reg [7:0]  gen_74;
    always @(posedge clk_74a)
        if (ds0082)
            gen_74 <= gen_74 + 8'd1;   // new slot load accepted
    reg [31:0] ldsize_c1, ldsize_c2;
    reg [7:0]  gen_c1, gen_c2;
    always @(posedge ctrl_clk) begin
        ldsize_c1 <= ld_size;
        ldsize_c2 <= ldsize_c1;
        gen_c1    <= gen_74;
        gen_c2    <= gen_c1;
    end

    // 74.25 -> machine: new-load generation pulse. gen_74 is stable for the
    // whole load (>> a machine sync), so a torn multi-bit sync can only
    // manifest as a spurious single change - a safe direction, since the
    // only consumer (the mount controller) reacts to a change by ejecting
    // the mounted drive, which is exactly what a reload wants.
    reg [7:0] gen_m1, gen_m2, gen_m3, gen_m3_d;
    always @(posedge clk_mach) begin
        gen_m1   <= gen_74;
        gen_m2   <= gen_m1;
        gen_m3   <= gen_m2;
        gen_m3_d <= gen_m3;
    end
    assign new_load_m = (gen_m3 !== gen_m3_d);

    // ==================================================================
    // DSK->WOZ converter (PLAN_DSK_WOZ_IMPORT_2026-11-27 §3/§4). Ctrl
    // domain. Reads the staged raw source (word base RAW_SRC_BASE_WORDS =
    // byte 0x40000, the raw slots' data.json address) and writes the
    // generated WOZ2 at dst base 0 (the native fetcher's existing base).
    // Source [65536,101376) words and output [0,58624) words do NOT
    // overlap; the converter only ever reads the source region and writes
    // the output region, so an in-place raw->woz overwrite cannot occur.
    // ==================================================================
    localparam [23:0] RAW_SRC_BASE_WORDS = 24'd65536;   // = 0x40000 >> 2
    localparam [23:0] CONV_DST_BASE_WORDS = 24'd0;
    localparam [31:0] CONV_TIMEOUT_74 = 32'd16000000;   // ~215 ms @ 74.25 MHz

    // start handshake: 74a toggle -> ctrl edge pulse. The toggle fires on
    // the 0082-accepted generation's entry into CO_CONV (co_nxt_is_conv is
    // set in the coordinator below); payload (order/base) is quasi-static
    // for the whole generation, so a plain 2FF + edge detect is safe.
    reg conv_tg_74;
    reg [1:0] conv_tg_c;
    reg conv_tg_c_d;
    wire conv_start_c = (conv_tg_c[1] != conv_tg_c_d);
    always @(posedge clk_74a)
        if (co_nxt_is_conv)
            conv_tg_74 <= ~conv_tg_74;
    always @(posedge ctrl_clk) begin
        conv_tg_c   <= {conv_tg_c[0], conv_tg_74};
        conv_tg_c_d <= conv_tg_c[1];
    end

    wire        conv_busy_c, conv_done_c, conv_aborted_c, conv_fault_c;
    wire [2:0]  conv_fault_code_c;
    wire [5:0]  conv_dbg_track_c;
    wire [2:0]  conv_dbg_detect_c;   // 0=n/a 1=no evidence (DO default) 2=boot sig only (default stands) 3=VDH PO 4=VDH DO
    wire [3:0]  conv_dbg_state_c;    // 2026-11-28 serial diag (REVERT)
    wire        cv_rd_req_c, cv_rd_done_c, cv_wr_req_c, cv_wr_done_c;
    wire        cv_wr_busy_c;
    wire [23:0] cv_rd_addr_c, cv_wr_addr_c;
    wire [31:0] cv_rd_data_c, cv_wr_data_c;

    // order select + abort crossed to ctrl. prodos_gen_74 is stable for the
    // generation (>> a 2FF sync). abort = a NEW 0082 generation supersedes
    // the in-flight conversion; the level is held one extra ctrl cycle so
    // the converter's synchronous abort check cannot miss it.
    reg prodos_gen_c1, prodos_gen_c2;
    reg [2:0] conv_abort_cs;
    always @(posedge ctrl_clk) begin
        prodos_gen_c1 <= prodos_gen_74;
        prodos_gen_c2 <= prodos_gen_c1;
        conv_abort_cs <= {conv_abort_cs[1:0], ds0082};
    end
    wire conv_abort_c = conv_abort_cs[2] | conv_abort_cs[1];

    dsk_woz_conv conv0 (
        .clk          ( ctrl_clk ),
        .rst_n        ( ~sdram_path_rst ),
        .start        ( conv_start_c ),
        .order_prodos ( prodos_gen_c2 ),
        .src_base     ( RAW_SRC_BASE_WORDS ),
        .dst_base     ( CONV_DST_BASE_WORDS ),
        .abort_req    ( conv_abort_c ),
        .busy         ( conv_busy_c ),
        .done         ( conv_done_c ),
        .aborted      ( conv_aborted_c ),
        .fault        ( conv_fault_c ),
        .fault_code   ( conv_fault_code_c ),
        .dbg_track    ( conv_dbg_track_c ),
        .dbg_detect   ( conv_dbg_detect_c ),
        .dbg_state    ( conv_dbg_state_c ),
        .cv_rd_req    ( cv_rd_req_c ),
        .cv_rd_addr   ( cv_rd_addr_c ),
        .cv_rd_done   ( cv_rd_done_c ),
        .cv_rd_data   ( cv_rd_data_c ),
        .cv_wr_req    ( cv_wr_req_c ),
        .cv_wr_addr   ( cv_wr_addr_c ),
        .cv_wr_data   ( cv_wr_data_c ),
        .cv_wr_done   ( cv_wr_done_c ),
        .cv_wr_busy   ( cv_wr_busy_c ),
        .port_wr_idle ( port_wr_idle )
    );

    // done/fault crossed back to 74a. conv_done/conv_fault are 1-CTRL-CYCLE
    // pulses (7.5 ns) - SHORTER than a 74a period (13.5 ns), so a direct
    // synch_3 level sync can miss them entirely (measured: conversion
    // finished, the coordinator never saw done and timed out). Instead each
    // pulse TOGGLES a ctrl-domain flip-flop (a persistent level change a
    // 2FF sync can never miss); the 74a side snapshots the synced toggle at
    // CO_CONV entry (co_nxt_is_conv) and detects a CHANGE - so a stale
    // toggle from the previous generation can never be mistaken for this
    // generation's completion.
    reg conv_done_tg_c, conv_fault_tg_c;
    always @(posedge ctrl_clk) begin
        if (sdram_path_rst) begin   // active-HIGH core POR (like the rest of this file)
            conv_done_tg_c  <= 1'b0;
            conv_fault_tg_c <= 1'b0;
        end else begin
            if (conv_done_c)  conv_done_tg_c  <= ~conv_done_tg_c;
            if (conv_fault_c) conv_fault_tg_c <= ~conv_fault_tg_c;
        end
    end
    reg [1:0] cvdtg_s, cvftg_s;
    always @(posedge clk_74a) begin
        cvdtg_s <= {cvdtg_s[0], conv_done_tg_c};
        cvftg_s <= {cvftg_s[0], conv_fault_tg_c};
    end
    // snapshot registers live IN the coordinator block (captured on the
    // CO_DRAIN->CO_CONV decision edge, one cycle BEFORE CO_CONV first
    // evaluates conv_done_74 - a separate co_nxt_is_conv-gated block would
    // update one cycle too late and the first CO_CONV cycle would see the
    // PREVIOUS generation's toggle as a false completion).
    reg cvdtg_snap, cvftg_snap;
    wire conv_done_74  = (cvdtg_s[1] != cvdtg_snap);
    wire conv_fault_74 = (cvftg_s[1] != cvftg_snap);

    // conversion timeout counter (74a); held at 0 unless converting
    reg [31:0] conv_to_74;
    always @(posedge clk_74a)
        if (co_st != CO_CONV) conv_to_74 <= 32'd0;
        else                  conv_to_74 <= conv_to_74 + 32'd1;

    // fetcher bound: a raw generation publishes the CONVERTED size so the
    // engine's last output LBA (457) is served, not the raw source's (279).
    // Safe for the whole generation: the proactive eject (new_load_m) keeps
    // the fetcher idle until the converted result mounts.
    reg raw_gen_c1, raw_gen_c2;
    always @(posedge ctrl_clk) begin
        raw_gen_c1 <= raw_gen_74;
        raw_gen_c2 <= raw_gen_c1;
    end
    wire [31:0] fetch_nbytes_c = raw_gen_c2 ? CONV_OUT_SIZE : ldsize_c2;

    sdram_word_owner owner0 (
        .clk        ( ctrl_clk ),
        .rst_n      ( ~sdram_path_rst ),
        .word_rd    ( ov_word_rd ),
        .word_wr    ( ov_word_wr ),
        .word_addr  ( ov_word_addr ),
        .word_data  ( ov_word_data ),
        .word_q     ( ov_word_q ),
        .word_busy  ( ov_word_busy ),
        .word_done  ( ov_word_done ),
        .word_rd_valid( ov_word_rd_valid ),
        .word_op_start( ov_word_op_start ),
        .init_done  ( sdram_init_done ),
        .st_req     ( sw_word_wr ),
        .st_addr    ( sw_word_addr ),
        .st_data    ( sw_word_data ),
        .st_busy    ( ov_st_busy ),
        .st_done    ( ov_st_done ),
        .vr_req     ( vreq_s[1] ),
        .vr_addr    ( var_s ),
        .vr_done    ( ov_vr_done ),
        .vr_data    ( ov_vr_data ),
        .fc_req     ( fc_req_eff ),
        .fc_addr    ( fc_addr_w ),
        .fc_gen     ( fc_gen_w ),
        .fc_active  ( ov_fc_active ),
        .fc_word_valid( ov_fc_word_valid ),
        .fc_done    ( ov_fc_done ),
        .fc_data    ( ov_fc_data ),
        .fc_done_len( ov_fc_done_len ),
        .fc_done_gen( ov_fc_done_gen ),
        // W1 savestate clients (slot ssrd/sswr + bridge hr/hwr) + write gate
        .ssrd_req   ( ssrd_req ),   .ssrd_addr ( ssrd_addr ),   .ssrd_done ( ssrd_done ),   .ssrd_data ( ssrd_data ),
        .sswr_req   ( sswr_req ),   .sswr_addr ( sswr_addr ),   .sswr_data ( sswr_data ),   .sswr_done ( sswr_done ),   .sswr_busy ( sswr_busy ),
        .hr_req     ( hr_req ),     .hr_addr   ( hr_addr ),     .hr_done   ( hr_done ),     .hr_data   ( hr_data ),
        .hwr_req    ( hwr_req ),    .hwr_addr  ( hwr_addr ),    .hwr_data  ( hwr_data ),    .hwr_done  ( hwr_done ),    .hwr_busy  ( hwr_busy ),
        .cv_rd_req  ( cv_rd_req_c ),  .cv_rd_addr ( cv_rd_addr_c ),
        .cv_rd_done ( cv_rd_done_c ), .cv_rd_data ( cv_rd_data_c ),
        .cv_wr_req  ( cv_wr_req_c ),  .cv_wr_addr ( cv_wr_addr_c ),
        .cv_wr_data ( cv_wr_data_c ), .cv_wr_done ( cv_wr_done_c ),
        .cv_wr_busy ( cv_wr_busy_c ),
        .port_wr_idle( port_wr_idle ),
        .port_rd_q   ( dbg_port_rd_q ),   // 2026-11-28: load-bearing (word_addr
                                          // mux must track the port's real
                                          // read-queue dequeue decision)
        .dbg_inflight( dbg_owner_inflight )   // 2026-11-16 SSD/SSX (REVERT)
    );

    sdram_sector_fetch fetch0 (
        .clk_mach      ( clk_mach ),
        .rst_n_mach    ( rst_n_mach ),
        .clk_ctrl      ( ctrl_clk ),
        .rst_n_ctrl    ( ~sdram_path_rst ),
        .fetch_req     ( fetch_req ),
        .fetch_lba     ( fetch_lba ),
        .fetch_busy    ( fetch_busy ),
        .sector_ready  ( sector_ready ),
        .sector_lba    ( sector_lba ),
        .sector_byte_addr ( sector_byte_addr ),
        .sector_byte_data ( sector_byte_data ),
        .sector_done   ( sector_done ),
        .fetch_fault   ( fetch_fault ),
        .init_done     ( sdram_init_done ),
        .img_nbytes    ( fetch_nbytes_c ),
        .img_gen       ( gen_c2 ),
        .fc_req        ( fc_req_w ),
        .fc_addr       ( fc_addr_w ),
        .fc_gen        ( fc_gen_w ),
        .fc_active     ( ov_fc_active ),
        .fc_word_valid ( ov_fc_word_valid ),
        .fc_done       ( ov_fc_done ),
        .fc_data       ( ov_fc_data ),
        .fc_done_gen   ( ov_fc_done_gen )
    );

    // owner-level read completion + data -> machine (3FF + 2FF, as M0)
    reg  [2:0]  vdone_sync;
    reg  [31:0] vdata_s1, vdata_s2;
    always @(posedge clk_mach) begin
        vdone_sync <= {vdone_sync[1:0], ov_vr_done};
        vdata_s1   <= ov_vr_data;
        vdata_s2   <= vdata_s1;
    end
    wire v_rd_done    = vdone_sync[1];
    wire v_rd_data_ok = vdone_sync[2] & vdone_sync[1] & vdone_sync[0];

    // ==================================================================
    // config (74.25) + machine-domain syncs
    // ==================================================================
    reg  [31:0] v_n_bytes_host;
    reg         v_start_host;
    wire        v_start_sync;   // net: driven by synch_3 output port (Q17 10663)
    wire        v_start_pulse;
    wire        v_start_done;

    // Config writes: explicit 0xF9 diag writes win; otherwise the
    // load/verify coordinator drives the verifier start/n_bytes
    // (single procedural driver for both registers).
    always @(posedge clk_74a) begin
        if (diag_wr) begin
            if (diag_wr_sel == 4'd4)
                v_n_bytes_host <= bridge_wr_data;
            else if (diag_wr_sel == 4'd9)
                v_start_host   <= bridge_wr_data[0];
        end else if (ds0082 && v_start_host) begin
            v_start_host <= 1'b0;      // new generation: release any held start
        end else if (co_start_release) begin
            v_start_host <= 1'b0;      // verifier done: release start level
        end else if (co_start_arm) begin
            v_start_host   <= 1'b1;    // 0->1: synch_3 pulses the verifier
            v_n_bytes_host <= ld_size; // exact size (partial words masked in CRC)
        end
    end
    synch_3 s_vstart (.i(v_start_host), .o(v_start_sync), .clk(clk_mach), .rise(v_start_pulse));

    wire        v_busy, v_done_i, v_ok_i, v_stuck;
    wire [31:0] v_crc32, v_first_word, v_last_word;
    wire [15:0] v_words_read, v_words_readout;
    wire [31:0] v_nbytes_m;
    wire        store_timeout_m_i, fifo_overflow_m_i;

    synch_3 #(.WIDTH(32)) s_vnbytes (.i(v_n_bytes_host), .o(v_nbytes_m), .clk(clk_mach));
    synch_3 s_vto (.i(store_timeout_i), .o(store_timeout_m_i), .clk(clk_mach));
    synch_3 s_vovf (.i(fifo_overflow), .o(fifo_overflow_m_i), .clk(clk_mach));

    wire [127:0] v_fp_first, v_fp_last;
    wire [31:0]  v_fp_w0, v_fp_w1, v_fp_w2, v_fp_w3;

    disk_verifier #(.TIMEOUT_CYCLES(20000), .FP_EN(FP_EN)) ver0 (
        .clk(clk_mach), .rst_n(rst_n_mach),
        .n_bytes(v_nbytes_m), .start(v_start_pulse), .start_done(v_start_done),
        .req(v_req), .req_addr(v_req_addr),
        .rd_done(v_rd_done), .rd_data_ok(v_rd_data_ok), .rd_data(vdata_s2),
        .busy(v_busy), .done(v_done_i), .ok(v_ok_i), .stuck(v_stuck),
        .timeout_override(timeout_override),
        .crc32(v_crc32), .first_word(v_first_word), .last_word(v_last_word),
        .words_read(v_words_read), .words_readout(v_words_readout),
        .fp_first(v_fp_first), .fp_last(v_fp_last),
        .fp_w0(v_fp_w0), .fp_w1(v_fp_w1), .fp_w2(v_fp_w2), .fp_w3(v_fp_w3)
    );

    // Machine-domain passthrough (verifier and overlay share clk_mach - no CDC).
    assign fp_first_m = v_fp_first;
    assign fp_last_m  = v_fp_last;
    assign fp_w_m     = {v_fp_w0, v_fp_w1, v_fp_w2, v_fp_w3};

    // ==================================================================
    // diagnostics: 74.25-domain syncs + 0xF9 readout
    // ==================================================================
    wire        init_done_74, load_drained_74, store_busy_74, store_timeout_74;
    wire [23:0] words_received_74, words_committed_74;
    wire        v_done_74, v_ok_74, v_stuck_74, v_busy_74;
    wire [31:0] v_crc32_74, v_first_word_74, v_last_word_74;
    wire [15:0] v_words_readout_74;
    wire        v_done_rise_74;

    synch_3 s_sd0 (.i(sdram_init_done), .o(init_done_74), .clk(clk_74a));
    synch_3 s_sd1 (.i(load_drained_i), .o(load_drained_74), .clk(clk_74a));
    synch_3 s_sd2 (.i(store_busy_i), .o(store_busy_74), .clk(clk_74a));
    synch_3 s_sd3 (.i(store_timeout_i), .o(store_timeout_74), .clk(clk_74a));
    synch_3 #(.WIDTH(24)) s_sd4 (.i(words_received_i), .o(words_received_74), .clk(clk_74a));
    synch_3 #(.WIDTH(24)) s_sd5 (.i(words_committed_i), .o(words_committed_74), .clk(clk_74a));
    synch_3 s_v0 (.i(v_done_i), .o(v_done_74), .clk(clk_74a), .rise(v_done_rise_74));
    synch_3 s_v1 (.i(v_ok_i), .o(v_ok_74), .clk(clk_74a));
    synch_3 s_v2 (.i(v_stuck), .o(v_stuck_74), .clk(clk_74a));
    synch_3 s_v3 (.i(v_busy), .o(v_busy_74), .clk(clk_74a));
    synch_3 #(.WIDTH(32)) s_v4 (.i(v_crc32), .o(v_crc32_74), .clk(clk_74a));
    synch_3 #(.WIDTH(32)) s_v5 (.i(v_first_word), .o(v_first_word_74), .clk(clk_74a));
    synch_3 #(.WIDTH(32)) s_v6 (.i(v_last_word), .o(v_last_word_74), .clk(clk_74a));
    synch_3 #(.WIDTH(16)) s_v7 (.i(v_words_readout), .o(v_words_readout_74), .clk(clk_74a));

    // ==================================================================
    // Load/verify coordinator (host domain)
    //
    // Event-driven on the APF data-slot handshake (0082 request pulse /
    // 008F allcomplete level, both on clk_74a from core_bridge_cmd).
    // Contract: pulse-start / result-latch. Re-arms on every new disk
    // 0082 (the slot is reloadable); a machine reset does NOT re-arm
    // (the resident image survives; the result is simply held).
    //
    // Failure policy: transport errors, invalid size, and incomplete
    // transfers are REJECTED (FAIL) - never reported as success.
    // ==================================================================
    localparam [15:0] DISK_SLOT_ID = 16'd1;        // data.json "disk" slot (native WOZ)
    // DSK->WOZ import (PLAN_DSK_WOZ_IMPORT_2026-11-27): raw floppy load
    // slot(s). Sector order is decided by CONTENT DETECTION only (word-0
    // ProDOS boot signature > PO VDH > DO VDH > DOS default) - owner
    // decision 0.4.8-r2, PLAN_RAW_SLOT_UNIFY_2026-11-29: one picker slot.
    // Slot ID 4 is deliberately NOT used (the command-overlay branch owns
    // it).
    localparam [15:0] DSK_DOS_SLOT_ID    = 16'd5;  // THE raw slot (.dsk/.do/.po,
                                                    // detection-driven order)
    localparam [15:0] DSK_PRODOS_SLOT_ID = 16'd6;  // LEGACY alias (removed from
                                                    // data.json 0.4.8-r2; still
                                                    // decoded so remembered
                                                    // slot-6 replays behave
                                                    // exactly like slot 5)
    localparam [31:0] RAW_DSK_SIZE  = 32'd143360;  // enforced EXACTLY
    localparam [31:0] CONV_OUT_SIZE = 32'd234496;  // generated WOZ2 bytes
    localparam [31:0] SDRAM_CAP    = 32'h0400_0000; // 64 MiB

    // NOTE: 7 states need 3 bits (2'd4 truncated to 0 in a 2-bit reg -
    // that made CO_RES alias CO_IDLE and broke the result guard).
    localparam [2:0] CO_IDLE  = 3'd0,
                     CO_LOAD  = 3'd1,
                     CO_DRAIN = 3'd2,
                     CO_WAITV = 3'd3,
                     CO_RES   = 3'd4,
                     CO_CONV  = 3'd5;   // raw generation: converter running

    reg  [2:0]  co_st;
    reg         co_nxt_is_conv;   // 1-cycle: this edge enters CO_CONV (conv start toggle)
    reg  [31:0] ld_size;      // exact byte size latched from 0082
    reg  [23:0] exp_words;    // (ld_size + 3) >> 2
    reg  [23:0] gen_words;    // words accepted into FIFO this generation
    reg         allc_s;

    wire        ds0082_woz = ds_requestwrite && (ds_requestwrite_id == DISK_SLOT_ID);
    wire        ds0082_dos = ds_requestwrite && (ds_requestwrite_id == DSK_DOS_SLOT_ID);
    wire        ds0082_pro = ds_requestwrite && (ds_requestwrite_id == DSK_PRODOS_SLOT_ID);
    wire        ds0082_raw = ds0082_dos || ds0082_pro;
    // any floppy-slot load: one generation counter, one eject path. Both a
    // native WOZ and a raw DSK load REPLACE the same floppy (never a second
    // drive); a remembered multi-slot cold replay resolves deterministically:
    // the LAST 0082 generation wins (each bumps gen/ejects and publishes its
    // own result; the mount controller consumes results in order).
    wire        ds0082    = ds0082_woz || ds0082_raw;
    wire        allc_edge = ds_allcomplete && !allc_s;

    // Per-generation format/order flags (74a; latched at 0082, stable for
    // the whole generation). A raw generation with a bad size FAILs
    // immediately and never arms the converter (raw_gen stays 0 -> the
    // fetcher keeps its native-size semantics for the still-published
    // previous image).
    reg         raw_gen_74, prodos_gen_74;
    always @(posedge clk_74a)
        if (ds0082) begin
            raw_gen_74      <= ds0082_raw && (ds_requestwrite_size == RAW_DSK_SIZE);
            // 0.4.8-r2: order is content-detection only (DOS default); the
            // slot id no longer selects it (single merged raw slot).
            prodos_gen_74   <= 1'b0;
        end

    // Result latch (host domain; synced to machine domain below)
    reg         res_valid;
    reg  [1:0]  res_code;   // 0=OK, 1=FAIL, 2=NOFILE
    reg  [1:0]  res_fail;   // 0=ST(uck), 1=OV(eflow), 2=TO, 3=IN(complete/invalid)
    reg  [31:0] res_crc;
    reg  [31:0] res_nbytes;

    // Start handshake to the config block. The done condition uses the
    // RISING edge of the synced done (not the level): a held done from an
    // earlier (manual or previous-generation) verify must not be accepted
    // for a new run.
    wire        co_start_arm    = (co_st == CO_DRAIN) && load_drained_74 &&
                                  (gen_words >= exp_words) &&
                                  !fifo_overflow && !store_timeout_74 &&
                                  !raw_gen_74;   // raw generations convert, not verify
    // Release the held start on done OR stuck: on a readback timeout the
    // verifier returns to IDLE without asserting done, so a done-only
    // release would hold the start level forever.
    wire        co_start_release = (co_st == CO_WAITV) &&
                                   (v_done_rise_74 | v_stuck_74);

    always @(posedge clk_74a) begin
        allc_s <= ds_allcomplete;
        co_nxt_is_conv <= 1'b0;   // default; set on the CO_DRAIN->CO_CONV edge

        if (ds0082) begin
            // New load generation: re-arm regardless of current state.
            ld_size   <= ds_requestwrite_size;
            exp_words <= (ds_requestwrite_size + 32'd3) >> 2;  // 32-bit expr -> 24-bit: benign, word count fits <=64MB media (the only source the Pocket SDRAM accepts)
            gen_words <= 24'd0;                // per-generation write count
            res_valid <= 1'b0;                 // clear the previous result
            if (ds0082_raw && (ds_requestwrite_size != RAW_DSK_SIZE)) begin
                // Raw floppy slots enforce EXACTLY 143,360 bytes (plan §4) -
                // not just the manifest ceiling. Fail visibly, stay unmounted
                // (the previously published image keeps serving until this
                // generation's result mounts or fails - the proactive eject
                // already fired via new_load_m, per the existing contract).
                res_valid  <= 1'b1;
                res_code   <= 2'd1;
                res_fail   <= 2'd3;            // invalid size
                res_nbytes <= ds_requestwrite_size;
                res_crc    <= 32'd0;
                co_st      <= CO_RES;
            end else if (ds_requestwrite_size == 32'd0) begin
                co_st <= CO_RES;               // empty slot: decided at 008F
            end else if (ds_requestwrite_size > SDRAM_CAP) begin
                res_valid  <= 1'b1;
                res_code   <= 2'd1;
                res_fail   <= 2'd3;            // invalid size
                res_nbytes <= ds_requestwrite_size;
                res_crc    <= 32'd0;
                co_st      <= CO_RES;
            end else begin
                co_st <= CO_LOAD;
            end
        end else begin
            if (fifo_wr_en)
                gen_words <= gen_words + 24'd1;
            case (co_st)
            CO_IDLE:
                if (allc_edge && !res_valid) begin // 008F with no load this generation
                    res_valid  <= 1'b1;
                    res_code   <= 2'd2;        // NOFILE
                    res_fail   <= 2'd0;
                    res_nbytes <= 32'd0;
                    res_crc    <= 32'd0;
co_st      <= CO_RES;
                end
            CO_LOAD:
                if (fifo_overflow) begin
                    res_valid <= 1'b1; res_code <= 2'd1; res_fail <= 2'd1;
                    res_nbytes <= ld_size; res_crc <= 32'd0;
                    co_st <= CO_RES;
                end else if (store_timeout_74) begin
                    res_valid <= 1'b1; res_code <= 2'd1; res_fail <= 2'd2;
                    res_nbytes <= ld_size; res_crc <= 32'd0;
                    co_st <= CO_RES;
                end else if (allc_edge) begin
                    co_st <= CO_DRAIN;
                end
            CO_DRAIN:
                if (fifo_overflow) begin
                    res_valid <= 1'b1; res_code <= 2'd1; res_fail <= 2'd1;
                    res_nbytes <= ld_size; res_crc <= 32'd0;
                    co_st <= CO_RES;
                end else if (store_timeout_74) begin
                    res_valid <= 1'b1; res_code <= 2'd1; res_fail <= 2'd2;
                    res_nbytes <= ld_size; res_crc <= 32'd0;
                    co_st <= CO_RES;
                end else if (load_drained_74) begin
                    if (gen_words < exp_words) begin
                        // Incomplete transfer: host declared N bytes, sent fewer
                        res_valid <= 1'b1; res_code <= 2'd1; res_fail <= 2'd3;
                        res_nbytes <= ld_size; res_crc <= 32'd0;
                        co_st <= CO_RES;
                    end else if (raw_gen_74) begin
                        // Raw DSK generation: start the CONVERTER, not a
                        // mount. The drive stays absent (no result published)
                        // until the output is fully drained incl. CRC patch.
                        // Snapshot the done/fault toggles on THIS edge (see
                        // the cvdtg_snap declaration): CO_CONV's first cycle
                        // must already compare against the fresh snapshot.
                        res_crc    <= 32'd0;
                        res_nbytes <= ld_size;
                        cvdtg_snap <= cvdtg_s[1];
                        cvftg_snap <= cvftg_s[1];
                        co_st      <= CO_CONV;
                        co_nxt_is_conv <= 1'b1;   // fires the conv start toggle
                    end else begin
                        // Arm the verifier (config block pulses start with the
                        // EXACT latched size; partial words are byte-masked).
                        res_crc    <= 32'd0;
                        res_nbytes <= ld_size;
                        co_st <= CO_WAITV;
                    end
                end
            CO_CONV:
                // Converter running in the ctrl domain (start request crossed
                // by toggle; done/fault cross back as toggles compared
                // against the entry snapshot - see the crossing block).
                if (conv_fault_74) begin
                    res_valid  <= 1'b1;
                    res_code   <= 2'd1;
                    res_fail   <= 2'd2;        // TO (converter write timeout)
                    res_crc    <= 32'd0;
                    res_nbytes <= ld_size;
                    co_st      <= CO_RES;
                end else if (conv_done_74) begin
                    // Output fully drained (incl. CRC patch) and byte-exact
                    // against the host encoder per the §3 gate: publish a
                    // fresh successful result with the CONVERTED size. The
                    // fetcher bounds flip to the output size in the same
                    // generation (fetch_nbytes mux), so the engine's last
                    // output LBA (457) is served.
                    res_valid  <= 1'b1;
                    res_code   <= 2'd0;        // OK
                    res_fail   <= 2'd0;
                    res_crc    <= 32'd0;       // input CRC n/a for raw loads
                    res_nbytes <= CONV_OUT_SIZE;
                    co_st      <= CO_RES;
                end else if (conv_to_74 == CONV_TIMEOUT_74) begin
                    // Bounded observable failure: conversion never finished
                    res_valid  <= 1'b1;
                    res_code   <= 2'd1;
                    res_fail   <= 2'd2;        // TO
                    res_crc    <= 32'd0;
                    res_nbytes <= ld_size;
                    co_st      <= CO_RES;
                end
                // else: keep waiting (conv_to_74 counts in its own block)
            CO_WAITV:
                if (v_done_rise_74) begin
                    res_valid <= 1'b1;
                    res_crc   <= v_crc32_74;   // stable during done-high
                    if (v_ok_74) begin
                        res_code <= 2'd0;      // OK
                        res_fail <= 2'd0;      // clear any stale subcode
                    end else begin
                        res_code <= 2'd1;      // readback error
                        res_fail <= v_stuck_74 ? 2'd2 : 2'd0;
                    end
                    co_st <= CO_RES;
                end else if (v_stuck_74) begin
                    // Readback timeout: the verifier latches stuck and
                    // returns to IDLE without asserting done, so the done
                    // edge never comes. Latch FAIL TO here - otherwise
                    // the coordinator waits forever and the storage fault
                    // is invisible on screen.
                    res_valid  <= 1'b1;
                    res_code   <= 2'd1;
                    res_fail   <= 2'd2;        // TO
                    res_crc    <= 32'd0;
                    res_nbytes <= ld_size;
                    co_st      <= CO_RES;
                end
            CO_RES:
                if (allc_edge && !res_valid) begin // 008F without a load, and no result latched this generation
                    res_valid <= 1'b1;
                    res_code   <= 2'd2;        // NOFILE
                    res_fail   <= 2'd0;
                    res_nbytes <= 32'd0;
                    res_crc    <= 32'd0;
                end
            default: ;    // states 5-7 unreachable (5 states in 3 bits)
            endcase
        end
    end

    // Host -> machine: coordinator result (on-screen overlay inputs)
`ifdef VERSUS_DUALPLAY
    // ------------------------------------------------------------------
    // Per-generation result-clear window (expert review 2026-12-21 P1).
    //
    // The immediate-FAIL paths re-set res_valid on the SAME ds0082 edge
    // that clears it (last NBA wins -> res_valid stays 1 across the
    // boundary), and a fast NOFILE/overflow publish can clear+re-set
    // within a few clk_74a cycles. The DUALPLAY boot-hold FSM
    // (versus_core_top.sv) detects each generation's result on the
    // res_valid_m RISING edge; with no falling edge the new generation's
    // FAIL/NOFILE stays invisible and the hold deadlocks with both
    // machines stalled.
    //
    // Gate the machine-domain sync through a window that forces the
    // synced result low for 10 clk_74a cycles (134 ns > one 14.318 MHz
    // period = 69.8 ns, so synch_3 always samples the 0) after every
    // ds0082. Publishes landing inside the window are held and follow
    // res_valid at expiry, so every generation produces exactly one
    // clean fall->rise per resolved result. Single-engine builds sync
    // res_valid directly (shipping netlist unchanged).
    // ------------------------------------------------------------------
    reg [3:0] res_clr_cnt;
    reg       res_valid_g;
    always @(posedge clk_74a) begin
        if (ds0082) begin
            res_clr_cnt <= 4'd9;
            res_valid_g <= 1'b0;
        end else if (res_clr_cnt != 4'd0) begin
            res_clr_cnt <= res_clr_cnt - 4'd1;
            res_valid_g <= 1'b0;
        end else begin
            res_valid_g <= res_valid;
        end
    end
    synch_3 s_rv (.i(res_valid_g), .o(res_valid_m), .clk(clk_mach));
`else
    synch_3 s_rv (.i(res_valid), .o(res_valid_m), .clk(clk_mach));
`endif
    synch_3 #(.WIDTH(2)) s_rc (.i(res_code), .o(res_code_m), .clk(clk_mach));
    synch_3 #(.WIDTH(2)) s_rf (.i(res_fail), .o(res_fail_m), .clk(clk_mach));
    synch_3 #(.WIDTH(32)) s_rca (.i(res_crc), .o(res_crc_m), .clk(clk_mach));
    synch_3 #(.WIDTH(32)) s_rnb (.i(res_nbytes), .o(res_nbytes_m), .clk(clk_mach));

    // ---- stage indicator (per generation, for the overlay marker) ----
    // bit0 = first data word seen, bit1 = 008F seen, bit2 = drain
    // complete, bit3 = verifier start armed. Set-only within a
    // generation; cleared on the next 0082.
    reg  [3:0] stg;
    wire       ev_drain = (co_st == CO_DRAIN) && load_drained_74;
    always @(posedge clk_74a) begin
        if (ds0082)
            stg <= 4'd0;
        else begin
            if (fifo_wr_en)    stg[0] <= 1'b1;
            if (allc_edge)     stg[1] <= 1'b1;
            if (ev_drain)      stg[2] <= 1'b1;
            if (co_start_arm)  stg[3] <= 1'b1;
        end
    end
    // Furthest stage: 0 none, 1 request, 2 data, 3 all-complete,
    // 4 drain, 5 verify, 6 result latched.
    wire [2:0] stage_74 = res_valid ? 3'd6 :
                          stg[3]    ? 3'd5 :
                          stg[2]    ? 3'd4 :
                          stg[1]    ? 3'd3 :
                          stg[0]    ? 3'd2 :
                          (co_st == CO_IDLE) ? 3'd0 : 3'd1;
    synch_3 #(.WIDTH(3)) s_stg (.i(stage_74), .o(stage_m), .clk(clk_mach));

    reg [31:0] diag_rd_data_r;
    always @(*) begin
        case (diag_addr[15:0])
            16'h0000: diag_rd_data_r = {init_done_74, load_drained_74,
                                        store_busy_74, store_timeout_74,
                                        fifo_overflow, v_busy_74, v_ok_74,
                                        v_done_74, 24'd0};
            16'h0004: diag_rd_data_r = v_n_bytes_host;
            16'h0008: diag_rd_data_r = {8'd0, words_received_74};
            16'h000C: diag_rd_data_r = {8'd0, words_committed_74};
            16'h0010: diag_rd_data_r = {23'd0, fifo_high_water};
            16'h0014: diag_rd_data_r = v_crc32_74;
            16'h0018: diag_rd_data_r = v_first_word_74;
            16'h001C: diag_rd_data_r = v_last_word_74;
            16'h0020: diag_rd_data_r = {16'd0, v_words_readout_74};
            16'h0024: diag_rd_data_r = {24'd0, co_st, res_fail, res_code, res_valid};  // 24-bit pad: total 32 (co_st3+res_fail2+res_code2+res_valid1), no 35->32 truncation
            16'h0028: diag_rd_data_r = res_crc;
            16'h002C: diag_rd_data_r = res_nbytes;
            default:  diag_rd_data_r = 32'd0;
        endcase
    end
    always @(posedge clk_74a)
        if (diag_rd) diag_rd_data <= diag_rd_data_r;

    assign init_done      = init_done_74;
    assign load_drained   = load_drained_74;
    assign store_busy     = store_busy_74;
    assign store_timeout  = store_timeout_74;
    assign words_received = words_received_74;
    assign words_committed= words_committed_74;
    assign n_bytes_m      = v_nbytes_m;
    assign store_timeout_m= store_timeout_m_i;
    assign fifo_overflow_m= fifo_overflow_m_i;
    assign ver_done       = v_done_i;
    assign ver_ok         = v_ok_i;
    assign ver_stuck      = v_stuck;
    assign ver_crc32      = v_crc32;
    assign ver_first_word = v_first_word;
    assign ver_last_word  = v_last_word;
    assign ver_words_readout = v_words_readout;

    // ==================================================================
    // SDRAM controller (Pocket-local: +word_done/word_rd_valid/boot_done)
    // Word port owned by sdram_word_owner (store/verifier/fetch clients).
    // ==================================================================
    wire [31:0] sw_word_q;

    io_sdram_pocket isr0 (
        .controller_clk   ( ctrl_clk ),
        .chip_clk         ( chip_clk ),
        .clk_90           ( clk_90 ),
        .reset_n          ( 1'b1 ),  // internal boot FSM owns power-on

        .phy_cke          ( dram_cke ),
        .phy_clk          ( dram_clk ),
        .phy_cas          ( dram_cas_n ),
        .phy_ras          ( dram_ras_n ),
        .phy_we           ( dram_we_n ),
        .phy_ba           ( dram_ba ),
        .phy_a            ( dram_a ),
        .phy_dq           ( dram_dq ),
        .phy_dqm          ( dram_dqm ),

        // burst ports unused (word port serves host load + verifier + M1 fetch)
        .burst_rd         ( 1'b0 ),
        .burst_addr       ( 25'd0 ),
        .burst_len        ( 11'd0 ),
        .burst_32bit      ( 1'b0 ),
        .burst_data       ( ),
        .burst_data_valid ( ),
        .burst_data_done  ( ),

        .burstwr          ( 1'b0 ),
        .burstwr_addr     ( 15'd0 ),
        .burstwr_ready    ( ),
        .burstwr_strobe   ( 1'b0 ),
        .burstwr_data     ( 16'd0 ),
        .burstwr_done     ( 1'b0 ),

        .word_rd          ( ov_word_rd ),
        .word_wr          ( ov_word_wr ),
        .word_addr        ( ov_word_addr ),
        .word_data        ( ov_word_data ),
        .word_q           ( ov_word_q ),
        .word_busy        ( ov_word_busy ),
        .word_done        ( ov_word_done ),
        .word_rd_valid    ( ov_word_rd_valid ),
        .word_op_start    ( ov_word_op_start ),
        .boot_done        ( sdram_init_done ),
        .dbg_state        ( dbg_port_state ),   // 2026-11-16 SSD/SSX (REVERT)
        .dbg_wr_q         ( dbg_port_wr_q ),
        .dbg_rd_q         ( dbg_port_rd_q )
    );

    // ==================================================================
    // 2026-11-29 DSK serial diagnostic (DEVKEY_DIAG build, REVERT for
    // shipping), expert-review rework. PER-GENERATION evidence latches
    // (74a, re-armed on every 0082): the since-reset sticky seen_* flags
    // are replaced by the existing stg[] stage flags (see below) plus the
    // latches here. One always block, own registers (no driver conflict
    // with the coordinator block that owns co_st/res_*/gen_words/stg).
    //   acc_*  : words ACCEPTED by a non-full FIFO (offered = gen_words;
    //            off_drop_g = at least one write hit a full FIFO).
    //   raw_id_g / size_top : the RAW 0082 id (before the slot filter) and
    //            declared size[22:16] - an unexpected id is distinguishable
    //            from no request, and 0x23 proves the size is BYTES
    //            (0x23000 = 143,360), not words.
    //   cv_*_g / cv_term : converter entry/done/fault/timeout frozen per
    //            generation (a ~215 ms conversion fits between two ~250 ms
    //            UART samples - the live conv nibbles are NOT the evidence).
    reg  [15:0] acc_words;      // accepted words this generation (sat 64K-1)
    reg  [7:0]  acc_first, acc_last;   // word addr[20:13] of first/last accept
    reg         acc_first_set;
    reg         off_drop_g;     // an offered write hit fifo_full this gen
    reg         out_range_g;    // an accepted write left scratch words[65536,131072)
    reg  [2:0]  raw_id_g;       // 0 none / 1 WOZ / 5 raw / 6 raw-legacy / 7 other id
    reg  [6:0]  size_top;      // declared size[22:16] (0x23 for 143,360 bytes)
    reg         cv_started_g, cv_done_g, cv_fault_g, cv_to_g;
    reg  [1:0]  cv_term;       // 0 none, 1 done, 2 fault, 3 timeout (frozen)
    always @(posedge clk_74a) begin
        if (sdram_path_rst) begin
            acc_words <= 16'd0; acc_first <= 8'd0; acc_last <= 8'd0;
            acc_first_set <= 1'b0; off_drop_g <= 1'b0; out_range_g <= 1'b0;
            raw_id_g <= 3'd0; size_top <= 7'd0;
            cv_started_g <= 1'b0; cv_done_g <= 1'b0;
            cv_fault_g <= 1'b0; cv_to_g <= 1'b0; cv_term <= 2'd0;
        end else if (ds0082) begin
            // new generation: re-arm everything
            acc_words <= 16'd0; acc_first <= 8'd0; acc_last <= 8'd0;
            acc_first_set <= 1'b0; off_drop_g <= 1'b0; out_range_g <= 1'b0;
            raw_id_g <= ds0082_woz ? 3'd1 : ds0082_dos ? 3'd5 : ds0082_pro ? 3'd6 : 3'd7;
            size_top <= ds_requestwrite_size[22:16];
            cv_started_g <= 1'b0; cv_done_g <= 1'b0;
            cv_fault_g <= 1'b0; cv_to_g <= 1'b0; cv_term <= 2'd0;
        end else begin
            if (fifo_wr_en) begin
                if (fifo_full)
                    off_drop_g <= 1'b1;        // offered but DROPPED
                else begin
                    // accepted: count + first/last scratch address
                    acc_words <= (acc_words == 16'hFFFF) ? 16'hFFFF : acc_words + 16'd1;
                    acc_last  <= bridge_addr[20:13];
                    if (!acc_first_set) begin
                        acc_first <= bridge_addr[20:13];
                        acc_first_set <= 1'b1;
                    end
                    if (bridge_addr[17:16] != 2'b01)
                        out_range_g <= 1'b1;
                end
            end
            // converter lifecycle, frozen per generation (levels; setting
            // them repeatedly is idempotent, the exit conditions end it)
            if (co_nxt_is_conv) cv_started_g <= 1'b1;
            if (co_st == CO_CONV) begin
                if (conv_fault_74)
                    begin cv_fault_g <= 1'b1; cv_term <= 2'd2; end
                else if (conv_done_74)
                    begin cv_done_g <= 1'b1;  cv_term <= 2'd1; end
                else if (conv_to_74 == CONV_TIMEOUT_74)
                    begin cv_to_g <= 1'b1;    cv_term <= 2'd3; end
            end
        end
    end

    // Snapshot assembly (2026-11-29 rework). w0/w1 are 74a per-generation
    // latches/levels (safe quasi-static reads). [95:64] (w2, machine-domain
    // mount events) is assembled in the top (see apf_stream_video_top.v)
    // which takes [63:0] of this output and appends its own w2.
    assign dbg_dsk = { 32'd0,    // [95:64] w2 machine events (see port map)
                        // ---- w1 [63:32]: load progress, accepted words ----
                        acc_last,             // [63:56] first... last scratch word addr[20:13]
                        acc_first,            // [55:48]
                        acc_words,            // [47:32] accepted (non-full FIFO) words
                        // ---- w0 [31:0]: per-generation coordinator state ----
                        cv_term,              // [31:30] conv terminal: 0/1 done/2 fault/3 TO
                        out_range_g,          // [29]
                        off_drop_g,           // [28]
                        size_top,             // [27:21] declared size[22:16]
                        raw_id_g,             // [20:18] raw 0082 id (pre-filter)
                        cv_to_g,              // [17]
                        cv_fault_g,           // [16]
                        cv_done_g,            // [15]
                        cv_started_g,         // [14]
                        stg,                  // [13:10] per-generation stages
                        res_valid,            // [9]
                        res_fail,             // [8:7]
                        res_code,             // [6:5]
                        prodos_gen_74,        // [4]
                        raw_gen_74,           // [3]
                        co_st };              // [2:0]
endmodule
