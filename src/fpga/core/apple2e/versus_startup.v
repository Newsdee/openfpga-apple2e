//
// versus_startup.v - Versus dual-machine cold-start controller (Stage 4C, Track 2)
//
// Owns the shared 256 KiB SRAM (AS6C2016-55BIN) as a DIRECT PIN-MASTER from
// cold configuration until the scheduler takes over. Unlike the single-machine
// ram_sweep_ctl (which sweeps through the machine RAM-bus overlay), both Versus
// machines are held in reset during the clear, so nothing else can drive the
// chip: versus_startup is the only pin master. The physical pins are muxed
// between this module and the scheduler by sram_owner_wrapper.v (ONE top-level
// tri-state for sram_dq, per the 2026-12-15 expert verdict D2).
//
// Expert 12-step sequence (verdict 2026-12-15) -> states:
//   1. both machine CEs low; both CPUs held reset   S_RESET (ce_a=ce_b=0, cpu_hold=1)
//   2. suppress scheduler write admission           su_own=1 muxes the scheduler out
//      (explicit: the wrapper structurally disconnects its pins; ce=0 + machines
//      in reset mean no consume/write request can even originate)
//   3. wait for stable PLL                          S_LOCK (input `locked`)
//   4. physical pattern test (diagnostic build)     S_PW0/S_PW1 (write) + S_PV0/S_PV1
//   5. clear 131,072 words, both byte lanes         S_CW0/S_CW1 (2 x 65,536)
//   6. retire final write; safe bus idle            S_TAIL
//   7. ownership transfer without contention        S_HANDOFF (su_own falls entering
//                                                     S_STAGGER; both sides idle)
//   8. exactly one CE stagger delta=DELTA           S_STAGGER (ce_a up, ce_b up
//                                                     DELTA cycles later; one-time)
//   9. settle then release both CPUs                S_SETTLE -> S_RUN (cpu_hold=0)
//  10. wide watchdog, fail closed                   24-bit wd; S_FAIL sticky
//  11. clear on every cold config / re-entry        cold_reset async (platform
//                                                     power-on sequence re-runs on
//                                                     FPGA reconfiguration)
//  12. warm CPU reset must NOT clear / restagger    FSM async-reset by cold_reset
//                                                     ONLY; a warm reset never
//                                                     re-enters the sequence
//
// Pattern scheme (verdict D4 diagnostic 1 + 2026-12-15 finding 1: FULL 16-bit
// address-dependent words. The prior {~a[7:0],a[7:0]} scheme depended ONLY on
// a[7:0] and could NOT detect a stuck a[15:8] despite this header's old claim):
//   write sweep  region 0: word = a[15:0] ^ 16'hA55A
//                region 1: word = a[15:0] ^ 16'h5AA5   (complement mask)
//   verify sweep region 0 / region 1 against the same expectations, per lane.
//   - Masks A55A/5AA5 differ in every bit position of BOTH byte lanes, so each
//     lane is an independent XOR of the FULL address: a stuck a[8]..a[15]
//     changes the expected word -> verify mismatch -> caught.
//   - A16 stuck (either direction): region-1 writes (mask 5AA5) land in region
//     0 -> region-0 verify (mask A55A) mismatches -> caught. Both regions are
//     fully written BEFORE any verify (the aliasing catch order).
//   - byte-lane enable stuck: that lane holds stale data != expected -> caught.
//   - a[7:0] stuck: addresses differing only in a[7:0] hit the same cell but
//     expect different words -> verify mismatch -> caught.
//   NOTE: word == 0 exactly when a == mask (0xA55A / 0x5AA5), so the TB must
//   classify pattern-vs-clear by PHASE, not by nonzero data (finding 1).
//
// Write window: 3 phases per word, mirroring the hardware-proven scheduler /
// sram_backend commit window. Phase pipeline (registered outputs; pins assigned
// at the edge are visible the FOLLOWING cycle, so wph counts the phase of the
// cycle just ended and the next phase's pins are assigned then):
//   wph=0 (address phase): su_a={region,addr}, WE# high, OE# high, lanes high,
//                          dq off.  Address stable a full cycle before WE# falls
//                          -> tAS margin = 1 cycle.
//   wph=1 (write phase):   WE# low (>= tWP 45 ns; one 69.84 ns cycle), dq driven,
//                          BOTH lanes low, address held.  Data setup to the WE#
//                          rise = the full write cycle -> tDW (25 ns) margin.
//   wph=2 (hold phase):    WE# high, address held (tAH), dq released, lanes high.
//   DQ turnaround is inherent: the write->read boundary passes through wph=2
//   (OE# high, dq off) and the read->write boundary through wph=0 (OE# high for
//   a full cycle before WE# falls / dq drives), so tOHZ/tOLZ/write-recovery never
//   collide - no separate gap counter needed.
// Read (verify): OE# low + both lanes low; the compare happens VERIFY_WAIT
//   cycles AFTER assertion, not at the first cycle end. 2026-12-17 hardware
//   diagnosis: the original 1-cycle/read sample left only the nominal 14.84 ns
//   (tAA 55 vs the 69.84 ns period), ~5 ns after board skew + input buffer +
//   wrapper mux + compare logic - thin enough that the real AS6C2016 could
//   fail reads the zero-delay sim model never fails (the integrated TB passes
//   while hardware garbles). Startup has NO bandwidth constraint, so waiting
//   is free: VERIFY_WAIT=2 -> compare 3 cycles (209.5 ns) after assertion ->
//   ~145 ns margin. Verify time grows 9.2 -> 27.5 ms; the full sequence stays
//   ~83 ms, inside the 139.7 ms watchdog (1.66x). The compare uses the address
//   actually presented on su_a (NOT the advance counter) so data and
//   expectation always pair.
//
// Clock/reset: machine-clock domain (~14.312 MHz = PLL mp1 outclk_0 = 14311905 Hz; finding 3
// corrects the prior stale 143.18 MHz figure). `cold_reset` must be the
// platform power-on/re-entry reset SYNCHRONIZED to this domain (async assert via
// the top's synchronizer); `locked` the PLL-stable flag likewise synced. A warm
// CPU reset is deliberately NOT an input here (step 12).
//
`timescale 1ns/1ps
module versus_startup #(
    parameter integer DELTA         = 4,       // one-time CE stagger (production; TB-validated)
    parameter integer SETTLE_CYCLES = 1024,    // settle after stagger before CPU release
    parameter integer WD_LIMIT      = 2000000, // 24-bit watchdog (~140 ms @ ~14.312 MHz;
                                               // worst-case sequence ~1.19M cycles ~83 ms,
                                               // ~1.66x margin - adequate with VERIFY_WAIT=2)
    parameter integer VERIFY_WAIT   = 2        // verify read-wait cycles (vph=0..VW-1 wait,
                                               // then compare): VW=2 -> compare 3 cycles
                                               // (209.5 ns) after OE# assertion -> ~145 ns
                                               // real-chip read margin (2026-12-17 fix)
) (
    input  wire        clk,          // machine clock domain (~14.312 MHz)
    input  wire        cold_reset,   // power-on / FPGA re-entry reset (sync'd, async assert)
    input  wire        locked,       // PLL / clock stable (sync'd to clk domain)
    input  wire        diag_pattern, // 1 = run the physical pattern test (diagnostic build: 1)

    // ---- pin-master side -> sram_owner_wrapper (su_*) ----
    output reg  [16:0] su_a,         // {region, addr[15:0]} (A16 = region/player bit)
    output reg         su_oe_n,      // chip OE#  (high = output off)
    output reg         su_we_n,      // chip WE#  (low = write)
    output reg         su_ub_n,      // upper byte (dq[15:8] = aux lane) enable
    output reg         su_lb_n,      // lower byte (dq[7:0]  = main lane) enable
    output reg  [15:0] su_dq_out,    // write data
    output reg         su_dq_oe,     // DQ drive enable (wrapper tri-states on this)
    input  wire [15:0] su_dq_in,     // chip DQ (wrapper routes the physical bus here)

    // ---- control / status -> top ----
    output wire        su_own,       // 1 = startup owns the physical SRAM pins
    output reg         clear_done,   // 1 = clear + handoff complete (sticky to cold_reset)
    output reg         fail,         // sticky: watchdog expiry or pattern mismatch
    output reg         cpu_hold,     // 1 = both CPUs held in reset
    output reg         ce_a,         // machine A chip enable (staggered, one-time)
    output reg         ce_b          // machine B chip enable (staggered, one-time)
);

    // ==================================================================
    // States
    // ==================================================================
    localparam [3:0]
        S_RESET   = 4'd0,   // cold_reset released: idle pins, CPUs held, ce low (step 1)
        S_LOCK    = 4'd1,   // wait for PLL stable                          (step 3)
        S_PW0     = 4'd2,   // pattern WRITE region 0                       (step 4)
        S_PW1     = 4'd3,   // pattern WRITE region 1 (both regions written
        S_PV0     = 4'd4,   //           before either is verified)
        S_PV1     = 4'd5,   // pattern VERIFY region 0
        S_CW0     = 4'd6,   // zero-clear region 0                          (step 5)
        S_CW1     = 4'd7,   // zero-clear region 1
        S_TAIL    = 4'd8,   // retire final write + safe bus idle           (step 6)
        S_HANDOFF = 4'd9,   // ownership transfer, contention-free          (step 7)
        S_STAGGER = 4'd10,  // one-time CE stagger                          (step 8)
        S_SETTLE  = 4'd11,  // settle before CPU release                    (step 9)
        S_RUN     = 4'd12,  // CPUs released, scheduler owns, steady state
        S_FAIL    = 4'd13,  // sticky fail-closed                           (step 10)
        S_PWIDLE  = 4'd14;  // ONE idle turnaround cycle: pattern-write W2 -> verify read (finding 2)

    reg [3:0] state;

    // Ownership: startup holds the pins from cold reset through the handoff
    // (and forever on fail - fail closed keeps the machines reset). It falls
    // entering S_STAGGER, once the scheduler (idling OE#/WE# high, dq undriven)
    // can take over without contention.
    assign su_own = (state == S_RESET)   || (state == S_LOCK)  ||
                    (state == S_PW0)     || (state == S_PW1)   || (state == S_PWIDLE) ||
                    (state == S_PV0)     || (state == S_PV1)   ||
                    (state == S_CW0)     || (state == S_CW1)   ||
                    (state == S_TAIL)    || (state == S_HANDOFF)||
                    (state == S_FAIL);

    // ==================================================================
    // Counters
    // ==================================================================
    reg [15:0] addr;        // sweep address within a region (write states)
    reg [1:0]  wph;         // write-window phase of the cycle just ended
    reg [1:0]  vph;         // verify read-wait phase (0..VERIFY_WAIT-1 wait, then compare)
    reg [15:0] stag;        // stagger counter
    reg [15:0] settle;      // settle counter
    reg [23:0] wd;          // 24-bit watchdog (verdict: wide, fail closed)

    wire wd_fire = (wd >= WD_LIMIT[23:0]);

    // ==================================================================
    // Pattern generation (physical-address-dependent / complement,
    // region-swapped so an A16 alias is detectable - see header)
    // ==================================================================
    function [15:0] pat_w;
        input [15:0] a;
        input        r;
        begin
            pat_w = r ? (a ^ 16'h5AA5)          // region 1: full-16-bit XOR mask
                      : (a ^ 16'hA55A);         // region 0: full-16-bit XOR mask
        end
    endfunction

    // write-state context
    wire        wr_region  = (state == S_PW1) || (state == S_CW1);
    wire        wr_is_pat  = (state == S_PW0) || (state == S_PW1);
    wire [15:0] wr_data    = wr_is_pat ? pat_w(addr, wr_region) : 16'd0;
    // verify compare: pair the chip data with the address PRESENTED on su_a
    wire [15:0] v_exp      = pat_w(su_a[15:0], su_a[16]);
    wire        v_match    = (su_dq_in === v_exp);

    always @(posedge clk or posedge cold_reset) begin
        if (cold_reset) begin
            state      <= S_RESET;
            su_a       <= 17'd0;
            su_oe_n    <= 1'b1;
            su_we_n    <= 1'b1;
            su_ub_n    <= 1'b1;
            su_lb_n    <= 1'b1;
            su_dq_out  <= 16'd0;
            su_dq_oe   <= 1'b0;
            clear_done <= 1'b0;
            fail       <= 1'b0;
            cpu_hold   <= 1'b1;
            ce_a       <= 1'b0;
            ce_b       <= 1'b0;
            addr       <= 16'd0;
            wph        <= 2'd0;
            vph        <= 2'd0;
            stag       <= 16'd0;
            settle     <= 16'd0;
            wd         <= 24'd0;
        end else begin
            // ---- watchdog: runs from reset release until S_RUN (step 10) ----
            if (state != S_RUN && state != S_RESET && state != S_FAIL && !wd_fire)
                wd <= wd + 24'd1;

            case (state)
            // ==========================================================
            S_RESET: begin
                // step 1: CEs low, CPUs held, pins idle (reset branch). Once
                // the platform releases reset, wait for the PLL (step 3).
                cpu_hold <= 1'b1;
                ce_a     <= 1'b0;
                ce_b     <= 1'b0;
                if (locked) state <= diag_pattern ? S_PW0 : S_CW0;
                else        state <= S_LOCK;
            end

            // ==========================================================
            S_LOCK: begin
                // step 3: wait for stable PLL (watchdog covers a dead PLL)
                if (locked) state <= diag_pattern ? S_PW0 : S_CW0;
            end

            // ==========================================================
            // WRITE micro-machine (shared by pattern-write + clear states).
            // wph = phase of the cycle just ended; assign the NEXT phase's
            // pins here (registered outputs are visible the following cycle).
            // ==========================================================
            S_PW0, S_PW1, S_CW0, S_CW1: begin
                su_oe_n <= 1'b1;                 // OE# high throughout a write
                case (wph)
                2'd0: begin
                    // address phase done -> write phase: WE# low, dq, lanes
                    su_we_n   <= 1'b0;
                    su_dq_out <= wr_data;
                    su_dq_oe  <= 1'b1;
                    su_ub_n   <= 1'b0;
                    su_lb_n   <= 1'b0;
                    wph       <= 2'd1;
                end
                2'd1: begin
                    // write phase done -> hold phase: WE# high, lanes high.
                    // DQ STAYS DRIVEN through the WE# RISING edge: the chip
                    // samples dq at WE# rise + settle (tDW/tDH), so releasing
                    // dq_oe here would make it latch a floating bus (writes 0 -
                    // masked for the zero-clear, fatal for the pattern test).
                    // dq_oe is released at wph=2 end instead (tWHZ margin).
                    su_we_n   <= 1'b1;
                    su_ub_n   <= 1'b1;
                    su_lb_n   <= 1'b1;
                    wph       <= 2'd2;
                end
                2'd2: begin
                    // hold phase done -> next address, or region end
                    su_we_n   <= 1'b1;
                    su_dq_oe  <= 1'b0;
                    su_ub_n   <= 1'b1;
                    su_lb_n   <= 1'b1;
                    wph       <= 2'd0;
                    addr      <= 16'd0;
                    if (addr == 16'hFFFF) begin
                        case (state)
                        // region 0 pattern done -> region 1 pattern (entry: W0)
                        S_PW0: begin state <= S_PW1; su_a <= {1'b1, 16'd0}; end
                        // both regions written -> ONE idle turnaround cycle (finding 2:
                        // the prior code released dq AND lowered OE# on the SAME edge;
                        // startup has no bandwidth constraint, so give the bus one
                        // clean idle cycle here), then verify region 0. Entry pins:
                        // bus idle (OE# high, lanes high, WE# high, dq off), su_a={0,0}.
                        S_PW1: begin state <= S_PWIDLE; su_a <= {1'b0, 16'd0};
                                     su_oe_n <= 1'b1; su_ub_n <= 1'b1; su_lb_n <= 1'b1;
                                     su_we_n <= 1'b1; su_dq_oe <= 1'b0; end
                        // region 0 clear done -> region 1 clear (entry: W0)
                        S_CW0: begin state <= S_CW1; su_a <= {1'b1, 16'd0}; end
                        // clear done -> step 6 retire + idle
                        S_CW1: begin state <= S_TAIL; end
                        default: state <= S_RESET;  // guarded by write-state branch - unreachable
                        endcase
                    end else begin
                        addr <= addr + 16'd1;
                        su_a <= {wr_region, addr + 16'd1};
                    end
                end
                default: wph <= 2'd0;  // wph in {0,1,2}; 2'd3 unreachable - safe resync
                endcase
            end

            // ==========================================================
            // VERIFY micro-machine (pattern read-back; 1 cycle/read).
            // su_a presents the current address; the chip data for it is
            // sampled at the cycle end and compared against pat_w(su_a).
            // Mismatch -> fail closed (step 10).
            // ==========================================================
            S_PV0, S_PV1: begin
                su_oe_n   <= 1'b0;
                su_we_n   <= 1'b1;
                su_ub_n   <= 1'b0;
                su_lb_n   <= 1'b0;
                su_dq_oe  <= 1'b0;
                if (vph < VERIFY_WAIT) begin
                    // read-wait phase: OE# already asserted; let the chip tAA
                    // + board + input buffer + wrapper mux settle before the
                    // first compare (2026-12-17 hardware-margin fix; see
                    // header). su_a is held, so v_exp keeps pairing with the
                    // presented address across the wait.
                    vph <= vph + 2'd1;
                end else begin
                vph <= 2'd0;
                if (!v_match) begin
                    state <= S_FAIL;                  // pattern mismatch: fail closed
                end else if (su_a[15:0] == 16'hFFFF) begin
                    // last address of this region verified
                    case (state)
                    // region 0 verified -> verify region 1 (entry: su_a={1,0})
                    S_PV0: begin state <= S_PV1; su_a <= {1'b1, 16'd0}; end
                    // both regions verified -> zero-clear LAST (step 5).
                    // Entering a write state: W0 entry pins (OE# high, lanes
                    // high, WE# high, dq off, su_a={0,0}, wph=0, addr=0).
                    S_PV1: begin state <= S_CW0; su_a <= {1'b0, 16'd0};
                                 su_oe_n <= 1'b1; su_ub_n <= 1'b1; su_lb_n <= 1'b1;
                                 su_we_n <= 1'b1; su_dq_oe <= 1'b0;
                                 wph <= 2'd0; addr <= 16'd0; end
                    default: state <= S_RESET;  // guarded by verify-state branch - unreachable
                    endcase
                end else begin
                    su_a <= {su_a[16], su_a[15:0] + 16'd1};
                end
                end
            end

            // ==========================================================
            // S_PWIDLE: ONE idle turnaround cycle between the final pattern
            // write and the first verify read (2026-12-15 finding 2). The
            // prior code released dq AND lowered OE# on the SAME edge; startup
            // has no bandwidth constraint, so give the bus one clean idle
            // cycle (FPGA dq off, chip OE# off) before asserting the read.
            // ==========================================================
            S_PWIDLE: begin
                su_oe_n   <= 1'b0;                // assert read (chip drives dq)
                su_we_n   <= 1'b1;
                su_ub_n   <= 1'b0;                // both byte lanes low (read)
                su_lb_n   <= 1'b0;
                su_dq_oe  <= 1'b0;                // FPGA dq stays released
                vph       <= 2'd0;                // verify wait phase restarts
                state     <= S_PV0;               // su_a already {0,0} from the S_PW1 entry
            end

            // ==========================================================
            S_TAIL: begin
                // step 6: retire final write (its W2 hold already done) ->
                // safe bus idle: all chip controls high, dq undriven, addr held.
                su_oe_n   <= 1'b1;
                su_we_n   <= 1'b1;
                su_ub_n   <= 1'b1;
                su_lb_n   <= 1'b1;
                su_dq_oe  <= 1'b0;
                state     <= S_HANDOFF;
            end

            // ==========================================================
            S_HANDOFF: begin
                // step 7: contention-free ownership transfer. Startup pins are
                // idle (OE#/WE# high, dq undriven); the scheduler idles the same
                // way, so su_own falling (entering S_STAGGER) switches the
                // wrapper to a chip that sees identical idle levels - no drive
                // ever overlaps. clear_done latches here (sticky to cold_reset).
                su_oe_n   <= 1'b1;
                su_we_n   <= 1'b1;
                su_ub_n   <= 1'b1;
                su_lb_n   <= 1'b1;
                su_dq_oe  <= 1'b0;
                clear_done <= 1'b1;
                state     <= S_STAGGER;
            end

            // ==========================================================
            S_STAGGER: begin
                // step 8: EXACTLY ONE ce stagger (TB ce_cnt mechanism): ce_a up
                // now, ce_b up DELTA cycles later. One-time - the FSM never
                // re-enters without cold_reset (step 12). su_own fell entering
                // here, so the scheduler owns the pins as the machines wake.
                ce_a <= 1'b1;
                if (stag >= DELTA[15:0]) begin
                    ce_b  <= 1'b1;
                    state <= S_SETTLE;
                end else begin
                    stag <= stag + 16'd1;
                end
            end

            // ==========================================================
            S_SETTLE: begin
                // step 9a: settle, then release both CPUs (step 9b)
                if (settle >= SETTLE_CYCLES[15:0]) begin
                    cpu_hold <= 1'b0;
                    state    <= S_RUN;
                end else begin
                    settle <= settle + 16'd1;
                end
            end

            // ==========================================================
            S_RUN: begin
                // steady state: scheduler owns the pins (su_own=0), CPUs
                // running, watchdog stopped. Nothing re-triggers without
                // cold_reset (steps 11/12).
                cpu_hold <= 1'b0;
            end

            // ==========================================================
            S_FAIL: begin
                // step 10: fail CLOSED - pins safe-idle, CPUs stay held,
                // clear_done stays 0, su_own stays 1 (the scheduler never takes
                // unverified RAM). Sticky until cold_reset.
                su_oe_n   <= 1'b1;
                su_we_n   <= 1'b1;
                su_ub_n   <= 1'b1;
                su_lb_n   <= 1'b1;
                su_dq_oe  <= 1'b0;
                cpu_hold  <= 1'b1;
                ce_a      <= 1'b0;
                ce_b      <= 1'b0;
                fail      <= 1'b1;
            end

            default: state <= S_RESET;
            endcase

            // ---- watchdog fire: any active state -> fail closed ----
            if (wd_fire && state != S_RUN && state != S_RESET && state != S_FAIL)
                state <= S_FAIL;
        end
    end

endmodule