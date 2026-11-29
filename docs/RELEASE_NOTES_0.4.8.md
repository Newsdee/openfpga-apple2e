# Release notes — 0.4.8 — 2026-11-29

**Raw floppy import: `.dsk` / `.po` disk images load directly and boot,
converted to WOZ on-the-fly.**

Base: 0.4.7-final (main `f376437`) + the DSK→WOZ import feature
(`feature/dsk-woz-mainbase`, worktree `apple2e-pocket-dsk2`).

## What's new

- **Picker slot**: a single raw slot `disk (dsk,do,po)` (dataslot 5,
  extensions `dsk,do,po`) alongside the native `disk (woz)`. Sector
  order is auto-detected from content (ProDOS word-0 boot signature > PO
  VDH > DO VDH), **DOS order is the default** when no evidence is found.
  Re-roll r2: the earlier `disk (po)` dataslot 6 is retired; id 6 remains
  a legacy RTL alias (remembered replays behave exactly like slot 5).
  Host upload contract: `0x0082` (slot + exact 143,360-byte size) →
  image data → `0x008F` (all-complete).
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

## Hardware status (2026-11-29, owner — on the RC bitstream)

- Native WOZ: loads (regression — unchanged path). **PASS**
- **Raw DSK: loads and boots** — the bring-up symptom (raw slots doing
  nothing on the 0.4.6-based build) is gone on this 0.4.7-base build.
  Root cause of the earlier failure is not yet isolated; the serial-debug
  round documented it (`docs/EXPERT_REVIEW_DSK_SERIAL_DEBUG_2026-11-28.md`).
  **PASS**
- `.po` slot: **PASS** — Ultima I (1981) Origin [Single Sided].po
  (143,360 B, no word-0 boot signature) boots. This image exercises the
  detection-override path: the DO-order VDH heuristic fires and the
  converter correctly converts it in DOS order. (Neuromancer disk 1
  .po rejected from the test set: the source image itself is bad —
  unrelated to the core.)

**Re-roll r2 HW test set (pending):** ① **Ultima I (1981) Origin
[Single Sided].po — MUST still boot** (the load-bearing regression:
no word-0 sig, DO-VHD override); ② one signed `.po` (word-0 ProDOS
sig) → ProDOS order; ③ one unsigned `.dsk` (DOS 3.3) → DOS default;
④ `Mini Replay v1.1.po` → expected NOT to boot (owner-accepted
cost; confirms the breakage is contained).

## Release state

- Debug instrumentation off for shipping: `DEVKEY_DIAG=1'b0`
  (dev-key UART + DSK/SSD/SSX serial taps elided; the ~10-ALM storage-side
  debug registers remain, zero-cost, and can be re-exposed if needed).
- **Shipped bitstream r1** (DEVKEY_DIAG=0 tree, commit 060c014, owner
  compile 2026-11-29 15:39, staged to K: 10/10 hash-verified):
  raw rbf `f70bc2c1b50a12…`, rbf_r `699fa49cf6f581d9…`.
  Full detail: `builds/2026-11-29_dskwoz_048/NOTE.md`.
- **Re-roll r2 (compiled 2026-11-29 18:51, HW-verified):** single
  raw-disk slot `disk (dsk,do,po)` (merges `disk (po)` into the raw
  slot; detection-only order, DOS default; 1,293/1,296 library images
  convert identically, owner accepted the 3 no-evidence `.po` cost).
  HW 2026-11-29: woz/dsk/do/po all load and boot (incl. Ultima I).
  See
  `PLAN_RAW_SLOT_UNIFY_2026-11-29.md` for the risk table and the HW
  gate. Bitstream r2: raw rbf
  `5df3237e548dfc9f…`, rbf_r `33c245c719abee3c…` (build ID
  `20261129/00183807/ebdc6bc4`). Quartus: full flow successful, no
  negative slack (r1's marginal mp2 divclk endpoint now +0.334 ns),
  zero new warnings, ALM 12,853 (+39 vs r1, noise class). Details:
  `builds/2026-11-29_rawslot_048r2/NOTE.md`.
- Known STA note: one endpoint at -0.014 ns (Slow 1100mV 85C setup,
  `mp2` PLL divclk, 133.12 MHz; +1.456 in 0.4.7 v6) — all other paths
  positive; full hardware verification passed on this bitstream.
- Instrumented bring-up bitstream (DEVKEY_DIAG=1, superseded, reference
  only): raw rbf `b32beb58e4e1d9ff…`, rbf_r `44bb08457e1ca82d…`.
- On-screen build ID was identical on the r1 and instrumented bitstreams
  (build_id.mif not re-stamped between them) — distinguish r1 by rbf_r
  sha256 (`699fa49c…`). **Resolved in r2**: build_id re-stamped, so the
  r2 on-screen ID is unique.

## Validation (sim, 2026-11-29, this tree)

- `run_tb_dsk_storage.sh`, `run_tb_dsk_woz_conv.sh`,
  `run_tb_dsk_track_encode.sh`: ALL CHECKS PASSED (incl. DOS + ProDOS
  golden byte-exact, wrong-order negative control, overflow/timeout
  paths, legacy slot 6).
- `run_tb_devkey_uart.sh`: ALL CHECKS PASSED (DSK tap decode).
- Full pocket_boot stack: build exit 0 / 0 errors; smoke boot OK.
- EOL clean across all touched files.
