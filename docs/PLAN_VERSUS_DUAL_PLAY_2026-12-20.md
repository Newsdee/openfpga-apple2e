# PLAN: Versus Dual-Play — shared-disk versus, score extraction, game-over freeze

**Status:** DRAFT for expert review (owner + specialist). Not started.
**Date:** 2026-12-20
**Branch:** `versus` (HEAD `fca96d7` = "versus: dual-machine Apple IIe core + WOZ disk-load stack")
**Build gate:** all work is `VERSUS_WOZ` / `VERSUS_CORE` define-gated; the shipping single-machine
build must stay byte-identical (proven by the 18-gate default regression after every change).

---

## 1. Goals

**Near term (this plan):**
1. **Same disk on both sides** — both machines boot/run from one mounted WOZ image so two players
   compete against each other on the same software.
2. **Score extraction** — snoop each machine's RAM for player-score data and present the leading
   player on screen.
3. **Game-over freeze** — detect when a player's game ends and freeze that core (STALL) until the
   other player finishes, then present the result.

**Later (out of scope here, but the architecture must not block it):**
- A **different WOZ per side** (machine A and machine B load independent images).
- Write support (today WP is hardwired ON; the write lane is structurally NO-GO in this core).

---

## 2. Current architecture (grounding — all refs verified in-tree)

### 2.1 WOZ storage + engine (`src/fpga/core/apple2e/versus_core_top.v:1300-1496`, `ifdef VERSUS_WOZ`)
- **M0 image path:** host firmware streams `disk.woz` (Assets/apple2e/common/, bridge window
  `addr[31:26]==0`) after the `0082` dataslot handshake → `sdram_storage` (`:1321`): slot_fifo →
  `disk_store` → SDRAM, CRC32 readback verify → `woz_mount_ctl` (`:1482`) mounts.
- **M1 engine (machine A only):** `disk_ii_woz` (`:1413`) on **machine A's slot-6 bus**
  (`a_io_sel[6]`, `a_dev_sel[6]`, `a_pz`, `a_cpu_addr`, `a_di`→`a_dout`); `sdram_woz_transport`
  (`:1455`, "single-block"); `sdram_sector_fetch` is **single-client, one outstanding sector,
  read-only** (`sdram_sector_fetch.v:24,30`).
- **Machine B disk pins are OPEN** (`:934-944`): `ADDR`, `PHASE_ZERO`, `IO_SELECT`,
  `DEVICE_SELECT`, `CPU_WE` all unconnected → B has no disk today.
- Drive 1 inactive, WP hardwired ON (`:1429` `D1_WP/D2_WP=1'b1`, `:1444` `IMG_READONLY=1'b1`),
  `eject_req` tied 0 (`:1490`), savestate clients tied off (`:1388-1406`).

### 2.2 Machine control hooks (`machine/apple2.v`, byte-pinned — DO NOT EDIT without owner sign-off)
- **`STALL`** input (`:90` "1: hold the CPU in place (OSD pause)") → CPU `.stall()`; both machines
  tie it to `1'b0` (`versus_core_top.v:907,936`).
- **`cpu_frozen`** output (`:143`, `assign cpu_frozen = STALL && !CPU_EN_RAW` `:698`) — currently open.
- **`machine_ce`** clock-enable (`:71`) — `ce_a`/`ce_b` today.
- **`ss_*` savestate/sideband port** (`:67-70`, `:138-141`). Read mux (`:803-813`):
  `addr==3` HRAM/soft-switches, `==4` READ_KEY/phase, `==5|6` **timing state** (scheduler predictor),
  `==7` video, **default = CPU register readout** `{reg_pc, reg_a, reg_x, reg_y, reg_s, flags, ir}`
  (`machine/cpu/nmos6502/cpu_65c02.sv:1537`). Versus pins `ss_addr=5` (`:920,949`) for the scheduler.
- **`DBG_T65_REGS`** (`{PC,S,P,Y,X,A}`, `:134`) is **tied to `64'd0`** (`:692`) — "the nmos6502 core
  exposes a savestate bus, not a direct register-file port." Not a free PC tap.
- CPU selection: `cpu=1` → `wdc65c02` core (`:768`); `cpu=0` → `nmos6502` (`:721`). Versus uses `cpu=1`.

