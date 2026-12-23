// =============================================================================
// versus_score_tap.v - Versus Phase 2a: per-game score config channel +
// passive RAM-write score tap.
//
// Expert review review_OWNO66L2ZEA7Z6PF2MB5LVTYBP (APPROVED 2026-12-22)
// decisions P2-1a/P2-1b/P2-2/P2-3/P2-5/P2-7; plan
// docs/PLAN_VERSUS_DUAL_PLAY_2026-12-20.md §5/§7.1.
//
// Two modules. Both are UNCONDITIONAL here; the instantiations in
// versus_core_top are gated by `ifdef VERSUS_SCORE (the vs_sector_arbiter.v
// pattern: registered source + gated instantiation - shipping builds with the
// define off compile the modules but fit nothing from them).
//
//   versus_score_cfg - 74a -> machine-domain config channel:
//     * Latches Game Profile @0x01F0002C (interact id 23, list, persist) and
//       Match Reset @0x01F00030 (interact id 24, action) on posedge clk_74a
//       with NO reset interaction - same reasoning as the kb_mode/j2k/
//       pad_mode block in versus_core_top: the host writes persisted values
//       at boot BEFORE Reset Exit (while reset_n is low), and a reset-loaded
//       cfg register would lose them (the 2026-12-19 field-report lesson).
//     * Game Profile toggle is value-change qualified: a per-frame
//       read-modify-write rewrite of an unchanged value does NOT flip the
//       toggle (idempotent), while any real change does.
//     * Match Reset momentary safety (P2-1b): pulse iff data[0] && !mr_last,
//       then mr_last <= data[0] on every write. Safe under BOTH host models
//       (press-only and per-frame RMW): identical rewrites produce no extra
//       edge; the host writing 0 back between presses re-arms. The bench
//       confirmation of APF's actual action-write behavior is a 2a hardware
//       item - the RTL is safe either way.
//     * CDC (P2-2 toggle-strobe): cfg changes flip 1-bit toggles; each toggle
//       crosses through synch_3 WIDTH(1) and the profile INDEX through
//       synch_3 WIDTH(4). The machine domain samples the index into
//       profile_m on ANY transition of the synchronized cfg toggle.
//       synch_3 is PER-BIT (common.v:70-72), so multi-bit fields can
//       transiently present bit-mixtures - sampling only on the toggle edge
//       guarantees the index has been stable >=1 full machine clock (toggle
//       and index travel the same synch_3 path and change on the same 74a
//       edge; the rise/fall decode sees the new o[0] only after stage_2/stage_3
//       have carried the new index through).
//     * Power-up determinism (Quartus lesson, versus_core_top §9): registers
//       power up 0 => profile 0 => tap disabled. profile_m deliberately has
//       NO reset load so a boot-time persisted sample survives Reset Exit;
//       the simulator zero-initializes and Quartus powers up at 0, so "Off"
//       is the deterministic default in sim and on hardware.
//     * LUT (bring-up, P2-6): profile 0 = Off; 1..4 = synthetic fixtures at
//       the 4-aligned window base $0300, main RAM (aux=0), formats LE/BE/
//       packed-BCD/ASCII. Real titles enter only with EMPIRICALLY VERIFIED
//       addresses (F6: aux at $2000-3FFF depends on STORE80/HIRES_MODE/
//       RAMWRT - a wrong-bank guess fails silently). gameover_val is a
//       Phase-3 field and is deliberately not decoded yet.
//
//   versus_score_tap - per-machine passive capture + decode (machine domain,
//   clk_core_14318; the whole tap/decode/display chain is machine-domain, so
//   Phase 2 needs NO CDC beyond the config channel - F4):
//     * Observation point: the machine's ram_we (apple2.v:278/:280) - also
//       carries language-card / RAM-card writes; address+aux qualification
//       makes false positives unlikely, and an LC write to the score address
//       IS captured (it is a write to that logical address - expert-accepted).
//     * DEVIATION from the brief's §5.1 edge expression (we && !we_d), made
//       after verifying the phase structure: PHI0/PHASE_ZERO is a timing-
//       generator state window (timing_generator.v:94-114), so one write's
//       we can span several clk_core cycles, and two back-to-back stores can
//       hold we high across consecutive cycles - an edge-only qualification
//       would MISS the second write of a 4-byte consecutive score burst.
//       Capture and decode-kick are therefore LEVEL-qualified (di is stable
//       across a write window, so repeat captures are idempotent, and
//       adjacent-cycle writes with different addr/di are each captured on
//       their own cycle). tap_count keeps the edge semantics as a debug aid
//       (it counts we-rising events, so adjacent-cycle writes are captured
//       but not individually counted).
//     * Window: cfg_addr must be 4-byte aligned (LUT contract); the window
//       is cfg_addr..cfg_addr+3, offset = addr[1:0]; qualification compares
//       addr[15:2] (one 14-bit comparator, no subtractor).
//     * Decode (P2-3 decode-at-capture): kicked one machine clock after each
//       qualifying tap cycle (cap registers are NBA-updated by then) and
//       RESTARTED on every further tap - the final decode after the last
//       byte wins; a multi-byte score may show a transient mixed value for
//       <=1 frame (P2-3 accepted). LE/BE binary->BCD uses a small sequential
//       double-dabble engine (32 iterations ~ 2.3 us), NOT a combinational
//       divider. Formats: 0=unsigned LE, 1=unsigned BE, 2=packed BCD (direct
//       nibble gather), 3=ASCII digits ([3:0] of each byte, '0'-'9' assumed).
//     * score_digits layout: digit k = score_digits[4k+3:4k], k=0 = least
//       significant. LE/BE: k counts from the double-dabble result. Packed
//       BCD: digit0=cap0[3:0], digit1=cap0[7:4], digit2=cap1[3:0], ...
//       (cap0 = first byte written). ASCII: digit k = cap_k[3:0], upper
//       nibbles 0. score_val is the binary value for formats 0/1 only (0 for
//       2/3). Display glyph ordering is a Phase-2b concern.
//     * Cleared by machine reset (async, active high - machine_reset_a/b);
//       the match_reset pulse and new_load (disk swap level) are machine-
//       domain signals and clear SYNCHRONOUSLY (Quartus 10200: non-edge
//       operands cannot join the async condition of the clk-or-reset block).
// ==================================================================

