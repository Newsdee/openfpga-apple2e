//
// sram_model_2016.v - behavioral model of the board's external async SRAM
// (Alliance AS6C2016-55BIN: 256 KiB x16) for the Versus Stage 2 differential
// TB. IDEAL cycle semantics first (the differential-equivalence gate); the
// delay-accurate variant (tAA/tOE/tOHZ via --timing) is deferred per progress
// D3-amended - margins are analytically covered by the Stage 1 budget report
// + SDC + the Stage 3 hardware gate.
//
// Chip semantics modeled:
//  * Write commits on the WE# RISING edge (standard async SRAM). The model
//    LATCHES a/dq/ub_n/lb_n at the WE# FALLING edge (pulse start) to avoid
//    the same-delta race with the combinational address mux - legal because
//    the sram_backend guarantees address+data stability across the whole
//    write pulse (machine pulses >= 2 cycles with held address; sweep
//    half-rate pulses with address held through the commit edge, tAH-safe).
//  * Byte lanes: dq[7:0] = lower byte (lb_n), dq[15:8] = upper byte (ub_n).
//  * Read: LANE-GATED per the AS6C2016 truth table - each byte lane drives
//    ONLY in read mode (OE# low, WE# high) with its own byte enable low;
//    with both enables high the real chip floats BOTH lanes. (The old
//    lane-ignoring read masked the backend's both-enables-high read defect -
//    expert review 2026-12-14, full-screen static on hardware.) The gate
//    wires rd_lo_en/rd_hi_en/rd_be_invalid are exported for the TB's
//    cycle-sampled invalid-read-enable and bus-contention checks: Verilator
//    is two-state, Z does not propagate, so the checks must be explicit.
//  * 256 KiB = 2^17 x 16: ALL 17 address bits are the word address
//    (131,072 words); byte lanes are selected by lb_n/ub_n ONLY - a[0]
//    is NOT a byte select within a word (first-run bug: indexing a[16:1]
//    aliased adjacent byte addresses into one word).
//  * No power-on initialization (Verilator 2-state -> 0; Quartus TB-only).
//
// Timing specs (ns, for the deferred delay variant / SDC cross-check):
// tAA 55, tRC 55, tOE 30, tOHZ 20, tOLZ 5, tWC 55, tWP 45, tAW 50, tBW 50,
// tDW 25, tDH 0, tWHZ 20.
`timescale 1ns/10ps
module sram_model_2016 (
    input  wire [16:0] a,
    inout  wire [15:0] dq,
    input  wire        oe_n,
    input  wire        we_n,
    input  wire        ub_n,
    input  wire        lb_n
);
    reg [7:0] mem_lo [0:131071];   // lower byte  (dq[7:0],   lb_n)
    reg [7:0] mem_hi [0:131071];   // upper byte  (dq[15:8],  ub_n)

    // synthesis translate_off
    reg        tb_probe_en   = 1'b0;   // TB sets to trace commits
    integer    tb_probe_count = 0;
    // synthesis translate_on

    // ---- write: address/BE# latched at WE# fall (+settle), data sampled
    //      at WE# rise (+settle), like the real chip's tDW window ----
    // The settle delays matter: the backend's controls are combinational
    // and change AT the we_n edges - sampling in the same delta races the
    // settle order (first-run bug: the fall-latched address saw the stale
    // rd_addr path -> every write committed to word 0). #0.5ns lands after
    // the combinational settle; the backend guarantees address/BE# stable
    // across the fall and dq stable across the rise.
    reg [16:0]  wr_a_q;
    reg         wr_ub_q, wr_lb_q;
    initial begin
        wr_a_q  = 17'd0;
        wr_ub_q = 1'b1;
        wr_lb_q = 1'b1;
    end
    always @(negedge we_n) begin
        #0.5;
        wr_a_q  = a;
        wr_ub_q = ub_n;
        wr_lb_q = lb_n;
    end
    always @(posedge we_n) begin
        #0.5;
        if (!wr_lb_q) mem_lo[wr_a_q] <= dq[7:0];
        if (!wr_ub_q) mem_hi[wr_a_q] <= dq[15:8];
        // synthesis translate_off
        if (tb_probe_en) begin
            $display("SRAM-WR a=%05h d=%04h lb=%b ub=%b", wr_a_q, dq, wr_lb_q, wr_ub_q);
            tb_probe_count = tb_probe_count + 1;
            if (tb_probe_count >= 16) tb_probe_en = 1'b0;
        end
        // synthesis translate_on
    end

    // ---- read: lane-gated per the AS6C2016 truth table ----
    wire        rd_lo_en = !oe_n &&  we_n && !lb_n;   // lower lane drives
    wire        rd_hi_en = !oe_n &&  we_n && !ub_n;   // upper lane drives
    wire        rd_be_invalid = !oe_n && we_n && ub_n && lb_n;  // read cmd, no lane
    wire [7:0] rd_lo = mem_lo[a];
    wire [7:0] rd_hi = mem_hi[a];
    assign dq[7:0]   = rd_lo_en ? rd_lo : 8'hZZ;
    assign dq[15:8]  = rd_hi_en ? rd_hi : 8'hZZ;

    // ---- optional coverage hook: TB can poke/inspect contents ----
    // synthesis translate_off
    function [15:0] peek(input [16:0] addr);
        peek = {mem_hi[addr], mem_lo[addr]};
    endfunction

    // Stage 4B differential TB: backdoor program injection. Called only
    // while the machines are frozen (no chip write in flight), writing the
    // same bytes the golden oracle bank receives through its manager port.
    task automatic poke(input [16:0] a, input [7:0] lo, input [7:0] hi);
        mem_lo[a] = lo;
        mem_hi[a] = hi;
    endtask
    // synthesis translate_on

endmodule