### 2.3 Shared SRAM + scheduler (`src/fpga/core/apple2e/sram_scheduler.v`, Stage 4B experimental)
- Physical address = `{player, addr[15:0]}` (17-bit); **reads priority, fixed A>B tie-break**;
  writes commit round-robin in predicted-safe windows; **no CPU wait states ever inserted**.
- Predictor replicates timing_generator HAL from **ss word5** (`:8-13`). The ss timing word is
  consumed continuously — this is why `ss_addr` is pinned to 5.
- Hardware-proven reference contract is `sram_backend.v` (single-machine); the scheduler is the
  versus addition with a differential TB (`tb_sram_frontend.sv`, 150,034 cycles zero-mismatch).

### 2.4 Video + overlay (`versus_core_top.v:954-1148`)
- SBS compositing: per-pane 280-px line buffers `lb_a_*`/`lb_b_*`, `sbs_px` selects A|B (`:1003-1030`).
- **Diagnostic overlay v2** (`:1035-1132`): monochrome 8-px indicator SQUARES drawn in BOTH panes at
  pane-local columns, per-event frame counters (`STICK_FRAMES=20`), line anchor at vblank (`dline`,
  `dpl`). `mono_src = diag_zone ? diag_sq : base_px` (`:1132`) → `mono_rgb` (`:1137`) → `apf_rgb`
  (`:1141`) → `apf_stream_video` (`:1143`).
- `disp_mode`: 0=SBS, 1=A, 2=B (`:1130-1131`). This overlay is the natural host for a score/winner
  display.

---

## 3. Feature 1 — same disk on both sides

**Approach: duplicate the M1 engine, share the M0 image.** The image data is read-only and static
after verify, so two engines can read one SDRAM region concurrently (arbitrated SDRAM reads). What
must be per-machine is the **drive state** (`disk_ii_woz` track/phase/scan/shift register) — two
machines cannot share one controller.

Work items:
1. **Wire machine B's slot-6 bus** to a second `disk_ii_woz` + `sdram_woz_transport`:
   `b_addr`, `b_pz`, `b_io_sel[6]`, `b_dev_sel[6]`, `b_cpu_we`, `b_di`, and a `b_dout` mux into the
   B peripheral data path. (These pins exist but are open — `:934-944`.)
2. **Fetch arbitration** — `sdram_sector_fetch` is single-client. Two options:
   - **(A) one engine, two clients** (recommended first): extend the fetcher/transport to accept
     `fetch_req` from either machine's transport and serialize (one outstanding sector). Disk reads
     are slow (~36 µs/sector at 1 byte/machine-cycle); serialization is acceptable and the logic
     delta is small.
   - **(B) two fetch engines** (one per machine), both reading the shared image through
     `sdram_word_owner` (already a multi-client arbiter — extend it for a 2nd read client). More
     parallel, more logic.
3. **Mount / fault isolation.** `woz_mount_ctl` today takes ONE `transport_fault` and unmounts the
   shared image on it. With two machines, a fault in A's engine must NOT unmount B (and vice versa).
   Decision needed: per-machine mount/lifecycle controllers sharing the single load result
   (`stor_res_*`, `mc_img_size`), with mount-level shared but fault/unmount per machine.
4. **`sdram_word_owner`**: extend for the 2nd fetch client (option B) or keep single fetch (option A).

**Resources:** duplicating M1 (controller + transport + fetch arbitration) is roughly +1–2k ALM on
top of the current WOZ build (9,228/18,480 ALM ≈ 50%). SDRAM is a non-issue (one 234 KB image).
**Must confirm with a Quartus compile** (owner-run) before hardware.

**Risk:** the scheduler/predictor and fetch timing are cycle-exact; any change to fetch pacing needs
differential TB coverage (extend `tb_versus_top_boot` + a dedicated dual-engine fetch TB).

---

## 4. Feature 2 — score extraction + on-screen display

**Approach: passive RAM bus tap (recommended) — zero scheduler changes.** The full RAM transaction
is already visible on `versus_core_top` nets: per machine `ram_addr` (`a_addr`/`b_addr`, 18-bit),
write-data (`a_di`/`b_di`), write-enable (`a_we`/`b_we`), and read-return (`sched_a_do`/`sched_b_do`).

1. **Tap:** compare the machine's address (low 16 bits, qualified by bank/aux — see caveat) against
   the configured score address; **latch `a_di`/`b_di` on a write** (`ram_we` high) — the CPU stores
   the score into RAM on every update, so write-capture tracks the live value. Optionally also latch
   `sched_*_do` on reads.
