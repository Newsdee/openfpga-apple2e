# PLAN: Versus Dual-Play — shared-disk versus, score extraction, game-over freeze

**Status:** PHASE-1C WIRED + EXPERT-RE-REVIEWED (owner + specialist, 2026-12-21). **Rev 4: §11
records the Phase-1c wiring (commit `04c4b4e`), the 2026-12-21 expert re-review verdicts + the fixes
implemented from them, the WOZ-regression root cause that re-review surfaced (reversed passthrough
assigns) + its fix + the four-experiment verification matrix, and the resolved default-config
formality anomaly (TB version drift, not RTL).** Rev 3 (expert re-review of rev 2): §4.5 NOFILE/FAIL
release escape + hot-reload resume / cold-boot safety notes; §4.6/§8 Phase-4 geometry tuple. Rev 2
(owner-approved): §4.5 boot/release sync + §4.6 engines-vs-fetch reconciliation. All eleven decisions
resolved (§9); four RTL hazards addressed in-design (§3). Remaining: Phase-1c sim, Phase 2 (score
tap), Phase 3 (game-over freeze).
**Date:** 2026-12-20 (rev 3); rev 4 updated 2026-12-21
**Branch:** `versus` — HEAD `04c4b4e` (Phase-1c wiring) on `fca96d7` (WOZ disk-load stack, hardware-verified); the expert-fix batch + passthrough fix are uncommitted pending the owner commit-scope decision.
**Build gate:** all work is `VERSUS_WOZ`/`VERSUS_CORE`-defined (or a new `VERSUS_DUALPLAY`); the
shipping single-machine build must stay byte-identical (re-run the 18-gate default regression).
Machine RTL (`machine/`) is **byte-pinned — no edits** (expert confirmed every fix below lands as
glue in `versus_core_top.v` or in new/duplicated instance wiring, except where noted).

---

## 1. Goals

**Near term (this plan):**
1. **Same disk on both sides** — both machines boot/run from one mounted WOZ image so two players
   compete on the same software.
2. **Score extraction** — snoop each machine's RAM for player-score data; present the leading player.
3. **Game-over freeze** — detect when a player's game ends, freeze that core (STALL) until the other
   finishes, then present the result.

**Later (architecture must not block it):** a **different WOZ per side**; write support (today WP is
hardwired ON; the write lane is structurally NO-GO in this core).

---

## 2. Current architecture (grounding — refs verified in-tree)

### 2.1 WOZ storage + engine (`src/fpga/core/apple2e/versus_core_top.v:1300-1496`, `ifdef VERSUS_WOZ`)
- **M0 image path:** firmware streams `disk.woz` (bridge window `addr[31:26]==0`) after the `0082`
  dataslot handshake → `sdram_storage` (`:1321`): slot_fifo → `disk_store` → SDRAM, CRC32 readback
  verify → `woz_mount_ctl` (`:1482`) mounts.
- **M1 engine (machine A only):** `disk_ii_woz` (`:1413`) on **machine A's slot-6 bus**
  (`a_io_sel[6]`, `a_dev_sel[6]`, `a_pz`, `a_cpu_addr`, `a_di`→`a_dout`); `sdram_woz_transport`
  (`:1455`, single-block); `sdram_sector_fetch` is **single-client, one outstanding sector,
  read-only** (`sdram_sector_fetch.v:24,30`).
- **Machine B disk pins are OPEN** (`:934-944`): `ADDR`, `PHASE_ZERO`, `IO_SELECT`, `DEVICE_SELECT`,
  `CPU_WE` unconnected; `.PD(8'd0)` tied off (`:938`). B has no disk today.
- Drive 1 inactive, WP hardwired ON (`:1429`, `:1444`), `eject_req` tied 0 (`:1490`), savestate
  clients tied off (`:1388-1406`).

### 2.2 Machine control hooks (`machine/apple2.v`, byte-pinned)
- **`STALL`** (`:90` "hold the CPU in place (OSD pause)") → CPU `.stall()`; `cpu_65c02.sv:740`
  gates state updates on `ce && !stall && rdy && !in_stp`. Both machines tie STALL=`1'b0`
  (`versus_core_top.v:907,936`).
- **`cpu_frozen`** = `STALL && !CPU_EN_RAW` (`:698`); `CPU_EN = machine_ce && CPU_EN_RAW` (`:697`).
- **`ram_we`** (`:280`): `machine_ce && (PHASE_ZERO == 1'b1) ? ((we & RAM_SELECT) | (we &
  (HRAM_WRITE_EN | ram_card_write))) : 1'b0` — gated by `machine_ce`/`PHASE_ZERO`, **NOT by STALL**
  (see Hazard §3.1).
- **`ram_addr`** (`:278`): `(PHASE_ZERO==1) ? CPU_RAM_ADDR : {2'b00, VIDEO_ADDRESS}`; with
  `saturn_5_inslot=0`, `ram_card_write=0` (`:296`) so `ram_addr[17:16]` stays `2'b00`. Main-vs-Aux
  is the separate 1-bit **`aux`** port (`:95`, wired as `a_aux`/`b_aux`); Language Card
  `$D000-$DFFF` bank1/2 folds into `ram_addr[12]`.
- **`ss_*` savestate port** read mux (`:803-813`): `addr==3` HRAM/soft-switches, `==4` READ_KEY/
  phase, `==5|6` **timing state** (scheduler predictor), `==7` video, **default = CPU register
  readout** `{reg_pc,reg_a,reg_x,reg_y,reg_s,flags,ir}` (`cpu_65c02.sv:1537`). Versus pins
  `ss_addr=5` (`:920,949`). **`DBG_T65_REGS` is tied to `64'd0`** (`:692`).

### 2.3 Shared SRAM + scheduler (`src/fpga/core/apple2e/sram_scheduler.v`, Stage 4B experimental)
- Physical address `{player, addr[15:0]}`; **reads priority, fixed A>B tie-break**; writes commit
  round-robin in predicted-safe windows; **no CPU wait states ever inserted**.
- Predictor replicates timing_generator HAL from **ss word5**, consumed **combinationally every
  14.318 MHz cycle** for a 3-cycle lookahead (`safe3`) — so `ss_addr` cannot leave 5 even for one
  cycle without breaking the conflict/write-window invariant (see Decision §9.3).
- Write push is `a_push = a_we & ~a_we_d` (rising-edge qualified).

### 2.4 Video + overlay (`versus_core_top.v:954-1148`)
- SBS compositing: per-pane 280-px line buffers, `sbs_px` selects A|B (`:1003-1030`). DELTA=4 clock
  skew aligns A's raster to B (`:958-974`).
- **Diagnostic overlay v2** (`:1035-1132`): monochrome 8-px squares in BOTH panes, per-event frame
  counters (`STICK_FRAMES=20`), vblank-anchored line counter (`dline`/`dpl`);
  `mono_src = diag_zone ? diag_sq : base_px` (`:1132`) → `mono_rgb` → `apf_rgb` → `apf_stream_video`.
- **Zero-M10K 5×7 font already in-tree:** `woz_status_overlay.v:107` and `sdram_status_overlay.v:197`
  each carry an inline combinational `function [34:0] gf` (row0=MSB, bit4=leftmost) with digits 0–9
  and letters A=11 B=12 … I=20 … N=27, W=29 — reusable for score/winner text at ~50–100 ALM, 0 M10K.

---

## 3. Expert review — four RTL hazards (address before coding)

### 3.1 CRITICAL — asserting STALL mid-write hammers `sram_scheduler` at ~1 MHz
`cpu_65c02` stall holds the CPU's `we` output register at its stalled-cycle value, while `apple2.v`
gates `ram_we` by `machine_ce && (PHASE_ZERO==1'b1)` — **not** by STALL. PHASE_ZERO keeps running
during STALL (that is what keeps video alive), so freezing the CPU on a cycle where `we==1` makes
`ram_we` pulse high every PHASE_ZERO half-cycle forever, continuously pushing writes into the
scheduler (`a_push = a_we & ~a_we_d`). Stalling while ADDR sits on `$C0xx` likewise holds an I/O
decode active while PHASE_ZERO ticks.
**Fix (no pinned-RTL edit):** latch `stall_a <= 1'b1` only when
`freeze_req_a && !a_cpu_we && (a_cpu_addr[15:8] != 8'hC0)` (same for B once `b_cpu_we`/`b_cpu_addr`
are wired in Phase 1). The CPU then parks cleanly on a non-I/O read cycle.

