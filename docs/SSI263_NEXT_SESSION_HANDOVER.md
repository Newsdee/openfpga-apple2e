# SSI-263 on the Pocket — fresh-session handover (2026-12-05)

Non-dated filename deliberately: `.gitignore:125` is `docs/*_20[0-9][0-9]-[0-9][0-9]-[0-9][0-9].md`,
which silently ignores fully-dated names in `docs/`.

## 0. Read these first, in this order

1. `AGENTS.md` (this worktree) — HDL rules, MSYS/EOL/Git safety, harness gotchas.
2. `docs/EXPERT_REVIEW_SSI263_M1_M2.md` — the review request **plus the expert's answers
   and my verified triage** (§6 findings, §7 fix order, §8 progress). This is the source
   of truth for what is open and why.
3. `docs/HANDOVER_SSI263.md` §3 (Milestone 1), §3b (Milestone 2), §5 (toolchain gotchas).
4. `docs/SSI263_DUALSOCKET_HARNESS_BRIEF.md` (v2) and `docs/SSI263_CLOCK_DOMAIN_REVIEW.md` (v3).

## 1. State

| item | state |
|---|---|
| Repo / branch | worktree `apple2e-pocket-ssi263`, branch `feature/phasor-ssi263` |
| HEAD | `55133c8` (handover checkpoint). **Uncommitted on top: review items 3+4 implemented and gated** (files: ssi263_card.sv, ssi263_ifr_cdc.sv, ssi263_bus_wrapper.sv, ssi263_voice.sv, tb_ssi263_card.sv, tb_ssi263_calibration.sv; progress in `docs/EXPERT_REVIEW_SSI263_M1_M2.md` §8). |
| History | `b736b5f` M1 gate PASS → `7ce81a5` M2 live (57/0) → `628c4b3` review triage → `234074a` gate repair → `55133c8` handover → [uncommitted items 3+4] |
| Milestone 1 (live Q3 gate) | **PASS**, expert cadence predicted exactly. Re-verified after items 3+4. |
| Milestone 2 (card CDC) | **PRELIMINARY.** 102 checks / 0 errors, gate self-proving, two negative controls. Items 3+4 DONE (session 2); item 5 open. |
| Milestone 3 (PCM parity + audio) | not started |
| Quartus | **never run on any of this.** Neither new file is in the project source list. |

## 2. Reproduce (expect PASS)

```bash
cd /e/MiSTer/Apple-II_FPGAdev/apple2e-pocket-ssi263
bash verilog/ssi263/run_tb_ssi263_q3gate.sh 2>&1 | tail -32   # Q3GATE_PASS
bash verilog/ssi263/run_tb_ssi263_card.sh  2>&1 | tail -40   # CARD_M2_PASS (102 checks)
SIM_ARGS="+NEGCTRL" bash verilog/ssi263/run_tb_ssi263_card.sh 2>&1 | tail -12
SIM_ARGS="+CA1NEG"  bash verilog/ssi263/run_tb_ssi263_card.sh 2>&1 | tail -12
#   ^ both controls must print CARD_M2_FAIL errors=1 / TB-RESULT: FAIL
#     (transaction gate and snapshot-coherence gate can each fail). If either
#     ever prints PASS, that gate is broken again.
```

`rc=127` with **no output** = this host's AV killing a freshly linked PE. Re-run (the runner
rebuilds/relinks → new hash). Each build ~2 min; sim ~1 s.

## 3. Do next — Step-2 follow-ups (audio) and hardware

> **2026-12-06 session 3:** Items 3, 4, AND 5 are all **DONE** (item 5:
> capacity MEASURED — sustained service 28.0 fabric clocks/record = the
> reviewer's ~3 machine-clock derivation, confirmed at the ports; sources
> enumerated; held+skid verdict kept with S5a/S5b/S5c/S5d/S5d2/S5e).
> **Step 2 is also now IMPLEMENTED**: `ssi263_card` is instantiated in
> `phasor.v` (see §3a below), `sdram_ctrl_clk` + Q3 routed from the top,
> both VIAs consume `ifr_sock`-routed records, PCR crosses per-voice, and
> both files are registered in `apf_apple2.qsf`. Gate ladder re-verified:
> card 124/0, calibration PASS, Q3 PASS, tb_phasor unchanged (5 known D3
> failures — same set as HEAD, verified in a clean baseline worktree),
> modeswitch ALL PASS, both negative controls fail correctly. Quartus
> full compile NOT yet run (user-launch; project is prepared — see §3a).
> Their original problem statements are kept below as history.

