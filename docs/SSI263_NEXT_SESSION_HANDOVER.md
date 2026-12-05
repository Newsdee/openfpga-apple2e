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
| HEAD | `234074a` (M2 gate repair + socket convention). Tree **clean**. |
| History | `b736b5f` M1 gate PASS → `7ce81a5` M2 live (57/0) → `628c4b3` review triage → `234074a` |
| Milestone 1 (live Q3 gate) | **PASS**, expert cadence predicted exactly. Accepted as useful evidence. |
| Milestone 2 (card CDC) | **PRELIMINARY.** 61 checks / 0 errors, gate now self-proving. Items 3–5 open. |
| Milestone 3 (PCM parity + audio) | not started |
| Quartus | **never run on any of this.** Neither new file is in the project source list. |

## 2. Reproduce (expect PASS)

```bash
cd /e/MiSTer/Apple-II_FPGAdev/apple2e-pocket-ssi263
bash verilog/ssi263/run_tb_ssi263_q3gate.sh 2>&1 | tail -32   # Q3GATE_PASS
bash verilog/ssi263/run_tb_ssi263_card.sh  2>&1 | tail -40   # CARD_M2_PASS (61 checks)
SIM_ARGS="+NEGCTRL" bash verilog/ssi263/run_tb_ssi263_card.sh 2>&1 | tail -12
#   ^ must print CARD_M2_FAIL errors=1 / TB-RESULT: FAIL. That is the negative control
#     proving the gate can fail. If it ever prints PASS, the gate is broken again.
```

`rc=127` with **no output** = this host's AV killing a freshly linked PE. Re-run (the runner
rebuilds/relinks → new hash). Each build ~2 min; sim ~1 s.

## 3. Do next — §7 items 3, 4, 5, then Step 2

### Item 3 — configuration coherence (start here)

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

### Item 2 remainder + Step 2

- **Two independently checked VIAs** routing by `ifr_sock` (encoding is now proven; routing
  is not, because nothing consumes `ifr_sock` yet).
- `phasor.v` has **no fabric-clock or Q3 input** — Step 2 adds them, plus `$C000–$C007`
  decode, IFR wiring, 18-bit L/R audio out, `sdram_ctrl_clk` routing, two VIAs.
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

1. `git log --oneline -4 && git status` to confirm the state above still matches.
2. Run the three commands in §2 — including the negative control — before touching anything.
3. Start item 3 (config coherence + per-voice PCR) in `ssi263_card.sv`; it is the cheapest
   remaining correctness bug and it gates Step 2's decode integration.
4. Do **not** launch a full Quartus compile; the user runs those manually. Prepare the
   project and say exactly what to compile and which reports to check.
5. No commits without being asked.