### 3.2 Bank/aux qualification (corrects §4.3 of the pre-review draft)
`ram_addr[17:16]` is always `2'b00` here (`saturn_5_inslot=0`). Main-vs-Aux rides the separate
`aux` port (`a_aux`/`b_aux`; 0=Main, 1=Aux). `ram_we` stays high for the full `PHASE_ZERO==1`
window (~7 cycles at 14.318 MHz), so the tap must qualify on its **rising edge** (matching the
scheduler's `a_we & ~a_we_d`). **Exact Main-RAM tap condition:**
`a_we && !a_we_d && (a_aux == cfg_aux) && (a_addr[15:0] == cfg_addr)`, default `cfg_aux = 1'b0`
(Main RAM `$0000-$BFFF`).

### 3.3 Game-over false-trigger at boot / title screen
Most Apple II games store `lives = 0` / `state = 0` on game-over — the same value as after cold
reset or on the title screen. A stateless `val == go_val` comparator would freeze both machines
during boot.
**Fix:** a 3-state per-machine latch **IDLE → ARMED → FROZEN**. Transition IDLE→ARMED only after
seeing a non-game-over / active-play value (or an explicit match-start arm); clear back to IDLE on
`machine_reset_*` or `stor_new_load_m`.

### 3.4 Platform note — Pocket config, not MiSTer OSD
The pre-review draft's "OSD status bits (`tools/osd_alloc.py`)" is **MiSTer** plumbing. On Analogue
Pocket, Versus uses **`interact.json`** (0x01F000xx write-only bridge regs) and **`data.json`** data
slots (0x01F10000 `.a2k`, 0x01F20000 `.a2o`). All config below follows the Pocket convention.

---

## 4. Feature 1 — same disk on both sides

**Approach (approved): duplicate the M1 engine, share the M0 image.** The image is read-only and
static after verify, so two engines can read one SDRAM region concurrently. What must be
per-machine is the **drive state** (`disk_ii_woz` track/phase/scan/shift register).

1. **Wire machine B's slot-6 bus** to a second `disk_ii_woz` + `sdram_woz_transport`: `b_addr`,
   `b_pz`, `b_io_sel[6]`, `b_dev_sel[6]`, `b_cpu_we`, `b_di`, and a **`b_pd_mux` matching
   `a_pd_mux`** into B's peripheral data path (B's `.PD` is tied `8'd0` today — `:938`).
2. **Fetch arbitration — Decision A (one fetcher, two clients):** keep the single
   `sdram_sector_fetch.v` and `sdram_word_owner.v` **untouched**, and put **two
   `sdram_woz_transport.v` instances** (byte-identical to shipping) behind a small 14.318 MHz
   **round-robin sector arbiter**. A 512-byte sector takes ~39 µs (~3 µs ctrl fetch + ~36 µs byte
   stream), so serializing adds <0.5 ms per track — invisible to Apple II software. This leaves the
   STA-tight 133.12 MHz `clk_ctrl` domain and the shipping `sdram_storage`/`sdram_word_owner`/
   `sdram_woz_transport` untouched.
   - **TB requirement:** with DELTA=4 clock skew, both machines collide on *every* boot sector —
     drive simultaneous Δ=0..4-cycle requests from A and B in the dual-engine TB.
3. **Mount / fault isolation — two `woz_mount_ctl.v` instances** (`woz_mc_a`, `woz_mc_b`) fed by the
   shared `stor_res_*` / `stor_new_load_m` nets, each taking its own `woz_transport_fault_a/b` (and
   future `eject_req_a/b`). It is a tiny 5-state FSM (~50 ALM), requires **zero edits** to shipping
   `woz_mount_ctl.v`, isolates faults cleanly, and naturally scales to per-side images later.
4. **Resources** (per `RESOURCE_UTILIZATION.md`): one `disk_ii_woz.sv` ≈ **1,779 ALM / 1,416 regs /
   35 M10K** (32 M10K track BRAM + meta_ram + ROM). Adding B's engine lands around **~11.0–11.5k
   ALM (~60–62%)** and **+35 M10K** — comfortably within Cyclone V 5CEBA4F23C8 (18,480 ALM / 308
   M10K). **Check M10K placement/hold timing in the Quartus fit/STA reports** (owner-run compile).
5. **Boot / release synchronization — mount-gated dual release** (rev 3: expert re-review added
   the NOFILE/FAIL escape below — without it a missing or failed image would hold both machines
   STALLED forever). Tighten the load hold from "data in SDRAM" to **mount-complete**: hold both
   machines (per-machine STALL, entry gated per §3.1) through the full sequence — firmware stream
   → `disk_store` write → **CRC32 readback verify** → `woz_mount_ctl` mount — then release **both**
   in the same cycle, so the two rasters start the same software at the same moment instead of
   racing the stream.
    - **Release gate (either):** `woz_mc_a.img_mounted && woz_mc_b.img_mounted` (normal mount),
      **or** `stor_res_valid_m && (stor_res_code_m != 2'd0)` — `res_code` is 0=OK/1=FAIL/2=NOFILE
      (`sdram_storage.v:90`, `woz_mount_ctl.v:45`), and a failed/no-file generation never raises
      `img_mounted` (`woz_mount_ctl.v:106-107,196-197`), so the escape lets both machines boot
      cleanly into Applesoft/Monitor with no disk instead of deadlocking. (`res_valid_m` is cleared
      on each new 0082 generation, `sdram_storage.v:765`, so the gate is level-safe across reloads.)
      Edge: a user `eject_req` held during load also defers release (mount blocked by design,
      `woz_mount_ctl.v:106`); it self-resolves on eject release via `remount_now` (`:99-100`).
    - **Hot-reload resumes in place:** re-asserting STALL on `stor_new_load_m` and dual-releasing
      *resumes* both CPUs at their frozen PC/RAM — correct for swapping to Disk 2 of a multi-disk
      game, and safe because `woz_mount_ctl` proactively ejects the moment `stor_new_load_m` fires
      (`woz_mount_ctl.v:48-55,165-172`). Loading a *different* game still uses Match Reset / core
      reset — hot-reload does not auto-reboot.
    - **Cold-boot safety (verified):** `machine_reset_a/b = machine_reset_base | cpu_hold`
      (`versus_core_top.v:330-331`) and STALL does not gate `machine_ce` (`ce_a`/`ce_b` come from
      `versus_startup`, `:849`) — so holding STALL=1 from POR while `machine_reset_*` pulses is
      safe: `cpu_65c02` prioritizes `reset` over `stall` (the reset branch forces `we<=0`,
      `reg_pc<=$0100`, `rst_seq<=1` unconditionally, `cpu_65c02.sv:686-687,711,740`), both CPUs
      park at reset-vector entry with `we==0` (no scheduler hammering, cf. §3.1), and the DELTA=4
      skew required by `sram_scheduler` is untouched.
    - **Implementation note:** `stor_res_*_m`/`new_load_m` are already machine-domain (synch_3 to
      `clk_mach`, `sdram_storage.v:924-926`; `new_load_m` is a 1-machine-cycle pulse, `:94`) and
      `woz_mount_ctl` runs at 14.318 MHz (`woz_mount_ctl.v:3,40`) — clock the hold FSM on
      `clk_core_14318` and consume them directly; both STALLs then deassert on the *same* machine
      cycle by construction (no extra CDC).
    - This is a *separate* qualifier on the same STALL pin as §6's game-over freeze (which
      auto-clears on `stor_new_load_m`); during the reload window the load-hold owns STALL and
      hands it back on dual-release.