2. **Per-game configuration:** score addresses are game-specific. Need a config channel (open
   question §8.5): bridge config registers, the core manifest, or OSD status bits. The versus core
   currently has **no media option** (`eject_req` tied 0, `:1306`), so this is new plumbing.
3. **Caveat — bank/aux qualification:** Apple II RAM is bank-switched (main/aux, language-card
   banks). `ram_addr[17:0]` carries region bits; the comparator must match the correct bank, or it
   will snoop the wrong byte. First pass: match `addr[15:0]` within the machine's main-RAM window.
4. **Display:** extend diagnostic overlay v2 (`:1035-1132`) to render the score. Two grades:
   - **Winner indicator** (cheap): reuse the existing square-overlay machinery — light a pane/corner
     marker for the leading player. No font needed.
   - **Numeric score** (richer): needs digit glyphs (0–9) — a small bitmap/ROM or hardcoded patterns,
     drawn in a corner/pane via the same `dline`/`dpl`/`mono_src` path. Confirm a font source
     (the pocket tree may not carry an Apple font ROM; the MiSTer core has `apple2_font_rom.v`).
5. **Alternative — active snoop:** an independent periodic read of the score address through
   `sram_scheduler` in a safe window. More robust (always-current value, not write-capture) but it
   is **scheduler surgery** on a Stage-4B experimental module with a differential-TB contract —
   higher risk. Recommend passive tap first; escalate to snoop only if write-capture proves
   insufficient for a target game.

---

## 5. Feature 3 — game-over detection + freeze

**Freeze mechanism (clean, verified):** assert **`STALL`** on the machine to end (OSD-pause
semantics, `apple2.v:90`; CPU holds, `cpu_65c02.sv:740` gates state updates on `!stall`). `cpu_frozen`
(`:698`) gives status. Wire a per-machine `freeze_a`/`freeze_b` from the detection logic into the
currently-tied-off `STALL` pins.

> **Verify (TB + hardware):** STALL holds the CPU but video timing (`timing_generator`, HBL/VBL) and
> the SRAM scheduler should keep running so the **frozen game screen stays displayed** and the
> predictor is not starved. Confirm STALL does not gate `machine_ce`/video or disturb SDRAM service.

**Detection — inherently game-specific; three candidate mechanisms:**
- **(a) RAM-flag via the Feature-2 passive tap (recommended):** the game writes a game-over /
  "player done" value to a known RAM address; the same tap that captures scores detects it. No new
  observation hardware, no PC risk.