### 3a. Step 2 as implemented (2026-12-06)

- **SSI window: I/O bytes $20-$2F** (`$C020-$C02F`), native mode only.
  IMPORTANT RECONCILIATION: PLAN §86 proposed `$C000–$C007`, but
  `tb_phasor_modeswitch` M4a pins native-mode byte `$C400` as UNDRIVEN
  (bus-float contract) — the pages collide. `$20-$2F` is free of VIA
  responses in native mode (A4=A7=0), gated off in compat, and keeps G3
  "unchanged outcomes" literally true. If speech software is ever written
  to a fixed map, change the one `ssi_page` decode line in `phasor.v`.
- **Write mailbox**: `wr_stb` = one `PHASE_ZERO_R` slot, one launch per
  bus access (`ssi_launched_q` dedup — a 4-cycle STA spans two slots and
  the measured 19-f `wr_wait` window can end between them; without dedup
  a command would publish TWICE). Backpressure: `O_SSI_WAIT = ssi_we &
  wr_wait` OR-ed into `CPU_WAIT` at the top (same 14.3 MHz domain, no
  synchronizer needed; mechanism proven by `cpu_wait_hdd_m`).
- **Socket/reg encoding**: `sock = I_ADDR[3]`, `reg = I_ADDR[2:0]`
  (AppleWin-style: reg 7 = command), `wr_sock` one-hot. NOT dual-select;
  dual-select coalescing stays harness-proven only (S5d2).
- **Reads**: byte $C027/$C02F → `{d7_sock,7'h00}`; other window reads →
  0xFF (cannot corrupt VIA reads — no VIA responds in the window).
- **IFR → VIAs**: `ifr_valid` gates `ifr_set_ext/clr_ext` per `ifr_sock`
  bit (left VIA = sock[0] = socket A, right = sock[1]). CA1(bit1) set-wins
  semantics live in `via6522_v2`; the ext ports were their documented
  reservation since porting.
- **IRQ**: `direct_irq` (Phasor-native mode, socket-combined) joins
  `O_IRQ_L`; Mockingboard mode keeps the IFR CA1 path (compat traffic
  never launches writes because the window is native-only — compat SSI
  via VIA-port handshake remains UNMODELED, as in the plan).
- **Resets/clocks**: `m_clk = CLK_14M`, `f_clk = CLK_FAB` (top:
  `sdram_ctrl_clk`), `Q3_RAW` (top: `m_clk2m` = `timing_generator.Q3`, no
  new clock), `m_rstn`/`f_rstn` = registered/2FF'd `I_RESET_L`,
  `apple_res = I_RESET_L` (idle-high contract per harness),
  `card_enabled = I_ENA_H`, `card_mode = native_mode ? 5 : 0`.
- **ROM**: `$readmemh` path via `` `ifdef SSI_ROM_PATH`` (localparam
  `SSI_ROM`, default `core/phasor/ssi/ssi263_sc02_rom.mem` = correct from
  the Quartus CWD `src/fpga`); Verilator runners pass `+define+` with the
  repo-root-relative path and compile all 16 SSI sources.
- **SDC**: NO change needed — machine (mp1 g0) vs fabric (mp2 g0) are
  already async-grouped in `apple2e_core_constraints.sdc`; verify in the
  next TimeQuest report that card sync chains show as cross-group paths.
- **Audio**: card `audio_a/b(+valid)` deliberately UNCONNECTED (Milestone
  3: mixer + I2S crossing; card runs with `audio_tick=1'b0` internally,
  engine datapath quiescent — same as every harness run to date).
- **What a full compile must show**: ~+2000-2500 ALM (dual engines) vs
  3,558 headroom; `ssi263_sc02_rom.mem` found (no Error 276002); no
  latch/multi-driver errors in the card tree; TimeQuest cross-domain
  paths to the card = async-excluded; machine-domain worst slack
  unaffected (card logic lives on the 133 MHz fabric side; the mailbox
  machine half is thin). If ALM overflows: single-socket fallback
  (parameter `SSI263_TYPE=0` on voice B via card param, per plan §Step3.2).