6. **Reconciliation — "full per-machine engines" vs. "shared fetch"; and what per-side images
   really need.** The two phrases describe different layers and do not conflict. **Fully duplicated
   per machine:** the entire M1 engine — `disk_ii_woz` drive state (track/phase/scan/shift
   register) + its own `sdram_woz_transport` + its own `woz_mount_ctl` (§4 items 1, 3). **Shared:**
   only the static, read-only M0 image in SDRAM and the single-client sector-fetch path. Option A
   shares the *fetcher*, not the lanes — each machine keeps its own independent lane behind the
   round-robin arbiter. Hence "shutting off one download lane" (a single-user / dark-B mode) is
   trivial — the lanes are already independent — but it does **not** yield different images.
   **Per-side images (Phase 4) need:** (1) two SDRAM image regions; (2) a per-side geometry tuple
   `{base_word_addr, img_nbytes, img_gen}` muxed per granted client into the fetch path — the
   fetcher bounds/staleness-checks on `img_nbytes` (`sdram_sector_fetch.v:56,104-106`) and
   `img_gen` (`:57,155,214`), so a bare base offset is not enough (expert rev-2 re-review; no
   Phase-1 impact); (3) a two-file host protocol / firmware (two bridge windows or a slot index);
   (4) per-side mount controllers — already built in Phase 1. The fetcher stays single-client,
   serving two geometry-tuple clients behind the same arbiter; the Phase-1 structure extends
   without rework.

---

## 5. Feature 2 — score extraction + on-screen display

**Approach (approved): passive write-capture tap — zero risk to `sram_scheduler.v`.**

1. **Tap** per machine, qualified on the `ram_we` rising edge (§3.2):
   `a_we && !a_we_d && (a_aux == cfg_aux) && (a_addr[15:0] == cfg_addr)`.
2. **Capture width — a 4-byte window (`base + 0..3`) with a 2-bit format selector** (unsigned LE,
   unsigned BE, packed BCD, ASCII digits) rather than a 1-byte latch: almost no Apple II game stores
   a score in one byte, and a 4-byte capture costs only ~32 FFs per side.
3. **Per-game configuration (§7.1):** score address (+ aux, + format) is game-specific — supplied by
   the Pocket config channel, not hardwired.
4. **Display — reuse the in-tree zero-M10K 5×7 font** (`gf()` in `woz_status_overlay.v:107` /
   `sdram_status_overlay.v:197`; digits 0–9 + A/B/W/I/N, ~50–100 ALM, 0 M10K) instead of porting
   `apple2_font_rom.v`. Phase the **winner marker first** (reuse the existing square overlay),
   **numeric score second** (draw glyphs through the same `dline`/`dpl`/`mono_src` path).
5. **Alternative (not chosen): active snoop** through a scheduler safe window — rejected: it is
   scheduler surgery on a Stage-4B experimental module with a differential-TB contract.

---

## 6. Feature 3 — game-over detection + freeze

**Freeze mechanism:** assert **`STALL`** per machine (OSD-pause semantics). Video + scheduler stay
alive during STALL (`timing_generator`, `VIDEO_DL_LATCH`, `ss_rdata` word 5 all run on `machine_ce`,
not STALL), so the frozen screen keeps displaying — **provided** STALL entry is gated per Hazard
§3.1 (`!cpu_we && addr[15:8] != 8'hC0`). **Auto-clear `freeze_a`/`freeze_b` on `stor_new_load_m`**
so a frozen screen does not stick across a disk swap.

**Detection — RAM-flag only (Decision §9.3), via the Feature-2 passive tap.** Do **not** time-multiplex
`ss_addr` to read `reg_pc`: the scheduler consumes `a_ss5`/`b_ss5` combinationally every cycle for its
3-cycle HAL lookahead; switching `ss_addr` off 5 for even one cycle breaks the invariant. Keep
`apple2.v` untouched unless a concrete target game proves impossible with RAM flags.

**False-trigger guard (§3.3):** 3-state per-machine latch **IDLE → ARMED → FROZEN** — arm only after
an active-play (non-game-over) value is seen or an explicit match-start arm; clear to IDLE on
`machine_reset_*` / `stor_new_load_m`.

