# PLAN - `level_m2` barebones Pocket build: implementation plan v3

Created 2026-12-04. Revised 2026-12-05 after review and owner confirmation:
**barebones first; Winnie debugging is a separate, later task.**

### v3.1 revision note (2026-12-05, owner decision: "clean checkout, keep it simple")

**The derivative base is a clean checkout of `main` (tip `80a06af`), NOT the
dirty working tree.** This supersedes the §3.1 "captured working tree, NOT a
clean checkout" wording for this implementation. Consequences:

- The base has **no mouse** (`apple_mouse_in`/`applemouse` were untracked WIP)
  and **no `woz_status_overlay`** (untracked WIP). So the §1 "WOZ diagnostic
  overlay, explicitly enabled in the lite project" and the §4/§6 `WOZ_DBG=1`
  lines are **not applicable** to this derivative: the overlay is absent from
  the clean base. The derivative is built overlay-free. If the owner wants the
  overlay, it must be copied in from the main-folder WIP as an explicit add.
- The implementation lives in a dedicated worktree
  (`apple2e-pocket-levelm2`, branch `level_m2`) so the dirty main-folder tree
  is untouched. All `fast/level_m2/` additions and the
  `sd_root/Cores/Newsdee.Apple2eBareBone/` manifests are in that worktree.
- The §3.1 source snapshot is of the **clean `main` working tree** (branch
  `level_m2`, HEAD `80a06af`); `fast/level_m2/capture_snapshot.sh` is
  reproducible and re-run after any input change.

Everything else in this plan stands.

### v3.2 scope change (2026-12-05, owner: "keep USB keyboard + joy2key, only remove the OSK video (heavy) - we need keys to operate")

The `apple2e_osk` module does TWO jobs:
1. **Keyboard path (light):** docked USB HID keyboard (type-4 reports, cont3 slot) -> `hid_to_ps2` -> `virtual_keyboard_controller` -> `keyboard` -> machine `K`/`akd`/`reads`. This is what makes the core operable.
2. **On-screen video overlay (heavy):** `virtual_keyboard_overlay` + `apple2_font_rom` + `a2o_game_ctrl` + `a2o_text_cache`. This is the "heavy OSK" to remove.

