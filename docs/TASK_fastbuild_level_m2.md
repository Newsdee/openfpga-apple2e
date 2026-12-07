# TASK — Fast build level: `level_m2` (motherboard + 64K + Disk II/WOZ)

Created 2026-12-04. Local task doc (gitignored by convention; see the header
rules in AGENTS.md for dated/local docs). Companion to the Winnie backward
trace — this is the *infrastructure* that makes the next iteration rounds
(disk write, WOZ stack) cheap.

## 1. Purpose

A second, lean APF build of the core: the Apple IIe **motherboard with the
64K RAM card and the Disk II/WOZ card populated** — nothing else. Target ≈
5.2K ALMs (~28% of 5CEBA4F23C8) vs the shipping build's 14.6K (79%).

Why it earns its place (the test for a level: "can it run software that tells
me something?"):
- It boots real disk software on hardware (unlike a bare-motherboard build,
  which is a dead end) → the **iteration build** for WOZ/disk work.
- It is the **bisection pair** for the full build: full broken, m2 fine →
  the fault is in a full-only card (MB/HDD/OSK) or their wiring; m2 broken →
  machine/WOZ side.
- At ~28% utilization the fitter stops being a placement lottery (cf. the
  Sound Mix M0-margin regression, 2026-12-02) → clean signal for
  timing-sensitive transport/flux iteration.

Explicitly NOT built: bare-motherboard (`m0`) and +64K-only (`m1`) levels.
Their only real value is as Verilator harnesses (we already have the shapes:
`tb_woz_machine`, `tb_pocket_boot`); as Quartus builds they run no meaningful
software. If a bare-machine harness is ever needed it arrives as a Verilator
TB, not a Quartus project (MiSTer ladder precedent: level_neg1/level_0 are
sim-only; Quartus projects start where software runs).

## 2. Design rules (the ones that keep it maintainable)

1. **Adds, never modifies.** The level owns new files only: its top, its
   Quartus project files, its build script, its core JSON set. All leaf
   modules are pulled **unmodified from current main** (the MiSTer LADDER
   rule: "levels pull in unmodified rtl/ modules"). No `#ifdef`s in
   shipping RTL, no stubs.
2. **One top to re-sync.** `level_m2_top.v` is the only derivative file. When
   main changes the ports/wiring of an included leaf, the top is re-synced
   consciously (a single reviewed edit, git-visible) — the only drift in the
   system.
3. **Own project state.** Own `.qpf/.qsf`, own `db/`, own output dir. Never
   touches the shipping project's `db/` (host rule: one Quartus process at a
   time still applies across the host).
4. **Own APF core identity.** The Pocket supports multiple cores on the card;
   the fast build ships as its **own core** so the card's core list is the
   population selector and the two bitstreams can never be confused.
5. **Not a shipping gate.** Shipping = full compile of `apf_apple2`, always.
   The fast build is debug/dev only; its congestion/timing findings do NOT
   transfer to the 79% full build.

## 3. Contents

**Populated (in):**
- Motherboard: `machine/apple2.v` + `wdc65c02` + base RAM + BIOS/font/video
  ROMs + video generator + PDL + speaker (beeper is a motherboard device)
- Card: 64K RAM — `apple2e_ram_bank`
- Card: Disk II/WOZ — `disk_ii_woz` (+ `flux_drive`, `woz_floppy_controller`,
  `woz_bram`, `woz_cell525`, `disk_ii_rom`) + transport (`sdram_storage`,
  `sdram_word_owner`, `sdram_sector_fetch`, `sdram_woz_transport`,
  `woz_mount_ctl`, `dsk_woz_conv`)
- Platform (mandatory APF contract): `core_bridge_cmd` + `mf_datatable`,
  `apf_stream_video`, `apf_stream_proto_pll`, `apple2e_sdram_pll`,
  bridge/pad peripherals, `io_sdram_pocket`
- Debug: `woz_status_overlay` (leave `WOZ_DBG=1` in this build — it's the
  debug core; the line is nearly free here)
- Audio: silent I2S tie-off (no MB/HDD/floppy sound engines in this build)

**Unpopulated (out):** Mockingboard (2×YM2149+2×6522, ~718 ALMs),
HDD (`hdd`+`hdv_bridge`+`hdv_seek_sound`, ~700), OSK/a2o stack
(`apple2e_osk` incl. a2o loader/text-cache/game-ctrl, hid_to_ps2,
virtual_keyboard_*, ~3.4K), savestates (`savestate_*`), audio engines.

Base-16K vs 64K-card module ownership: **out of scope for this task** —
it only matters if/when the core is refactored to an explicit
motherboard+cards layout (owner decision 2026-12-04: not now).

## 4. Core identity (owner decision 2026-12-04: Pocket alternate-core)

- Core dir: `Cores/Newsdee.Apple2eBareBone/` (display name e.g.
  "Apple2e BareBone (dev)" in its `core.json`).
- Own `core.json` (reduced `CONF_STR`), `data.json` (mount + memories only),
  `interact.json` (**only options the fast build actually decodes** — no
  MB/HDD/OSK/sound-mix options; the OSD must not offer knobs that do
  nothing), `video.json`/`input.json`/`audio.json` as minimal as the
  framework allows.
- Own `bitstream.rbf_r`. Coexists with `Newsdee.Apple2e/` on the card; the
  Pocket core list is the switch.
- Staging: both core folders live in the same `sd_root` / `K:` tree; the
  fast core gets its own staging copy step (extend, don't fork, the existing
  staging procedure).
- Cross-check gate: the fast `core.json` CONF_STR options must match the
  status-bit decodes in `level_m2_top.v` (same discipline as
  `tools/osd_alloc.py` for the shipping core — adapt or hand-verify).

## 5. Build + gates

- Project: `fast/level_m2/level_m2.qpf` + `.qsf` (device
  `5CSEBA4F23C8`, same family settings as the shipping project),
  `build_fast.sh` (MSYS2 wrapper around `quartus_sh --flow compile`
  with its own output dir; owner runs compiles per repo convention).
- Gates after compile:
  1. Flow Successful + A&S 0 errors.
  2. Fit summary: expect ~5.2K ALMs / ~28% (record actual).
  3. `tools/python/ram_bank_map_check.py` against the fast map report
     (the 64K card IS in this build — the gate applies unchanged).
  4. `tools/python/rbf2rbf_r.py` → `bitstream_apple2barebone.rbf_r`.
  5. Stage core folder to `sd_root/Cores/Newsdee.Apple2eBareBone/` + copy to
     `K:`, verify hashes (same verify procedure as the shipping core).
  6. Record compile wall time vs the last full compile (the speedup number
     this whole task exists to measure).

## 6. Hardware validation (first run)

- Pick the fast core on the Pocket; it must boot a **known-good** disk image
  (one that works on shipping 0.4.9) and reach its normal screen.
- The `woz_status_overlay` line must be visible (T/C/S/B/R/M/A).
- Winnie on the fast core is **expected to still fail** identically — it is a
  WOZ-stack bug, and the WOZ stack is in this build. The fast build is for
  *iteration speed*, not a different behavior.
- Reverting/abandoning the level = delete the core folder + the `fast/` dir;
  nothing else is touched (rule 1).

## 7. Sequencing

- NOT now: the `WOZ_DBG=1` diagnostic compile (shipping revision) is in
  flight and the Winnie hardware test comes first.
- Next: after the Winnie debug round is extracted from the Pocket, build
  `level_m2` and use it as the workbench for the disk-write plan
  (`docs/PLAN_DISK_WRITE_2026-12-02.md`).