**Freeze flow:** detect A game-over → `freeze_a` (STALL A; A's screen holds) → B keeps playing →
detect B game-over → `freeze_b` / end match → present winner (Feature 2). A host/OSD control should
allow manual freeze/unfreeze and match reset (§7.1 Match Reset).

---

## 7. Cross-cutting

### 7.1 Per-game config channel (two-stage, Pocket convention — §3.4)
1. **Bring-up:** add a **Game Profile** list + **Match Reset** control in `interact.json`
   (0x01F0002C / 0x01F00030 write-only bridge regs) indexing a small RTL LUT of known games
   (score addr, aux, format, game-over val).
2. **Once verified:** add a tiny **32–64 byte data slot** (e.g. `.a2v` at 0x01F30000 in `data.json`,
   mirroring `.a2k`/`.a2o`) so new games need **no FPGA recompile**.

### 7.2 Define-gating
Everything lands under `VERSUS_WOZ`/`VERSUS_CORE` (or a new `VERSUS_DUALPLAY`); the default build
must stay byte-identical (re-run the 18-gate regression).

### 7.3 TB strategy
Extend `tb_versus_top_boot` (both machines mount + engine reads, freeze/unfreeze, score tap); add a
dedicated **dual-engine fetch-arbitration TB** (simultaneous Δ=0..4 requests, DELTA=4 skew); reuse
`tb_sram_frontend` discipline for any scheduler-adjacent change. Differential vs the single-machine
WOZ path where image service is shared.

### 7.4 Hardware
Owner-run compile (watch M10K placement/hold per §4.4) + flash. The WOZ disk-load path is already
hardware-verified (machine A boots DOS 3.3), so Feature 1 extends a proven baseline.

---

## 8. Recommended phasing

1. **Phase 1 — dual-disk (Feature 1):** wire B's engine + `b_pd_mux`, one-fetcher/two-transport
   round-robin arbiter, two `woz_mount_ctl`. Gate: both machines mount and the engine reads on BOTH
   sides (sim), then compile + hardware.
2. **Phase 2 — score tap + display (Feature 2):** passive 4-byte tap + config channel + overlay
   (winner marker first, numeric glyphs second via `gf()`).
3. **Phase 3 — game-over freeze (Feature 3):** RAM-flag detection (3-state latch) → gated STALL
   freeze flow → winner presentation.
4. **Later — per-side images:** two SDRAM image regions + host protocol/firmware for two files;
   mechanism detailed in §4.6 (per-side `{base_word_addr, img_nbytes, img_gen}` tuple per granted
   client). The Phase-1 per-machine engine structure extends to this without rework.

---

## 9. Resolved design decisions (expert review, 2026-12-20)

| # | Question | Decision & rationale |
|---|----------|----------------------|
| 1 | Fetch arbitration | **Option A** — 1 `sdram_sector_fetch`, 2 `sdram_woz_transport` behind a 14.318 MHz round-robin sector arbiter. ~39 µs/sector ⇒ serialization <0.5 ms/track (invisible). Leaves `sdram_storage`/`sdram_word_owner`/133.12 MHz `clk_ctrl` untouched; `sdram_woz_transport` stays byte-identical for shipping. |
| 2 | Mount/fault isolation | **Two `woz_mount_ctl`** (`woz_mc_a/b`) on shared `stor_res_*`/`stor_new_load_m`, each with its own transport fault. ~50 ALM 5-state FSM, zero shipping edits, clean isolation, scales to per-side images. |
| 3 | PC observation | **RAM-flag only.** No `ss_addr` time-mux (scheduler consumes `ss5` combinationally every cycle; a 1-cycle switch breaks `safe3`). Keep `apple2.v` untouched unless a game demands PC. |
| 4 | Score tap | **Passive write-capture**, 4-byte window + 2-bit format selector (LE/BE/BCD/ASCII), ~32 FFs/side. Zero scheduler risk. |
| 5 | Per-game config | **Two-stage:** `interact.json` Game Profile + Match Reset (0x01F0002C/30) → small RTL LUT; later a 32–64 B `.a2v` data slot (0x01F30000) for no-recompile game adds. |
| 6 | Display/font | **Reuse in-tree `gf()` 5×7 font** (`woz_status_overlay.v`/`sdram_status_overlay.v`), 0–9 + A/B/W/I/N, ~50–100 ALM, 0 M10K. Winner marker first, numeric second. |
| 7 | Freeze semantics | Video + scheduler stay alive (run on `machine_ce`); gate STALL entry on `!cpu_we && addr[15:8]!=8'hC0` (§3.1); auto-clear freeze on `stor_new_load_m`. |
| 8 | Bank/aux qualification | `a_we && !a_we_d && (a_aux==cfg_aux) && (a_addr[15:0]==cfg_addr)`, default `cfg_aux=0` (Main `$0000-$BFFF`); `ram_addr[17:16]` is always 0 here. |
| 9 | Boot/release sync | **Mount-gated dual release** (§4.5) — hold both machines (gated STALL) through stream→store→CRC-verify→mount; release both in the same cycle; same hold re-arms on `stor_new_load_m` (hot-reload). Separate qualifier from the §6 freeze on the STALL pin. |
| 10 | Release escape (rev 3) | Hold releases on dual-mount **or** `stor_res_valid_m && stor_res_code_m != 2'd0` (NOFILE/FAIL never raises `img_mounted` — `woz_mount_ctl.v:106-107,196-197`); both machines boot cleanly without a disk. Level-safe: `res_valid_m` clears per 0082 generation (`sdram_storage.v:765`). User `eject_req` during load defers release, self-resolves on release (`woz_mount_ctl.v:99-100,106`). |
| 11 | Hot-reload semantics (rev 3) | STALL re-assert on `stor_new_load_m` **resumes in place** (frozen PC/RAM; proactive eject `woz_mount_ctl.v:165-172`); a *different* game uses Match Reset / core reset — hot-reload never auto-reboots. Cold-boot hold is safe: reset beats stall (`cpu_65c02.sv:687,711` vs `:740`); STALL does not gate `ce_a/ce_b` (`versus_core_top.v:849`). |

---

## 10. Key file / signal reference

| Concern | Location |
|---|---|
| WOZ stack wiring (machine A) | `versus_core_top.v:1300-1496` |
| Machine B open disk pins + `.PD(8'd0)` | `versus_core_top.v:934-944,938` |
| `disk_ii_woz` / slot-6 bus | `versus_core_top.v:1413-1449` |
| sector fetch (single-client, read-only) | `sdram_sector_fetch.v:1-34` |
| transport (single-block, host-paced) | `sdram_woz_transport.v:1-37` |
| mount lifecycle (single fault today) | `woz_mount_ctl.v:1-36` |
| STALL / cpu_frozen / machine_ce | `apple2.v:90,143,697-698,71` |
| `ram_we` gating (NOT STALL) — Hazard §3.1 | `apple2.v:280` |
| `ram_addr` / `aux` port — §3.2 | `apple2.v:278,95,296` |
| ss read mux (timing vs CPU regs) | `apple2.v:803-813` |
| CPU register readout `{reg_pc,...}` | `machine/cpu/nmos6502/cpu_65c02.sv:1537`; stall `:740` |
| `DBG_T65_REGS` tied off | `apple2.v:690-692` |
| SRAM scheduler (player regions, A>B, `a_push`) | `sram_scheduler.v:1-84` |
| RAM bus nets per machine | `versus_core_top.v:902-952` |
| SBS + diagnostic overlay v2 | `versus_core_top.v:1003-1141` |
| 5×7 font `gf()` (reuse for score) | `woz_status_overlay.v:107`; `sdram_status_overlay.v:197` |
| `disk_ii_woz` resource cost | `RESOURCE_UTILIZATION.md` (~1,779 ALM / 1,416 regs / 35 M10K) |
| WOZ hardware-verified baseline | commit `fca96d7`; `results_tb_versus_woz_full` (engine sd_rd_reqs=16 / 8192 B) |
| Boot/release hold inputs (machine domain) | `versus_core_top.v:821-825`; `woz_mount_ctl.v:40-74` (`img_mounted` output); `sdram_storage.v:924-926` (synch_3→`clk_mach`) |
| CPU reset-over-stall priority | `cpu_65c02.sv:687` (`if (reset)` branch), `:711` (`we<=0`), `:740` (stall gate in else) |---

## 11. Rev 4 (2026-12-21): Phase-1c wiring + expert re-review of the fixes + verification

**Scope.** Phase-1c wiring (gated B engine + fetch arbiter + boot/release hold, commit `04c4b4e`) was
expert-reviewed (owner + specialist, 2026-12-21). Every P0/P1 finding was re-verified against the RTL
before acting — the review both rejected one claim and exposed a real defect that claim missed
(§11.2). This section records the verdicts, the implemented fixes, the WOZ-regression root cause, the
verification matrix, and the default-config formality anomaly (resolved). All fixes are
`VERSUS_DUALPLAY`-gated or netlist-identical for the single-engine build; the shipping build is
unaffected (§11.5).

### 11.1 Expert re-review verdicts (each verified against RTL before acting)

| Finding | Verdict | Disposition |
|---|---|---|
| P0 #1 — "reversed WOZ-only passthrough" | **INVALID as quoted; a REAL bug existed in the same region** | The quote matched no version of the file: the fetch-side signals are `sdram_storage` INPUTS (`sdram_storage.v:79-86`) and transport OUTPUTS (`sdram_woz_transport.v:55-63`), and the committed fetch-side assigns were correct-direction. But re-verification found 5 of 9 return-path assigns reversed — §11.2. |
| P0 #2 — STALL-entry race (§3.1) | **REAL — FIXED** | Phase-qualified STALL entry (below). |
| P1 — immediate-FAIL/NOFILE publish deadlock | **REAL — FIXED** (`sdram_storage.v`, DUALPLAY-gated) | Publish window holds the synced result low long enough for the hold-FSM edge detector to see the generation. |
| P1 — arbiter handover gap | **REAL — FIXED** (`vs_sector_arbiter.v` DRAIN) | `OWN_x → DRAIN → IDLE`; `stor_req` low through DRAIN. |
| Q5 — guards | **DONE** | Nested `ifdef` WOZ/DP backstop + runner `DP=1 requires WOZ=1`. |

**P0 #2 fix (STALL-entry race).** Mechanism: a `safe` term sampled at the PHI0-falling edge while the
CPU (old STALL=0) advances on that edge into a write → `we=1` latched → STALL blocks the next advance
→ `we` stuck → `ram_we` (NOT STALL-gated, `apple2.v:280`) re-fires every PHI0-high window, hammering
`sram_scheduler` (§3.1). **Fix** (`versus_core_top.v:1739-1740`, consumed `:1770-1771`):
`safe_a = a_pz && !a_cpu_we && (a_cpu_addr[15:12] != 4'hC)` (same for B). This refines §3.1: the
`a_pz`/`b_pz` (PHI0-high) term (`:799/:808`, from machine `.PHASE_ZERO` at `:952/:985`) guarantees
`st_a_r` is set in a window where the CPU receives no `ce` advance, so the next `ce` edge always
samples the new STALL; `!cpu_we` excludes an in-flight write; the exclusion widens from `$C0xx`
(`addr[15:8]==8'hC0`) to the whole `$C000-$CFFF` page (`addr[15:12]!=4'hC`) to keep soft-switch/slot-ROM
sequences contiguous. Rationale comment at `:1714-1727`.

**P1 publish-deadlock fix.** On `ds0082`, `res_valid<=0` then an immediate-FAIL/NOFILE path re-sets
`res_valid<=1` on the SAME edge (last NBA wins → 1→1, no falling edge) → the hold-FSM edge detector
misses the generation → both machines stall forever. **Fix** (`sdram_storage.v:945-958`,
`VERSUS_DUALPLAY`-gated): `res_clr_cnt`/`res_valid_g` force the synced result low for 10 `clk_74a`
cycles (134 ns > 69.8 ns machine period) so the edge is visible; single-engine builds sync `res_valid`
directly (inert for WOZ-only).

**P1 arbiter-handover fix.** The fetcher clears the window in the ctrl domain, but ready/busy cross to
the machine domain via 2FF (`sdram_sector_fetch.v:335-344`) → ~2 machine cycles of stale visibility
after `done_g`; a same-LBA re-request in the gap could consume the previous client's window. **Fix**
(`vs_sector_arbiter.v:111,143-148,156`): `OWN_x → DRAIN (on rel_g) → IDLE`; DRAIN exits on
`!stor_busy && !stor_ready && !stor_fault`; `stor_req` stays low through DRAIN+IDLE.

**Q5 guards.** `versus_core_top.v:811,877-882`: `hold_a/hold_b` driven by the hold FSM only under
`VERSUS_WOZ && VERSUS_DUALPLAY`, tied `1'b0` otherwise (including illegal DP-without-WOZ). Runner
`run_tb_versus_top_boot.sh`: hard `DP=1 requires WOZ=1` guard.

### 11.2 WOZ-regression root cause (surfaced by the re-review; FIXED)

The Phase-1c commit `04c4b4e` introduced a **single-engine WOZ boot regression**: the engine streamed
0 bytes (`WOZACT: sd_rd_reqs=1 engine_bytes=0`; green 12-20 run: 16/8192 PASS) with CPU-side behavior
byte-identical to green. Root cause: **5 of 9 WOZ-only passthrough assigns in `versus_core_top.v`
were direction-reversed** — the first-cut bridge drove `sdram_storage` OUTPUT nets
(`stor_sector_ready/lba/byte_data/fetch_fault/sector_done`) from undriven transport-INPUT nets, so the
transport's real inputs floated to 0: it never saw `sector_ready`, never ACKed in `S_REQ`, and
`sector_done` never reached the fetcher → `ST_HOLD` 8192-cycle timeout self-release → re-request →
infinite loop (0 bytes forever). Silent because `-Wno-undriven` suppressed the warnings and net
multi-driver resolution is quiet (identical 193-warning profiles for failing and green builds; the
4-config lint sweep passed).

**Fix** (`versus_core_top.v:1793-1801`): the 9-assign bridge re-audited against
`sdram_storage.v:79-87` and `sdram_woz_transport.v:55-63`, each assign commented with its direction
(`transport OUT -> storage IN` / `storage OUT -> transport IN`). The 5 corrected return-path assigns:
`wtr_a_ready=stor_sector_ready`, `wtr_a_slba=stor_sector_lba`, `wtr_a_sdata=stor_sector_byte_data`,
`wtr_a_fault=stor_fetch_fault`, `stor_sector_done=wtr_a_done`; the 4 fetch-side assigns
(`stor_fetch_req/lba`, `wtr_a_busy`, `stor_sector_byte_addr`) were already correct. The DUALPLAY
arbiter instance wiring was audited in the same pass — CORRECT (`vs_sector_arbiter.v:70-106`).

**Lesson (load-bearing).** Verify an assign's direction by explicitly enumerating the LHS-net role
(which module's input/output) and the RHS-net driver/consumer — never by eye, never by matching a
quoted snippet. The earlier "all 9 directions verified" claim was wrong (an LHS/RHS flip error); the
grep output was right. This is the same error class the expert's P0 #1 made in reverse: the quote was
invalid, but the region it pointed at held a real defect.

### 11.3 Verification matrix (all four experiments, 2026-12-21)

| Experiment | Verdict | Proved |
|---|---|---|
| Green-exe re-run (12-20 binary, `obj_dir_tb_versus_woz`) | PASS 16/8192 | deterministic; environment/inputs/toolchain unchanged |
| `fca96d7` bisect (fresh build via `git archive`; logs `results_bisect_fca_log/`) | PASS 16/8192 | pre-passthrough tree healthy |
| Failing run (`04c4b4e` + inert edits, `results_tb_versus_regress_20261221`) | FAIL 1/0 | my edits prep-inert ⇒ window is exactly `04c4b4e` |
| Formal WOZ regression on fixed tree (`results_tb_versus_wozfix`) | PASS 16/8192, all gates | full green sequence restored |

Fixed-tree regression: `WOZACT 16/8192`, `actA=67160 actB=579997 c6xx=5533` (exact green numbers),
`TB_VERSUS_TOP_BOOT PASS`, rc=0. Diag trace (post-fix, `results_tb_versus_diag`) confirmed the full
engine flow: INFO(60)/TMAP(160)/TRKS(234240) parsed → IDLE → WOZ_SETTLE → Seek 255→0 → Track 0 load
(13 blocks) → healthy idle.

### 11.4 Default-config formality regression — anomaly resolved (no RTL concern)

The default-config (shipping-build) regression PASSED today (`results_tb_versus_def_20261221`) but
differs from the 12-19 baseline (`results_tb_versus_top_boot_def`): 492 vs 607 lines, `C062MON
reads=1` vs `2`, `peek[1040]=00f0` vs `00a0`, `$finish` tb:740 vs tb:722. **Root cause: TB version
drift, not RTL.** The baseline predates `fca96d7` (12-20 10:14); its `$finish:722` does not exist in
the committed TB (sites 626/740/767), and the committed `tb_versus_top_boot.sv` plusarg-gates KBDTEST
(`+kbdtest`: lines 487/618/715/1183-1194) while the baseline-era TB ran keyboard injection
unconditionally. All boot-critical gates are byte-identical between runs (G1 `t_ms=83.128` polls=831,
`C062READ t=84132279000 D=00 d7=0`, `C6XX-HIT t=214438134000 A=c605`, G2=862, G3=2); everything
before the first INJE (t=83.08 ms) is identical. The baseline's 2nd `$C062` read (t=231533710000)
fires immediately after `KBDTEST PASS` — injection stimulus; without `+kbdtest` the machine reads
`$C062` once at boot. TR traces: both 300 lines on the SAME time grid
(t=1368454578000..1368458605000), different CPU-address content (baseline `004e→c281` vs today
`c27e→c27f`) — state diverged after the kbdtest window. **Verdict:** today's log is the valid
default-config reference; the 12-19 baseline is stale, do not diff-compare. Lesson: when a formality
regression diffs vs an old baseline, check whether the TESTBENCH (not just RTL) changed — `$finish`
line numbers + plusarg gating are quick tells.

### 11.5 Current state + next

**Uncommitted** (awaiting owner commit-scope decision; named files only — the unrelated mouse WIP
`apple_mouse_in.sv`/`tb_mouse_in.sv`/`video.json`/`build_id.mif` stays out): expert-fix batch
(`versus_core_top.v` safe_a/b + hold backstop + passthrough fix; `sdram_storage.v` publish window;
`vs_sector_arbiter.v` DRAIN + reworked TB `tb_vs_sector_arbiter.sv` PASS; runner DP guard) — all
validated. **Shipping single-machine build unaffected:** all edits DUALPLAY-gated or netlist-identical
for single engine; default regression PASS today (§11.4). Untracked diag tooling kept for Phase 1c:
`verilog/tb/tb_versus_diag.sv` + `run_tb_versus_diag.sh`.

**Next:** Phase 1c sim — dual-play gates in `tb_versus_top_boot` (mount-gated dual release, Δ=0..4
collision, NOFILE escape, hot-reload re-arm, parking-delay watchdog for the widened `safe_a`) +
`WOZ=1 DP=1` run + default/WOZ regressions. Then Phase 2 (score tap, §5) / Phase 3 (game-over freeze,
§6).

### 11.6 Rev 5 (2026-12-21): Phase 1c sim gates — expert sim verdict, implementation, DP-run result

*(Supersedes the §11.5 "Next" — Phase 1c dual-play integration is now green.)*

**Expert sim-gate verdicts** (BRIEF_EXPERT_REVIEW_VERSUS_PHASE1C_SIMGATES_2026-12-21; read-only,
binding; every claim re-verified against RTL before folding in):
- **D1 = (a)+(c).** Normal cold boot proves the mount/release sequence but NOT that STALL stopped the
  CPUs → prove that in G4 (both machines running, reset inactive). G1 corrections: (i) the timing gen
  advances on `machine_ce`, NOT CPU reset — PHASE_ZERO toggles after CE rises even under reset
  (`apple2.v:620-654`); (ii) the hold FSM latches resolution, clears `holding`, then clears both STALL
  regs **one clock after** `holding` falls (`versus_core_top.v:1764` holding<=0 @E, `:1767-8` st<=0 @E+1)
  → assert both STALLs fall **together**, not on holding's/mount's edge.
- **D2 = (a).** Keep the forced Δ=0..4 sweep in the arbiter UNIT TB; in integration **require an observed
  overlap** between requests; add at most **ONE directed overlap case**, not a second sweep. **Per-engine
  data scoreboard**: latch the requested LBA, check ≥1 **complete block's** byte addresses + data against
  the fixture — a byte count alone is insufficient (the transport **can assert `sector_done` on abort**:
  `sdram_woz_transport.v:116-121,147-157`). Cross-engine A==B compare is the sound scoreboard (the fetcher
  maps LBA linearly `lba*512` over the SAME stored image; `sdram_sector_fetch.v:104`).
- **D3 = (c)** both: NOFILE = zero-size `0082` then `008F` → code 2 (`sdram_storage.v:910-917`). FAIL =
  after a previous result is visibly valid, `0082` with declared size **above the 64 MiB cap**
  (`SDRAM_CAP=32'h0400_0000`, `:691`) with **no** streamed data → a fresh valid low-to-high transition,
  code 1, **dual release** (this is the publish-window regression test). **Do NOT use a byte flip** — the
  verifier **reports** the computed CRC (`:888 res_crc<=v_crc32_74`) but does not **compare** it; no
  expected-CRC register exists. A timeout alone is NOT a pass. Hot failure: both **resume** prior
  execution without reset.
- **G4/G5 binding:** prove forward execution **before** the load, **no CPU progress or per-machine RAM
  write requests while parked**, and **resumed execution** from the parked state after release, with reset
  **inactive throughout**. Measure each park latency from the new-load event; require STALL to latch on the
  **first eligible safe edge**. A RAM canary helps, but **cumulative write counts cannot establish the
  sequence**.
- **Runner ordering:** dual-play FIRST, then WOZ-only, then shipping. The runner must **fail explicitly**
  (marker check).

**Gate implementation** (`tb_versus_top_boot.sv`, all under `ifdef VERSUS_DUALPLAY`, +428/-0 lines, LF
0-CR, lint clean on BOTH WOZ+DP and WOZ-only): G1 mount-gated dual release (fall-edge sampler `dp_edge`
cycle-count), G1-c1 PHASE_ZERO-during-reset counters, G2 per-engine data scoreboard (512-bit addr mask +
first-full-block capture + overlap detect + cross-engine byte compare), G3 NOFILE (zero-size → code 2),
G4 forward/parked-flat/resumed + park latency + first-safe-edge lag, G5 park-hammering guard (0 we /
addr-$Cxxx / ram_we while parked), G3-FAIL (over-cap size → code 1 + fresh-valid-edge release). Runner
`run_tb_versus_top_boot.sh` requires a `DUALPLAY GATES RAN` marker when DP=1 (mirrors the KBDTEST pattern).

**G1 cross-domain observation race (found by review BEFORE the long run; fixed).** `clk_74a` = 13.468 ns
(74.25 MHz) is ~5.2× FASTER than `clk_core_14318` (~69.8 ns, 14.318 MHz). The mount settle
`repeat(20) @(posedge clk_74a)` ≈ 269 ns ≈ only ~3.85 clk_core cycles, but the mount-rise → holding-fall
→ st-fall chain spans **3 clk_core edges (~210 ns)** AFTER the mount lands inside that window → the G1 gate
read the negedge-sampled fall regs before the sampler recorded them (false "fall not observed"). Fix: a
bounded observation wait (poll up to 400 clk_74a ≈ 5.4 µs) before the gate reads; the timing assertion
(`safall==sbfall==hfall+1`) is unchanged. **General rule:** any TB gate reading a negedge-clk_core-sampled
register after a clk_74a-domain settle must poll (bounded) for the sample, never read once.

**DP run v1 — 4 gates FAILED (a metric bug, NOT a machine bug).** v1 (`run_boot_v1_actmetric_FAIL.log`)
passed G2/G3/G5/G3F-res_code/park-latency but failed G4-forward, G4-resume, G3F-forward, G3F-resume, all
`dA=0 dB=0`. Root cause: `actA`/`actB` count `a_we`/`b_we` = **RAM writes**. The `cpu_late` TR lines prove
the machines ARE executing — `a_cpu_addr` advances through `$fcab..$fcae/$60fe` — but `rwe=0` in ALL 340
samples: the CPU sits in a **read-only wait loop**. So the RAM-write delta is 0 even while running, and
G5's "0 writes while parked" was **vacuous**. The expert had warned "cumulative write counts cannot
establish the sequence."

**Fix — `progA`/`progB` CPU-progress counters.** Change-counters on `dut.a_cpu_addr`/`dut.b_cpu_addr` (the
CPU address outputs, `[15:0]`, `versus_core_top.v:797/806`), sampled negedge clk_core with `!==` (X-safe).
The address bus changes on **every bus cycle while the CPU runs** (read-only loop included) and **FREEZES
when STALL parks** the core — both 6502 models hold on `ce && !stall && rdy && !in_stp`
(`wdc65c02/cpu_65c02.sv:639`, `nmos6502/cpu_65c02.sv:740`), and the freeze is **immediate** (the guard
blocks further ce updates once `st_a_r=1`; no multi-cycle latency). G4/G3F forward + resume require
`progA/progB ≥ 2`; G4 parked-flat requires `== 0` after a 96 clk_74a (~1.3 µs > 1 CPU cycle) freeze-settle
before the snapshot. `actA`/`actB` are kept for the informational WOZACT report + the pre-existing
VERSUS_WOZ "machine B unaffected (actB≥100)" gate (cumulative, passed, out of scope).

**General TB lesson (load-bearing).** A "CPU is executing / made progress" gate must use a signal that
ticks under ANY execution including read-only wait loops — the CPU **address-bus change-count** does; a
**RAM-write count does not** (blind to read-only). Corollary: a "no progress while parked" check is only
non-vacuous if the running metric would be >0 — pair it with a freeze-settle so the snapshot lands on a
definitely-frozen bus.

**DP run v2 — PASS (all gates).** `results_tb_versus_dp/run_boot.log` (walltime 2869 s, rc=0):
`DPG2` cross-engine 512/512 match LBA0000 + overlap lba=0002 (both engines 8192 B / 16 reqs); `DPG3`
NOFILE res_code=2, hold released, CPUs resumed in place; `DPG4` **fwd(dA=28 dB=28)/parked(pd=0/0)/
resumed(rs dA=27 dB=28)** — the non-vacuous sequence proof (28 running → 0 frozen → 27 resumed), park lat
140 ns ≤ 3000, first-safe-edge 70 ns ≤ 300; `DPG5` clean park (0 violations / 102 samples); `DPG3F`
over-cap → res_code=1 + fresh-valid-edge release; `DUALPLAY GATES RAN`; `TB_VERSUS_TOP_BOOT PASS`,
OVERALL PASS.

**Current state + next:** Phase 1c dual-play integration is **green**. WOZ-only single-engine + default
shipping regressions are running to confirm the DUALPLAY-gated TB changes do not perturb them (all edits
gated; lint clean on both configs). When green → **Phase 2** (score RAM tap + display, §5), then
**Phase 3** (game-over freeze, §6). The `progA/progB` progress metric is reusable for the Phase 3 freeze
check (prove the CPU is held at game-over the same way it is proven held at a disk park).

## 12. Rev 6 (2026-12-22): Phase 2a — score tap + config channel (implemented)

### 12.1 Expert verdict

`review_OWNO66L2ZEA7Z6PF2MB5LVTYBP` (DESIGN via MyAgentHQ, item
`work_P32GVFIXA6YG2XOZ6JDGFDWIV5`, brief = `attachment_5543JEQFWEYD4DWJDZAIRVFC7L@1`):
**APPROVED**, `findings[]` empty, every decision re-verified in-tree @ `0db491d`. Two MANDATORY
premise corrections:

- **P2-1b**: Match Reset interact type must be `"action"`, NOT `"check"` — a persisted check re-fires
  at EVERY boot (host writes persisted values before Reset Exit) and the per-frame RMW write stream
  would make "pulse on ANY write" a permanent reset. RTL safety recipe adopted: track `mr_last` on
  74a; pulse iff `data[0] && !mr_last`; then `mr_last <= data[0]` — safe under BOTH the press-only
  and the per-frame host models. Bench item: confirm APF's actual action-write behavior on the next
  owner hardware pass (confirmation, not a blocker).
- **P2-4**: the score display must be a STANDALONE layer, not a diag-overlay-v2 extension — the entire
  diag machinery is inside `` `ifdef VERSUS_DIAG_IN `` (`versus_core_top.v:1084-1187`) which NO build
  sets (qsf = SBS+WOZ only; runner sets neither). Applies to 2b, not 2a.

Other confirmations: P2-2 toggle-strobe CDC (synch_3 is per-bit `common.v:70-72` → sample the index
only on toggle transition; ≥1 machine clock of settling proven by the shared synch path); P2-3
decode-at-capture with a small sequential double-dabble (~32-40 cycles), NOT a combinational divider;
P2-5 new `VERSUS_SCORE` define; P2-6 synthetic fixture first (F6: aux at $2000-3FFF depends on
STORE80/HIRES_MODE/RAMWRT — a wrong-bank guess fails silently); P2-7 modularization + unit TB on
synthetic vectors (SRAM-model pokes CONFIRMED unable to fire the tap); P2-8 scope split 2a→2b→3 with
Phase-1c artifacts committed first (done: `ec7cb5e`).

**Ack blocker**: `acknowledge_review` is not in the coder session's tool catalog (only
`respond_to_finding`, and findings are empty). Review stands at `status=answered`; ack from a session
that has the tool. Per server rule, no transport probing.

### 12.2 What was implemented (2a = config + tap + capture + TBs, no display)

- **NEW `src/fpga/core/apple2e/versus_score_tap.v`** (LF): two UNCONDITIONAL modules (the
  vs_sector_arbiter pattern — registered source + gated instantiation):
  - `versus_score_cfg` — 74a latches for Game Profile @0x01F0002C (interact id 23) and Match Reset
    @0x01F00030 (id 24) with NO reset interaction (host writes land before Reset Exit — the
    2026-12-19 lesson); profile toggle is VALUE-CHANGE qualified (RMW rewrites don't re-toggle);
    `mr_last` edge recipe; toggle-strobe CDC (synch_3 WIDTH(1) toggles + WIDTH(4) index; machine
    domain samples `profile_m` on `rise|fall` of the synced cfg toggle); bring-up LUT: 0=Off,
    1..4 = synthetic fixtures @$0300 (LE/BE/packed-BCD/ASCII, aux=0). `gameover_val` deferred to
    Phase 3 (nothing consumes it in 2a).
  - `versus_score_tap` — per-machine passive tap. **DEVIATION from the brief's §5.1 edge expression**
    (documented in the module header): capture + decode-kick are LEVEL-qualified; `tap_count` keeps
    edge semantics as a debug aid. Reason (verified in RTL): PHI0/PHASE_ZERO is a timing-generator
    state window (`timing_generator.v:94-114`), so one write's `we` can span several clk_core cycles
    and two back-to-back stores can hold `we` high across CONSECUTIVE cycles — edge-only qualification
    would miss writes 2..4 of a 4-byte consecutive burst. Level capture is idempotent (`di` is stable
    across a write window) and takes adjacent-cycle bursts on their own cycles. Sequential
    double-dabble (32 iterations, ~2.3 µs) for LE/BE; direct nibble gather for BCD/ASCII; kick-
    restart per tap (final decode after the last byte wins; ≤1-frame transient accepted per P2-3).
    Clears: machine reset (async high, `machine_reset_a/b`) / `match_reset` pulse / `new_load` level
    (`stor_new_load_m` under WOZ, tied 0 outside).
- **`versus_core_top.v`** (LF, +74): `` `ifdef VERSUS_SCORE `` block after `machine_b` — `u_score_cfg`
  + `u_score_tap_a/b`; tap outputs OPEN in 2a (2b consumes them for the score layer). Bridge
  readback untouched (default-0 casex covers the new addresses — F8).
- **`src/fpga/apf_apple2.qsf`** (mixed EOL — insert written LF to match neighbors, CR count unchanged
  at 896, numstat +4/−0): `versus_score_tap.v` registered; the `VERSUS_SCORE` macro is deliberately
  NOT set until 2b consumes the outputs.
- **interact.json** (canonical `sd_root_versus/...`, LF enforced by the deploy script; `sd_root/`
  mirror synced byte-identical): id 23 "Game Profile" list/persist/writeonly/defaultval 0
  @0x01F0002C (Off + 4 fixture options); id 24 "Match Reset" **action**/writeonly @0x01F00030
  value 1 (no persist/defaultval — momentary). 5 of 16 budget (F7). New manifest against an old
  bitstream = inert entries (safe direction; deploy stages manifest+bitstream as a contract pair).
  Schema caveat: no in-repo `action` example exists — fields follow the official spec quote in the
  review ("action writes `value` when pressed"); the bench pass confirms.
- **TBs/runners**: NEW `verilog/tb/tb_versus_score_tap.sv` + `verilog/run_tb_versus_score_tap.sh`
  (unit, 38 checks, explicit PASS marker + watchdog); `tb_versus_top_boot.sv` +90 (`sc_mr_cnt`
  negedge sampler + `score_gate_blk`: IG1 profile sample, IG2/IG3 mr edge semantics through the real
  bridge path, IG4 Off, IG5 informational tap peek, `SCORE GATES RAN` marker);
  `run_tb_versus_top_boot.sh` +15/−0 (`SCORE_EXTRA` + marker enforcement; SBS half via existing
  `VS_EXTRA` passthrough).

### 12.3 Verification

- **Unit TB: 38/38 PASS** (first run, walltime 0.014 s): C1-C5 (LUT sweep, Off/defaults, mr_last
  edge semantics incl. RMW storm + re-arm, value-change toggle); T1-T10 (LE/BE/BCD/ASCII goldens,
  window edges $02FC/$02FF/$0304 rejects, aux qualification both directions, multi-cycle we window,
  ADJACENT-cycle burst (the level-qualification case), en gate, match_reset/new_load/reset clears,
  kick-restart convergence at 2-cycle spacing).
- **Lint**: `versus_core_top` 5/5 combos (default, WOZ+SCORE, WOZ+DP+SCORE, WOZ+DP regression,
  SBS+SCORE) and TB 2/2 combos (WOZ+DP+SCORE, SBS+SCORE), 0 errors, zero score-related warnings.
- **Sim: all green.** Integration `WOZ=1 DP=1 SCORE=1` (results_tb_versus_dp_score, walltime 2837 s,
  rc=0): every DPG gate PASS (DPG2 cross-engine 512/512 + overlap lba=0002, both engines 8192 B/16
  reqs; DPG3 NOFILE code 2; DPG4 fwd=28/parked=0/resumed=27; DPG5 clean park; DPG3F over-cap code 1
  + fresh-valid-edge release) AND every score gate PASS — SCOREG1 bridge 0x2C=1 → LE fixture sampled
  in the machine domain (18 polls), SCOREG2/3 mr_last edge semantics through the real bridge path
  (pulse / identical-rewrite no-edge / 0-write re-arm / next press pulses), SCOREG4 profile=0 → Off;
  `DUALPLAY GATES RAN` + `SCORE GATES RAN` + `TB_VERSUS_TOP_BOOT PASS`. SCOREINFO (informational):
  tap_a=0 tap_b=0 digits=0 — the DOS-boot window writes nothing at $0300 aux=0 (fixture address is
  collision-free; also confirms the real-CPU tap-firing gate needs the purpose-built image / first
  verified title). Default shipping re-run (results_tb_versus_default2, 876.5 s): PASS, C062MON
  reads=1 d7set=0 c6xx_visits=1 = the valid non-kbdtest reference — define-off build unperturbed.
  WOZ-only re-run skipped: the score block is preprocessor-excluded and the WOZ+DP regression lint
  is clean.
- **Deferred**: real-CPU tap-firing integration gate with a purpose-built WOZ image — no WOZ image
  builder exists in-tree, and per P2-6/F6 a wrong-address fixture fails silently; it lands with the
  first empirically verified title. Residual risk for 2a: tap input net miswiring at top level — the
  connections are three wire taps (`a_we/a_addr[15:0]/a_di/a_aux` + B mirror), inspection-verified.

## 13. Rev 7 (2026-12-22): Phase 2b — on-screen score display (implemented, sim verification in flight)

### 13.1 What was built (per the P2-4 standalone recipe)

- **NEW `src/fpga/core/apple2e/versus_score_overlay.v`** (LF): PURE COMBINATIONAL per-pane
  layer (no clock/reset ports — the vbl-anchored line counter `sline` (own copy of the dline
  pattern) and pane-local `dpl` live in versus_core_top; the module is scan position + score
  data in, zone/px out). Layout inside the P2-4 budget rows 19-26: score band rows 19-25
  (7-line 5x7 font), 8 glyph cells at 6-px pitch from x=224 (cells 224-271, 1-px gap per
  cell); leader marker = solid 8x8 at x=8-15 rows 19-26, drawn only while lit (its box does
  NOT blank the base when off; the band box always blanks when enabled — diag-zone precedent).
  Font: gf() digits 0-9 copied verbatim from woz_status_overlay.v:111-120 (same 35-bit
  convention). Display-order contracts: formats 0/1/2 = standard BCD MSB-first with
  leading-zero suppression (all-zero shows '0' in the last cell); format 3 = cap0..cap3
  left-to-right as-is (cells 4-7 blank; nibbles >9 fall through the gf default = blank).
- **versus_core_top.v** (LF, +~90): inside `ifdef VERSUS_SBS —
  * F3 restructure: `dpl` + `base_px` HOISTED out of the DIAG_IN branch into SBS scope;
    `mono_src` is now ONE assign for every define combination:
    `diag_zone_w ? diag_sq_w : (s_score_zone ? s_score_px : base_px)` with the inactive
    layers tied 1'b0 (constants fold; shipping bit-identical). Non-SBS path untouched
    (`mono_rgb = sel_video`).
  * `ifdef VERSUS_SCORE` display block: own `sline` counter (dline pattern, no reset);
    leader comparator (normalized MSB-first 32-bit word — formats 0/1/2 as-is, format 3
    reverses the low half; unsigned compare = lexicographic nibble compare); gate
    `s_score_en = score_cfg_en_m && (disp_mode == 2'd0)` — the score layer is SBS-only
    (fullscreen modes have no pane geometry; tap/capture stays WOZ-independent per P2-5);
    pane-scanned enables (`sbs_widx < 280` / `>= 280`); two overlay instances;
    `s_score_zone/px = a | b`.
  * 2a block: tap outputs now land on named wires (`score_digits_a_w` etc.) instead of open
    — consumed by the display in SBS+SCORE builds, trimmed otherwise.
- **INTERIM leader semantics** (documented in RTL): live leader = strictly higher normalized
  score; Phase 3 supersedes with the match-end winner latch (freeze flow §6).
- **qsf** (CRLF region — deliberate): `VERILOG_MACRO VERSUS_SCORE` SET (2b consumes the
  outputs) + `versus_score_overlay.v` registered + tap comment updated. EOL lesson: the
  region is CRLF throughout; the earlier "CR=896 unchanged" check was based on a misread
  `cat -A` — the correct invariant is region consistency (my 2a lines converted LF→CRLF,
  macro block written CRLF; CR=907 = 896+6+5). Git blobs are LF-normalized (text=auto), so
  worktree EOL is invisible to diffs either way.
- **TBs**: NEW `tb_versus_score_ov.sv` + `run_tb_versus_score_ov.sh` — pure-combinational
  unit TB vs a verbatim font-table copy (geometry wiring, not font content): **2091/2091
  checks PASS first run** (en=0 passthrough sweep; band zone box + boundaries; all-zero '0'
  display; leading-zero suppression; ASCII order; marker box on/off/boundaries; all 10 digit
  bitmaps; format1==format0 rendering; px⇒zone consistency). Boot TB +18: IG6 (SBS-nested —
  `s_score_en` live with profile=1 & disp_mode=0, leaders idle on a tie; pixel rendering is
  the unit TB's domain). `cell` is a Verilog reserved word (renamed `cell_sel`); the hoisted
  `dpl` reuses `sbs_bidx[8:0]` (expression part-selects are unsupported in this Verilator,
  and the 10-bit-mix avoided a new WIDTHEXPAND warning the hoist would otherwise surface).

### 13.2 Verification

- Lint (top): 8/8 combos clean — default, SBS, SBS+SCORE, WOZ+SCORE, WOZ+DP+SCORE,
  WOZ+DP+SBS+SCORE, SBS+DIAG_IN, SBS+DIAG_IN+SCORE — zero score/dpl/mono_src warnings
  (the diag-interaction combos prove the F3 restructure keeps every branch elaborating).
- Lint (TB): 4/4 — default, SBS+SCORE, WOZ+DP+SCORE, WOZ+DP+SBS+SCORE.
- Unit: overlay 2091/2091; tap 38/38 (2a, unchanged).
- Sim: **3/3 green.** (1) WOZ=1 DP=1 SBS+SCORE full integration
  (results_tb_versus_dp_sbs_score, 3021 s, rc=0): ALL DPG gates (DPG2 cross-engine
  512/512 + overlap lba=0002, DPG3 NOFILE code 2, DPG4 fwd=28/parked=0/resumed=27,
  DPG5 clean park, DPG3F over-cap code 1) + ALL score gates (SCOREG1-4 + SCOREG6
  display-enable path) + `DUALPLAY GATES RAN` + `SCORE GATES RAN` +
  `TB_VERSUS_TOP_BOOT PASS`; (2) SBS+SCORE (results_tb_versus_sbs_score, 889 s):
  SCOREG1-4 + SCOREG6 + markers; (3) default shipping re-run (results_tb_versus_default3,
  918 s, C062MON reads=1 = the valid reference): the F3 mono_src restructure is MEASURED
  non-perturbing for the define-off build (the pre-restructure 876.5 s default run agrees).
  SCOREINFO tap=0/digits=0 in all SCORE runs (DOS boot writes nothing at $0300 aux=0 -
  fixture collision-free). The TB's SBS section (SBSGATE checkpoints) is informational
  only (prints, never increments fails); score gates run at the end of the main flow after
  all video metrics.
- Owner hardware path now armed: qsf compiles SBS+WOZ+SCORE → the 2b build is flashable;
  bench items ride with it (P2-1b APF action-write behavior; score-band placement/legibility
  eyeball; marker/score visible with a fixture profile or a real title's LUT entry).