module versus_score_cfg (
    input  wire        clk_74a,
    input  wire        clk_machine,
    // bridge config writes (74a domain; versus_core_top top-level ports)
    input  wire        bridge_wr,
    input  wire [31:0] bridge_addr,
    input  wire [31:0] bridge_wr_data,
    // machine-domain config (consumed by the versus_score_tap instances)
    output wire        cfg_en_m,
    output wire [15:0] cfg_addr_m,
    output wire        cfg_aux_m,
    output wire [1:0]  format_m,
    output wire        match_reset_m
);

    // ------------------------------------------------------------------
    // 74a-domain config capture. NO reset (see header: persisted host
    // writes land before Reset Exit). All power up 0 = Off / no pulse.
    // ------------------------------------------------------------------
    reg  [3:0] score_profile;   // latched Game Profile value
    reg        cfg_toggle;      // flips on profile VALUE change
    reg        mr_last;         // last Match Reset data[0] seen (P2-1b)
    reg        mr_toggle;       // flips on Match Reset 0->1 edge
    always @(posedge clk_74a) begin
        if (bridge_wr && bridge_addr == 32'h01F0002C) begin
            if (bridge_wr_data[3:0] != score_profile) begin
                score_profile <= bridge_wr_data[3:0];
                cfg_toggle    <= ~cfg_toggle;
            end
        end
        if (bridge_wr && bridge_addr == 32'h01F00030) begin
            if (bridge_wr_data[0] && !mr_last)
                mr_toggle <= ~mr_toggle;
            mr_last <= bridge_wr_data[0];
        end
    end

    // ------------------------------------------------------------------
    // CDC: toggle + index through synch_3 (per-bit chains; the machine
    // domain samples ONLY on the toggle transition - P2-2).
    // ------------------------------------------------------------------
    wire [3:0] prof_idx_m;
    wire       cfg_tog_m, cfg_tog_rise, cfg_tog_fall;
    wire       mr_tog_m,  mr_tog_rise,  mr_tog_fall;
    synch_3 #(.WIDTH(4)) s_prof_idx (
        .i(score_profile), .o(prof_idx_m), .clk(clk_machine),
        .rise(), .fall()   // tied 0 inside synch_3 for WIDTH>1
    );
    synch_3 #(.WIDTH(1)) s_cfg_tog (
        .i(cfg_toggle), .o(cfg_tog_m), .clk(clk_machine),
        .rise(cfg_tog_rise), .fall(cfg_tog_fall)
    );
    synch_3 #(.WIDTH(1)) s_mr_tog (
        .i(mr_toggle), .o(mr_tog_m), .clk(clk_machine),
        .rise(mr_tog_rise), .fall(mr_tog_fall)
    );
    wire cfg_edge_m = cfg_tog_rise | cfg_tog_fall;
    wire mr_edge_m  = mr_tog_rise  | mr_tog_fall;

    // Sampled profile index. NO reset load: power-up 0 = Off, and the
    // boot-time persisted sample must survive Reset Exit (header).
    reg [3:0] profile_m;
    always @(posedge clk_machine) begin
        if (cfg_edge_m)
            profile_m <= prof_idx_m;
    end

    // Match Reset: registered so the pulse is a clean single machine clock
    // for the tap clear inputs.
    reg match_reset_r;
    always @(posedge clk_machine) begin
        match_reset_r <= mr_edge_m;
    end
    assign match_reset_m = match_reset_r;

    // ------------------------------------------------------------------
    // Bring-up LUT (P2-6): 0 = Off; 1..4 = synthetic fixtures at $0300
    // (4-aligned, main RAM). Defaults on every path - no latch.
    // ------------------------------------------------------------------
    reg        cfg_en;
    reg [15:0] cfg_addr;
    reg        cfg_aux;
    reg [1:0]  format;
    always @(*) begin
        cfg_en   = 1'b0;
        cfg_addr = 16'h0000;
        cfg_aux  = 1'b0;
        format   = 2'd0;
        case (profile_m)
            4'd1: begin cfg_en = 1'b1; cfg_addr = 16'h0300; format = 2'd0; end
            4'd2: begin cfg_en = 1'b1; cfg_addr = 16'h0300; format = 2'd1; end
            4'd3: begin cfg_en = 1'b1; cfg_addr = 16'h0300; format = 2'd2; end
            4'd4: begin cfg_en = 1'b1; cfg_addr = 16'h0300; format = 2'd3; end
            default: ; // 0 and 5..15: Off (defaults above)
        endcase
    end
    assign cfg_en_m   = cfg_en;
    assign cfg_addr_m = cfg_addr;
    assign cfg_aux_m  = cfg_aux;
    assign format_m   = format;

