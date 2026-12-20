# PLAN: Versus Dual-Play — shared-disk versus, score extraction, game-over freeze

**Status:** EXPERT-REVIEWED (owner + specialist, 2026-12-20). **Rev 3 (expert re-review of rev 2):
§4.5 deadlock fix — NOFILE/FAIL release escape — plus hot-reload resume / cold-boot safety notes
and the machine-domain implementation note; §4.6/§8 Phase-4 geometry-tuple refinement. Rev 2
(owner-approved): added §4.5 boot/release sync + §4.6 engines-vs-fetch reconciliation. All eleven
decisions resolved (§9); four RTL hazards addressed in-design (§3). **Ready for Phase-1
implementation** (expert verdict 2026-12-20: solid once the release escape is in — it is).
**Date:** 2026-12-20
**Branch:** `versus` — HEAD `6b59f2c` (plan checkpoint) on `fca96d7` (WOZ disk-load stack, hardware-verified).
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
| CPU reset-over-stall priority | `cpu_65c02.sv:687` (`if (reset)` branch), `:711` (`we<=0`), `:740` (stall gate in else) |