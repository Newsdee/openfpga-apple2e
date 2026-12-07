# 0.4.8 RC build — DSK/WOZ import

State 2026-11-29 (RC compiled, staged, pending HW verification):
- Tree: worktree apple2e-pocket-dsk2, branch feature/dsk-woz-mainbase
  (base main f376437 = 0.4.7-final), RC state committed as 060c014
  ("dsk import: 0.4.8 RC ... (debug off)").
- core.json: 0.4.8 / 2026-11-29; CHANGELOG + RELEASE_NOTES_0.4.8.md written.
- DEVKEY_DIAG reverted to 1'b0 (shipping); stp1.stp identical to 0.4.7.

## RC bitstream (owner compile 2026-11-29 15:39, A&S/Fitter/Assembler OK)
- raw rbf  sha256 f70bc2c1b50a1273fd63fb02338457b776858f3bcf1e8f7134a5fa11ed9ea13e
- rbf_r    sha256 699fa49cf6f581d951b8b89e6d3cf23a8d115170c009a1ed506d6259bc80c966
  (packed with tools/python/rbf2rbf_r.py; raw = src/fpga/output_files_apple2e/apf_apple2.rbf,
  1,789,596 B; also saved to sd_root/Cores/Newsdee.Apple2e/bitstream.rbf_r)
- Fit: 12,814 ALM (69%), 14,463 reg, 203 RAM blk (66%), 32 DSP (48%), 2 PLL.
  (0.4.7 v6: 12,112 ALM / 13,588 reg / 202 RAM — DSK delta +702 ALM, +1 RAM.)
- **STA flag (new vs 0.4.7 v6):** Slow 1100mV 85C setup on
  `ic|mp2|altera_pll_i|general[0].gpll~PLL_OUTPUT_COUNTER|divclk`
  (133.12 MHz, 7.512 ns period) = **-0.014 ns** (1 failing endpoint, TNS -0.022);
  same corner/clock in 0.4.7 v6 was +1.456. All other corners/clocks positive
  (tightest on this clock: +0.037, +0.332). Watch item for release sign-off:
  if a clean STA is wanted, a fitter re-run (fresh seed) is the cheap first move.
- **build_id stamp caveat:** build_id.mif was not re-stamped between the two
  2026-11-29 builds — on-screen ID (20261129 00085410) is IDENTICAL for the
  instrumented and RC bitstreams. Distinguish them by rbf_r sha256 only.

## Staged to K: 2026-11-29 16:0x — 10/10 hash-verified (replaced instrumented bring-up)
| file | sha256 (first 16) |
|---|---|
| audio.json | 1a8e9949d2c5c251 |
| bitstream.rbf_r | 699fa49cf6f581d9 |
| core.json | a2cfc688a3802e6b |
| data.json | 167b773e37059383 |
| icon.bin | 8a4e5d98fc9057bd |
| input.json | 4034097f5502c5be |
| interact.json | 052ea6775c1a30cd |
| interact_beeper_swap.json | 0caf1ccdd5a62d21 |
| variants.json | 1b8db49cd4fca13f |
| video.json | 830f832beced1056 |

## Bring-up bitstream (DEVKEY_DIAG=1, superseded by RC — reference only)
- raw rbf sha256 b32beb58e4e1d9ff7c24d849727d971208cb989320001a405341ed0bc03c5d5a
- rbf_r  sha256 44bb08457e1ca82dbf870b6edb5151b84f174930786c5bc22d43afccd72f2fba
- HW result on it (owner 2026-11-29): native WOZ + raw DSK both load; .po pending.
- Detail: builds/2026-11-29_dskserial_dbg/NOTE.md

## Hardware verification (2026-11-29, owner, on THIS RC binary) — ALL PASS
1. Native WOZ: loads (regression re-confirmed on the RC binary). PASS
2. Raw DSK: loads and boots. PASS
3. `.po` slot 6: **PASS** — Ultima I (1981) Origin [Single Sided].po
   (143,360 B, no word-0 signature; DO-order VDH at 0xB00 fires the
   detection override -> converted in DOS order -> boots). Neuromancer
   disk 1 .po excluded: source image itself is bad, not a core fault.

## Closed (0.4.8 released)
- STA flag (-0.014 ns, mp2 divclk) noted in release notes as a known
  marginal path; passed full hardware verification on this bitstream.
- feature/dsk-woz-mainbase merged to main as 0.4.8.
