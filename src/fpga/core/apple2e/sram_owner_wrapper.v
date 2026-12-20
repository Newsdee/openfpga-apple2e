//
// sram_owner_wrapper.v - Physical SRAM ownership mux (Stage 4C, Track 1b)
//
// Per expert verdict D2 (2026-12-15): the scheduler DQ is split into
// dq_in/dq_out/dq_oe and THIS wrapper provides the ONE top-level physical
// tri-state assign for sram_dq. It explicitly muxes the shared 256 KiB
// SRAM (AS6C2016-55BIN) pins between the two owners:
//   - versus_startup (su_*)  : direct pin-master during the cold-start clear
//                              and pattern test (machines held in reset)
//   - sram_scheduler (sch_*) : normal dual-machine arbitration (steady state)
//
// Contention-free handoff is the STARTUP controller's responsibility: it drops
// su_own only while both sides idle (OE#/WE# high, dq_oe low), so the bus is
// never driven by two masters and never left floating mid-access. This wrapper
// is a PURE combinational mux + the single tri-state - it holds no state.
// su_dq_in / sch_dq_in both tie to the physical bus; each owner simply ignores
// the bus when it does not own it (inputs are high-impedance CMOS loads).
//
// Pin-level safety note: while su_own=1 the scheduler is structurally
// disconnected from the chip (verdict step 2 "suppress scheduler write
// admission") - its pins cannot reach the SRAM even if its internal state
// changed, and ce_a/ce_b=0 + the machines in reset mean no request can
// originate anyway.
//
`timescale 1ns/1ps
module sram_owner_wrapper (
    // ---- physical chip pins (AS6C2016-55BIN, 256 KiB x16) ----
    output wire [16:0] sram_a,
    inout  wire [15:0] sram_dq,
    output wire        sram_oe_n,
    output wire        sram_we_n,
    output wire        sram_ub_n,
    output wire        sram_lb_n,

    // ---- owner select (from versus_startup.su_own) ----
    input  wire        su_own,       // 1 = startup owns the pins; 0 = scheduler

    // ---- startup pin-master side (versus_startup su_*) ----
    input  wire [16:0] su_a,
    input  wire        su_oe_n,
    input  wire        su_we_n,
    input  wire        su_ub_n,
    input  wire        su_lb_n,
    input  wire [15:0] su_dq_out,
    input  wire        su_dq_oe,
    output wire [15:0] su_dq_in,

    // ---- scheduler side (sram_scheduler dq_*) ----
    input  wire [16:0] sch_a,
    input  wire        sch_oe_n,
    input  wire        sch_we_n,
    input  wire        sch_ub_n,
    input  wire        sch_lb_n,
    input  wire [15:0] sch_dq_out,
    input  wire        sch_dq_oe,
    output wire [15:0] sch_dq_in
);

    // ONE physical tri-state: only the current owner drives DQ. During a
    // handoff both sides are idle (dq_oe low), so the net is never double-driven.
    assign sram_dq = su_own ? (su_dq_oe  ? su_dq_out  : 16'hZZZZ)
                            : (sch_dq_oe ? sch_dq_out : 16'hZZZZ);

    // Read data: the physical bus routes to both owners; the non-owner ignores it.
    assign su_dq_in  = sram_dq;
    assign sch_dq_in = sram_dq;

    // Control / address mux: the selected owner drives the chip pins.
    assign sram_a    = su_own ? su_a    : sch_a;
    assign sram_oe_n = su_own ? su_oe_n : sch_oe_n;
    assign sram_we_n = su_own ? su_we_n : sch_we_n;
    assign sram_ub_n = su_own ? su_ub_n : sch_ub_n;
    assign sram_lb_n = su_own ? su_lb_n : sch_lb_n;

endmodule