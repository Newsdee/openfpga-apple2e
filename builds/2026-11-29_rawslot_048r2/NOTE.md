# Build note — 0.4.8 re-roll r2 (single raw-disk slot) — 2026-11-29

**Tree:** `feature/rawslot-unify` @ `76c88f4` (worktree
`apple2e-pocket-rawslot`, base main `efed5b9` = 0.4.8 r1 content).

**Change:** `disk (po)` merged into `disk (dsk)` (slot 5, extensions
`dsk,do,po`); slot 6 removed from data.json (legacy RTL alias retained).
Sector order = content detection only, DOS default
(`prodos_gen_74 <= 1'b0` in `sdram_storage.v`). Owner-accepted cost: the
3 no-evidence `.po` images (Mini Replay v1.1.po + 2x Captain Goodnight)
may no longer boot if truly ProDOS-order; 1,293/1,296 library images
convert identically to r1. `PLAN_RAW_SLOT_UNIFY_2026-11-29.md`.

## Sim gates (all pass, this tree)

tb_dsk_storage 7/7 (incl. rewritten case G: slot 6 -> DO default, golden
`marker_woz_poasdos.hex`), tb_dsk_woz_conv 6/6, tb_dsk_track_encode 3/3,
tb_devkey_uart, pocket_boot smoke (SMOKE BOOT OK: frames=10 mt=1
crc=74EA1324 t=217 ms, exit 0).

## Quartus (owner compile, full flow, 2026-11-29 18:41-18:51)

- A&S: Successful. W1 RAM-inference gate PASS (u_ram_bank = 2x64KiB
  M10Ks, no 276007).
- Fitter: Successful. ALM 12,853 / 18,480 (70%) — r1 was 12,814 (+39,
  packing-noise class; the tied-off prodos_gen logic is trivial).
  Registers 14,438 (r1 14,463), RAM blocks 203/308 (same), DSP 32, PLL 2.
- STA: **no negative slack anywhere.** Worst: Slow 1100mV 85C setup on
  the `mp2` PLL divclk at **+0.334 ns** — r1's known marginal endpoint
  (-0.014 ns) is positive this round.
- Warnings: the same 10 pre-existing (10268) mixed-assignment infos as
  r1 (vga_controller x3, woz_floppy_controller, pdl_timer, io_sdram,
  io_sdram_pocket, hdv_seek_sound, flux_drive, disk_ii_woz). **Zero new.**
- Assembler: Successful, RBF generated.

## Bitstream hashes (r2)

| artifact | sha256 |
|---|---|
| raw `apf_apple2.rbf` (1,785,652 B) | `5df3237e548dfc9f088c17f7e0a3915ecd99b9df03be165417f00874819127e9` |
| packed `bitstream.rbf_r` (1,789,596 B) | `33c245c719abee3c6d603b3d7cfac6d361a2cfeb0478de6581d953ec6eb41f82` |

r2 on-screen build ID: `20261129 / 00183807 / ebdc6bc4` (re-stamped by
the owner at compile time; unique vs r1's `00085410 / 27d3acd2`).

r1 bitstream preserved (backup, do not re-release as 0.4.8):
rbf_r `699fa49cf6f581d9…` at
`apple2e-pocket-dsk2/sd_root/Cores/Newsdee.Apple2e/bitstream.rbf_r` and
`apple2e-pocket/sd_root/Cores/Newsdee.Apple2e/bitstream.rbf_r` (plus
inside the roll-1 `Apple2e_Pocket_0.4.8.zip`).

## Staging

- `sd_root/Cores/Newsdee.Apple2e/` (this worktree): bitstream.rbf_r +
  single-slot data.json + 8 other core files.
- K:\Cores\Newsdee.Apple2e\ : **10/10 hash-verified** (2026-11-29 18:5x).

## Pending (HW gate, then release re-cut)

1. **Ultima I (1981) Origin [Single Sided].po — MUST still boot**
   (no word-0 sig; DO-VHD override — the load-bearing regression).
2. One signed `.po` (word-0 ProDOS sig) -> ProDOS order.
3. One unsigned `.dsk` (DOS 3.3) -> DOS default.
4. `Mini Replay v1.1.po` -> expected NOT to boot (accepted cost;
   confirms the breakage is contained).

Pass -> re-cut `Apple2e_Pocket_0.4.8.zip` (same name, replaces roll 1)
-> owner replaces the GitHub 0.4.8 asset -> merge
`feature/rawslot-unify` to main.
