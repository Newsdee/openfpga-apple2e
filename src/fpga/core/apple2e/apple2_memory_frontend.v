//
// apple2_memory_frontend.v - memory-contract abstraction for the Apple IIe
// machine RAM (Versus Stage 2, 2026-12-13; PLAN_MULTI_CORE_2026-12-13.md §3).
//
// Presents the EXACT shipping `apple2e_ram_bank` machine-side port list (the
// drop-in contract characterized in REPORT_RAM_CONTRACT_STAGE1_2026-12-13.md)
// and selects the storage backend at elaboration time:
//
//   BACKEND_SEL = 0  M10K reference - the shipping `apple2e_ram_bank`
//                    (zero logic added: pure pass-through, shipping behavior
//                    byte-identical; SRAM pins tied off internally, exactly
//                    as the current top ties them).
//   BACKEND_SEL = 1  SRAM - `sram_backend` on the board's unused 256 KiB
//                    async SRAM (AS6C2016-55BIN); player_id selects the
//                    128 KiB half (sram_a[16]).
//
// Future backends (sdram_backend per DESIGN_APPLE2_SRAM_RAM_2026-12-13.md,
// MiST SDRAM) slot in here without touching machine/apple2.v or the top.
// The Stage 3 diagnostic core uses BACKEND_SEL=1 with player_id=0; Stage 4
// (two machines) wires player_id 0/1.
//
// Sweep note: both backends take sweep_start (reboot_ctl ram_clear) and
// report sweep_done (-> reboot_ctl clr_done). The SRAM backend's dual-lane
// sweep (ub_n=lb_n=0 clears both 64K banks per cycle) measures 131,074
// cycles - the same duration class as the bank's 131,072+65 - so the stock
// reboot_ctl CLR_TIMEOUT=262,144 fits (progress doc O6 void).
`default_nettype none
`timescale 1ns/10ps
module apple2_memory_frontend #(
    parameter integer BACKEND_SEL = 0
) (
    input  wire        clk,           // machine clock (clk_core_14318)
    // ---- machine bus (bank-identical) ----
    input  wire        m_ram_we,
    input  wire [17:0] m_ram_addr,
    input  wire [7:0]  m_ram_di,
    input  wire        m_ram_aux,
    output wire [15:0] m_ram_do,
    // ---- cold-reset clearing sweep (reboot_ctl) ----
    input  wire        sweep_start,
    output wire        sweep_done,
    // ---- savestate manager access ----
    input  wire        ss_ram_bank,
    input  wire [15:0] ss_ram_addr,
    input  wire        ss_ram_rd,
    input  wire        ss_ram_wr,
    input  wire [7:0]  ss_ram_wdata,
    output wire [7:0]  mgr_ram_rdata,
    // ---- SRAM backend extras (unused, tied off, in M10K mode) ----
    input  wire        player_id,     // sram_a[16]: 0 = A region, 1 = B region
    output wire [16:0] sram_a,
    inout  wire [15:0] sram_dq,
    output wire        sram_oe_n,
    output wire        sram_we_n,
    output wire        sram_ub_n,
    output wire        sram_lb_n
);

    generate
        if (BACKEND_SEL == 0) begin : g_m10k
            apple2e_ram_bank u_bank (
                .clk          ( clk ),
                .m_ram_we     ( m_ram_we ),
                .m_ram_addr   ( m_ram_addr ),
                .m_ram_di     ( m_ram_di ),
                .m_ram_aux    ( m_ram_aux ),
                .m_ram_do     ( m_ram_do ),
                .sweep_start  ( sweep_start ),
                .sweep_done   ( sweep_done ),
                .ss_ram_bank  ( ss_ram_bank ),
                .ss_ram_addr  ( ss_ram_addr ),
                .ss_ram_rd    ( ss_ram_rd ),
                .ss_ram_wr    ( ss_ram_wr ),
                .ss_ram_wdata ( ss_ram_wdata ),
                .mgr_ram_rdata( mgr_ram_rdata )
            );
            // SRAM pins: tied off exactly as the current top does
            assign sram_a   = 17'd0;
            assign sram_dq  = 16'hZZZZ;
            assign sram_oe_n = 1'b1;
            assign sram_we_n = 1'b1;
            assign sram_ub_n = 1'b1;
            assign sram_lb_n = 1'b1;
        end else begin : g_sram
            sram_backend u_sram (
                .clk          ( clk ),
                .player_id    ( player_id ),
                .m_ram_we     ( m_ram_we ),
                .m_ram_addr   ( m_ram_addr ),
                .m_ram_di     ( m_ram_di ),
                .m_ram_aux    ( m_ram_aux ),
                .m_ram_do     ( m_ram_do ),
                .sweep_start  ( sweep_start ),
                .sweep_done   ( sweep_done ),
                .ss_ram_bank  ( ss_ram_bank ),
                .ss_ram_addr  ( ss_ram_addr ),
                .ss_ram_rd    ( ss_ram_rd ),
                .ss_ram_wr    ( ss_ram_wr ),
                .ss_ram_wdata ( ss_ram_wdata ),
                .mgr_ram_rdata( mgr_ram_rdata ),
                .sram_a       ( sram_a ),
                .sram_dq      ( sram_dq ),
                .sram_oe_n    ( sram_oe_n ),
                .sram_we_n    ( sram_we_n ),
                .sram_ub_n    ( sram_ub_n ),
                .sram_lb_n    ( sram_lb_n )
            );
        end
    endgenerate

endmodule
`default_nettype wire
