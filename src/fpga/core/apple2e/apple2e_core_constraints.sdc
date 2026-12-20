#
# apple2e core constraints
#
# Declares the asynchronous clock groups for the Apple IIe core. The four
# apple2e_pll outputs (14.318 / 12.288 / 12.288-90 / 3.072 MHz) are treated
# as separate clock groups (the core pipelines across them with synchronizers),
# as are the two 74.25 MHz main clocks and the bridge SPI clock.
#
# Net names MUST be the internal PLL divclk nets (as Quartus names them in the
# STA report), NOT the core_top wire names - the wire names do not match and
# the async-clock groups silently fail to apply (leaving false cross-domain
# setup/recovery paths on the video domain). Matches the template's SDC
# pattern (ic|mp1|...|general[N].gpll~PLL_OUTPUT_COUNTER|divclk). The 4 PLL
# outputs are general[0]=14.318, [1]=12.288, [2]=12.288-90, [3]=3.072 MHz.
#

set_clock_groups -asynchronous \
 -group { bridge_spiclk } \
 -group { clk_74a } \
 -group { clk_74b } \
 -group { ic|mp1|altera_pll_i|general[0].gpll~PLL_OUTPUT_COUNTER|divclk } \
 -group { ic|mp1|altera_pll_i|general[1].gpll~PLL_OUTPUT_COUNTER|divclk } \
 -group { ic|mp1|altera_pll_i|general[2].gpll~PLL_OUTPUT_COUNTER|divclk } \
 -group { ic|mp1|altera_pll_i|general[3].gpll~PLL_OUTPUT_COUNTER|divclk } \
 -group { ic|mp2|altera_pll_i|general[0].gpll~PLL_OUTPUT_COUNTER|divclk } \
 -group { ic|mp2|altera_pll_i|general[1].gpll~PLL_OUTPUT_COUNTER|divclk }

#
# M0 SDRAM image-storage memory bus (mirrors refs/basicassets core_constraints.sdc):
#   chip clock     = mp2 general[1] (133.12 MHz, 180 deg vs controller)
#   controller clk = mp2 general[0] (133.12 MHz)
# Input delay (chip -> core, DQ) and output delay (core -> chip, command
# pins) use the reference's measured windows; the controller's read capture
# is a 2-cycle (multicycle) path from the chip clock domain.
#
set dram_chip_clk "ic|mp2|altera_pll_i|general[1].gpll~PLL_OUTPUT_COUNTER|divclk"
set dram_cont_clk "ic|mp2|altera_pll_i|general[0].gpll~PLL_OUTPUT_COUNTER|divclk"

set_input_delay -clock $dram_chip_clk -reference_pin [get_ports {dram_clk}] -max 5.9 [get_ports dram_dq[*]]
set_input_delay -clock $dram_chip_clk -reference_pin [get_ports {dram_clk}] -min 0.9 [get_ports dram_dq[*]]

set_output_delay -clock $dram_chip_clk -reference_pin [get_ports {dram_clk}] -max 2.0 [get_ports {dram_cke dram_a* dram_ba* dram_cas_n dram_ras_n dram_we_n}]
set_output_delay -clock $dram_chip_clk -reference_pin [get_ports {dram_clk}] -min -1.0 [get_ports {dram_cke dram_a* dram_ba* dram_cas_n dram_ras_n dram_we_n}]

set_multicycle_path -from $dram_chip_clk -to $dram_cont_clk -setup -end 2

#
# Board SRAM bus (Versus Stage 3, 2026-12-13): AS6C2016-55BIN 256 KiB async
# SRAM on the sram_* pads. Single clock domain: sram_backend launches and
# captures on the 14.318 MHz machine clock = PLL mp1 outclk_0 (TimeQuest
# auto-named divclk net; same reference pattern as the M0 section above;
# actual rate 14.311905 MHz -> period 69.87 ns). The chip is asynchronous,
# so the read path is modeled launch-synchronous: address launch edge ->
# tCO + board fwd + tAA (55 max) + board rev -> data capture edge ONE
# period later. Budget: 69.87 - 64.0 - tSU ~= 5.5 ns of fitter-visible
# slack; the Stage 1 report's ~12-13 ns "net margin" counted tAA against
# the period only - the hardware gate is what proves board reality. Hold on
# sram_dq is structural (the chip cannot re-drive faster than tAA_min after
# the NEXT address change, i.e. never before the capture edge); -min is
# small to avoid false hold reports.
# Write-side chip windows (tWP 45 / tWC 55 / tDW 25) are met structurally:
# we_n low spans >= 1 machine period, the data-first dq leads the WE# fall
# by a full period, address+data are held through commit + 1 cycle. The
# output bounds only keep the pins sane relative to the launch edge.
#
set sram_clk "ic|mp1|altera_pll_i|general[0].gpll~PLL_OUTPUT_COUNTER|divclk"

set_input_delay  -clock $sram_clk -max 64.0 [get_ports sram_dq[*]]
set_input_delay  -clock $sram_clk -min 2.0  [get_ports sram_dq[*]]

set_output_delay -clock $sram_clk -max 8.0  [get_ports {sram_a[*] sram_dq[*] sram_oe_n sram_we_n sram_ub_n sram_lb_n}]
set_output_delay -clock $sram_clk -min -3.0 [get_ports {sram_a[*] sram_dq[*] sram_oe_n sram_we_n sram_ub_n sram_lb_n}]
