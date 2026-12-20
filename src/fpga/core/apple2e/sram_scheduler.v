//
// sram_scheduler.v - VERSUS Stage 4B EXPERIMENTAL shared-SRAM transaction
// scheduler (docs/PLAN_VERSUS_STAGE4B_2026-12-14.md). Standalone module for
// the differential TB; the hardware-proven single-machine sram_backend.v is
// the reference contract and stays UNCHANGED.
//
// Design (expert review 2026-12-14), all facts measured in Stage 4A/4A.1:
//  * Request adapters: each machine's timing state is observable on ss word5
//    (Q3=18 RAS_N=19 CAS_N=20 AX=21 PHI0=22 VID7M=17 CLK_7M=16 COLOR_REF=23
//    H=[6:0]). The timing_generator HAL equations are replicated as a purely
//    combinational 1-cycle lookahead (cascaded 3 deep for the write guard):
//      cons during cycle n  =>  chip must serve addr(n-1) during cycle n-1
//      =>  do captures at edge n through the bank's per-lane mux.
//  * One latched physical transaction owner + FULL 17-bit physical address
//    {player, addr[15:0]}. WE pulses latch at pulse start (addr/data/bank
//    stable across every pulse - 4A.1 stab=0) into per-player FIFOs: ONE
//    physical write per logical sustained WE pulse.
//  * Commit window mirrors the proven sram_backend shape: OE# high over the
//    window, WE# low exactly one cycle (69.84ns >= tWP 45ns), dq drive +
//    address hold through the tail. Commits are placed only when NEITHER
//    machine has a predicted consume in the 3 guarded cycles.
//  * Independent registered read results (a_do/b_do update only when that
//    machine was served). Write-first: machine-we cycles bypass di on the
//    written lane; pending (uncommitted) writes forward di on reads of the
//    same address+lane - replicating apple2e_ram_bank per-lane semantics.
//  * Deterministic scheduling: reads priority (fixed A>B tie-break, conflict
//    counter must stay 0 at delta>=3); writes commit round-robin in safe
//    windows. No CPU wait states are ever requested or inserted.
//
// Toolchain notes (5.050): no expression part-selects; sized literals.
`timescale 1ns/1ps
module sram_scheduler #(
    parameter integer FIFO_DEPTH = 8
) (
    input  wire        clk,
    input  wire        ce_a,
    input  wire        ce_b,
    // machine A: RAM interface + ss-word5 observation
    input  wire        a_we,
    input  wire [17:0] a_addr,
    input  wire [7:0]  a_di,
    input  wire        a_aux,
    input  wire [63:0] a_ss5,
    output reg  [15:0] a_do,
    // machine B
    input  wire        b_we,
    input  wire [17:0] b_addr,
    input  wire [7:0]  b_di,
    input  wire        b_aux,
    input  wire [63:0] b_ss5,
    output reg  [15:0] b_do,
    // TB stress knob: minimum pending-write age (cycles) before a commit may
    // start. 0 = production behavior; >0 widens the write-first forwarding
    // window so same-address pending reads are exercised deterministically.
    input  wire [7:0]  stress_delay,
    // shared chip pins (AS6C2016-55BIN, 256 KiB x16)
    output wire [16:0] sram_a,
    input  wire [15:0] dq_in,     // read data from chip (via ownership wrapper)
    output wire [15:0] dq_out,    // write data to chip (valid when dq_oe)
    output wire        dq_oe,     // chip DQ drive enable (= win_d|win_d2)
    output wire        sram_oe_n,
    output wire        sram_we_n,
    output wire        sram_ub_n,
    output wire        sram_lb_n,
    // instrumentation / debug
    output wire        pred_cons_a,
    output wire        pred_cons_b,
    output wire        rd_grant_a,
    output wire        rd_grant_b,
    output wire        dq_drive_o,
    output wire        win_valid_o,
    output wire        win_owner_o,
    output wire [31:0] dbg_logical_a,
    output wire [31:0] dbg_logical_b,
    output wire [31:0] dbg_phys_a,
    output wire [31:0] dbg_phys_b,
    output wire [31:0] dbg_overflow,
    output wire [31:0] dbg_conflict,
    output wire [31:0] dbg_cwait_max,
    output wire [31:0] dbg_fw,
    output wire [31:0] dbg_pend_a,
    output wire [31:0] dbg_pend_b,
    output wire [15:0] dbg_commit_addr
);

    // ==================================================================
    // Predictor: timing_generator HAL state replicated from ss word5.
    // state vector st[13:0] = {H[6:0], Q3, RAS_N, CAS_N, AX, PHI0,
    //                          CLK_7M, COLOR_REF}
    //   st[13:7]=H  st[6]=Q3 st[5]=RAS_N st[4]=CAS_N st[3]=AX
    //   st[2]=PHI0  st[1]=CLK_7M  st[0]=COLOR_REF
    // ce gating mirrors the machine FSM (holds when machine_ce=0).
    // ==================================================================
    function [13:0] pred_state(input [13:0] st, input ce);
        reg [6:0] H, hn;
        reg q3, ras, casn, ax, phi0, c7, cref, rasri, c7n, crefn;
        begin
            H=st[13:7]; q3=st[6]; ras=st[5]; casn=st[4]; ax=st[3];
            phi0=st[2]; c7=st[1]; cref=st[0];
            rasri = ras & ~phi0 & ~q3;                       // RASRISE1
            hn    = (ce & rasri) ? (H[6] ? (H + 7'd1) : 7'd64) : H;
            c7n   = ce ? ~c7 : c7;
            crefn = ce ? (c7 ^ cref) : cref;
            pred_state[6]   = ce ? ~((~ax & ~phi0 & ~c7) | (~ax & phi0 & c7)
                                     | (~q3 & ~ras)) : q3;                       // Q3
            pred_state[5]   = ce ? ~(q3 | (~ras & ~ax) | (~ras & cref & H[0] & phi0)
                                     | (~ras & ~c7 & H[0] & phi0)) : ras;       // RAS_N
            pred_state[4]   = ce ? ~((~ax) | (~ax & ~phi0) | (~casn & ~ras)) : casn; // CAS_N
            pred_state[3]   = ce ? ~((~ras & q3) | (~ax & q3)) : ax;            // AX
            pred_state[2]   = ce ? ~((phi0 & ras & ~q3) | (~phi0 & ~ras)
                                     | (~phi0 & q3)) : phi0;                    // PHI0
            pred_state[1]   = c7n;
            pred_state[0]   = crefn;
            pred_state[13:7]= hn;
        end
    endfunction

    // ss word5 decode: H=w[6:0] Q3=w[18] RAS_N=w[19] CAS_N=w[20] AX=w[21]
    //                  PHI0=w[22] CLK_7M=w[16] COLOR_REF=w[23]
    function [13:0] dec5(input [63:0] w);
        dec5 = {w[6:0], w[18], w[19], w[20], w[21], w[22], w[16], w[23]};
    endfunction

    wire [13:0] sta1 = pred_state(dec5(a_ss5), ce_a);
    wire [13:0] stb1 = pred_state(dec5(b_ss5), ce_b);
    wire [13:0] sta2 = pred_state(sta1, ce_a);
    wire [13:0] stb2 = pred_state(stb1, ce_b);
    wire [13:0] sta3 = pred_state(sta2, ce_a);
    wire [13:0] stb3 = pred_state(stb2, ce_b);

    // cons = machine_ce & AX & ~CAS_N & RAS_N & ~Q3  (apple2.v:308)
    wire consa1 = ce_a & sta1[3] & ~sta1[4] &  sta1[5] & ~sta1[6];
    wire consb1 = ce_b & stb1[3] & ~stb1[4] &  stb1[5] & ~stb1[6];
    wire consa2 = ce_a & sta2[3] & ~sta2[4] &  sta2[5] & ~sta2[6];
    wire consb2 = ce_b & stb2[3] & ~stb2[4] &  stb2[5] & ~stb2[6];
    wire consa3 = ce_a & sta3[3] & ~sta3[4] &  sta3[5] & ~sta3[6];
    wire consb3 = ce_b & stb3[3] & ~stb3[4] &  stb3[5] & ~stb3[6];

    assign pred_cons_a = consa1;
    assign pred_cons_b = consb1;

    // Safe window: commit starting now occupies OE#-high cycles n, n+1, n+2
    // (window shape below); reads served during those cycles feed cons in
    // n+1..n+3, so all three must be consume-free for BOTH machines.
    wire safe3 = ~consa1 & ~consb1 & ~consa2 & ~consb2 & ~consa3 & ~consb3;

    // ==================================================================
    // Read grants: deterministic, reads priority, fixed A>B tie-break.
    // ==================================================================
    wire conflict  = consa1 & consb1;
    assign rd_grant_a = consa1;
    assign rd_grant_b = consb1 & ~consa1;

    // ==================================================================
    // Per-player write FIFOs. Latch at pulse start (we rising). The golden
    // bank writes on EVERY we cycle; pulses are stable (4A.1), so one
    // latched transaction per pulse is equivalent. No ce gate on push
    // (bank parity: the bank has no ce gate either).
    // ==================================================================
    localparam [3:0] DEPTH_N  = FIFO_DEPTH[3:0];
    localparam [3:0] DEPTH_M1 = FIFO_DEPTH[3:0] - 4'd1;
    // FIFO arrays are sized 2*FIFO_DEPTH so the 4-bit pointers/idx index
    // natively (no width-truncation warnings); logical depth = FIFO_DEPTH,
    // pointers wrap at DEPTH_M1.
    reg [15:0] qa_addr [0:FIFO_DEPTH*2-1];
    reg [7:0]  qa_dat  [0:FIFO_DEPTH*2-1];
    reg        qa_bk   [0:FIFO_DEPTH*2-1];
    reg [15:0] qb_addr [0:FIFO_DEPTH*2-1];
    reg [7:0]  qb_dat  [0:FIFO_DEPTH*2-1];
    reg        qb_bk   [0:FIFO_DEPTH*2-1];
    reg [3:0]  qa_w=0, qa_r=0, qa_n=0;
    reg [3:0]  qb_w=0, qb_r=0, qb_n=0;
    reg        a_we_d=0, b_we_d=0;
    reg [31:0] logical_a=0, logical_b=0, phys_a=0, phys_b=0;
    reg [31:0] overflow=0, conflict_c=0, cwait_max=0, cwait_cnt=0;
    reg        pref_b=0;                 // round-robin: prefer B next?
    reg [15:0] commit_addr=0;
    reg [7:0]  commit_dat=0;
    reg        commit_bk=0, commit_owner=0;
    reg        win_d=0, win_d2=0;
    reg [16:0] last_rd_phys=0;

    wire a_push = a_we & ~a_we_d;
    wire b_push = b_we & ~b_we_d;
    wire head_a = (qa_n != 0);
    wire head_b = (qb_n != 0);
    wire sel_b  = head_b & (pref_b | ~head_a);
    wire sel_a  = head_a & ~sel_b;
    wire commit_dec = (head_a | head_b) & safe3 & ~win_d & ~win_d2
                      & ((stress_delay == 8'd0) |
                         (cwait_cnt >= {24'd0, stress_delay}));
    // P3 (D2 full-FIFO boundary): a push is admissible when the queue has
    // room OR a simultaneous SAME-PLAYER commit frees a slot on this edge.
    // The freeing pop must be the pushing player's own head (sel_a for A,
    // sel_b for B); the other player's commit never authorizes this queue.
    wire a_room = (qa_n != DEPTH_N) || (commit_dec && sel_a);
    wire b_room = (qb_n != DEPTH_N) || (commit_dec && sel_b);
    wire a_rej  = a_push & ~a_room;   // true full-without-pop: explicit fault
    wire b_rej  = b_push & ~b_room;

    always @(posedge clk) begin
        a_we_d <= a_we;
        b_we_d <= b_we;
        if (conflict) conflict_c <= conflict_c + 32'd1;
        // ---- pushes: data + write pointers (count handled net below) ----
        // P3 (D2): accept at full when a same-player commit frees a slot this
        // edge (a_room/b_room). The outgoing head is preserved because the
        // commit samples qa_addr[qa_r] pre-edge while the push NBA-writes the
        // freed slot (qa_w == qa_r at full); circular pointers stay consistent.
        if (a_push && a_room) begin
            qa_addr[qa_w] <= a_addr[15:0];
            qa_dat[qa_w]  <= a_di;
            qa_bk[qa_w]   <= a_aux;
            qa_w <= (qa_w == DEPTH_M1) ? 4'd0 : qa_w + 4'd1;
        end
        if (a_push) logical_a <= logical_a + 32'd1;
        if (b_push && b_room) begin
            qb_addr[qb_w] <= b_addr[15:0];
            qb_dat[qb_w]  <= b_di;
            qb_bk[qb_w]   <= b_aux;
            qb_w <= (qb_w == DEPTH_M1) ? 4'd0 : qb_w + 4'd1;
        end
        if (b_push) logical_b <= logical_b + 32'd1;
        // P3 (D2): ONE net overflow assignment. Two independent NBAs on the
        // same reg undercounted a simultaneous A+B overflow (both read the
        // pre-edge value -> net +1, not +2). a_rej/b_rej count TRUE full-
        // without-pop faults only (a push+pop at full is now admitted).
        overflow <= overflow + (a_rej ? 32'd1 : 32'd0)
                           + (b_rej ? 32'd1 : 32'd0);
        // ---- commit pop (window start edge) ----
        if (commit_dec) begin
            if (sel_b) begin
                commit_addr  <= qb_addr[qb_r];
                commit_dat   <= qb_dat[qb_r];
                commit_bk    <= qb_bk[qb_r];
                commit_owner <= 1'b1;
                qb_r <= (qb_r == DEPTH_M1) ? 4'd0 : qb_r + 4'd1;
                phys_b <= phys_b + 32'd1;
                pref_b <= 1'b0;
            end else begin
                commit_addr  <= qa_addr[qa_r];
                commit_dat   <= qa_dat[qa_r];
                commit_bk    <= qa_bk[qa_r];
                commit_owner <= 1'b0;
                qa_r <= (qa_r == DEPTH_M1) ? 4'd0 : qa_r + 4'd1;
                phys_a <= phys_a + 32'd1;
                pref_b <= 1'b1;
            end
            cwait_max <= (cwait_cnt > cwait_max) ? cwait_cnt : cwait_max;
            cwait_cnt <= 32'd0;
        end else if (head_a | head_b) begin
            cwait_cnt <= cwait_cnt + 32'd1;
        end
        // ---- NET counts: a push and a pop can land on the same edge; one
        //      assignment per counter keeps them consistent (the first cut
        //      had +1 and -1 NBA races on the same reg).
        qa_n <= qa_n + ((a_push && a_room) ? 4'd1 : 4'd0)
                     - ((commit_dec && sel_a) ? 4'd1 : 4'd0);
        qb_n <= qb_n + ((b_push && b_room) ? 4'd1 : 4'd0)
                     - ((commit_dec && sel_b) ? 4'd1 : 4'd0);
        // ---- window pipeline (sram_backend shape: W0=dec, W1=we low, W2=tail)
        win_d  <= commit_dec;
        win_d2 <= win_d;
    end

    // ==================================================================
    // Write-first forwarding: scan the player's pending FIFO for entries
    // matching the served read address; LAST match (newest) per lane wins.
    // ==================================================================
    reg        fw_main_a, fw_aux_a;
    reg [7:0]  fw_dat_main_a, fw_dat_aux_a;
    reg        fw_main_b, fw_aux_b;
    reg [7:0]  fw_dat_main_b, fw_dat_aux_b;
    integer k;
    reg [3:0] idx;
    always @* begin
        fw_main_a=1'b0; fw_aux_a=1'b0; fw_dat_main_a=8'd0; fw_dat_aux_a=8'd0;
        fw_main_b=1'b0; fw_aux_b=1'b0; fw_dat_main_b=8'd0; fw_dat_aux_b=8'd0;
        for (k = 0; k < FIFO_DEPTH; k = k + 1) begin
            if (k < qa_n) begin
                idx = (qa_r + k[3:0] >= DEPTH_N) ?
                      (qa_r + k[3:0] - DEPTH_N) : (qa_r + k[3:0]);
                if (qa_addr[idx] == a_addr[15:0]) begin
                    if (!qa_bk[idx]) begin fw_main_a=1'b1; fw_dat_main_a=qa_dat[idx]; end
                    else              begin fw_aux_a=1'b1;  fw_dat_aux_a=qa_dat[idx];  end
                end
            end
            if (k < qb_n) begin
                idx = (qb_r + k[3:0] >= DEPTH_N) ?
                      (qb_r + k[3:0] - DEPTH_N) : (qb_r + k[3:0]);
                if (qb_addr[idx] == b_addr[15:0]) begin
                    if (!qb_bk[idx]) begin fw_main_b=1'b1; fw_dat_main_b=qb_dat[idx]; end
                    else              begin fw_aux_b=1'b1;  fw_dat_aux_b=qb_dat[idx];  end
                end
            end
        end
    end

    // ==================================================================
    // do capture: bank per-lane semantics (apple2e_ram_bank.v:128-139):
    //   written lane (machine we this cycle) -> di bypass
    //   else pending-write match on that lane -> forwarded di
    //   else chip dq (served read).
    // Capture happens only on a served read (grant), matching the bank's
    // every-cycle capture at CONSUME edges (the only sampled edges).
    // ==================================================================
    always @(posedge clk) begin
        if (rd_grant_a) begin
            if (a_we & ~a_aux)  a_do[7:0]  <= a_di;
            else if (fw_main_a) a_do[7:0]  <= fw_dat_main_a;
            else                a_do[7:0]  <= dq_in[7:0];
            if (a_we & a_aux)   a_do[15:8] <= a_di;
            else if (fw_aux_a)  a_do[15:8] <= fw_dat_aux_a;
            else                a_do[15:8] <= dq_in[15:8];
        end
        if (rd_grant_b) begin
            if (b_we & ~b_aux)  b_do[7:0]  <= b_di;
            else if (fw_main_b) b_do[7:0]  <= fw_dat_main_b;
            else                b_do[7:0]  <= dq_in[7:0];
            if (b_we & b_aux)   b_do[15:8] <= b_di;
            else if (fw_aux_b)  b_do[15:8] <= fw_dat_aux_b;
            else                b_do[15:8] <= dq_in[15:8];
        end
    end

    // ==================================================================
    // Chip pins. Window: W0=commit_dec (OE high, write addr presented,
    // tAS), W1=win_d (WE low, dq drive, addr hold), W2=win_d2 (OE high
    // tail, dq drive + addr hold thru tAH). Reads: OE low, BOTH lanes low,
    // grantee address with its player bit. Idle: OE high, lanes high.
    // ==================================================================
    wire win_now  = commit_dec | win_d | win_d2;
    wire win_tail = win_d | win_d2;
    wire        wr_owner = win_tail ? commit_owner : sel_b;
    wire [15:0] wr_addr  = win_tail ? commit_addr
                        : (sel_b ? qb_addr[qb_r] : qa_addr[qa_r]);
    wire [7:0]  wr_dat   = win_tail ? commit_dat
                        : (sel_b ? qb_dat[qb_r]  : qa_dat[qa_r]);
    wire        wr_bk    = win_tail ? commit_bk
                        : (sel_b ? qb_bk[qb_r]  : qa_bk[qa_r]);

    wire rd_active = rd_grant_a | rd_grant_b;
    wire [16:0] rd_phys = {rd_grant_b, rd_grant_b ? b_addr[15:0] : a_addr[15:0]};

    always @(posedge clk)
        if (rd_active) last_rd_phys <= rd_phys;

    assign sram_a   = win_now ? {wr_owner, wr_addr}
                   : (rd_active ? rd_phys : last_rd_phys);
    assign sram_oe_n = win_now ? 1'b1 : ~rd_active;
    assign sram_we_n = ~win_d;
    assign sram_ub_n = ~sram_oe_n ? 1'b0 : (win_d ? (wr_bk ? 1'b0 : 1'b1) : 1'b1);
    assign sram_lb_n = ~sram_oe_n ? 1'b0 : (win_d ? (wr_bk ? 1'b1 : 1'b0) : 1'b1);

    wire dq_drive = win_d | win_d2;
    assign dq_out = {wr_dat, wr_dat};
    assign dq_oe  = dq_drive;

    assign dq_drive_o  = dq_drive;
    assign win_valid_o = win_d;
    assign win_owner_o = commit_owner;

    assign dbg_logical_a   = logical_a;
    assign dbg_logical_b   = logical_b;
    assign dbg_phys_a      = phys_a;
    assign dbg_phys_b      = phys_b;
    assign dbg_overflow    = overflow;
    assign dbg_conflict    = conflict_c;
    assign dbg_cwait_max   = cwait_max;
    assign dbg_commit_addr = commit_addr;

    // ---- write-first forwarding usage counter (instrumentation: proves the
    //      forwarding path is exercised, not just present) ----
    reg [31:0] fw_c = 0;
    always @(posedge clk) begin
        if (rd_grant_a && !(a_we & ~a_aux) && fw_main_a) fw_c <= fw_c + 32'd1;
        if (rd_grant_a && !(a_we &  a_aux) && fw_aux_a)  fw_c <= fw_c + 32'd1;
        if (rd_grant_b && !(b_we & ~b_aux) && fw_main_b) fw_c <= fw_c + 32'd1;
        if (rd_grant_b && !(b_we &  b_aux) && fw_aux_b)  fw_c <= fw_c + 32'd1;
    end
    assign dbg_fw = fw_c;
    // FIFO occupancy at sample time: the lost-write invariant is
    //   logical == physical + pending
    // at ANY instant (every latched write is committed or still queued).
    assign dbg_pend_a = {28'd0, qa_n};
    assign dbg_pend_b = {28'd0, qb_n};

endmodule
