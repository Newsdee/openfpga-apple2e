# Release notes — 0.4.8 (RC) — 2026-11-29

**Raw floppy import: `.dsk` / `.po` disk images load directly and boot,
converted to WOZ on-the-fly.**

Base: 0.4.7-final (main `f376437`) + the DSK→WOZ import feature
(`feature/dsk-woz-mainbase`, worktree `apple2e-pocket-dsk2`).

## What's new

- **Picker slots**: `disk (dsk)` (dataslot 5, 16-sector/track DOS order)
  and `disk (po)` (dataslot 6, 1-sector/track ProDOS order) alongside the
  native `disk (woz)`. Host upload contract: `0x0082` (slot + exact
  143,360-byte size) → image data → `0x008F` (all-complete).
- **In-flight conversion**: raw image lands in the scratch region
  (0x40000..), is converted track-by-track (DOS or ProDOS order) into a
  pulsed WOZ stream while the machine keeps running, and is published to
  the WOZ engine only after a full verified drain. The mounted image then
  behaves exactly like a native `.woz` (same engine, same fetch path,
  on-screen drive status, drive sound).
- **Priority discipline**: conversion runs at the lowest bus priority; a
  mounted drive's fetches always win, so a loaded disk is never starved.
- **Scope (v1)**: 143,360-byte (35×16-sector / 35×1-sector) images only —
  no 13-sector or 40-track disks, no write-back.

## Hardware status (2026-11-29, owner)

- Native WOZ: loads (regression — unchanged path).
- **Raw DSK: loads and boots** — the bring-up symptom (raw slots doing
  nothing on the 0.4.6-based build) is gone on this 0.4.7-base build.
  Root cause of the earlier failure is not yet isolated; the serial-debug
  round documented it (`docs/EXPERT_REVIEW_DSK_SERIAL_DEBUG_2026-11-28.md`).
- `.po` slot: **pending test** (RC stays RC until it passes).

## RC state

- Debug instrumentation reverted for shipping: `DEVKEY_DIAG=1'b0`
  (dev-key UART + DSK/SSD/SSX serial taps elided; the ~10-ALM storage-side
  debug registers remain, zero-cost, and can be re-exposed if needed).
- Candidate bitstream (instrumented bring-up build, for reference only —
  NOT the RC binary): raw rbf `b32beb58e4e1d9ff…`, rbf_r
  `44bb08457e1ca82d…` (2026-11-29 09:06 compile, DEVKEY_DIAG=1).
- **RC compile pending**: one owner Quartus compile of the reverted tree
  (QPF `src/fpga/apf/apf_apple2.qpf`), then stage + verify as 0.4.8.

## Validation (sim, 2026-11-29, this tree)

- `run_tb_dsk_storage.sh`, `run_tb_dsk_woz_conv.sh`,
  `run_tb_dsk_track_encode.sh`: ALL CHECKS PASSED (incl. DOS + ProDOS
  golden byte-exact, wrong-order negative control, overflow/timeout
  paths, legacy slot 6).
- `run_tb_devkey_uart.sh`: ALL CHECKS PASSED (DSK tap decode).
- Full pocket_boot stack: build exit 0 / 0 errors; smoke boot OK.
- EOL clean across all touched files.