### Item 3 — configuration coherence (history)

`ssi263_card.sv:131` 2FFs whole bytes: `cfg_pcr_q <= via_pcr; cfg_pcr_s <= cfg_pcr_q;`.
That is **one synchroniser per bit**, so a multi-bit change can present a transient
intermediate value for a cycle or two. It matters because `ssi263_bus_wrapper.sv:348-351`
**acts** on `card_mode` together with `via_pcr[0]` to reroute a pending D7 — a transient
can mis-reroute an interrupt. My original comment ("slow updates", "no field-coherent
requirement") was wrong; the review rejected it.

Required: transfer mode/PCR **coherently** (ordered control channel, or a coherent
configuration handshake), and *state* its ordering relative to writes, completions and
reset. Also: **one `via_pcr` input currently feeds both voices** (`ssi263_card.sv:74`) but
the integrated card has **two VIAs** — give each voice its own PCR.

### Item 4 — independent-reset replay

`ssi263_ifr_cdc.sv`: `req_tog_q` resets under `f_rstn` (line 89), `ack_tog_q` under
`m_rstn` (line 141) — independent domains. With the request toggle already high, a
**machine-only** reset clears `req_m1_q`/`req_m2_q` and `ack_tog_q`, so after release the
difference is re-detected and the stale payload **recaptures → replayed IRQ**. My I4 test
resets both domains together, so this is unproven, not safe.

Required: specify coordinated channel reset/flush including assert/release skew. Keep it
**separate from SSI263AP warm-reset semantics — do not reset the engines just to simplify
the mailbox.**

### Item 5 — prove IFR capacity from the handshake (not probability)

My "one record per ~9.3 fabric clocks" was a **clock ratio**, not the round trip. The path
is: `req_tog_q` flip → `req_m1_q` → `req_m2_q` → `cap_q` (≈3 machine clocks) → `ack_tog_q`
→ `ack_f1_q` → `ack_f2_q` → `held_free` (≈2+ fabric clocks). So sustained service is closer
to **one record per ~3 machine clocks (~28 fabric clocks)** — and the review explicitly
rejected probability as a losslessness argument.

Required, in order:
1. **Measure** record-to-record service in the harness (don't re-derive it on paper).
2. **Enumerate** every event source: both sockets' completions, the mode-reroute D7 path
   (`ssi263_bus_wrapper.sv:348-360`), and supported control operations.
3. Bound worst-case burst × service latency, including pause/reset behaviour.
4. Keep held+skid (2 records) **only if** the bound supports it; otherwise size a proven
   async FIFO from the bound. Deeper is not automatically a proof.

I3b currently proves events past 2 are lost; it does **not** prove such a burst is reachable
from legal card traffic. That is exactly the missing link.

### Item 2 remainder + Step 2 (DONE 2026-12-06 — see §3a)

- ~~**Two independently checked VIAs** routing by `ifr_sock`~~ done §3a.
- ~~`phasor.v` has **no fabric-clock or Q3 input**~~ done §3a. Remaining
  Step-2-adjacent work (Milestone 3): 18-bit L/R audio out + mixer + I2S.
- Reviewer's Q6 additions: real decode→both sockets→both VIAs incl. IRQ clear; coherent
  mode/PCR changes around pending completions; reset/disable with pending writes and IFR
  records; real `timing_generator` pause/resume (`machine_ce`) and the `ss_wdata[18]`
  savestate load of Q3; earliest legal write→D7 read **at the real CPU sampling edge**.
- Two honesty notes the review flagged and I accepted: my P1 loop sweeps **Q3 sub-cycles
  only**, never the machine/fabric clock phase the mailbox samples; and W2's "maximum legal
  rate" is a **cooperative requester gated on `wr_wait`**, not a real-bus timing proof — the
  Pocket model is one bus access per cycle with purely combinational `devselect`.
- Replace "D7 read immediately after a write returns the written value" with the real
  semantics: relevant writes **clear** D7, completion **sets** it.
- Constraints: `apple2e_core_constraints.sdc` **already declares machine and fabric clocks
  asynchronous** — a `set_max_delay` stacked under an overriding false path may do nothing.
  Keep sync stage-to-stage paths timed, bound the bundled-data path against real capture
  latency, and verify actual TimeQuest coverage rather than assuming.
- First real fit risk: **3,558 ALM headroom** for two engines + wrappers + CDC + mixer has
  never been counted (last full compile 14,922/18,480 with the SSI files registered but
  uninstantiated).

## 4. Decisions — do not re-litigate

- Engines + shared `ssi263_xck_ce` on the existing zero-phase **133.119993 MHz
  `sdram_ctrl_clk`**; no new PLL; 148.5 MHz only for a *demonstrated* tick shortage. At
  14.3 MHz the 8-sample glitch filter never settles → silence.
- **`HAS_SC01(1'b0)`**, votrax ports tied 0 (Phasor has no Votrax).
- Do not use the SDRAM-controller reset as card/Apple reset.
- Extracting `ssi263_ifr_cdc.sv` as its own module: **endorsed** by the review.
- Mixer stays **outside** `ssi263_card.sv`: **endorsed**, with the contract — voices signed
  16-bit mono + valid, mixer signed 18-bit L/R, cross exactly one completed stereo pair
  for the defined next frame, publish silence on reset/disable, and **deliberately stagger
  the voice-valid pulses** so a mixed old/new pair cannot be published.
- `overflow` stays sticky as the minimum diagnostic, but must be exposed through an existing
  debug facility, prefer explicit clear over clear-on-read, and **must not invent an
  Apple-visible register** that changes card compatibility. Any overflow under *legal*
  traffic should be fatal in verification.
- Deferral path `rise_pending_q` in `ssi263_xck_ce.sv`: review said **keep and test it**
  (6 directed cases listed in §Q5, incl. multiple qualified rises while pending — a 1-bit
  flag cannot count arbitrarily many arrivals, so state the allowed input envelope).

## 5. Meta-lessons from this cycle

1. **A gate that cannot fail is worse than no gate.** Fix the verdict before trusting a
   number. Also place negative controls where they can't be silently overwritten — my first
   `+NEGCTRL` corrupted the next free slot and would have manufactured confidence.
2. **A correct one-cycle `valid` says nothing about its payload.** `ifr_set` stayed latched
   after publish; the VIA's set-wins rule then suppressed the CA1 clear forever. Actively
   zero event payloads when idle.
3. **`{A,B}` vs `{B,A}` needs the asymmetric case.** A-only + both-sides tests cannot pin
   bit order; only B-only can.
4. **Don't describe the stimulus as if it were the constraint.** "Clock ratio" ≠ handshake
   round trip; "cooperative requester" ≠ real bus; "moved Q3's sub-cycle phase" ≠ clock
   phase sweep.
5. When a check contradicts itself, add the counter that **distinguishes** the candidate
   causes. Two wrong hypotheses died instantly once I counted `ifr_valid` pulses in a window
   (=0, with `stages=00`, `overflow=0`) → stuck payload, not a traffic race.
6. Verify claims against code before acting on them — including an expert's. All four review
   findings were true, but each needed a line-number confirmation first.
7. Two shell hazards I hit: a long `git commit` heredoc got truncated mid-message (use
   `-F file`), and one mangled quote nearly ran `rm -f verilog/ssi263` (a directory; it
   failed harmlessly). Never mix heredocs with inline `rm`.

## 6. Suggested first actions

1. `git log --oneline -4 && git status` to confirm the state above still
   matches (items 3+4+5 and Step 2 are uncommitted working-tree changes on
   `55133c8` unless committed since).
2. Run the commands in §2 — including BOTH negative controls — before
   touching anything.
3. Ask the user to launch `apf_apple2_build.bat` (cold ~33 min; qsf changed
   so the cache is invalidated anyway) and check: map RPT for
   `ssi263_card`/`ssi263_ifr_cdc` elaboration + ALM delta in fit.summary vs
   14,922/18,480; sta.summary for machine/fabric async groups on the new
   chains; NO readmemh file-not-found error.
4. After the fit: on-hardware speech audition needs software that uses the
   `$C020-$C02F` window (documented §3a) — a raw-SSI test program, not stock
   Phasor disks (those use the VIA-port handshake, still unmodeled).
5. No commits without being asked.