**New removal/keep set (supersedes the §1 table's OSK/joy_to_key rows):**
- KEEP the keyboard path (`hid_to_ps2` + `virtual_keyboard_controller` + `keyboard`) so the core is operable via the docked USB HID keyboard.
- KEEP `joy_to_key` (owner wants it) - it feeds `j2k_key_code`/`j2k_key_press` into the keyboard path.
- REMOVE the OSK on-screen video overlay (`virtual_keyboard_overlay` + `apple2_font_rom` + `a2o_game_ctrl` + `a2o_text_cache`).
- The other plan removals stand: `a2o_loader` (feeds the removed game panel), `hdv_seek_sound`, `hdd`.

**Strategy (respects "adds, never modifies"):** the derivative does NOT instantiate the full `apple2e_osk`. It instantiates a NEW add-only module `apple2e_kbd.v` that wires `hid_to_ps2` + `virtual_keyboard_controller` + `keyboard` (the keyboard path) and omits the video overlay. The shipping `apple2e_osk.v` is left unmodified.

**Boundary impact of the new scope:**
- Machine `.K`/`.akd`/`.reads` now come from `apple2e_kbd` (not `apple2e_osk`).
- Machine `.GAMEPORT` `open_apple`/`closed_apple` bits come from `apple2e_kbd`'s `keyboard` outputs (preserved, not tied off).
- The OSK `video_out`/`video_rgb24` overlay is GONE - the video pipeline uses the machine's native video directly (no OSK compositing). `osk_visible`/`osk_cmd_reset` no longer exist.
- The `a2o_*` game-panel nets (`a2o_valid`/`a2o_page_count`/`a2o_byte_busy`/`a2o_pub_toggle`/`a2o_page_idx`) are GONE with the game panel; `a2o_loader` is removed.

## 0. Authority and assignment boundary

Read [AGENTS.md](../AGENTS.md) and [README.md](../README.md) first.
This is the authoritative implementation specification for `level_m2`.
The [original TASK](TASK_fastbuild_level_m2.md) supplies motivation only:
its silence/no-savestates scope, 64K shorthand, CONF_STR references, device
spelling and build instructions are superseded here. The
[Winnie continuation](TASK_winnie_level_m2_continue_2026-12-05.md) is NOT
an execution prerequisite or part of this assignment.

**Coding-agent deliverable:** implement the isolated build and pass the
pre-Quartus gates, then stop at a compile-ready handoff. Do not launch
Quartus or deploy to a card without explicit owner authorization.
**Owner acceptance:** compile, package, deploy explicitly, and test on Pocket.
Do not call the workbench hardware-accepted before those checks pass.

No Winnie reproduction, idealized disk decoder, first-divergence tracing,
game-specific fix, or disk-write implementation belongs in this task.
Do not alter retained RTL to fix pre-existing diagnostic or disk behavior.

## 1. Frozen scope

Build a reduced development core, not the smallest possible Apple II:
`Newsdee.Apple2eBareBone`, independent of the shipping core on the same card.

| Keep unchanged | Remove from the derivative |
|---|---|
| Apple IIe machine, forced 65C02 selection, ROMs and existing memory map | Mockingboard and its YM2149/VIA stack |
| **128 KiB RAM: 64 KiB main + 64 KiB auxiliary**, existing `ramcard` logic | HDD, HDV bridge, HDD ROM and seek sound |
| Existing q17 video pipeline and Pocket video output | OSK renderer/controller, keyboard/HID and joy-to-key stack |
| Disk II/WOZ and current single-block SDRAM transport | A2K/A2O profile loader/cache/control machinery |
| Raw DSK/DO/PO conversion and mount/reboot handling | SDRAM diagnostic overlay |
| Joystick/paddles and their synchronization | Menu entries and input labels for removed features |
| Speaker and floppy sound | |
| Savestates, freeze handshake, RAM and SDRAM access paths | |
| WOZ diagnostic overlay, explicitly enabled in the lite project | |
| Mandatory APF bridge, datatable, PLL, pad and output infrastructure | |

Retained leaves include `apple2`, CPU dependencies, `apple2e_ram_bank`,
`disk_ii_woz`, `flux_drive`, `woz_floppy_controller`, `woz_bram`,
`woz_cell525`, `disk_ii_rom`, `sdram_storage`, `sdram_word_owner`,
`sdram_sector_fetch`, `sdram_woz_transport`, `woz_mount_ctl`, `dsk_woz_conv`,
`dsk_track_encode`, `slot_fifo`, `disk_store`, `disk_verifier`,
`ram_sweep_ctl`, `reboot_ctl`, joystick/paddle modules,
`savestate_bridge/manager/slot`, `speaker_i2s`, and `floppy_sound`.
Confirm the complete dependency closure; this list is not a replacement
for checking the elaborated design.

No RAM reduction, CPU replacement, new disk transport, motherboard/cards
refactor, general feature-configuration framework, or `m0`/`m1` projects.
Keep retained debug helpers at their existing settings except `WOZ_DBG=1`.

Savestates are machine checkpoints, NOT floppy checkpoints: they do not
restore WOZ angular/sequencer state, in-flight transfers or image contents.
Test at a quiescent checkpoint before a fresh disk command. A restore does
not undo a disk write.

## 2. Work order and gates

| Step | Deliverable | Exit gate |
|---|---|---|
| A - Capture and inspect | Source snapshot, complete removal-boundary table, named acceptance fixtures | No unresolved wiring or input decisions |
| B - Create isolated project | Generator, derivative, project, ROM staging, manifests and build wrapper | Deterministic generation; source/path/parameter checks pass |
| C - Validate retained behavior | Isolated full/lite simulation targets and results | Lint/static checks and functional gates pass |
| D - Compile-ready handoff | Exact commands, source hashes, results and remaining risks | Agent stops; Quartus and hardware remain explicitly unverified |
| E - Owner acceptance | Coherent compile, package, hardware results and rebuild measurements | Hardware accepted separately from build-speed assessment |

Do not skip a gate or weaken it to make progress. Report a blocked gate
with its evidence and the specific decision or prerequisite needed.

## 3. Step A: capture the source and acceptance contract

1. Record branch, HEAD, `git status`, and SHA-256 hashes of the actual
   working-tree sources, QSF/QIP/SDC dependencies, ROMs and source manifests.
   **(v3.1: the base is a clean `main` checkout — see the v3.1 revision note —
   so "shipping source" = the clean `main` working tree, branch `level_m2`,
   HEAD `80a06af`; the mouse and `woz_status_overlay` WIP are absent.)**
   Preserve all unrelated changes; unexpected changes to an input require
   review and a new snapshot, not silent regeneration.
2. Trace each removed block's boundary. Record signal, direction, width,
   clock/reset domain, current driver, surviving consumers and replacement.
   Preserve clock enables, reset sequencing, CDC handshakes, RAM latency
   and assignment ordering on retained paths.
3. Select a named known-good WOZ fixture and raw-image fixture; record
   paths, SHA-256, settings, reset/mount/input sequence, observable software
   milestone, timeout, and required disk-trace coverage. Do not use Winnie
   as an acceptance fixture.
4. Resolve keyboardless operation BEFORE implementation. The default is
   no keyboard path: choose fixtures that reach boot, remount/read and
   save/restore/read checkpoints without typing (APF menu actions and
   retained joystick controls may be used). A simulation-only injected
   keypress does not establish hardware usability. If suitable fixtures
   are unavailable, ask the owner to approve a minimal existing input
   path and update this scope; do not silently restore the full OSK or
   defer the decision until hardware testing.

### Required boundary corrections

Directions below are relative to `apple2` unless stated otherwise.
This is the verified starting set, not the complete removal-boundary audit.

| Signal | Direction / width | Required treatment |
|---|---|---|
| `K`, `AKD` | Inputs, 8 / 1 bits | `8'h00`, `1'b0` with no keyboard |
| `READ_KEY`, `AN`, `STB`, `PDL_STROBE` | Outputs, 1 / 4 / 1 / 1 bits | Never tie to constants; preserve surviving consumers, especially paddle timing; unused outputs may be open |
| `CPU_WAIT` | Input, 1 bit | `1'b0` after removing the HDD wait source |
| `STALL` | Input, 1 bit | Preserve `ss_stall` from the savestate manager |
| `machine_ce` | Input, 1 bit | Preserve `ss_machine_ce`; never force high with savestates retained |
| `ss_*`, `cpu_frozen` | Mixed directions | Preserve full manager/machine handshake and widths |
| `IRQ_n`, `NMI_n` | Inputs, 1 bit each | `1'b1` after removing Mockingboard drivers |
| `Z80_EN`, `Z80_A`, `Z80_DO`, `Z80_WE` | Inputs, 1 / 16 / 8 / 1 bits | Preserve existing inactive constants |
| `ioctl_*`, `saturn_5_inslot` | Inputs | Preserve existing sized constants; these are already tied off at the machine |
| `PD` | Input, 8 bits | Preserve slot-6 data/ROM selection; removed slots use existing empty-slot value `8'h00` |
| `osk_cmd_reset`, `osk_visible`, `osk_open_apple`, `osk_closed_apple` | Removed OSK outputs, 1 bit each | Inactive zero; preserve APF/cold-reset logic, joystick enable and physical gameport buttons |
| Removed SDRAM/host clients | Integration boundary; enumerate exact nets | Deassert requests/write enables; preserve retained arbitration and response ownership; never fake completion for a live request |
| MB/HDD audio contributions | Integration boundary; retain widths/signedness | Zero sample contributions; preserve speaker/floppy mixing and I2S timing |

The machine runs in the `clk_core_14318` domain; APF host/control uses
`clk_74a`, and SDRAM has its own controller clock. Copy existing clock and
reset wiring rather than deriving new clocks or bypassing synchronizers.
The retained machine reset includes APF reset synchronization, PLL lock
and the cold-reset/RAM-sweep path.

## 4. Step B: layout and generator

All implementation additions belong to the new project/core directories:

```text
fast/level_m2/
  gen_level_m2.py                  # deterministic generator + read-only --check
  stream_video_core_top.v          # generated, original module name
  level_m2.qpf
  level_m2.qsf
  build_level_m2.bat               # preflight -> compile -> verify -> package
  rtl/roms/                       # hash-verified runtime copies
  apf/build_id.mif                 # local pre-flow output
  sim/                            # isolated runner/TB adaptations and runtime data
  db/                             # private Quartus state
  output_files_levelm2/            # reports, bitstreams, build provenance
sd_root/Cores/Newsdee.Apple2eBareBone/
  core.json data.json interact.json video.json input.json audio.json variants.json
  bitstream.rbf_r                 # only packaged after accepted compile
```

Do not edit shipping files under `src/fpga/`, `machine/`, existing harnesses,
or `sd_root/Cores/Newsdee.Apple2e/`. Do not delete any existing build cache.
One Quartus flow at a time remains the host rule despite isolated databases.

### Generator contract

- Input: captured `src/fpga/core/apple2e/apf_stream_video_top.v`.
  Output: the single derivative above. Preserve `stream_video_core_top`,
  its ports and the complete parameter contract, including `SIM_TAP` and
  `HDV_TSCALE` used by simulation, not just the four wrapper overrides.
- Remove MB/HDD/OSK/profile/SDRAM-overlay instances and their required
  private control blocks; repair every boundary from Step A.
  Do not perform unrelated declaration/style cleanup. Harmless unused
  declarations may remain for synthesis to remove.
- Each named transformation must match exactly once. Validate all
  transformations before replacing the output; missing/ambiguous matches
  fail nonzero without partially writing a derivative.
- `--check` computes the expected output without writing; any difference
  from the on-disk derivative fails. Regeneration must be explicit, never
  an automatic fallback in a build/check command. No commit is required.
- Static checks verify no removed instances or live references remain,
  exactly one integration top is registered, and the boundary contract is
  satisfied. Do not reject harmless comments merely naming removed modules.
- Video: pre-OSK `sel_rgb` -> `woz_status_overlay` -> `apf_stream_video`;
  preserve matching blanking/latency. Bypass the SDRAM overlay.

`sdram_woz_transport_mb` means multi-block, not Mockingboard. It is not
instantiated in the captured shipping path: omit its unused source without
inventing tie-offs or substituting it for `sdram_woz_transport`.

### Project relocation and preflight

1. Target Quartus 17.0.2 Lite, device **5CEBA4F23C8**, revision `level_m2`,
   top `apf_top_apple2`. Reuse the shipping wrapper and
   `src/fpga/apf/apf_stream.qip` unchanged. Its nested QIP paths are anchored
   with `quartus(qip_path)`; do not flatten or duplicate that platform list.
2. List core sources in the lite QSF with paths relative to `fast/level_m2`:
   `..\..\src\fpga\...` and `..\..\machine\...`. Preserve parser types,
   pin assignments and applicable settings. Replace only the shipping
   integration-top source with the derivative; validate all nested sources.
3. Set the private output directory. Re-anchor the pre-flow script to the
   shipping `apf/build_id_gen.tcl` and the core SDC to
   `src/fpga/core/apple2e/apple2e_core_constraints.sdc`.
   Preserve wrapper instance `ic` and PLL hierarchy `ic|mp1` / `ic|mp2`.
   Explicitly override wrapper `WOZ_DBG=1` in the lite project; do not rely
   on the shared wrapper's temporary debug default.
4. Run from the lite project directory and create its `apf` directory
   before pre-flow. The existing script generates `apf/build_id.mif`
   relative to CWD. Before mapping, verify that local MIF exists; after
   the build, verify the shipping MIF hash is unchanged. A map-only command
   must not assume a full-flow pre-script has already run.
5. Enumerate initialization dependencies through the retained source/QIP
   closure, including parameter-supplied ROM filenames. Stage hash-verified
   copies under the actual Quartus and simulator runtime roots. Check
   content/size for ROMs and the 65,536-byte zero image; a missing file is
   fatal, not a zero-filled simulation fallback.

### Canonical Pocket manifests

Maintain JSONs only in the new `sd_root` core directory, derived from the
shipping set. Do not introduce a second hand-maintained `fast/.../core` set.

- `core.json`: distinct development identity, version `0.1.0-dev`,
  description matching the retained features, filename `bitstream.rbf_r`.
  Preserve savestate capability and `sleep_supported=true`; the unchanged
  RAM map alone is not proof of sleep/resume correctness (Step E tests it).
- `data.json`: WOZ slot **1**, address `0x00000000`; raw DSK/DO/PO slot **5**,
  address `0x00040000`. Preserve their protocol fields, size limits and
  conversion path. Drop HDV/A2K/A2O slots 2/3/4. There is no Memories slot.
- `interact.json`: audit addresses/defaults/values against retained
  bridge-domain decoders. Remove MB/HDD/OSK controls. Make the remaining
  boot-media behavior unambiguously floppy-enabled. Keep only Sound Mix
  choices with distinct retained behavior; preserve their original numeric
  values, not their list positions. No CONF_STR/status-bit allocator applies.
- Keep video/audio settings and joystick/paddle mappings that still work;
  remove OSK-only labels/actions. Include the applicable variants manifest.
  Validate JSONs, file references and APF variable/slot limits.

## 5. Step C: pre-Quartus validation

### Static and lint gates

- Test deterministic generation, `--check`, and missing/duplicate transform
  failures without altering shipping inputs. Re-run source/path/ROM checks.
- Lint full and lite targets with undriven, width, latch and multiple-driver
  diagnostics enabled. Do not inherit blanket `-Wno-undriven`,
  `-Wno-width` or `-Wno-latch` suppressions. Separate inherited warnings
  from new ones by source/symbol, accounting for generated line movement.
  No new unexplained correctness warnings; report intentional unused/open
  outputs explicitly rather than hiding them.
- Check Quartus parser compatibility and one procedural writer per
  persistent register. Verilator success does not prove Quartus synthesis.
- Verify shipping files remain unchanged by the implementation, including
  pinned/generated video sources. A stale helper output is a failure to
  report, not permission for a runner to regenerate shared sources.

### Isolated full/lite functional test

Reuse the existing `verilog/pocket_boot` APF host/SDRAM models and runtime
pattern, but create isolated targets under the new project. The existing
TB references OSK/joy-to-key/HDD internals and is NOT a drop-in lite TB.
Exclude removed-peripheral checks from the new common test; do not add
fake hardware instances just to satisfy old hierarchical references.
Keep separate build/runtime directories and explicitly stage their ROMs.

Use the Step A fixtures and identical host/reset/mount/input schedules,
clock phases, deterministic seeds and retained settings. Configure the full
reference with HDD and Mockingboard disabled and no OSK/keyboard activity
(or the same owner-approved minimal input sequence).

Required checks:

1. APF reset/PLL-lock handling and cold RAM sweep complete before CPU
   release; retained clock enables and reset behavior match.
2. Real CPU boot reaches the agreed software milestone within its timeout.
   Existing `--smoke` may exit around 100 ms on image CRC, mount and frames:
   that is a transport/video check, NOT proof of software boot.
3. Compare retained slot-6 transactions and transport contents over the
   agreed nonempty window. Capture accepted CPU accesses with cycle/event
   index, address, R/W and data, plus transfer address/data/handshake at a
   defined boundary. Assert fixture-specific minimum read/transfer coverage.
   Align reset/mount and control state before comparing; do not arbitrarily
   realign streams to hide a mismatch. Investigate the first divergence.
   A new idealized sector/IWM decoder is not required.
4. Eject/remount and a subsequent known read succeed. Exercise both the
   retained WOZ mount path and raw-image conversion path.
5. Save at the agreed quiescent checkpoint, verify the machine freeze/RAM
   ownership handshake, restore and repeat a fresh read with the same result.
   Verify both main and auxiliary RAM through the retained savestate path.
6. Check joystick/paddle behavior, retained speaker/floppy contributions and
   video output sufficiently to catch disconnections; perceptual checks
   remain for hardware.

Use repository toolchain/environment rules, but follow this runner's actual
CWD and ROM layout rather than assuming every harness runs at repo root.
Document exact commands and results. If host tooling prevents execution,
report the blocked gate; lint alone is not a compile-ready functional pass.

## 6. Step D: compile-ready handoff and owner build wrapper

Deliver source hashes, changed-file list, boundary table, test fixtures,
commands/results, warning classification and explicit remaining Quartus/HW
checks. No source files may change underneath an active compile.

Implement `build_level_m2.bat` as the single owner-run entry point:

**Read-only preflight -> Quartus full compile -> report checks -> package.**

From Command Prompt (after implementation; not an instruction for the agent
to run a build during this task):

```bat
cd /d E:\MiSTer\Apple-II_FPGAdev\apple2e-pocket\fast\level_m2
build_level_m2.bat
```

The wrapper must:

1. Refuse to start alongside another Quartus flow; never terminate another
   user's process. Capture input hashes and compile start time after
   successful generator/source/ROM/manifest preflight.
2. Run `quartus_sh --flow compile level_m2` from the private project root.
   Propagate failure and never package a stale successful artifact.
3. Require successful, fresh map/fit/STA/assembler results from that run.
   Verify before/after input hashes as well as timestamps. A changed input
   invalidates the run; do not silently relabel it with new hashes.
4. Require no timing failures, no new missing clocks, and no unexpectedly
   ignored retained SDRAM constraints. Check actual PLL/clock hierarchy
   resolution against the shipping SDC, including `ic|mp2`.
5. Run `tools/python/ram_bank_map_check.py` on the lite map report: exactly two
   64 KiB banks under `u_ram_bank`, no uninferred-RAM regression. Record
   fit ALMs, registers, implemented memory/M10Ks, DSPs and timing.
6. Convert the fresh RBF using existing `tools/python/rbf2rbf_r.py` and package
   `sd_root/Cores/Newsdee.Apple2eBareBone/bitstream.rbf_r` only after all
   gates pass. Record package hashes and input provenance.

**Card deployment is separate and explicit.** Supply a documented copy/
verification command for the owner-selected SD root (which may be `K:`).
Copy only the new core package and verify hashes; do not overwrite the
shipping core, silently assume a drive letter, or deploy as a compile side effect.

## 7. Step E: owner hardware acceptance

Using the exact fixture hashes and control sequence from Step A:

1. Select `Newsdee.Apple2eBareBone`; verify distinct identity/build and
   known-good software boot, correct video and retained controls.
2. Eject, remount and perform the specified read; also verify raw-image
   boot/conversion. Record expected versus observed results.
3. Verify speaker/floppy audio and diagnostic overlay visibility. Overlay
   rendering is an integration check, not proof of disk correctness.
4. Perform the quiescent savestate round-trip and fresh read; verify
   retained sleep/resume behavior before accepting its advertised support.
5. Confirm the shipping core/package is untouched.

No Winnie result is required. Do not interpret the inherited overlay's
track field as whole tracks (it is a quarter-track TMAP index), or a zero
blocks-minus-one field as proof of an empty transfer. Diagnostic semantic
corrections and game investigation remain separate work.

## 8. Measure usefulness after functional acceptance

Measure warm full versus warm lite rebuilds after the same owner-approved,
representative retained WOZ leaf edit, applied before either sequential
compile. Keep toolchain, applicable settings and fitter seed matched;
record source hashes, cache conditions, per-stage and end-to-end wall times.
Never delete caches or make benchmark edits while a build is running.
Report compile/package time separately from manual deployment time.

Record actual resource use; earlier 5.2K / 6.5-7K ALM estimates are not
acceptance thresholds. Do not sum parent and child hierarchy rows.
No minimum speedup has been agreed: report measurements honestly and let
the owner decide whether the workbench is useful.

Lower utilization does not prove timing/CDC correctness or eliminate
placement sensitivity. A full/lite behavioral difference narrows the issue
to the builds, including wiring, settings and physical implementation; it
does not identify a removed card. Lite success never replaces full-core
shipping validation.

## 9. Completion states

- **Compile-ready:** Steps A-C pass, Step D wrapper and handoff delivered;
  Quartus timing/resources and hardware behavior remain unverified.
- **Hardware-accepted:** owner compile/report/package and Step E checks pass.
- **Performance measured:** matched rebuild results recorded independently
  of functional acceptance.

After acceptance, a separately authorized disk-write or Winnie task may use
the workbench. Neither investigation is needed to finish this infrastructure
assignment, and neither may introduce speculative fixes into its baseline.
