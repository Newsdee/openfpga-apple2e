# Versus variant-branch sync rules

Decision 2026-12-23 (owner): **one repo, `versus` as a long-lived variant
branch** - NOT a separate repository yet. Measured basis: since the common
base, versus touched 43 files and main touched 59, and the overlap was
**exactly one file** (`src/fpga/core/apple2e/apf_stream_video_top.v`).
Zero overlap in `machine/` (byte-pinned), `src/fpga/apf/` (shell), and
`src/fpga/core/woz/`. A branch already provides the isolation a split
would buy; a split would sever the donor-pinning discipline for no gain.

## Rules

**R1 - Shared surface stays byte-identical.** `machine/**`,
`src/fpga/apf/**`, `src/fpga/core/woz/**` are pinned (donor:
`../Apple-II_MiSTer/rtl`, NOTICE.md provenance per file). Versus never
edits them; mainline fixes flow in via merges.

**R2 - Divergence lives in versus-only files or gated blocks.** New
modules (`versus_core_top.v`, `versus_score_*.v`, `vs_sector_arbiter.v`,
SRAM-arbitration stack) and `ifdef VERSUS_*`-gated instantiations in
shared files (pattern: unconditional module + gated instantiation, as in
`vs_sector_arbiter` / `VERSUS_SCORE`). When versus MUST edit a shared
file (e.g. `apf_stream_video_top.v` - RAM_BACKEND generate block), keep
the edit minimal, region-local, and listed in R6.

**R3 - Merge procedure (main -> versus).**
1. Protect uncommitted work first: any dirty tracked file main also
   touches must be compared against `origin/main` (identical -> discard;
   separate work -> copy aside to a backup dir, restore after the merge).
2. `git merge origin/main`; resolve conflicts (expect few - R2 keeps the
   surfaces disjoint).
3. Post-merge gates, in order:
   - `tools/dev/check_machine_sync.sh` (with the R5 known-result table);
   - q17 twin freshness (built into the same script - regen check);
   - versus TB set: `run_tb_versus_score_tap.sh`, `run_tb_versus_score_ov.sh`,
     SRAM/arbiter gates (`run_tb_sram_*.sh`, `run_tb_versus_4*.sh`), and the
     integration gate `run_tb_versus_top_boot.sh` with
     `WOZ=1 DP=1 SCORE=1 VS_EXTRA="+define+VERSUS_SBS"`;
   - hand the owner a compile only after the sim gates pass (Quartus 17
     parses `.v` as Verilog-2001 - see repo AGENTS.md traps section).

**R4 - Versioning.** Versus does NOT share `Newsdee.Apple2e` version
numbering. It ships the full switchable core variant
`sd_root/Cores/Newsdee.Apple2eVersus/` (shortname `Apple2eVersus`,
`0.5.2-versus-dev` line, own bitstream/manifests, tracked since `78d7c2b`;
`bitstream.rbf_r` untracked per convention). Deploy with
`tools/dev/stage_versus_deploy.sh` (stages bitstream + interact.json as a
contract pair, hash-verifies every mirror and the card).

**R5 - check_machine_sync.sh known results (NOT regressions).** As of
2026-12-23 the script reports:
- `DIFFERS machine/osk/virtual_keyboard_controller.sv`,
  `..._overlay.sv` - DOCUMENTED intentional deviations (see
  `machine/osk/NOTICE.md`; the script reporting them is by design).
- `DIFFERS machine/osk/joy_to_key.v` - EOL-ONLY artifact (content in sync;
  the script's byte-level `cmp` trips on CRLF worktree vs LF donor copies).
- `DIFFERS machine/video/video_pipeline.sv`, `..._vga_controller.v` -
  PRE-EXISTING drift (donor moved ahead; not merge-introduced; main-repo
  follow-up, same drift expected in `apple2e-pocket-main`).
Anything ELSE differing = real drift: stop and classify before merging on.

**R6 - Shared-file edit inventory (versus side).** Files versus has
modified that main also owns (conflict-prone on future merges):
- `src/fpga/core/apple2e/apf_stream_video_top.v` - RAM_BACKEND generate
  block (Stage 3, 2026-12-13); auto-merged cleanly against main's a2o
  changes at `c181d32`.
- `src/fpga/apf_apple2.qsf` - VERSUS_* macro block + source registrations
  (main has not touched the qsf since the base; keep versus qsf edits
  region-local to the macro/source blocks).
- `sdram_storage.v`, `apple2_memory_frontend.v`, `sram_*.v` - versus SRAM
  arbitration work; if main later touches them, treat as a real conflict.

**R7 - Split trigger.** If versus work begins to REQUIRE deliberate
deviation in byte-pinned `machine/` files (e.g. per-machine OSK layouts or
pad mapping inside `machine/osk/*`, `joystick_input.sv`, `apple2.v`),
R1/R5 stop being true and the sync gates become a liability - revisit a
dedicated repo at that point: seed from the current tree, keep a
cross-repo sync checker (precedent: `check_mirror_sync.sh` mirrors OSK
files between two repos today), carry NOTICE.md provenance. Input-handling
refinement (owner next step, 2026-12-23) must be scoped against the
pinned-file list BEFORE implementation.

**R8 - Known tooling bugs (workarounds until fixed, owner-approved fix
pending).** `tools/dev/check_machine_sync.sh`: (a) donor path
`../../Apple-II_MiSTer/rtl` is wrong for this layout (donor lives at
`../Apple-II_MiSTer/rtl` from the repo root); (b) the script `cd`s to its
own directory, so a fixed copy must run from `tools/dev/`, not `/tmp`;
(c) byte-level `cmp` is EOL-sensitive (R5 joy_to_key case). The same bugs
exist in the main repo's copy.

## History snapshot

- Base (merge-base with main): `f589798`.
- Versus stack: `fca96d7` (dual-machine core + WOZ) ... `1399794`
  (Quartus 10200 fix + VERSUS_DUALPLAY; HW-verified 2026-12-23: WOZ loads,
  both machines run independently).
- `c181d32` = merge of `origin/main` (a2o-v3 lineage, 14 commits) into
  versus; `78d7c2b` = variant manifests tracked.
- Branch pushed to `origin/versus` (github.com/Newsdee/openfpga-apple2e);
  a future PR-to-main or repo migration must account for the a2o-v3
  content (now merged in via `c181d32`).
