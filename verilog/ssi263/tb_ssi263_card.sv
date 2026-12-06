`timescale 1ns / 1ps

// Milestone 2 - ssi263_card write mailbox + IFR ordered event channel.
//
// Gate definitions (docs/SSI263_DUALSOCKET_HARNESS_BRIEF.md v2, Milestone 2):
//   WRITE GATE  every legal write issued machine-side reaches the engines
//               exactly once, in order, with the same socket mask / register /
//               data. Compared against ACTUAL engine delivery observed at the
//               card's fabric-side engine bus (dbg_write_*), never against the
//               mailbox's own claim of acceptance.
//   IFR GATE    records cross losslessly and in order: set-then-clear stays TWO
//               records, both sockets on one fabric edge is ONE record, the VIA's
//               set-wins rule resolves a genuinely simultaneous set/clear, and a
//               reset with a record in flight leaves no stale IRQ.
//
// Measurement rules inherited from Milestone 1 (docs/HANDOVER_SSI263.md section
// 3): every observation is a port or top-level net of this TB; no hierarchical
// reference into DUT internals; no block-scoped variable with an initialiser
// inside any process (static lifetime -> the initialiser runs once and reads go
// stale); counters are structural.
//
// The engine tree is real: production timing_generator supplies Q3, and the card
// instantiates production ssi263_xck_ce + two production ssi263_voice engines.
// The 2 MHz audio_tick is a free-running local stub; audio timing is Milestone 3.
module tb_ssi263_card;
    localparam real MACH_HALF_NS   = 34.936;    // 14.311905 MHz
    localparam real FABRIC_HALF_NS = 3.7560;    // 133.119993 MHz

    logic m_clk = 0;
    logic f_clk = 0;
    initial begin m_clk = 0; forever #(MACH_HALF_NS)   m_clk = ~m_clk; end
    initial begin f_clk = 0; forever #(FABRIC_HALF_NS) f_clk = ~f_clk; end

    // ---------------------------------------------------------------- resets
    logic card_rstn = 0;      // f_rstn: the fabric / card reset (NOT SDRAM reset)
    logic mach_res  = 1;      // apple_res (idle high) - machine domain
    logic via_reset = 1;      // via6522_v2 reset is active-high

    // ------------------------------------------------------- live Q3 source
    logic Q3, tg_PHI0_EN_R, tg_PHI0_EN_F;
    logic [15:0] tg_VADDR;
    logic tg_VID7M, tg_RAS_N, tg_CAS_N, tg_AX, tg_PHI0, tg_COLOR_REF;
    logic tg_SEGA, tg_SEGB, tg_SEGC, tg_GR1, tg_GR2, tg_HBLANK, tg_VBLANK;
    logic tg_WNDW_N, tg_LDPS_N;
    logic [63:0] tg_ss_rdata;
    timing_generator tg (
        .CLK_14M(m_clk), .PALMODE(1'b0),
        .TEXT_MODE(1'b0), .PAGE2(1'b0), .HIRES_MODE(1'b0), .MIXED_MODE(1'b0),
        .COL80(1'b0), .STORE80(1'b0), .DHIRES_MODE(1'b0), .VID7(1'b0),
        .ss_addr(10'd0), .ss_wdata(64'd0), .ss_wren(1'b0), .machine_ce(1'b1),
        .VID7M(tg_VID7M), .Q3(Q3), .RAS_N(tg_RAS_N), .CAS_N(tg_CAS_N),
        .AX(tg_AX), .PHI0(tg_PHI0), .COLOR_REF(tg_COLOR_REF),
        .PHI0_EN_R(tg_PHI0_EN_R), .PHI0_EN_F(tg_PHI0_EN_F),
        .VIDEO_ADDRESS(tg_VADDR), .SEGA(tg_SEGA), .SEGB(tg_SEGB),
        .SEGC(tg_SEGC), .GR1(tg_GR1), .GR2(tg_GR2), .HBLANK(tg_HBLANK),
        .VBLANK(tg_VBLANK), .WNDW_N(tg_WNDW_N), .LDPS_N(tg_LDPS_N),
        .ss_rdata(tg_ss_rdata)
    );

    // 2 MHz audio tick stub (real LRCK-derived tick is Milestone 3).
    logic audio_tick = 0;
    always @(posedge m_clk) audio_tick <= tg_PHI0_EN_R;

    // -------------------------------------------------------- card signals
    logic        wr_stb = 0, wr_wait;
    logic [1:0]  wr_sock = 2'b00;
    logic [2:0]  wr_reg = 3'd0;
    logic [7:0]  wr_data = 8'd0;
    logic [6:0]  ifr_set_w, ifr_clr_w;
    logic [1:0]  ifr_sock_w;
    logic        ifr_valid_w;
    logic        d7_a_w, d7_b_w, direct_irq_w;
    logic [15:0] aud_a_w, aud_b_w;
    logic        aud_va_w, aud_vb_w;
    logic        dbg_stb_w;
    logic [1:0]  dbg_sock_w, dbg_stages_w;
    logic [2:0]  dbg_reg_w;
    logic [7:0]  dbg_data_w;
    logic        dbg_ovf_w, dbg_full_w, dbg_xck_w;
    logic [20:0] dbg_cfg_snap_w;
    logic        dbg_cfg_coh_w, dbg_cfg_chg_w;

    // Step-2-form configuration drivers: socket A's PCR is the REAL VIA's
    // pcr_out (written through the VIA like the 6502 will); socket B's is
    // tied 0 (no second VIA in this harness yet - Step 2 adds it). The mode
    // driver card_mode_r is declared below with the results section.

    // Phase-sweep delay applied to Q3 before it reaches the card. 0 is the
    // unswept shipping alignment.
    // Sub-cycle phase offsets, as transport delay on Q3. Integer fabric-cycle
    // shifts are deliberately NOT used: they do not move an edge inside the
    // sampling window (brief, Phase sweep). One-cycle period = 7.512 ns, so
    // 0 / 1.878 / 3.756 / 5.634 ns are 0, 1/4, 1/2, 3/4, plus +/-1 ps around the
    // half-cycle point = an edge one sim time step before / after a sample.
    // Numeric-literal delays only (real-valued delay EXPRESSIONS were the
    // %Error-DIDNOTCONVERGE shape in Milestone 1).
    int   q3_phase = 0;
    wire  q3_p0 = Q3;
    wire  q3_p1, q3_p2, q3_p3, q3_pPre, q3_pPost;
    assign #(1.878)  q3_p1  = Q3;
    assign #(3.756)  q3_p2  = Q3;
    assign #(5.634)  q3_p3  = Q3;
    assign #(3.755)  q3_pPre = Q3;
    assign #(3.757)  q3_pPost = Q3;
    logic q3_to_card;
    always_comb begin
        case (q3_phase)
            0:      q3_to_card = q3_p0;
            1:      q3_to_card = q3_p1;
            2:      q3_to_card = q3_p2;
            3:      q3_to_card = q3_p3;
            4:      q3_to_card = q3_pPre;
            default:q3_to_card = q3_pPost;
        endcase
    end

    ssi263_card #(.SSI263_TYPE(2), .HAS_SC01(1'b0), .VERIFY_TAPS(1'b1)) card (
        .f_clk(f_clk), .f_rstn(card_rstn), .q3_raw(q3_to_card),
        .m_clk(m_clk), .m_rstn(mach_res),
        .apple_res(mach_res), .card_enabled(1'b1), .card_mode(card_mode_r),
        .via_pcr_a(via_pcr_out), .via_pcr_b(via_pcr_b_w),
        .wr_stb(wr_stb), .wr_sock(wr_sock), .wr_reg(wr_reg), .wr_data(wr_data),
        .wr_wait(wr_wait),
        .ifr_set(ifr_set_w), .ifr_clr(ifr_clr_w), .ifr_sock(ifr_sock_w),
        .ifr_valid(ifr_valid_w),
        .d7_a(d7_a_w), .d7_b(d7_b_w), .direct_irq(direct_irq_w),
        .audio_a(aud_a_w), .audio_a_valid(aud_va_w),
        .audio_b(aud_b_w), .audio_b_valid(aud_vb_w),
        .dbg_write_stb(dbg_stb_w), .dbg_write_sock(dbg_sock_w),
        .dbg_write_reg(dbg_reg_w), .dbg_write_data(dbg_data_w),
        .dbg_fifo_overflow(dbg_ovf_w), .dbg_fifo_full(dbg_full_w),
        .dbg_ifr_stages(dbg_stages_w), .dbg_xck_ce(dbg_xck_w),
        .dbg_cfg_snap(dbg_cfg_snap_w), .dbg_cfg_coherent(dbg_cfg_coh_w),
        .dbg_cfg_change(dbg_cfg_chg_w)
    );

    // ------------------------------------------- standalone channel instance
    // Driven directly so set/clr can be placed on exact fabric cycles. The
    // engines cannot produce via_ifr_clr in this build (HAS_SC01=0), so the
    // ordering contract is unprovable through them; this instance is the same
    // production module the card uses, not a model of it.
    logic [6:0]  ch_set_a = 0, ch_clr_a = 0, ch_set_b = 0, ch_clr_b = 0;
    logic [6:0]  ch_ifr_set, ch_ifr_clr;
    logic [1:0]  ch_ifr_sock, ch_stages;
    logic        ch_ifr_valid, ch_overflow, ch_full;
    ssi263_ifr_cdc #(.RW(16)) ch (
        .f_clk(f_clk), .f_rstn(card_rstn),
        .set_a(ch_set_a), .clr_a(ch_clr_a), .set_b(ch_set_b), .clr_b(ch_clr_b),
        .overflow(ch_overflow), .full(ch_full),
        .m_clk(m_clk), .m_rstn(mach_res),
        .ifr_set(ch_ifr_set), .ifr_clr(ch_ifr_clr), .ifr_sock(ch_ifr_sock),
        .ifr_valid(ch_ifr_valid), .dbg_stages(ch_stages)
    );

    // ------------------------------------------------------------- real VIA
    logic [7:0] via_dout;
    logic [7:0] via_din = 8'h00;
    logic [3:0] via_addr = 4'h0;
    logic       via_stb = 0, via_we = 0, via_irq;
    logic [7:0] via_porta_out, via_portb_out, via_portb_bus, via_ddrb, via_pcr_out;
    logic [7:0] via_pcr_b_w = 8'h00;
    logic       via_ca2_out, via_cb1_out, via_cb2_out;
    via6522_v2 via_i (
        .data_out(via_dout), .data_in(via_din), .addr(via_addr),
        .strobe(via_stb), .we(via_we), .irq(via_irq),
        .ifr_set_ext(ifr_set_w), .ifr_clr_ext(ifr_clr_w),
        .porta_out(via_porta_out), .porta_in(8'hFF),
        .portb_out(via_portb_out), .portb_in(8'hFF), .portb_bus(via_portb_bus),
        .pcr_out(via_pcr_out), .ddrb_out(via_ddrb),
        .ca1_in(1'b0), .ca2_out(via_ca2_out), .ca2_in(1'b0),
        .cb1_out(via_cb1_out), .cb1_in(1'b0), .cb2_out(via_cb2_out),
        .cb2_in(1'b0), .slow_clock(1'b0), .timer_read_extra_clock(1'b0),
        .clk(m_clk), .reset(via_reset), .power_reset(via_reset)
    );

    // ---------------------------------------------------- config-coherence
    // monitors (review item 3). Every observation is a port or top-level net;
    // no block-scoped initialiser inside a process (static-lifetime lesson).
    //
    // mhist: the DISTINCT machine-domain bundle values that exist (one entry
    // per m_clk where the bundle differs from its registered copy - the same
    // cadence the coherent channel launches on). fhist: every fabric
    // snapshot published at a change pulse. If the channel ever tears a
    // bundle, the fabric publishes a value absent from mhist - CA3 fails.
    localparam int MHIST = 64;
    logic [20:0] mhist [MHIST];   int mhist_n;
    logic [20:0] fhist [MHIST];   int fhist_n;
    int          mi;              // module-scope loop temp (static-lifetime rule)
    int          fhist_bad;       // snapshots never seen machine-side
    int          coh_chg_low;     // change pulse while coherent is low
    int          fhist_lost;      // fabric history overflow (raise MHIST)
    logic [20:0] mach_bundle, mhist_last;   logic mhist_valid;
    int          mhist_base, fhist_base;

    // function-call form of the bundle for mid-test equality checks
    // (top-level net + function of nets only; no block-scoped initialisers)
    function automatic logic [20:0] mach_bundle_now;
        begin
            mach_bundle_now = {mach_res, 1'b1, card_mode_r, via_pcr_out, via_pcr_b_w};
        end
    endfunction

    assign mach_bundle = {mach_res, 1'b1, card_mode_r, via_pcr_out, via_pcr_b_w};

    initial begin
        for (int i = 0; i < MHIST; i++) begin mhist[i] = '0; fhist[i] = '0; end
        mhist_n = 0; fhist_n = 0; fhist_bad = 0; coh_chg_low = 0; fhist_lost = 0;
        mhist_last = '0; mhist_valid = 1'b0;
    end

    // record each distinct value the machine bundle takes
    always @(posedge m_clk) begin
        if (!mhist_valid || (mach_bundle != mhist_last)) begin
            mhist_last  <= mach_bundle;
            mhist_valid <= 1'b1;
            if (mhist_n < MHIST) begin
                mhist[mhist_n] <= mach_bundle;
                mhist_n++;
            end
        end
    end

    // sample published snapshots mid-fabric-cycle (negedge rule); a change
    // pulse with coherent low is structurally impossible and counted
    // separately so it cannot hide.
    always @(negedge f_clk) begin
        if (dbg_cfg_chg_w) begin
            if (!dbg_cfg_coh_w) coh_chg_low++;
            if (fhist_n < MHIST) begin
                fhist[fhist_n] <= dbg_cfg_snap_w;
                fhist_n++;
            end else fhist_lost++;
        end
    end

    // ------------------------------------------------------ simultaneous
    // change drivers for CA2: card_mode_r flips on the SAME m_clk edge the
    // VIA latches a PCR write, so the bundle changes several fields at once
    // through the same CDC path mode takes in Step 2.
    logic [2:0] card_mode_r = 3'd0;
    logic [2:0] c2_mode_val = 3'd0;
    bit         c2_load = 0;
    always @(posedge m_clk) if (c2_load) card_mode_r <= c2_mode_val;

    // ------------------------------------------------- S5 (item 5) taps
    // ALL observations are ports or top-level nets (no hierarchical refs).
    // ch stream telemetry:
    int   ch_full_cycles;          // fabric cycles the ch channel was busy
    int   ch_tk [8];               // fcnt at each of the first 8 ch publishes
    // card round-trip telemetry (free probe: with the IFR channel empty, an
    // engine-delivery cycle after a launch can only BE the launch):
    int   card_launch [4];
    int   card_launch_n;
    int   card_pub [4];
    int   card_pub_n;
    logic card_stb_p;
    logic card_stb_rise;
    bit   rtt_collect;
    int   s5t, s5g, sus_t;         // S5 measurement temporaries (module scope)
    assign card_stb_rise = dbg_stb_w && !card_stb_p;
    always @(negedge f_clk) begin
        card_stb_p <= dbg_stb_w;
        if (rtt_collect && card_stb_rise && card_launch_n < 4) begin
            card_launch[card_launch_n] = fcnt;
            card_launch_n++;
        end
        if (rtt_collect && ifr_valid_w && card_pub_n < 4) begin
            card_pub[card_pub_n] = fcnt;
            card_pub_n++;
        end
        if (ch_collect && ch_full) ch_full_cycles++;
    end

    // ============================================================== results
    int errors = 0, checks = 0;
    int drain_done;    // m_clk index of the last event during C1 draining
    task fail(input string msg);
        begin
            errors++;
            $display("   FAIL: %s", msg);
        end
    endtask
    task check(input bit cond, input string msg);
        begin
            checks++;
            if (!cond) fail(msg);
        end
    endtask

    // ------------------------------------------------- expected/actual lists
    localparam int MAXW = 2048;
    int          exp_n = 0, got_n = 0;
    int          exp_base = 0, got_base = 0;   // reset_lists marks a base, not 0
    int          exp_sock[MAXW], exp_reg[MAXW], exp_data[MAXW];
    int          got_sock[MAXW], got_reg[MAXW], got_data[MAXW];
    bit          collecting = 0;

    // Actual engine delivery: the card's own fabric-side engine bus.
    always @(posedge f_clk) begin
        if (collecting && dbg_stb_w && (exp_n > 0 || got_n >= 0)) begin
            if (got_n < MAXW) begin
                got_sock[got_n] = dbg_sock_w;
                got_reg[got_n]  = dbg_reg_w;
                got_data[got_n] = dbg_data_w;
                got_n++;
            end else begin
                fail("delivery list overflow");
            end
        end
    end

    // ------------------------------------------------------- IFR event log
    localparam int MAXI = 512;
    int          ifr_n = 0;
    int          ifr_ev_sock[MAXI], ifr_ev_set[MAXI], ifr_ev_clr[MAXI];
    bit          ifr_collect = 0;
    always @(posedge m_clk) begin
        if (ifr_collect && ifr_valid_w && ifr_n < MAXI) begin
            ifr_ev_sock[ifr_n] = ifr_sock_w;
            ifr_ev_set[ifr_n]  = ifr_set_w;
            ifr_ev_clr[ifr_n]  = ifr_clr_w;
            ifr_n++;
        end
    end
    // standalone channel log
    int          ch_n = 0;
    int          ch_ev_sock[MAXI], ch_ev_set[MAXI], ch_ev_clr[MAXI];
    bit          ch_collect = 0;
    always @(posedge m_clk) begin
        if (ch_collect && ch_ifr_valid && ch_n < MAXI) begin
            ch_ev_sock[ch_n] = ch_ifr_sock;
            ch_ev_set[ch_n]  = ch_ifr_set;
            ch_ev_clr[ch_n]  = ch_ifr_clr;
            if (ch_n < 8) ch_tk[ch_n] = fcnt;   // fabric clock of publication
            ch_n++;
        end
    end
    // publish-width assertion: ifr_valid must be a single machine cycle
    int          v_run = 0, v_maxrun = 0;
    always @(posedge m_clk) begin
        if (ifr_valid_w) begin
            v_run++;
            if (v_run > v_maxrun) v_maxrun = v_run;
        end else v_run = 0;
    end
    int          ch_run = 0, ch_maxrun = 0;
    always @(posedge m_clk) begin
        if (ch_ifr_valid) begin
            ch_run++;
            if (ch_run > ch_maxrun) ch_maxrun = ch_run;
        end else ch_run = 0;
    end

    // ---------------------------------------------------------- fabric clock
    longint fcnt = 0;
    always @(posedge f_clk) fcnt++;

    // -------------------------------------------------- overflow loss counters
    // `overflow` is STICKY in the RTL (asserted on loss, cleared only by reset),
    // so a LEVEL check reads "no loss since reset", not "no loss during this
    // test". Count rising edges and compare deltas per test instead.
    int   ovf_card = 0, ovf_card_base = 0;
    int   ovf_ch   = 0, ovf_ch_base   = 0;
    logic ovf_c_prev = 0, ovf_x_prev = 0;
    always @(posedge f_clk) begin
        if (dbg_ovf_w && !ovf_c_prev) ovf_card++;
        ovf_c_prev <= dbg_ovf_w;
        if (ch_overflow && !ovf_x_prev) ovf_ch++;
        ovf_x_prev <= ch_overflow;
    end

    // ================================================================= tasks
    // One machine-cycle write pulse. Records the issue ONLY if the card
    // accepted it (wr_wait low); the transaction check then requires a
    // matching delivery, so a dropped-but-recorded-accepted write fails.
    task m_write(input int sock, input int reg_, input int data);
        begin
            @(negedge m_clk);
            // The source HOLDS OFF until the mailbox round trip completes. This
            // is the contract under test, so the harness obeys it rather than
            // trusting the card to absorb overrun.
            while (wr_wait) @(negedge m_clk);
            if (exp_n < MAXW) begin
                exp_sock[exp_n] = sock; exp_reg[exp_n] = reg_;
                exp_data[exp_n] = data; exp_n++;
            end
            wr_stb  = 1'b1;
            wr_sock = sock[1:0];
            wr_reg  = reg_[2:0];
            wr_data = data[7:0];
            @(negedge m_clk);
            wr_stb  = 1'b0;
            wr_sock = 2'b00;
        end
    endtask

    // Deliberate contract violation: present a write while wr_wait is high and
    // confirm the card neither garbles nor duplicates the in-flight record.
    task m_write_overrun(input int sock, input int reg_, input int data);
        begin
            @(negedge m_clk);
            wr_stb  = 1'b1;
            wr_sock = sock[1:0];
            wr_reg  = reg_[2:0];
            wr_data = data[7:0];
            @(negedge m_clk);
            @(negedge m_clk);
            wr_stb  = 1'b0;
            wr_sock = 2'b00;
        end
    endtask

    task wait_drain(input int max_fab);
        longint start;
        begin
            start = fcnt;
            @(negedge m_clk);
            while (wr_wait && (fcnt - start) < max_fab) @(negedge m_clk);
            if ((fcnt - start) >= max_fab) fail("write mailbox did not drain");
            // leave room for the final engine pulse + IFR crossing
            repeat (40) @(negedge m_clk);
            // A completion takes ~115k machine clocks, so any record still in
            // flight here is a real stall, not latency.
            if (wr_wait) fail("write mailbox stalled with a record pending");
        end
    endtask

    task reset_lists();
        begin
            // Counters are monotonic; a test compares against the base it
            // recorded at its own start. Zeroing them here would silently
            // re-alias old entries as new ones.
            exp_base = exp_n; got_base = got_n; ifr_n = 0; ch_n = 0;
            ovf_card_base = ovf_card; ovf_ch_base = ovf_ch;
        end
    endtask

    task check_transactions_at(input string name, input int ebase, int gbase);
        int i, n_e, n_g;
        bit ok;
        begin
            n_e = exp_n - ebase;
            n_g = got_n - gbase;
            ok = 1'b1;
            if (n_e != n_g) begin
                $display("   %s: issued=%0d delivered=%0d", name, n_e, n_g);
                ok = 1'b0;
            end
            i = 0;
            while (i < n_e && i < n_g) begin
                if (exp_sock[ebase+i] !== got_sock[gbase+i] ||
                    exp_reg[ebase+i]  !== got_reg[gbase+i]  ||
                    exp_data[ebase+i] !== got_data[gbase+i]) begin
                    $display("   %s: mismatch at %0d exp{s=%0d r=%0d d=%02x} got{s=%0d r=%0d d=%02x}",
                             name, i, exp_sock[ebase+i], exp_reg[ebase+i], exp_data[ebase+i],
                             got_sock[gbase+i], got_reg[gbase+i], got_data[gbase+i]);
                    ok = 1'b0;
                    i = n_e;
                end
                i++;
            end
            checks++;
            // Expert review finding 1: this used to PRINT the failure without
            // incrementing errors, so the gate could report PASS on corrupted
            // transactions. Every comparison must be able to fail the run.
            if (!ok) begin
                errors++;
                $display("   FAIL: transaction check (%s)", name);
            end else     $display("   ok  : %s transactions exact (%0d writes, order+mask+reg+data)",
                              name, n_e);
        end
    endtask

    task check_transactions(input string name);
        begin
            check_transactions_at(name, exp_base, got_base);
        end
    endtask

    // ---------------- R1 diagnostic counters ----------------
    // Is ifr_valid a single event or a repeating stream? Is the VIA's CA1 flag
    // being re-asserted on the same cycles as a PORTA clear?
    int rv_count = 0;      // ifr_valid pulses
    int rv_set1  = 0;      // pulses carrying bit1
    int via_ca1_seen = 0;  // VIA-side flag transitions high
    always @(posedge m_clk) begin
        if (ifr_valid_w) begin
            rv_count++;
            if (ifr_set_w[1]) rv_set1++;
        end
    end

    // Same as m_write but WITHOUT appending an expectation: the delivery
    // still happens (counted in got_), used by the C tests which track
    // their own boundaries instead of the shared transaction list.
    task m_write_only(input int sock, input int reg_, input int data);
        begin
            @(negedge m_clk);
            while (wr_wait) @(negedge m_clk);
            wr_stb  = 1'b1;
            wr_sock = sock[1:0];
            wr_reg  = reg_[2:0];
            wr_data = data[7:0];
            @(negedge m_clk);
            wr_stb  = 1'b0;
            wr_sock = 2'b00;
        end
    endtask

    // =============================================================== driver
    integer tk;
    integer find_77;
    initial begin
        $display("=== SSI263 CARD MILESTONE 2: write mailbox + IFR channel ===");
        repeat (30) @(negedge f_clk);
        card_rstn = 1;
        via_reset = 0;   // via6522_v2 reset is ACTIVE HIGH and must be released
                         // before any flag/IRQ assertion means anything. Leaving
                         // it asserted was a TB bug, not an RTL one: it made R1's
                         // real completion look like "the flag never set".
        repeat (30) @(negedge f_clk);

        // ---------------- W1: single-socket writes, spaced -----------------
        $display("-- W1: single and dual socket writes, spaced");
        collecting = 1;
        reset_lists();
        m_write(1, 0, 8'h85);   wait_drain(3000);
        m_write(2, 1, 8'h11);   wait_drain(3000);
        m_write(3, 2, 8'h22);   wait_drain(3000);
        m_write(1, 3, 8'h80);   wait_drain(3000);
        // Negative control (expert review: "deliberately corrupt one expected
        // transaction and verify the complete runner returns failure"). Run with
        // +NEGCTRL. Placement matters: it must be AFTER the m_writes (which append
        // the expectations) and BEFORE the check. Corrupting here, rather than at
        // test start, is what makes the control real - exp_data[exp_base] before
        // the writes is the next free slot and would simply be overwritten.
        if ($test$plusargs("NEGCTRL")) begin
            exp_data[exp_base] = exp_data[exp_base] ^ 8'hFF;
            $display("   NEGCTRL: corrupted exp_data[exp_base=%0d]", exp_base);
        end
        check_transactions("W1");
        check(ovf_card == ovf_card_base, "W1: no IFR channel loss (delta)");

        // ---------------- W2: max-rate back-to-back writes ----------------
        $display("-- W2: back-to-back writes at maximum legal rate");
        reset_lists();
        for (tk = 0; tk < 120; tk++) begin
            m_write(1 + (tk % 3), tk % 8, (tk * 7 + 3) & 8'hFF);
        end
        wait_drain(20000);
        check_transactions("W2");

        // ---------------- W3: dual-select is ONE delivery with mask 2'b11 --
        $display("-- W3: dual-select write delivered once with socket mask 11");
        reset_lists();
        m_write(3, 0, 8'hC5);
        wait_drain(5000);
        check_transactions("W3");
        check(got_n - got_base == 1 && got_sock[got_base] == 2'b11,
              "W3: single dual-mask delivery");

        // ---------------- W4: D7 semantics are write-driven -----------------
        // ssi263_bus_wrapper clears d7_q on a write to reg 0/1/2 and on a
        // CTTRAMP write with bit7 set (:365/:396); it only SETS d7_q on a real
        // response completion (:433). So D7 set/clear is asserted in R1 below,
        // after an actual completion, not from a bare control write.
        $display("-- W4: D7 is completion-driven (asserted in R1)");

        // ---------------- R1: real engine completion -> channel -> VIA -----
        $display("-- R1: engine completion reaches the VIA flag and IRQ");
        ifr_collect = 1;
        reset_lists();
        // IER bit1 (CA1) enable, ACR CA1 edge = active, PCR[0]=0 (positive)
        via_din = 8'h82; via_addr = 4'he; via_we = 1; via_stb = 1;
        @(negedge m_clk); via_stb = 0; via_we = 0;
        m_write(1, 0, 8'h85);   // D=2 (interrupt on response), phone 5
        // RATE[7:4]=F: the slot length is (4-D)*(16-R)*256-1 = 511 ticks, so a
        // completion lands ~115k machine clocks away. RATE=0x08 would make it
        // 1.8M clocks and the wait would look like a dead engine.
        m_write(1, 2, 8'hF0);   // rate -> shortest legal duration slots
        // power down first so the DURPHON->power-on transition starts a phone
        m_write(1, 3, 8'h80);
        m_write(1, 3, 8'h0F);   // power on, ampct=15 -> backend starts
        // A phoneme takes thousands of DIV2 XCK ticks (duration_left_q is 14
        // bits and duration_high is tens of slots), so this wait is long: at one
        // Q3 rise per 7 machine clocks it is on the order of milliseconds.
        // d7_a is the engine's own held completion flag, used as the indicator.
        tk = 0;
        while (ifr_n == 0 && d7_a_w === 1'b0 && tk < 300000) begin
            @(negedge m_clk); tk++;
        end
        $display("   R1: waited %0d machine clocks (ifr_n=%0d d7_a=%b)", tk, ifr_n, d7_a_w);
        wait_drain(2000);
        check(ifr_n >= 1, "R1: a completion event crossed the channel");
        check(ovf_card == ovf_card_base, "R1: no channel loss (delta)");
        if (ifr_n >= 1) begin
            $display("   R1: first event sock=%0b set=%03b clr=%03b",
                     ifr_ev_sock[0], ifr_ev_set[0], ifr_ev_clr[0]);
            check(ifr_ev_set[0][1] === 1'b1, "R1: event is CA1 (SSI-263)");
            check(ifr_ev_sock[0] == 2'b01,
                  "R1: socket-A completion reports {B,A}=01 (convention control)");
            // VIA flag/IRQ checks run BEFORE any further DURPHON write: a
            // DURPHON write starts another phoneme, whose completion re-asserts
            // CA1 ~115k machine clocks later and races the PORTA-clear check.
            // (This ordering was the cause of the last two M2 failures.)
            // ---- R1 diagnostics: is the channel publishing once or forever? ----
            rv_count = 0; rv_set1 = 0;
            repeat (2000) @(negedge m_clk);
            $display("   R1DIAG: over 2000 m_clk -> ifr_valid pulses=%0d (carrying CA1=%0d) stages=%0b%0b ovf_total=%0d",
                     rv_count, rv_set1, dbg_stages_w[1], dbg_stages_w[0], ovf_card);
            @(negedge m_clk);
            via_addr = 4'hd; via_we = 0; via_stb = 1;
            @(negedge m_clk); via_stb = 0;
            $display("   R1: VIA IFR readback = %02b irq=%b", via_dout, via_irq);
            check(via_dout[1] === 1'b1, "R1: VIA IFR CA1 flag set");
            checks++;
            if (via_irq !== 1'b1) fail("R1: VIA IRQ not asserted");
            else $display("   ok  : R1 VIA IRQ asserted");
            // reading PORTA clears CA1 (real 6522 behaviour)
            @(negedge m_clk);
            via_addr = 4'h1; via_we = 0; via_stb = 1;
            @(negedge m_clk); via_stb = 0;
            rv_count = 0; rv_set1 = 0;
            repeat (200) @(negedge m_clk);
            $display("   R1DIAG: after PORTA read, 200 m_clk -> ifr_valid pulses=%0d CA1=%0d",
                     rv_count, rv_set1);
            @(negedge m_clk);
            via_addr = 4'hd; via_we = 0; via_stb = 1;
            @(negedge m_clk); via_stb = 0;
            check(via_dout[1] === 1'b0, "R1: PORTA read cleared CA1");
            checks++;
            if (via_irq !== 1'b0) fail("R1: VIA IRQ not cleared");
            else $display("   ok  : R1 IRQ cleared by flag read");
            // D7: set by this completion, and only on the programmed socket.
            @(negedge m_clk);
            check(d7_a_w === 1'b1, "R1: D7 set by the completion");
            check(d7_b_w === 1'b0, "R1: D7 stays clear on the idle socket");
            // a write to reg 0 must clear it (write-driven clear path)
            m_write(1, 0, 8'h85);
            wait_drain(4000);
            @(negedge m_clk);
            check(d7_a_w === 1'b0, "R1: D7 cleared by the following DURPHON write");
        end
        ifr_collect = 0;

        // ---------------- I1: set-then-clear stays TWO records -------------
        $display("-- I1: set-then-clear on adjacent fabric cycles");
        ch_collect = 1;  reset_lists();
        @(negedge f_clk);
        ch_set_a = 7'h02;                       // CA1 set
        @(negedge f_clk);
        ch_set_a = 7'h00; ch_clr_a = 7'h02;     // CA1 clear, next fabric cycle
        @(negedge f_clk);
        ch_clr_a = 7'h00;
        tk = 0;
        while (ch_n < 2 && tk < 500) begin @(negedge m_clk); tk++; end
        $display("   I1: delivered=%0d (expect 2) stages=%0b%0b",
                 ch_n, ch_stages[1], ch_stages[0]);
        check(ch_n == 2, "I1: two separate records (not merged)");
        if (ch_n >= 2) begin
            $display("   I1: rec0 set=%03b clr=%03b | rec1 set=%03b clr=%03b",
                     ch_ev_set[0], ch_ev_clr[0], ch_ev_set[1], ch_ev_clr[1]);
            check(ch_ev_set[0][1] === 1'b1 && ch_ev_clr[0] === 7'd0,
                  "I1: first record is the SET");
            check(ch_ev_sock[0] == 2'b01, "I1: {B,A} convention - set_a only -> 2'b01");
            check(ch_ev_clr[1][1] === 1'b1 && ch_ev_set[1] === 7'd0,
                  "I1: second record is the CLEAR");
        end
        check(ovf_ch == ovf_ch_base, "I1: no overflow (delta)");
        ch_collect = 0;

        // ---------------- I2: both sockets, same fabric edge ---------------
        $display("-- I2: both sockets firing on one fabric edge -> one record");
        ch_collect = 1; reset_lists();
        @(negedge f_clk);
        ch_set_a = 7'h02; ch_set_b = 7'h02;
        @(negedge f_clk);
        ch_set_a = 7'h00; ch_set_b = 7'h00;
        tk = 0;
        while (ch_n == 0 && tk < 500) begin @(negedge m_clk); tk++; end
        repeat (20) @(negedge m_clk);
        check(ch_n == 1, "I2: exactly one coalesced record");
        if (ch_n >= 1) begin
            $display("   I2: rec0 sock=%0b set=%03b", ch_ev_sock[0], ch_ev_set[0]);
            check(ch_ev_sock[0] == 2'b11, "I2: sock mask reports both sockets");
        end
        ch_collect = 0;

        // -------- I2b: B-only control, pins the {B,A} bit order ----------
        // I1 (A-only -> 2'b01) and I2 (both -> 2'b11) cannot by themselves tell
        // {A,B} from {B,A}; this is the case that does.
        $display("-- I2b: socket B alone -> sock bit1 set (B is the high bit)");
        ch_collect = 1; reset_lists();
        @(negedge f_clk);
        ch_set_b = 7'h02;
        @(negedge f_clk);
        ch_set_b = 7'h00;
        tk = 0;
        while (ch_n == 0 && tk < 500) begin @(negedge m_clk); tk++; end
        repeat (20) @(negedge m_clk);
        check(ch_n == 1, "I2b: exactly one record");
        if (ch_n >= 1) begin
            $display("   I2b: rec0 sock=%0b set=%03b", ch_ev_sock[0], ch_ev_set[0]);
            check(ch_ev_sock[0] == 2'b10, "I2b: {B,A} convention - set_b only -> 2'b10");
        end
        ch_collect = 0;

        // ---------------- I3: burst within capacity, all in order ----------
        // Capacity is 2 buffered records (held + skid) + 1 in the consumer, and
        // a round trip is ~10 fabric cycles. Events spaced 20 fabric cycles
        // apart must all cross, in order, with no overflow.
        $display("-- I3: 5 events spaced 20 fabric cycles, lossless");
        ch_collect = 1; reset_lists();
        for (tk = 0; tk < 5; tk++) begin
            @(negedge f_clk);
            ch_set_a = 7'h02 << (tk & 1);
            @(negedge f_clk);
            ch_set_a = 7'h00;
            repeat (19) @(negedge f_clk);
        end
        tk = 0;
        while (ch_n < 5 && tk < 3000) begin @(negedge m_clk); tk++; end
        check(ch_n == 5, "I3: all five records delivered");
        check(ovf_ch == ovf_ch_base, "I3: no event lost to overflow (delta)");
        if (ch_n == 5) begin
            for (tk = 0; tk < 5; tk++)
                if (ch_ev_set[tk] !== (7'h02 << (tk & 1)))
                    fail("I3: burst order corrupted");
            checks++;
            $display("   ok  : I3 burst order preserved");
        end
        ch_collect = 0;

        // ---------------- I3b: over-capacity must be REPORTED, never hidden -
        // Eight consecutive edges exceed capacity. The contract is that loss is
        // visible: overflow asserts, and whatever did cross is intact and in
        // issue order (no torn record, no reordering).
        $display("-- I3b: 8 consecutive events exceed capacity -> reported");
        ch_collect = 1; reset_lists();
        for (tk = 0; tk < 8; tk++) begin
            @(negedge f_clk);
            ch_set_a = 7'h02 << (tk & 1);
        end
        @(negedge f_clk); ch_set_a = 7'h00;
        repeat (600) @(negedge m_clk);
        $display("   I3b: delivered=%0d overflow=%b", ch_n, ch_overflow);
        check(ovf_ch > ovf_ch_base || ch_n == 8,
              "I3b: loss reported via overflow, or burst actually fit");
        for (tk = 0; tk < ch_n; tk++) begin
            checks++;
            if (ch_ev_set[tk] !== 7'h02 && ch_ev_set[tk] !== 7'h04)
                fail("I3b: torn record delivered");
        end
        ch_collect = 0;

        // ---------------- I4: reset with a record in flight ----------------
        $display("-- I4: reset with an event in flight leaves no stale IRQ");
        ch_collect = 1; reset_lists();
        @(negedge f_clk); ch_set_a = 7'h02;
        @(negedge f_clk); ch_set_a = 7'h00;
        @(negedge m_clk);                       // record now mid-crossing
        ch_n = 0;
        via_reset = 1; mach_res = 0; card_rstn = 0;
        repeat (60) @(negedge m_clk);
        via_reset = 0; mach_res = 1; card_rstn = 1;
        repeat (200) @(negedge m_clk);
        check(ch_n == 0, "I4: no stale record published after reset");
        check(ovf_ch == ovf_ch_base, "I4: no overflow during reset (delta)");
        @(negedge m_clk);
        via_addr = 4'hd; via_we = 0; via_stb = 1;
        @(negedge m_clk); via_stb = 0;
        check((via_dout & 8'h02) === 8'h00, "I4: VIA CA1 flag clear after reset");
        check(via_irq === 1'b0, "I4: VIA IRQ low after reset");
        ch_collect = 0;
        // channel must still work after the reset
        ch_collect = 1; reset_lists();
        @(negedge f_clk); ch_set_a = 7'h02;
        @(negedge f_clk); ch_set_a = 7'h00;
        tk = 0;
        while (ch_n == 0 && tk < 500) begin @(negedge m_clk); tk++; end
        check(ch_n == 1, "I4: channel functional after reset release");
        ch_collect = 0;

        // ---------------- I5: publish width is exactly one machine clock ---
        $display("-- I5: ifr_valid single-cycle publish");
        check(v_maxrun <= 1, "I5: card ifr_valid never wider than one m_clk");
        check(ch_maxrun <= 1, "I5: channel ifr_valid never wider than one m_clk");
        $display("   I5: max valid run card=%0d channel=%0d (must be <=1)",
                 v_maxrun, ch_maxrun);

        // ---------------- I6: machine-ONLY reset, record in flight --------
        // Review item 4: req_tog_q resets under f_rstn and ack_tog_q under
        // m_rstn were independent; with the request toggle already high, a
        // machine-only reset re-detected the difference after release and
        // replayed the stale payload as a phantom IRQ. I4 reset both domains
        // together and could not see this. The coordinated flush (m_rstn
        // observed through a 2FF flushes the fabric producer side) must
        // DISCARD the old-epoch record and still work after release.
        $display("-- I6: machine-only reset with a record in flight (item 4)");
        ch_collect = 1; reset_lists();
        @(negedge f_clk); ch_set_a = 7'h02;
        @(negedge f_clk); ch_set_a = 7'h00;
        @(negedge m_clk);              // launch is in flight (crossing ~2 mc)
        mach_res = 0;                  // machine-only: fabric keeps running
        repeat (20) @(negedge m_clk);  // > 4 mc: flush lands long before release
        ch_n = 0;                      // count ONLY new-epoch publications
        mach_res = 1;
        repeat (150) @(negedge m_clk);
        $display("   I6: new-epoch publications=%0d (must be 0)", ch_n);
        check(ch_n == 0, "I6: stale record DISCARDED, never replayed (no phantom IRQ)");
        // new epoch works: a fresh record crosses normally
        @(negedge f_clk); ch_set_a = 7'h04;
        @(negedge f_clk); ch_set_a = 7'h00;
        tk = 0;
        while (ch_n == 0 && tk < 500) begin @(negedge m_clk); tk++; end
        check(ch_n == 1 && ch_ev_set[0] === 7'h04,
              "I6: channel functional after machine-only reset (new epoch)");
        ch_collect = 0;

        // ---------------- I7: fabric-ONLY reset, no write-channel deadlock --
        // ack_tog_q reset under f_rstn with the machine req toggle high made
        // the post-reset first write toggle EQUAL the stale ack value: the
        // level compare never fired and wr_wait stuck forever. The
        // coordinated flush of the fabric consumer side must keep the channel
        // usable after release.
        // ---------------- I7: fabric-ONLY reset, both in-flight phases ---
        // ack_tog_q reset under f_rstn with the machine req toggle high made
        // the post-reset first write toggle EQUAL the stale ack value: the
        // level compare never fired and wr_wait stuck forever. Coordinated
        // reset now flushes the fabric side and ABORTS the machine side.
        // I7b tests the deterministic post-delivery phase; I7c the delivery
        // race itself (launch and fabric reset ~1 fabric clock apart - the
        // assert/release skew shape item 4 names).
        $display("-- I7b: fabric-only reset AFTER a completed write");
        collecting = 1; reset_lists();
        m_write(1, 0, 8'h31);
        tk = 0;
        while (wr_wait && tk < 200) begin @(negedge m_clk); tk++; end
        checks++;
        if (wr_wait) fail("I7b: round trip did not complete pre-reset");
        else if (got_n - got_base != 1 || got_data[got_base] != 8'h31)
            fail("I7b: pre-reset write not delivered exactly once");
        else $display("   ok  : I7b write delivered exactly once before any reset");
        @(negedge m_clk); card_rstn = 0;
        repeat (30) @(negedge m_clk);
        @(negedge m_clk); card_rstn = 1;
        repeat (40) @(negedge m_clk);
        check(got_n - got_base == 1, "I7b: no duplicate/re-fire across the reset");
        check(!wr_wait, "I7b: channel idle across the reset");
        collecting = 0;

        // I7c: LAUNCH/RACE variant - req flips on the machine posedge, then
        // f_rstn drops ~1 fabric clock later: whether the fabric captured
        // before flushing is exactly the skew under test. BOTH outcomes are
        // legal; what must never happen is a stuck wr_wait, a double, or a
        // late re-delivery of the aborted payload.
        $display("-- I7c: fabric-only reset racing the write delivery");
        collecting = 1; reset_lists();
        @(posedge m_clk); #1;
        wr_stb = 1'b1; wr_sock = 2'b01; wr_reg = 3'd0; wr_data = 8'h31;
        @(posedge m_clk); #1;          // req toggled on this edge; hold stb
        card_rstn = 0;                 // fabric reset ~1 fabric clock later
        @(negedge m_clk);
        wr_stb = 1'b0; wr_sock = 2'b00;
        repeat (30) @(negedge m_clk);
        @(negedge m_clk); card_rstn = 1;
        tk = 0;
        while (wr_wait && tk < 500) begin @(negedge m_clk); tk++; end
        check(!wr_wait, "I7c: machine abort prevents deadlock (wr_wait released)");
        repeat (60) @(negedge m_clk);
        $display("   I7c: deliveries=%0d (0 = aborted at the flush edge, 1 = won the race; both legal)",
                 got_n - got_base);
        checks++;
        if (got_n - got_base > 1)
            fail("I7c: double or late delivery across the reset");
        else if (got_n - got_base == 1 && got_data[got_base] != 8'h31)
            fail("I7c: torn payload delivered");
        else $display("   ok  : I7c delivery legal (abort or exactly-once, intact)");
        // channel usable in the new epoch
        m_write(1, 1, 8'h32);
        wait_drain(5000);
        check(!wr_wait, "I7c: write channel works after the aborted epoch");
        checks++;
        if (got_n - got_base < 1 || got_data[got_n-1] !== 8'h32)
            fail("I7c: post-reset write not delivered in the new epoch");
        collecting = 0;

    // ---------------- W5: no delivery after traffic stops --------------
        $display("-- W5: quiescent - no spurious deliveries");
        collecting = 1; reset_lists();
        repeat (2000) @(negedge m_clk);
        check(got_n == got_base, "W5: zero deliveries with zero writes");
        check(ifr_n == 0, "W5: zero IFR records with no engine activity");

        // ---------------- W6: overrun must not corrupt the in-flight write --
        $display("-- W6: deliberate overrun - in-flight record stays correct");
        collecting = 1; reset_lists();
        m_write(1, 0, 8'h5A);              // accepted; now busy
        @(negedge m_clk);
        check(wr_wait === 1'b1, "W6: wr_wait asserts after an accepted write");
        m_write_overrun(2, 7, 8'hEE);      // ignores the contract
        m_write_overrun(3, 7, 8'hDD);
        m_write(2, 1, 8'h77);              // now obey the contract
        wait_drain(8000);
        // Honest properties. The RTL captures a write whenever the mailbox is
        // free, so an ignored-wait write may be taken LATE or not at all - it is
        // not reliably "dropped". What must never happen is a torn record, a
        // reordering, or loss of a write that was issued while free.
        $display("   W6: issued(recorded)=%0d delivered=%0d",
                 exp_n - exp_base, got_n - got_base);
        check(got_n - got_base >= 2, "W6: both contract-abiding writes delivered");
        if (got_n - got_base >= 2) begin
            check(got_sock[got_base] == 2'b01 && got_reg[got_base] == 0 &&
                  got_data[got_base] == 8'h5A,
                  "W6: first delivery is the in-flight write, uncorrupted");
            // the post-wait write must appear, after any late overrun capture
            find_77 = -1;
            for (tk = got_base; tk < got_n; tk++)
                if (got_data[tk] == 8'h77) find_77 = tk;
            check(find_77 >= 0, "W6: the post-wait write was delivered");
            if (find_77 >= 0)
                check(got_sock[find_77] == 2'b10 && got_reg[find_77] == 1,
                      "W6: post-wait record is intact (mask+reg+data)");
        end
        // no torn records: every delivery must be one of the three payloads
        for (tk = got_base; tk < got_n; tk++) begin
            checks++;
            if (!((got_sock[tk] == 2'b01 && got_reg[tk] == 0 && got_data[tk] == 8'h5A) ||
                  (got_sock[tk] == 2'b10 && got_reg[tk] == 1 && got_data[tk] == 8'h77) ||
                  (got_sock[tk] == 2'b10 && got_reg[tk] == 7 && got_data[tk] == 8'hEE) ||
                  (got_sock[tk] == 2'b11 && got_reg[tk] == 7 && got_data[tk] == 8'hDD)))
                fail("W6: torn record delivered (mixed fields)");
        end
        check(ovf_card == ovf_card_base, "W6: no IFR channel loss (delta)");

        // ---------------- P1: phase sweep ---------------------------------
        // Fractions of the ~7.5 ns receiver cycle, on the real Q3.
        $display("-- P1: Q3 phase sweep, transaction integrity");
        for (tk = 0; tk < 6; tk++) begin
            q3_phase = tk;
            reset_lists();
            collecting = 1;
            ifr_collect = 1; reset_lists();
            m_write(1, 0, 8'h85);
            m_write(2, 2, 8'h33);
            m_write(3, 1, 8'h44);
            wait_drain(8000);
            $display("   P1: phase idx=%0d", tk);
            check_transactions("P1");
            check(ovf_card == ovf_card_base, "P1: no channel loss at this phase (delta)");
        end
        q3_phase = 0;
        // Let the P1 loop's in-flight socket-A backends complete and drain
        // BEFORE the C tests start (each phase started a DURPHON backend;
        // completions land ~115k m_clk after their start). Without this, an
        // early C test's m_write_only DURPHON could clear d7 mid-phoneme and
        // remove that leftover event - the C1 wait would then race the C1
        // own completion instead of proving the re-route path alone.
        repeat (150000) @(negedge m_clk);
        ifr_collect = 0;

        // ---------------- C: coherent configuration channel (item 3) -----
        // The channel publishes the whole {res,en,mode,pcr_a,pcr_b} bundle as
        // snapshots; the wrapper's mode-change re-route acts only on coherent
        // snapshots. These tests drive REAL inputs: PCR A through the real
        // VIA's PCR register (the Step-2 wiring), mode as a machine-domain
        // level, and use a registered simultaneous change to construct the
        // case that torn per-bit synchronisation used to miss.
        $display("-- C0: channel settled and monotonic");
        reset_lists();
        check(dbg_cfg_coh_w === 1'b1, "C0: a coherent snapshot is published");
        check(fhist_n >= 1, "C0: history captured the settled snapshot");
        check(coh_chg_low == 0, "C0: no change pulse without coherence");
        check(fhist_lost == 0, "C0: fabric history did not overflow");

        // ---------------- CR1: machine-only reset, config relaunch --------
        // Review item 4 for the CONFIG channel: flush to the epoch zero
        // snapshot (en=0 -> wrapper holds power-on state), then RELAUNCH the
        // live bundle (re-sampled level, relaunch-not-loss). Runs before the
        // CA1 torn-snapshot scan so these publications are covered by it.
        $display("-- CR1: machine-only reset relaunches the config snapshot");
        fhist_base = fhist_n;
        @(negedge m_clk); mach_res = 0;      // apple_res follows (same driver,
        repeat (20) @(negedge m_clk);        // like a VIA reset in Step 2)
        @(negedge m_clk); mach_res = 1;      // release (>= 4 mc, item-4 bound)
        tk = 0;
        while ((fhist_n < fhist_base + 1) && (tk < 100)) begin @(negedge m_clk); tk++; end
        check(fhist_n > fhist_base && fhist[fhist_n-1] === mach_bundle_now(),
              "CR1: snapshot relaunched after machine-only reset, == live bundle");
        $display("   CR1: %0d new snapshot(s), last=%0h (live machine=%0h)",
                 fhist_n - fhist_base, fhist[fhist_n-1], mach_bundle_now());
        check(dbg_cfg_coh_w === 1'b1, "CR1: coherent snapshot republished (not stuck flushed)");

        $display("-- CA1: every published snapshot was a real machine value");
        // Negative control for CA1 itself (gate-can-fail discipline): run with
        // +CA1NEG. The injection MUST happen BEFORE the scan loop - a control
        // placed after the check cannot fail it (the exact placement mistake
        // the M2 gate repair documented; meta-lesson 1).
        if ($test$plusargs("CA1NEG")) begin
            if (fhist_n < MHIST) begin
                fhist[fhist_n] = 21'h1F3F17;   // a bundle value never issued
                fhist_n++;
                $display("   CA1NEG: injected a bogus snapshot");
            end
        end
        for (tk = 0; tk < fhist_n; tk++) begin
            find_77 = 0;
            for (mi = 0; mi < mhist_n; mi++)
                if (mhist[mi] === fhist[tk]) find_77 = 1;
            checks++;
            if (!find_77) begin
                fhist_bad++;
                $display("   CA1: snapshot %0h never existed machine-side (TORN)", fhist[tk]);
            end
        end
        if (fhist_bad == 0) $display("   ok  : CA1 all %0d published snapshots real (%0d distinct machine values)",
                                     fhist_n, mhist_n);
        check(fhist_bad == 0, "CA1: zero torn snapshots across the whole run");

        // CA2: simultaneous multi-bit change crosses as ONE snapshot.
        // card_mode_r is clocked from m_clk like the VIA's PCR register, so
        // the mode bits and PCR bits take effect on the SAME m_clk edge - a
        // bundle change no single-field synchroniser could deliver coherently
        // under the old per-bit scheme (3'd0->3'd5 flips bits 0+2, 8'h00->
        // 8'h09 flips bits 0+3: independent 2FF chains would expose partial
        // combinations that never existed machine-side).
        $display("-- CA2: simultaneous mode+PCR change, single snapshot");
        c2_mode_val = 3'd0; c2_load = 1;   // baseline first (idempotent)
        @(negedge m_clk); c2_load = 0;
        repeat (30) @(negedge m_clk);
        mhist_base = mhist_n; fhist_base = fhist_n;
        @(negedge m_clk);
        c2_mode_val = 3'd5; c2_load = 1;      // via registered mux: one edge
        via_din = 8'h09; via_addr = 4'hc; via_we = 1; via_stb = 1;
        @(negedge m_clk);
        via_stb = 0; via_we = 0; c2_load = 0; // write landed on the posedge
        tk = 0;
        while ((fhist_n < fhist_base + 1) && (tk < 200)) begin @(negedge m_clk); tk++; end
        repeat (40) @(negedge m_clk);   // any torn extra publish lands here
        $display("   CA2: new snapshots=%0d new machine values=%0d",
                 fhist_n - fhist_base, mhist_n - mhist_base);
        checks++;
        if (mhist_n - mhist_base != 1) fail("CA2: machine bundle did not change exactly once");
        checks++;
        if (fhist_n - fhist_base != 1) fail("CA2: fabric did not publish exactly one snapshot");
        if (fhist_n > fhist_base) begin
            checks++;
            if (fhist[fhist_n-1] !== {1'b1, 1'b1, 3'd5, 8'h09, 8'h00})
                fail("CA2: snapshot is not the simultaneous mode=5 pcr=09 bundle");
            else $display("   ok  : CA2 snapshot %0h = {res1,en1,mode5,pcrA09,pcrB00}",
                          fhist[fhist_n-1]);
        end

        // CA4 (negative control): proof that CA2's change really flipped
        // >=2 fields on ONE machine edge - a one-field-at-a-time stimulus
        // could pass CA2 without ever exercising coherence. The XOR of the
        // last two machine bundle values must differ in mode AND pcrA.
        checks++;
        if (mhist_n >= 2 &&
            (((mhist[mhist_n-1] ^ mhist[mhist_n-2]) & 21'h70000) != 0) &&    // mode bits [18:16]
            (((mhist[mhist_n-1] ^ mhist[mhist_n-2]) & 21'h0FF00) != 0)) begin // pcrA bits [15:8]
            $display("   ok  : CA4 one m_clk edge flipped mode AND pcrA bits together");
        end else begin
            fail("CA4: no simultaneous multi-bit change was exercised");
        end

        $display("-- C1: pending-D7 re-route through the coherent channel");
        // socket A back to MB-mode config, PCR cleared (VIA write, not a tie)
        via_din = 8'h00; via_addr = 4'hc; via_we = 1; via_stb = 1;
        @(negedge m_clk); via_stb = 0; via_we = 0;
        c2_mode_val = 3'd0; c2_load = 1;
        @(negedge m_clk); c2_load = 0;
        repeat (30) @(negedge m_clk);
        // Drain anything still in flight so the C1 act checks have NO other
        // event source: wait until 5000 m_clk of silence after the last
        // arrival (bounded at 200k).
        ifr_collect = 1; ifr_n = 0; drain_done = -1;
        tk = 0;
        while (tk < 200000 && (drain_done < 0 || tk < drain_done + 5000)) begin
            @(negedge m_clk); tk++;
            if (ifr_n != 0) drain_done = tk;
        end
        $display("   C1: drained %0d leftover events (%0d m_clk)", ifr_n, tk);
        collecting = 1;
        // arm a completion on socket A (shortest legal slot, DUR=2)
        m_write_only(1, 0, 8'h85);
        m_write_only(1, 2, 8'hF0);
        m_write_only(1, 3, 8'h80);
        m_write_only(1, 3, 8'h0F);   // power on -> backend starts
        tk = 0;
        while (ifr_n < 1 && tk < 200000) begin @(negedge m_clk); tk++; end
        check(ifr_n >= 1, "C1: completion event crossed the IFR channel");
        check(ifr_ev_sock[0] == 2'b01, "C1: event is socket A");
        check(d7_a_w === 1'b1, "C1: D7 set by the completion");
        check(direct_irq_w === 1'b0, "C1: direct IRQ low in MB mode");
        // dismiss the flag through the real VIA
        @(negedge m_clk);
        via_addr = 4'h1; via_we = 0; via_stb = 1;
        @(negedge m_clk); via_stb = 0;
        ifr_n = 0;
        // switch to PHASOR with the D7 still pending
        c2_mode_val = 3'd5; c2_load = 1;
        @(negedge m_clk); c2_load = 0;
        tk = 0;
        while (direct_irq_w !== 1'b1 && tk < 40) begin @(negedge m_clk); tk++; end
        $display("   C1: mode0->5 direct_irq asserted after %0d m_clk", tk);
        check(tk < 40 && direct_irq_w === 1'b1,
              "C1: coherent mode change routed pending D7 to direct IRQ");
        // switch back to MB: IRQ must drop and the pending D7 re-route into
        // the VIA as a fresh event record (via_pcr_a[0] is 0 after the write)
        c2_mode_val = 3'd0; c2_load = 1;
        @(negedge m_clk); c2_load = 0;
        tk = 0;
        while ((direct_irq_w !== 1'b0 || ifr_n < 1) && tk < 60) begin @(negedge m_clk); tk++; end
        check(direct_irq_w === 1'b0, "C1: direct IRQ cleared leaving PHASOR");
        $display("   C1: 5->0 re-route: ifr_n=%0d after %0d m_clk sock=%0b set=%03b",
                 ifr_n, tk, ifr_ev_sock[0], ifr_ev_set[0]);
        check(ifr_n >= 1 && ifr_ev_set[0][1] === 1'b1 && ifr_ev_sock[0] == 2'b01,
              "C1: re-route raised a CA1 event for socket A");
        @(negedge m_clk);
        via_addr = 4'hd; via_we = 0; via_stb = 1;
        @(negedge m_clk); via_stb = 0;
        check(via_dout[1] === 1'b1, "C1: VIA CA1 flag set by the re-route");
        @(negedge m_clk);   // release the read strobe BEFORE the next write
        via_addr = 4'h1; via_we = 0; via_stb = 1;   // dismiss
        @(negedge m_clk); via_stb = 0;

        // C2: PCR routed per voice. pcr_a[0]=1 now suppresses ONLY socket A's
        // completion event; socket B (pcr_b tied 0) still publishes.
        $display("-- C2: per-voice PCR (A suppressed, B passes)");
        via_din = 8'h01; via_addr = 4'hc; via_we = 1; via_stb = 1;
        @(negedge m_clk); via_stb = 0; via_we = 0;
        repeat (30) @(negedge m_clk);      // let the snapshot cross
        ifr_n = 0;
        m_write_only(1, 0, 8'h85);         // re-arm A: also clears d7
        m_write_only(1, 2, 8'hF0);
        m_write_only(1, 3, 8'h80);
        m_write_only(1, 3, 8'h0F);
        tk = 0;
        while (d7_a_w !== 1'b1 && tk < 200000) begin @(negedge m_clk); tk++; end
        check(d7_a_w === 1'b1, "C2: socket A completion occurred");
        // give the channel ample time: a published event would be visible
        repeat (300) @(negedge m_clk);
        $display("   C2: socket-A events with pcr_a[0]=1: %0d (expect 0)", ifr_n);
        check(ifr_n == 0, "C2: socket A event suppressed by ITS PCR only");
        // now socket B, whose PCR is tied 0 -> the event must appear
        m_write_only(2, 0, 8'h85);
        m_write_only(2, 2, 8'hF0);
        m_write_only(2, 3, 8'h80);
        m_write_only(2, 3, 8'h0F);
        tk = 0;
        while (ifr_n < 1 && tk < 200000) begin @(negedge m_clk); tk++; end
        check(ifr_n >= 1, "C2: socket B completion published (B PCR clear)");
        if (ifr_n >= 1) begin
            check(ifr_ev_sock[0] == 2'b10, "C2: record is socket B");
            @(negedge m_clk);
            via_addr = 4'hd; via_we = 0; via_stb = 1;
            @(negedge m_clk); via_stb = 0;
            check(via_dout[1] === 1'b1, "C2: VIA flag set by socket B event");
            @(negedge m_clk);
            via_addr = 4'h1; via_we = 0; via_stb = 1;
            @(negedge m_clk); via_stb = 0;
        end
        // restore baseline: A's PCR positive-edge again
        via_din = 8'h00; via_addr = 4'hc; via_we = 1; via_stb = 1;
        @(negedge m_clk); via_stb = 0; via_we = 0;
        repeat (30) @(negedge m_clk);

        // ---------------- S5d: write-channel round trip, measured --------
        // The wr_wait PORT window (rise -> drop) is the machine-visible
        // cost of one legal write including engine delivery and the ack
        // round trip - the number Step-2 decode pacing must respect,
        // measured, not derived. A bare register write crosses the WRITE
        // channel and must fabricate NO IFR record (quiescence assertion).
        $display("-- S5d: measured write-channel round trip (wr_wait window)");
        rtt_collect = 1;
        card_launch_n = 0; card_pub_n = 0;
        @(negedge m_clk);
        tk = 0;
        while (wr_wait && tk < 100) begin @(negedge m_clk); tk++; end
        ifr_n = 0;
        m_write_only(1, 1, 8'h4D);
        s5t = -1; s5g = 0;
        while (s5g < 100) begin
            @(negedge m_clk); s5g++;
            if (wr_wait && s5t < 0) s5t = fcnt;          // busy started
            else if (!wr_wait && s5t >= 0) begin
                s5t = fcnt - s5t;                         // busy window, f
                break;
            end
        end
        rtt_collect = 0;
        check(s5t > 10 && s5t < 60, "S5d: wr_wait window in plausible 10..60 f range");
        $display("   S5d: wr_wait window = %0d fabric clocks (~%0d.%0d mc)",
                 s5t, s5t/9, ((s5t*10)/9)%10);
        checks++;
        if (ifr_n != 0) fail("S5d: probe write must not fabricate IFR events");
        else $display("   ok  : S5d no spurious events from the probe write");

        // ---------------- S5a: drain service under saturation -------------
        // Events presented EVERY fabric clock: the queue is never empty, so
        // publish-to-publish intervals equal the true record-to-record
        // SERVICE (the reviewer's measurement ask, not a paper derivation).
        $display("-- S5a: ch drain service under saturated load");
        ch_collect = 1; reset_lists();
        ch_full_cycles = 0;
        for (s5g = 0; s5g < 8; s5g++) ch_tk[s5g] = 0;
        // ~200 fabric cycles of continuous events, alternating mask
        sus_t = 200;
        fork
            begin : drv
                int n;
                n = 0;
                while (sus_t > 0) begin
                    @(negedge f_clk);
                    ch_set_a = (n & 1) ? 7'h04 : 7'h02;
                    n++;
                    sus_t--;
                end
                ch_set_a = 7'h00;
            end
            begin : mon
                s5g = 0;
                while (ch_n < 8 && s5g < 600) begin @(negedge m_clk); s5g++; end
            end
        join
        repeat (60) @(negedge m_clk);
        ch_collect = 0;
        // Service-interval checks ONLY. Overflow ASSERTING here is the
        // correct contract: an input arriving every fabric clock is faster
        // than the measured drain (~28 f/record), and loss must be REPORTED,
        // never hidden (I3b owns the loss-reporting proof).
        for (tk = 1; tk < 8; tk++) begin
            checks++;
            s5t = ch_tk[tk] - ch_tk[tk-1];
            if (s5t <= 0) fail("S5a: non-positive publish interval (stamps broken)");
            else if (tk < 4) $display("   S5a: pub%0d->%0d = %0d fabric clocks (~%0d.%0d mc)",
                                      tk-1, tk, s5t, s5t/9, ((s5t*10)/9)%10);
        end
        checks++;
        if (ch_n < 8) fail("S5a: did not sustain 8 publishes under load");
        // THE capacity number, measured: sustained drain = the handshake
        // round trip. 3 intervals must land in 75..93 f (25..31 f/record),
        // i.e. the reviewer's ~3 machine-clock derivation - a paper 9.3
        // would fail here.
        checks++;
        if (!(ch_tk[0] > 0 && (ch_tk[3]-ch_tk[0]) >= 75 && (ch_tk[3]-ch_tk[0]) <= 93))
            fail("S5a: mean service not in 25..31 f/record - drain differs");
        else $display("   ok  : S5a sustained service = %0d.%0d f/record (measured RT bound)",
                     (ch_tk[3]-ch_tk[0])/3, (((ch_tk[3]-ch_tk[0])*10)/3)%10);
        $display("   S5a: busy cycles=%0d, publishes=%0d, ovf delta=%0d (oversubscribed load)",
                 ch_full_cycles, ch_n, ovf_ch - ovf_ch_base);

        // ---------------- S5b: single-event drain latency ----------------
        // One event, idle channel: present -> publish in fabric clocks.
        // Together with S5a (sustained service) this brackets the drain
        // model used by the capacity argument below.
        $display("-- S5b: single-event present->publish latency");
        repeat (120) @(negedge m_clk);           // let earlier publishes drain
        ch_collect = 1; reset_lists();
        @(negedge f_clk);
        s5t = fcnt;                              // present marker
        ch_set_a = 7'h02;
        @(negedge f_clk);
        ch_set_a = 7'h00;
        s5g = 0;
        while (ch_n < 1 && s5g < 200) begin @(negedge m_clk); s5g++; end
        check(ch_n == 1, "S5b: exactly one record published");
        if (ch_n >= 1) begin
            s5g = ch_tk[0] - s5t;
            $display("   S5b: present->publish = %0d fabric clocks (~%0d.%0d mc)",
                     s5g, s5g/9, ((s5g*10)/9)%10);
            check(s5g > 5 && s5g < 60, "S5b: latency in plausible 5..60 f window");
        end
        ch_collect = 0;

        // ---------------- S5c: worst LEGAL arrival burst = 2 adjacent ------
        // Enumerated sources per wrapper port analysis: each voice emits
        // <=1 via_ifr_set pulse per fabric cycle (single register), and the
        // sources (completion, mode-change reroute) fire on independently
        // scheduled fabric cycles. The response_timing duration table
        // quantises completions to >=256-tick steps, so two COMPLETION
        // events can never be adjacent; but a completion landing on fabric
        // cycle N and a config-snapshot reroute on N+1 IS legal (the two
        // crossing channels are independent, and Step-2 snapshot changes
        // have no phase lock to engine ticks). Two adjacent events are
        // exactly what a 1-deep mailbox loses: capacity proof for held+skid.
        $display("-- S5c: two adjacent-cycle events (worst legal burst)");
        ch_collect = 1; reset_lists();
        @(negedge f_clk);
        ch_set_a = 7'h02;                      // event 1, cycle N
        @(negedge f_clk);
        ch_set_a = 7'h00; ch_set_b = 7'h04;    // event 2, cycle N+1
        @(negedge f_clk);
        ch_set_b = 7'h00;
        s5g = 0;
        while (ch_n < 2 && s5g < 400) begin @(negedge m_clk); s5g++; end
        repeat (30) @(negedge m_clk);
        check(ch_n == 2, "S5c: adjacent events -> exactly TWO records");
        check(ovf_ch == ovf_ch_base, "S5c: adjacent burst lost nothing");
        if (ch_n >= 2) begin
            $display("   S5c: rec0 sock=%0b set=%03b | rec1 sock=%0b set=%03b",
                     ch_ev_sock[0], ch_ev_set[0], ch_ev_sock[1], ch_ev_set[1]);
            check(ch_ev_sock[0] == 2'b01 && ch_ev_set[0] === 7'h02 &&
                  ch_ev_sock[1] == 2'b10 && ch_ev_set[1] === 7'h04,
                  "S5c: two records keep order and socket identity");
        end
        ch_collect = 0;

        // ---------------- S5e: 3 events spanning one service epoch --------
        // The MAXIMAL LEGAL burst is 2 interleaved records (S5c: a
        // completion + a reroute one fabric clock apart, and the dual-arm
        // same-cycle case coalesces to one - S5d2). A third interleaved
        // arrival inside one ~28 f service epoch is OUTSIDE the legal
        // envelope: two config changes need two STA instructions >= 4 m_clk
        // apart (37 f) and the response table gives >=330k-f completion
        // periods, so three interleaved sources cannot all be card traffic.
        // This test pins the beyond-envelope contract: the third event is
        // REPORTED (overflow, full), never silently absorbed or torn - the
        // honest answer to the review's "keep 2 slots only if the bound
        // supports it" (it does: legal max = 2, held+skid = 2).
        $display("-- S5e: 3 interleaved arrivals -> reported, never silent");
        // clear the sticky overflow from S5a's oversubscribed load via a
        // machine-domain flush (item-4 coordinated epoch): S5e must observe
        // a RISING edge of overflow for the third arrival, not a residual 1.
        @(negedge m_clk); mach_res = 0; repeat (10) @(negedge m_clk); mach_res = 1;
        repeat (30) @(negedge m_clk);
        ch_collect = 1; reset_lists();
        @(negedge f_clk); ch_set_a = 7'h02;      // event 1 @ ~0
        @(negedge f_clk); ch_set_a = 7'h00; ch_set_b = 7'h04;  // event 2 @ ~1f
        repeat (10) @(negedge f_clk);            // ~9f later
        @(negedge f_clk); ch_set_a = 7'h08;      // event 3 @ ~10f
        @(negedge f_clk); ch_set_a = 7'h00; ch_set_b = 7'h00;
        s5g = 0;
        while (ch_n < 3 && s5g < 400) begin @(negedge m_clk); s5g++; end
        repeat (40) @(negedge m_clk);
        check(ovf_ch == ovf_ch_base + 1,
              "S5e: third interleaved arrival REPORTED as overflow exactly once");
        check(ch_n == 2, "S5e: first two records cross intact, third refused not torn");
        if (ch_n >= 2) begin
            $display("   S5e: sock=%0b/%0b set=%03b/%03b (ovf delta from base %0d)",
                     ch_ev_sock[0], ch_ev_sock[1], ch_ev_set[0], ch_ev_set[1],
                     ovf_ch - ovf_ch_base);
            checks++;
            if (ch_ev_set[0] !== 7'h02 || ch_ev_sock[0] !== 2'b01 ||
                ch_ev_set[1] !== 7'h04 || ch_ev_sock[1] !== 2'b10)
                fail("S5e: reported overflow coincided with torn/reordered records");
            else $display("   ok  : S5e loss is bounded, visible, and ordered (2-slot verdict)");
        end
        ch_collect = 0;

        // ---------------- S5d2: dual-select arms BOTH engines together ----
        // One Apple write, mask 2'b11: both wrappers pulse on the SAME
        // engine-delivery cycle -> the channel must publish ONE coalesced
        // record for BOTH sockets (review item 5 enumeration case, through
        // the real engines this time, not a port drive).
        $display("-- S5d2: dual-select simultaneous completion -> one record");
        m_write_only(1, 3, 8'h80);              // clears d7 on both sockets
        m_write_only(2, 3, 8'h80);
        repeat (20) @(negedge m_clk);
        ifr_n = 0;                              // drop any repeat-pulse events
        m_write_only(3, 0, 8'h85);              // both sockets: DUR=2 (D2)
        m_write_only(3, 2, 8'hF0);              // both: shortest legal slots
        ovf_card_base = ovf_card; ifr_collect = 1;
        m_write_only(3, 3, 8'h0F);              // both power on together
        tk = 0;
        while (d7_a_w !== 1'b1 && tk < 250000) begin @(negedge m_clk); tk++; end
        check(d7_a_w === 1'b1 && d7_b_w === 1'b1, "S5d2: both sockets completed");
        s5g = 0;
        while (ifr_n < 1 && s5g < 300) begin @(negedge m_clk); s5g++; end
        repeat (200) @(negedge m_clk);
        $display("   S5d2: records=%0d (expect 1) ovf delta=%0d sock0=%0b set0=%03b",
                 ifr_n, ovf_card - ovf_card_base, ifr_ev_sock[0], ifr_ev_set[0]);
        check(ifr_n >= 1 && ovf_card == ovf_card_base,
              "S5d2: simultaneous completions crossed losslessly");
        if (ifr_n >= 1)
            check(ifr_ev_sock[0] === 2'b11 && ifr_ev_set[0] === 7'h02,
                  "S5d2: both sockets coalesced into ONE {B,A}=11 CA1 record");
        ifr_collect = 0;
        check(coh_chg_low == 0, "C-end: still no orphan change pulses");
        checks++;
        if (fhist_n > 1 && fhist_lost == 0) begin
            $display("   C-end: %0d snapshots published, %0d distinct machine values",
                     fhist_n, mhist_n);
        end else begin
            fail("C-end: snapshot history did not grow as expected");
        end

        // ================================================================
        $display("=== M2 SUMMARY: checks=%0d errors=%0d ===", checks, errors);
        if (errors == 0 && checks >= 20) $display("CARD_M2_PASS");
        else                             $display("CARD_M2_FAIL errors=%0d checks=%0d",
                                                  errors, checks);
        $finish;
    end

    // watchdog
    initial begin
        repeat (3000000) @(negedge m_clk);
        $display("CARD_M2_FAIL watchdog timeout (errors=%0d checks=%0d)", errors, checks);
        $finish;
    end
endmodule
