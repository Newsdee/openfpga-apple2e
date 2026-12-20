//
// sram_timing_checker.v - P6 (D5) timing-margin checker for the Versus shared
// SRAM interface (dual-machine). Verilator is two-state (Z does not propagate,
// no analog inout delays), so this does NOT model chip propagation delays;
// instead it observes the cycle-accurate control/bus timing at the chip pins
// and verifies the AS6C2016-55BIN margins hold under real traffic. This is the
// dynamic leg of the Finding-8 turnaround audit (structural) + the numeric
// margin report D5 asked for.
//
// What it measures (all sampled at NEGEDGE clk = mid-cycle, after the
// combinational controls have settled, so no glitch artifacts):
//   * DQ ownership: chip lane drive (rd_lo_en|rd_hi_en) and FPGA drive
//     (dq_drive) must NEVER coincide - the two-state-safe form of the analog
//     contention check.
//   * Turnaround ordering (dynamic Finding-8 confirmation):
//       - r2w: the FPGA must not raise dq_drive while OE# is low (a read is
//         active). Structurally safe3 + OE#-high-through-window forbid it.
//       - w2r: OE# must not fall for a read while the FPGA still drives DQ
//         (the FPGA releases at W2 end, one cycle before the earliest read).
//   * tWP: WE# low run width per write pulse, in negedge samples (= machine
//     cycles) -> ns, vs the 45 ns spec.
//
// Analytical margins from the known window structure (1 machine cycle =
// PERIOD_NS) are reported alongside:
//   read access  = PERIOD - tAA   (1-cycle read capture vs 55 ns access)
//   read->write  = PERIOD - tOHZ  (OE# high -> FPGA first drive vs 20 ns)
// The ideal functional model (sram_model_2016) remains the differential-
// equivalence reference; this checker adds only the timing-margin leg.
//
// Specs (ns): tWP 45, tDW 25, tAA 55, tOE 30, tOHZ 20. Machine period 69.8414.
//
`timescale 1ns/1ps
module sram_timing_checker #(
    parameter real PERIOD_NS = 69.8414,  // 2 x PM_HALF (34.9207), 14.31818 MHz
    parameter real T_WP  = 45.0,         // write pulse width (WE# low) min
    parameter real T_AA  = 55.0,         // access time (addr/OE# -> data) max
    parameter real T_OE  = 30.0,         // OE# low -> output valid max
    parameter real T_OHZ = 20.0          // OE# high -> output Hi-Z max
)(
    input  wire clk,          // machine clock (sampled at negedge)
    input  wire enable,       // 1 = measure (TB gates with +TIMING)
    input  wire we_n,         // chip write enable (active low)
    input  wire oe_n,         // chip output enable (active low)
    input  wire dq_drive,     // FPGA driving DQ (scheduler dq_drive_o)
    input  wire rd_lo_en,     // chip lower byte lane driving
    input  wire rd_hi_en      // chip upper byte lane driving
);
    // ---- dynamic stats (TB reads hierarchically for gates + report) ----
    integer overlap_n = 0;    // chip lane + FPGA drive coincide
    integer r2w_viol_n = 0;   // FPGA raised dq_drive while OE# low
    integer w2r_viol_n = 0;   // OE# fell for a read while FPGA still drove DQ
    integer wp_min_cyc = 1000000;
    integer wp_max_cyc = 0;
    integer wp_count   = 0;
    integer wp_run     = 0;   // consecutive negedge samples with WE# low
    reg     oe_n_p = 1'b1;    // previous-negedge OE#
    reg     dq_p   = 1'b0;    // previous-negedge dq_drive

    always @(negedge clk) if (enable) begin
        // DQ ownership: the two drivers must never be on the bus together.
        if ((rd_lo_en | rd_hi_en) & dq_drive) overlap_n = overlap_n + 1;

        // tWP: WE# low run width (negedge samples = machine cycles).
        if (!we_n) begin
            wp_run = wp_run + 1;
        end else if (wp_run != 0) begin
            if (wp_run < wp_min_cyc) wp_min_cyc = wp_run;
            if (wp_run > wp_max_cyc) wp_max_cyc = wp_run;
            wp_count = wp_count + 1;
            wp_run = 0;
        end

        // Turnaround ordering (dynamic Finding-8 confirmation).
        if (dq_drive & ~dq_p & ~oe_n)  r2w_viol_n = r2w_viol_n + 1;
        if (~oe_n & oe_n_p & dq_drive) w2r_viol_n = w2r_viol_n + 1;

        oe_n_p <= oe_n;
        dq_p   <= dq_drive;
    end

    // TB calls this at end-of-run; it prints the dynamic counts + margins.
    task automatic report;
        real rd_acc_margin, r2w_margin, wp_min_ns, wp_margin;
        begin
            rd_acc_margin = PERIOD_NS - T_AA;    // read access (1-cycle capture)
            r2w_margin    = PERIOD_NS - T_OHZ;   // read->write turnaround
            if (wp_count > 0) begin
                wp_min_ns  = wp_min_cyc * PERIOD_NS;
                wp_margin  = wp_min_ns - T_WP;
            end else begin
                wp_min_ns  = 0.0;
                wp_margin  = -1.0;               // no write pulses measured
            end
            $display("TIMING dyn: overlap=%0d r2w_viol=%0d w2r_viol=%0d | tWP pulses=%0d min=%0d cyc (%0.2f ns, margin %0.2f vs tWP %0.0f)",
                     overlap_n, r2w_viol_n, w2r_viol_n, wp_count,
                     wp_min_cyc, wp_min_ns, wp_margin, T_WP);
            $display("TIMING margins: read-access=%0.2f ns (period %0.4f - tAA %0.0f) | read->write=%0.2f ns (period - tOHZ %0.0f) | write->read tOE=%0.0f ns (FPGA releases 1 cyc before earliest read)",
                     rd_acc_margin, PERIOD_NS, T_AA, r2w_margin, T_OHZ, T_OE);
        end
    endtask

endmodule