- **(b) PC-based:** `reg_pc` lives in the CPU savestate readout at the **default `ss_addr`**
  (`apple2.v:813`, `cpu_65c02.sv:1537`), but versus pins `ss_addr=5` for the scheduler predictor.
   Options to observe PC:
   - time-multiplex `ss_addr` (5 ↔ default) and sample PC in a safe window — **delicate**, the
     scheduler predictor consumes timing continuously;
   - reconstruct from the **ADDR bus** (`a_cpu_addr`, already wired for A; B's `ADDR` is open) during
     opcode-fetch cycles — cycle-accurate, needs fetch qualification (`sync` is not exposed);
   - owner-approved edit of pinned `apple2.v` to expose a PC tap (e.g. wire `DBG_T65_REGS` from the
     register word) — **requires sign-off**, machine RTL is byte-pinned.
- **(c) score-threshold / no-change:** derive "game over" from the tapped score (e.g. lives hit 0,
   or score stops changing) — game-specific heuristics, least reliable.

**Recommendation:** RAM-flag (a) as primary — it reuses the Feature-2 tap and avoids the PC-observation
complexity entirely. Keep PC-based (b) as the fallback for games that signal game-over only by code
location. Either way the trigger is **per-game configured** (§8.5).

**Freeze flow:** detect A game-over → `freeze_a` (STALL A; A's screen holds) → B keeps playing →
detect B game-over → `freeze_b` / end match → present winner (Feature 2 display). A host/OSD control
should also allow manual freeze/unfreeze and match reset.

---

## 6. Cross-cutting

- **Per-game configuration channel** is the key new plumbing: score address, game-over address/value,
  and (later) per-side image selection. Candidates: bridge config registers (the `0xF8xxxxxx` window
  already carries host params), the core manifest (`interact.json`/`data.json`), or OSD status bits
  (mind the `tools/osd_alloc.py` allocation rules). Decide before implementing Features 2/3.
- **Resources:** Features 1+2+3 together are modest logic (M1 duplication + tap + overlay glyphs +
  freeze mux) but Feature 1's fetch/word-owner change and any overlay font could matter. **Compile
  to confirm** against the 18,480-ALM / 308-RAM-block budget.
- **Define-gating:** everything lands under `VERSUS_WOZ`/`VERSUS_CORE` (or a new `VERSUS_DUALPLAY`);
  the default build must stay bit-identical (re-run the 18-gate regression).
- **TB strategy:** extend `tb_versus_top_boot` (dual-disk mount + engine activity on BOTH machines,
  freeze/unfreeze, score tap); add a dedicated dual-engine fetch-arbitration TB; reuse
  `tb_sram_frontend` discipline for any scheduler-adjacent change. Differential vs the single-machine
  WOZ path where the image service is shared.
- **Hardware:** owner-run compile + flash; the WOZ disk-load path is already hardware-verified
  (machine A boots DOS 3.3), so Feature 1 extends a proven baseline.

---

## 7. Recommended phasing

1. **Phase 1 — dual-disk (Feature 1):** wire B's engine + fetch arbitration + mount/fault isolation.
   Gate: both machines mount and the engine reads on BOTH sides (sim), then compile + hardware.
2. **Phase 2 — score tap + display (Feature 2):** passive tap + config channel + overlay (winner
   indicator first, numeric glyphs if a font source is confirmed).
3. **Phase 3 — game-over freeze (Feature 3):** RAM-flag detection (primary) → STALL freeze flow →
   winner presentation. PC-based detection only if a target game requires it.
4. **Later — per-side images:** two SDRAM image regions + host protocol/firmware for two files. The
   Phase-1 per-machine engine structure extends to this without rework.

---

## 8. Open questions for expert review

1. **Fetch arbitration:** one 2-client engine (serialize) vs two engines (parallel + word-owner
   extension)? Latency vs logic trade.
2. **Mount/fault isolation:** shared `woz_mount_ctl` with per-machine fault masking, vs per-machine
   mount controllers sharing the load result?
3. **PC observation (if used):** ss time-multiplex vs ADDR-bus reconstruction vs owner-approved
   pinned-RTL edit vs RAM-flag-only? (Recommendation: RAM-flag-only for now.)
4. **Score tap:** passive write-capture sufficient for the target game(s), or is an active scheduler
   snoop needed (and is scheduler surgery acceptable)?
5. **Per-game config channel:** bridge registers vs manifest vs OSD bits? Who owns the address table?
6. **Display:** winner indicator vs numeric score; is a font/glyph source available in the pocket tree?
7. **Freeze semantics:** confirm STALL preserves video + scheduler service (frozen screen displayed).
8. **Bank/aux qualification** for the RAM tap (which window is "the score").

---

## 9. Key file / signal reference

| Concern | Location |
|---|---|
| WOZ stack wiring (machine A) | `versus_core_top.v:1300-1496` |
| Machine B open disk pins | `versus_core_top.v:934-944` |
| `disk_ii_woz` instance / slot-6 bus | `versus_core_top.v:1413-1449` |
| sector fetch (single-client, read-only) | `sdram_sector_fetch.v:1-34` |
| transport (single-block) | `sdram_woz_transport.v:1-37` |
| mount lifecycle (single fault) | `woz_mount_ctl.v:1-36` |
| STALL / cpu_frozen / machine_ce | `apple2.v:90,143,698,71` |
| ss read mux (timing vs CPU regs) | `apple2.v:803-813` |
| CPU register readout {reg_pc,...} | `machine/cpu/nmos6502/cpu_65c02.sv:1537` |
| DBG_T65_REGS tied off | `apple2.v:690-692` |
| SRAM scheduler (player regions, A>B) | `sram_scheduler.v:1-84` |
| RAM bus nets per machine | `versus_core_top.v:902-952` |
| SBS + diagnostic overlay v2 | `versus_core_top.v:1003-1141` |
| WOZ hardware-verified baseline | commit `fca96d7`; `results_tb_versus_woz_full` (engine sd_rd_reqs=16/8192 B) |