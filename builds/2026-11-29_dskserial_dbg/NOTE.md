# DSK serial-instrumented build (2026-11-29)

Instrumented DSK hardware-debug bitstream per the expert review
(`docs/EXPERT_REVIEW_DSK_SERIAL_DEBUG_2026-11-28.md` §8-9): reworked DSK
trace (per-generation flags, accepted-word progress, first/last scratch
addresses, frozen converter terminal state, separate eject/mount/LBA-0
records). DEVKEY_DIAG=1 (dev-key dongle + serial 115200 8N1 required for
the trace; without the dongle the core runs normally, diag is inert).

## Build
- Worktree: `E:\MiSTer\Apple-II_FPGAdev\apple2e-pocket-dsk2` (branch
  `feature/dsk-woz-mainbase`, base main f376437 = 0.4.7-final RTL).
- Owner Quartus compile: 2026-11-29 09:06 (Fitter + Assembler Successful).
- raw rbf: `src/fpga/output_files_apple2e/apf_apple2.rbf`
  sha256 `b32beb58e4e1d9ff7c24d849727d971208cb989320001a405341ed0bc03c5d5a`
- packed `bitstream.rbf_r` sha256
  `44bb08457e1ca82dbf870b6edb5151b84f174930786c5bc22d43afccd72f2fba`

## Card (staged to K: 2026-11-29, 10/10 files hash-verified)
| file | sha256 (first 16) |
|---|---|
| audio.json | 1a8e9949d2c5c251 |
| bitstream.rbf_r | 44bb08457e1ca82d |
| core.json | 0818f779c5691b17 |
| data.json | 167b773e37059383 |
| icon.bin | 8a4e5d98fc9057bd |
| input.json | 4034097f5502c5be |
| interact.json | 052ea6775c1a30cd |
| interact_beeper_swap.json | 0caf1ccdd5a62d21 |
| variants.json | 1b8db49cd4fca13f |
| video.json | 830f832beced1056 |

**Card flip:** this replaced the mainline 0.4.7 v6 core on K:
(v6 `bitstream.rbf_r` = `962f654ad3b8…`, still backed up in the main repo at
`apple2e-pocket/builds/2026-11-28_hdvloadind_047/`). To restore the
shipping core later, re-stage from the main repo's
`sd_root/Cores/Newsdee.Apple2e/` + that build dir's v6 rbf_r.

## DSK line format (new, 32 chars)
`DSK <w0> <w1> <w2>` — field map in `src/fpga/core/apple2e/sdram_storage.v`
(dbg_dsk comment) and the expert-review doc §9. Clean raw DSK load
expectations: w1 = `088C0019`-class (acc_words=0x8C00=35840, first=0x08
=0x40000, last=0x19=0x62FFC); w0 raw_id_g=5 (slot 5), size_top=0x23;
w2: zero-size EJECT rise then nonzero MOUNT rise (size 0x39) then LBA-0.
A reboot is NOT proof of mount — read w2.

## Hardware test (reviewer-prescribed order)
1. Raw DSK first, **no floppy mounted**.
2. Native MiniReplay WOZ → raw MiniReplay DSK on the same build.
3. `.po` on slot 6.
