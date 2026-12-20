//
// sram_backend.v - SRAM backend for `apple2_memory_frontend` (Versus Stage 2,
// 2026-12-13): the machine RAM on the Pocket board's unused 256 KiB x16
// async SRAM (AS6C2016-55BIN), reproducing the `apple2e_ram_bank` (M10K
// golden) machine-side contract BYTE-FOR-BYTE.
//
// Design derivation + measured contract: docs/REPORT_RAM_CONTRACT_STAGE1_2026-12-13.md
// and docs/PROGRESS_VERSUS_STAGE2_3_2026-12-13.md §8. Chip specs (ns):
// tAA 55, tRC 55, tOE 30, tOHZ 20, tOLZ 5, tWC 55, tWP 45, tAW 50, tBW 50,
// tDW 25, tDH 0, tWHZ 20. Machine period 69.84 ns (14.31818 MHz).
//
// Equivalence arguments (each tied to a Stage 1 measurement):
//  * READ: sram_a is COMBINATIONAL (direct wire) from the muxed bus address
//    - the bank's "direct-wire inputs" golden shape. The chip drives dq
//    within tOE/tAA of the address; m_ram_do captures at the next posedge
//    => do(k) = mem[A(k-1)] = the golden contract. Worst-case budget:
//    tCO_FPGA + PCB + tAA(55) + PCB - tSU <= 69.84 ns (~12-13 ns net
//    margin; the Stage 1 SDC obligation).
//  * WRITE (registered chip window - chip-safe timing against the
//    combinational read path): the machine's we/address change at group
//    boundaries, so driving we_n combinationally would put address/data
//    transitions AT the chip's commit edge (tAS/tAH/tDW margins left to
//    random FPGA tCO skew - and it raced the TB model's edge latch). The
//    chip window is wr_active_d (one cycle delayed): we_n = ~wr_active_d
//    falls a cycle after pulse start (address stable a full cycle before
//    the fall, tAS) and rises a cycle after pulse end. wr_addr_hold /
//    wr_aux_hold / wr_di_hold (all latched at pulse start) + hold_win =
//    d|d2 keep sram_a on the SAME value through the commit edge and one
//    cycle past it (tAH); the dq drive begins one cycle after oe_n rises
//    (wr_active_d), so the chip releases both lanes within tOHZ (20 ns max)
//    of the oe_n rise - a full machine period of margin - before the FPGA
//    drives (read->write turnaround); data then spans the WE# fall and the
//    commit rise with multi-cycle margin (tDW 25 ns to the rise; tDH 0
//    hold: live di_s while the pulse is up, pulse-start latch in the tail).
//    oe_n is extended over the whole window + d2 cycle, so the chip never
//    drives while the FPGA does and the address mux switch at pulse end is
//    hidden while the chip is off. The READ path
//    stays combinational (golden do(k) = mem[A(k-1)] preserved); the two
//    post-pulse cycles where do diverges are never consumption edges
//    (CPU group ended at the pulse; video consumption >= 6 cycles later)
//    and are masked in the TB (M4). Machine pulses are >= 2 cycles
//    (Stage 1: 7 typical, never 1), so the chip window is >= 2 cycles
//    = 139.7 ns >= tWP 45 ns.
//  * TURNAROUND (expert review 2026-12-14): read->write - oe_n rises at the
//    pulse start, the FPGA dq drive starts one cycle later (69.9 ns >= tOHZ
//    20). write->read - FPGA release and oe_n fall share the d2-fall edge;
//    the chip's first drive is >= tOLZ (5 ns min) after the fall while the
//    FPGA release is a tCO, so the FPGA is silent first. Sweep start - the
//    SW_START lead-in cycle holds oe_n high with no drive. Sweep end - the
//    FPGA releases at DONE entry, a cycle before DONE-exit lowers oe_n.
//    Sweep data and post-sweep chip data are both 0 (benign if ever
//    overlapped). TB counters bad_re_cyc/contention_cyc gate zero
//    violations; the lane-gated chip model no longer masks an invalid read.
//  * SWEEP pacing: the dual-lane walker's we_n stays COMBINATIONAL
//    (~swp_we; commit at write-cycle end, walker advances the address in
//    the following gap -> address stable across the commit edge, tAH ok);
//    dq drive extends through the gap (swp_we | swp_we_d) so it is stable
//    across the commit edge; di is forced to 0 for the whole sweep window.
//    The chip word at w = {aux[w], main[w]}, so dual-lane writes (ub_n =
//    lb_n = 0) clear BOTH banks in one cycle -> a single 65,536-address
//    pass ~= 131,074 cycles: the SAME duration class as the shipping
//    bank's two-pass sweep and inside the stock CLR_TIMEOUT=262,144
//    (2x headroom; NOTE: reboot_ctl's CLR_MAX is an 18-bit localparam -
//    overrides above 262,144 truncate, first-run bug O6). oe_n is high
//    for the whole sweep window (chip never drives -> no contention);
//    machine-side do during sweep is COSMETIC (screen blanked by
//    cold_reset) => the TB compares the sweep FUNCTIONALLY (cleared
//    contents + done handshake + duration), not cycle-exact.
//  * SWEEP: the chip needs a we_n RISE per write; back-to-back full-rate
//    cycles would hold we_n low and never commit. The walker paces one
//    write + one gap cycle per address (address advancing in the gap, so
//    tAH holds across the commit edge). KEY: the chip word at address w
//    is {aux[w], main[w]}, so a DUAL-LANE write (ub_n=lb_n=0, data 0)
//    clears BOTH banks at w in ONE cycle -> the sweep is a single
//    65,536-address pass ~= 131,074 cycles: the SAME duration class as
//    the shipping bank's two-pass sweep (user-visible cold-reset blanking
//    preserved) and well inside the stock reboot_ctl CLR_TIMEOUT=262,144
//    (2x headroom; NOTE: CLR_MAX is an 18-bit localparam - overrides
//    above 262,144 truncate and drop ram_clear mid-sweep, first-run bug
//    O6). During the sweep window oe_n is held HIGH (chip never drives):
//    machine-side m_ram_do during sweep is COSMETIC (screen blanked by
//    cold_reset; the bank shows sweep-walk data, this shows bypass-0) =>
//    the differential TB compares the sweep FUNCTIONALLY (cleared
//    contents + done handshake + duration), not cycle-exact.
//  * MANAGER: machine frozen during use (top-level guarantee); the read
//    address has priority (ss_ram_rd ? ss_ram_addr : machine); a private
//    16-bit capture reg + mux reproduces the bank's u_k T+1 protocol.
//    Consecutive manager WRITE cycles would hold we_n low (no commit
//    edge) - verify savestate_manager pacing before enabling savestate
//    here (progress O5; v1 savestate is deferred, port quiescent).
//  * m_ram_addr[17:16] dropped: the bank indexes [15:0] only.
//
// No reset by design (matches the bank): registers power up 0 (Quartus
// GSR / Verilator 2-state); walker IDLE = state 0.
`default_nettype none
`timescale 1ns/10ps
module sram_backend (
    input  wire        clk,           // machine clock (clk_core_14318)
    input  wire        player_id,     // sram_a[16]: 0 = player A region, 1 = B
    // ---- machine bus (identical port list to apple2e_ram_bank) ----
    input  wire        m_ram_we,
    input  wire [17:0] m_ram_addr,
    input  wire [7:0]  m_ram_di,
    input  wire        m_ram_aux,
    output reg  [15:0] m_ram_do,
    // ---- cold-reset clearing sweep (reboot_ctl) ----
    input  wire        sweep_start,   // ram_clear_m
    output wire        sweep_done,
    // ---- savestate manager access ----
    input  wire        ss_ram_bank,
    input  wire [15:0] ss_ram_addr,
    input  wire        ss_ram_rd,
    input  wire        ss_ram_wr,
    input  wire [7:0]  ss_ram_wdata,
    output wire [7:0]  mgr_ram_rdata,
    // ---- board SRAM pins (AS6C2016-55BIN, 256 KiB x16) ----
    output wire [16:0] sram_a,
    inout  wire [15:0] sram_dq,
    output wire        sram_oe_n,
    output wire        sram_we_n,
    output wire        sram_ub_n,     // dq[15:8] = aux bank (upper byte)
    output wire        sram_lb_n      // dq[7:0]  = main bank (lower byte)
);

    // ---- bank-replica overlay mux (verbatim shape from apple2e_ram_bank;
    //      swp_* come from the internal dual-lane sweep walker below) ----
    wire        swp_we;
    wire        swp_aux;
    wire [15:0] swp_addr;
    wire [17:0] m_ram_addr_f = swp_we ? {2'b00, swp_addr} : m_ram_addr;
    wire [7:0]  m_ram_di_f   = swp_we ? 8'd0 : m_ram_di;
    wire        m_ram_aux_f  = swp_we ? swp_aux : m_ram_aux;
    wire        m_ram_we_f   = swp_we | m_ram_we;
    // manager-write mux (bank: ss_ram_wr selects addr/bank/data)
    wire        m_ram_we_s   = ss_ram_wr | m_ram_we_f;
    wire        m_ram_aux_s  = ss_ram_wr ? ss_ram_bank : m_ram_aux_f;
    wire [15:0] addr_s       = ss_ram_wr ? ss_ram_addr : m_ram_addr_f[15:0];
    wire [7:0]  di_s         = ss_ram_wr ? ss_ram_wdata
                                      : (sweep_mode ? 8'd0 : m_ram_di_f);

    // ---- chip write activity (pre-edge combinational) ----
    wire        wr_active = m_ram_we_s;
    wire        wr_aux    = m_ram_aux_s;
    wire [15:0] wr_addr   = addr_s;
    wire [7:0]  wr_di     = di_s;
    // ---- chip write pipeline (registered window; chip-safe timing) ----
    // See the header WRITE/SWEEP bullets for the full timing argument.
    // Sweep keeps a combinational we_n (~swp_we) with the walker's gap
    // pacing; machine/manager writes use the 1-cycle-delayed window.
    reg         wr_active_d;
    reg         wr_active_d2;
    reg         swp_we_d;
    reg  [15:0] wr_addr_hold;
    reg         wr_aux_hold;
    reg  [7:0]  wr_di_hold;
    always @(posedge clk) begin
        wr_active_d  <= wr_active;
        wr_active_d2 <= wr_active_d;
        swp_we_d     <= swp_we;
        // Latch the whole write at pulse start: the chip window
        // (wr_active_d) extends one cycle past the machine's we/data
        // assertion (a manager 1-cycle wr deasserts before the commit;
        // machine D can change at group end), so the live di_s would have
        // reverted to bus data at commit (first-run bug: every write
        // committed 0). The latched values are stable across the window.
        if (wr_active & ~wr_active_d) begin
            wr_addr_hold <= addr_s;
            wr_aux_hold  <= m_ram_aux_s;
            wr_di_hold   <= di_s;
        end
    end
    wire chip_win = wr_active_d;                  // chip write window
    wire hold_win = wr_active_d | wr_active_d2;   // address held thru commit+1
    wire chip_read = ~sram_oe_n;                  // chip drives dq now

    // ---- SRAM control generation ----
    assign sram_we_n = sweep_mode ? ~swp_we : ~wr_active_d;
    // oe_n spans the whole write window PLUS the sweep states (swp_busy:
    // START..DONE): the chip must be disabled before the FPGA drives dq at
    // sweep cycle 0, and through the sweep-end release (header TURNAROUND
    // bullet).
    assign sram_oe_n = swp_busy | wr_active | wr_active_d | wr_active_d2;
    // Byte enables: READ cycles drive BOTH lanes low (AS6C2016 truth table:
    // each lane drives only in read mode with its own enable low; both high
    // = both lanes float - the hardware static defect, expert review
    // 2026-12-14). Write cycles keep the aux-selective lane; the sweep
    // clears both lanes for its whole window.
    assign sram_ub_n = sweep_mode ? 1'b0 : (chip_read ? 1'b0 : ((chip_win &  wr_aux_hold) ? 1'b0 : 1'b1));
    assign sram_lb_n = sweep_mode ? 1'b0 : (chip_read ? 1'b0 : ((chip_win & ~wr_aux_hold) ? 1'b0 : 1'b1));

    // dq drive: data valid across the whole commit window. Drive begins at
    // wr_active_d - one cycle after the machine pulse starts and one cycle
    // after oe_n rises - so the chip releases both lanes within tOHZ (20 ns
    // max) of the oe_n rise, a full machine period (69.9 ns) before the FPGA
    // drives: read->write turnaround never contends (expert review
    // 2026-12-14). Data then spans the WE# fall and the commit rise with
    // multi-cycle margin (tDW 25 ns to the rise; tDH 0 hold): live di_s
    // while the pulse is up (stable across it per Stage 1), the pulse-start
    // latch in the window tail. Sweep data is constant 0 (di_s forced) - no
    // edge.
    wire dq_drive = sweep_mode ? (swp_we | swp_we_d)
                               : (wr_active_d | wr_active_d | wr_active_d2);
    wire [7:0] dq_data = wr_active ? di_s : wr_di_hold;
    assign sram_dq = dq_drive ? {dq_data, dq_data} : 16'hZZZZ;

    // address: sweep walker -> machine write hold -> live write -> read mux
    // (manager read wins: machine is frozen during manager use)
    wire [15:0] rd_addr = ss_ram_rd ? ss_ram_addr : m_ram_addr_f[15:0];
    assign sram_a = {player_id, sweep_mode ? swp_addr
                             : (hold_win ? wr_addr_hold
                             : (wr_active ? addr_s : rd_addr))};

    // ---- m_ram_do: bank replica with the chip word as the "array output" ----
    // Write cycles bypass in fabric (write-first; Stage 1: every write
    // cycle doubles as a same-address read consumption). Capture is gated
    // by chip_read: when the chip is not driving (pulse cycle 1, the chip
    // window, and the d2 cycle) do HOLDS instead of latching the still-
    // FPGA-driven dq - the divergent post-pulse cycles are never consumed
    // and the TB masks them (M4).
    always @(posedge clk) begin
        if (wr_active & ~wr_aux) m_ram_do[7:0]  <= wr_di;
        else if (chip_read)      m_ram_do[7:0]  <= sram_dq[7:0];
        if (wr_active & wr_aux)  m_ram_do[15:8] <= wr_di;
        else if (chip_read)      m_ram_do[15:8] <= sram_dq[15:8];
    end

    // ---- manager read: private capture (bank u_k shape), T+1 protocol ----
    reg [15:0] mgr_rd_q;
    always @(posedge clk)
        if (ss_ram_rd) mgr_rd_q <= sram_dq;   // chip data at ss_ram_addr, valid T+1
    assign mgr_ram_rdata = ss_ram_bank ? mgr_rd_q[15:8] : mgr_rd_q[7:0];

    // ---- internal dual-lane sweep walker ----
    // Pacing: one write + one gap cycle per address (the chip needs a we_n
    // rise per commit). Dual-lane writes clear main+aux together, so a
    // SINGLE 65,536-address pass suffices: ~= 131,074 cycles, the shipping
    // duration class, inside the stock CLR_TIMEOUT=262,144 (2x headroom).
    // Handshake mirrors ram_sweep_ctl: done is a level while start is high;
    // start falls -> IDLE. sweep_mode keeps oe_n high for the whole window
    // (no chip drive, no contention).
    localparam [1:0] SW_IDLE = 2'd0, SW_START = 2'd1, SW_BOTH = 2'd2, SW_DONE = 2'd3;
    // swp_busy spans START..DONE: oe_n high through the idle lead-in cycle
    // (chip releases its read lanes before the first FPGA drive) and through
    // the DONE tail (FPGA releases a cycle before the chip is enabled again).
    wire swp_busy = (swp_state != SW_IDLE);
    reg  [1:0]  swp_state;
    reg  [15:0] swp_addr_r;
    reg         swp_phase;     // 1 = write cycle, 0 = gap cycle
    reg         swp_done_r;

    wire sweep_mode = (swp_state == SW_BOTH);
    assign swp_we   = sweep_mode & swp_phase;
    assign swp_addr = swp_addr_r;
    assign swp_aux  = 1'b0;            // lanes decided by the ub/lb override
    assign sweep_done = swp_done_r;

    always @(posedge clk) begin
        case (swp_state)
            SW_IDLE: begin
                swp_done_r <= 1'b0;
                if (sweep_start) begin
                    swp_state  <= SW_START;
                    swp_addr_r <= 16'd0;
                    swp_phase  <= 1'b1;       // first BOTH cycle is a write
                end
            end
            SW_START: begin
                // one idle lead-in cycle: oe_n high (swp_busy), no dq drive -
                // the chip releases its read lanes (tOHZ) before the first
                // write drive at SW_BOTH cycle 0 (turnaround sequencing).
                swp_state <= SW_BOTH;
            end
            SW_BOTH: begin
                if (swp_phase) begin
                    swp_phase <= 1'b0;        // write cycle done -> gap
                end else begin
                    // gap cycle: commit edge passed with the address held
                    // (tAH safe); advance now
                    if (swp_addr_r == 16'hFFFF)
                        swp_state <= SW_DONE;
                    else
                        swp_addr_r <= swp_addr_r + 16'd1;
                    swp_phase <= 1'b1;
                end
            end
            SW_DONE: begin
                swp_done_r <= 1'b1;           // level while start high
                if (!sweep_start) begin
                    swp_state  <= SW_IDLE;
                    swp_done_r <= 1'b0;
                end
            end
            default: swp_state <= SW_IDLE;
        endcase
    end

endmodule
`default_nettype wire