endmodule


module versus_score_tap (
    input  wire        clk,           // clk_core_14318 (machine domain)
    input  wire        reset,         // async, active high (machine_reset_x)
    // machine RAM write observation point (apple2.v :278/:280 semantics)
    input  wire        we,
    input  wire [15:0] addr,
    input  wire [7:0]  di,
    input  wire        aux,
    // config (machine domain, from versus_score_cfg)
    input  wire        cfg_en,
    input  wire [15:0] cfg_addr,      // 4-aligned window base (LUT contract)
    input  wire        cfg_aux,
    input  wire [1:0]  format,
    // clears
    input  wire        match_reset,   // single-machine-clock pulse
    input  wire        new_load,      // disk swap (level)
    // outputs (Phase-2b display / TB consume; open in 2a)
    output wire [31:0] score_digits,  // 8 BCD nibbles, layout in header
    output wire [31:0] score_val,     // binary value (format 0/1 only)
    output wire        score_update,  // single-clock strobe: digits/val valid
    output wire [15:0] tap_count      // we-rising events since last clear
);

    // ------------------------------------------------------------------
    // Tap qualification (level, duty-robust - see header DEVIATION note).
    // ------------------------------------------------------------------
    reg  we_d;
    always @(posedge clk or posedge reset) begin
        if (reset) we_d <= 1'b0;
        else       we_d <= we;
    end
    wire qual_addr = (addr[15:2] == cfg_addr[15:2]);
    wire qual_aux  = (aux == cfg_aux);
    wire tap_level = we && cfg_en && qual_addr && qual_aux;
    wire tap_edge  = we && !we_d && cfg_en && qual_addr && qual_aux;
    wire [1:0] win_off = addr[1:0];

    // ------------------------------------------------------------------
    // Capture window: cap[0..3] + per-offset mask + edge-based debug count
    // + decode kick (one clock after the tap cycle, so the decode reads the
    // NBA-updated cap registers). Single driver block.
    // ------------------------------------------------------------------
    reg  [7:0] cap0, cap1, cap2, cap3;
    reg  [15:0] tap_cnt;
    reg         kick_d;
    // Quartus Error 10200: in an @(posedge clk or posedge reset) block the
    // outer if may only test signals that appear in the event control.
    // match_reset (registered machine-domain pulse) and new_load
    // (stor_new_load_m level) are SAME-domain, so they are SYNCHRONOUS
    // clears - identical to the sim semantics (they were never in the
    // sensitivity list) and free of the 10240 latch inference the OR'd
    // form triggered.
    always @(posedge clk or posedge reset) begin
        if (reset) begin
            cap0     <= 8'd0;
            cap1     <= 8'd0;
            cap2     <= 8'd0;
            cap3     <= 8'd0;
            tap_cnt  <= 16'd0;
            kick_d   <= 1'b0;
        end else if (match_reset || new_load) begin
            cap0     <= 8'd0;
            cap1     <= 8'd0;
            cap2     <= 8'd0;
            cap3     <= 8'd0;
            tap_cnt  <= 16'd0;
            kick_d   <= 1'b0;
        end else begin
            kick_d <= tap_level;
            if (tap_level) begin
                if (tap_edge)
                    tap_cnt <= tap_cnt + 16'd1;
                case (win_off)
                    2'd0: cap0 <= di;
                    2'd1: cap1 <= di;
                    2'd2: cap2 <= di;
                    2'd3: cap3 <= di;
                endcase
            end
        end
    end

    // ------------------------------------------------------------------
    // Decode. Binary formats (0/1): sequential double-dabble, 32 iterations
    // (dd_cnt 0..31), ~2.3 us at 14.318 MHz - restarted on every kick so the
    // final decode after the last byte wins (P2-3 accepted transient).
    // BCD/ASCII formats (2/3): direct nibble gather on the kick, no engine.
    // Single driver block.
    // ------------------------------------------------------------------
    wire [31:0] dd_bin = (format == 2'd0) ? {cap3, cap2, cap1, cap0}   // LE
                        :                    {cap0, cap1, cap2, cap3}; // BE
    reg  [63:0] dd_sr;   // declared before the iteration wires below read it
    // one double-dabble iteration: add 3 to each BCD nibble >= 5, then
    // shift the whole {bcd, bin} register left by one. 5-bit intermediates
    // keep the width math explicit (nibbles are <= 9 by the algorithm
    // invariant; 9+3 = 12 fits, and the shift carries the decimal overflow).
    wire [3:0] n0 = dd_sr[35:32], n1 = dd_sr[39:36], n2 = dd_sr[43:40], n3 = dd_sr[47:44];
    wire [3:0] n4 = dd_sr[51:48], n5 = dd_sr[55:52], n6 = dd_sr[59:56], n7 = dd_sr[63:60];
    wire [4:0] a0 = {1'b0, n0} + (n0 >= 4'd5 ? 5'd3 : 5'd0);
    wire [4:0] a1 = {1'b0, n1} + (n1 >= 4'd5 ? 5'd3 : 5'd0);
    wire [4:0] a2 = {1'b0, n2} + (n2 >= 4'd5 ? 5'd3 : 5'd0);
    wire [4:0] a3 = {1'b0, n3} + (n3 >= 4'd5 ? 5'd3 : 5'd0);
    wire [4:0] a4 = {1'b0, n4} + (n4 >= 4'd5 ? 5'd3 : 5'd0);
    wire [4:0] a5 = {1'b0, n5} + (n5 >= 4'd5 ? 5'd3 : 5'd0);
    wire [4:0] a6 = {1'b0, n6} + (n6 >= 4'd5 ? 5'd3 : 5'd0);
    wire [4:0] a7 = {1'b0, n7} + (n7 >= 4'd5 ? 5'd3 : 5'd0);
    wire [31:0] dd_adj = {a7[3:0], a6[3:0], a5[3:0], a4[3:0],
                          a3[3:0], a2[3:0], a1[3:0], a0[3:0]};
    wire [63:0] dd_next = {dd_adj, dd_sr[31:0]} << 1;

    // BCD/ASCII gather (formats 2/3) - layout in the header.
    wire [31:0] bcd_gather = (format == 2'd2)
        ? {cap3[7:4], cap3[3:0], cap2[7:4], cap2[3:0],
           cap1[7:4], cap1[3:0], cap0[7:4], cap0[3:0]}
        : {16'd0, cap3[3:0], cap2[3:0], cap1[3:0], cap0[3:0]};

    reg         dd_run;
    reg  [5:0]  dd_cnt;
    reg  [31:0] score_digits_r;
    reg  [31:0] score_val_r;
    reg         score_update_r;
    always @(posedge clk or posedge reset) begin
        if (reset) begin
            dd_run         <= 1'b0;
            dd_cnt         <= 6'd0;
            dd_sr          <= 64'd0;
            score_digits_r <= 32'd0;
            score_val_r    <= 32'd0;
            score_update_r <= 1'b0;
        end else if (match_reset || new_load) begin
            // synchronous clear - see the capture-block comment (10200)
            dd_run         <= 1'b0;
            dd_cnt         <= 6'd0;
            dd_sr          <= 64'd0;
            score_digits_r <= 32'd0;
            score_val_r    <= 32'd0;
            score_update_r <= 1'b0;
        end else begin
            score_update_r <= 1'b0;
            if (kick_d) begin
                if (format == 2'd0 || format == 2'd1) begin
                    dd_sr       <= {32'd0, dd_bin};
                    dd_cnt      <= 6'd0;
                    dd_run      <= 1'b1;
                    score_val_r <= dd_bin;
                end else begin
                    dd_run         <= 1'b0;
                    score_digits_r <= bcd_gather;
                    score_val_r    <= 32'd0;
                    score_update_r <= 1'b1;
                end
            end else if (dd_run) begin
                dd_sr <= dd_next;
                if (dd_cnt == 6'd31) begin
                    dd_run         <= 1'b0;
                    score_digits_r <= dd_next[63:32];
                    score_update_r <= 1'b1;
                end
                dd_cnt <= dd_cnt + 6'd1;
            end
        end
    end

    assign score_digits = score_digits_r;
    assign score_val    = score_val_r;
    assign score_update = score_update_r;
    assign tap_count    = tap_cnt;

endmodule