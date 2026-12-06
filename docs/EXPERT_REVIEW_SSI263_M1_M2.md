# Expert review request — SSI-263 dual-socket card, Milestones 1 & 2

**Date:** 2026-12-04
**Project:** Analogue Pocket Apple IIe core (`apple2e-pocket`), Phasor slot-4 card
**Branch / worktree:** `feature/phasor-ssi263` (worktree `apple2e-pocket-ssi263`)
**Commits:** `b736b5f` (Milestone 1 gate PASS) → `a2826dd` (Milestone 2 checkpoint)
→ M2-close commit
**Asking for:** design review of the clock-domain crossings and the open design
decisions, **before** Step 2 card integration makes them expensive to unwind.
**Read-only requested** — no code changes needed from you.

## 0. Architecture already confirmed (please do not re-litigate)

- Both `ssi263_voice` engines and the shared `ssi263_xck_ce` run on the existing
  zero-phase **133.119993 MHz `sdram_ctrl_clk`** (second PLL, `apple2e_sdram_pll`
  outclk_0). No new PLL. 148.5 MHz held only as a fallback for a *demonstrated*
  cycles-per-tick shortage.
- Machine clock **14.311905 MHz**; ratio to fabric 9.30117.
- The engines are **not** on the machine clock: at 14.3 MHz the 8-sample glitch
  filter never settles (Q3 half-period ~3.5 clocks) -> missing XCK -> silence.
- Do **not** use the SDRAM controller reset as card/Apple reset.
- Q3 is a derived clock phase (function of PHI0/AX/RAS_N/CLK_7M and the H-counter
  low bit), not a divide, and not display-mode dependent.
- No Votrax / SC-01 on Phasor: `HAS_SC01(1'b0)`, votrax ports tied 0.

Companion documents: `docs/SSI263_DUALSOCKET_HARNESS_BRIEF.md` (v2),
`docs/SSI263_CLOCK_DOMAIN_REVIEW.md` (v3), `docs/HANDOVER_SSI263.md` sections 3
and 3b.

## 1. Milestone 1 — live Q3 gate: PASS, prediction confirmed exactly

Harness: production `machine/timing_generator.v` + production
`src/fpga/core/phasor/ssi/ssi263_xck_ce.sv`, one full frame (2,218,329 fabric
clocks = 238,500 machine clocks), `verilog/ssi263/tb_ssi263_q3gate.sv`.

| Measurement | Prediction (machine clocks) | Measured |
|---|---|---|
| Rise period | 129x7 + 1x9 per 912 repeat | 7: 33,725 / 9: 261 / **other: 0** (ratio 0.00768 vs 1/130 = 0.00769) |
| High dwell | 4 | 4: 33,986 / **other: 0** |
| Low dwell | 3, with 5 once per repeat | 3: 33,725 / 5: 261 / **other: 0** (`low5 == period9`) |
| Rises vs enables | equal | 34,058 machine-tap = 34,058 fabric-tap = 34,058 enables |
| `min_enable_gap` | >= 62 fabric clocks | **65** (max 84, 0 violations) |

Fabric-domain bands match the quantisation: 65/66 (7 mc), 83/84 (9 mc), high dwell
37/38, low 27/28 and 46/47. Measured cycle ratio 9.3014 vs 9.30117.

**Consequence we want your opinion on -> Question 5 below.**

## 2. Milestone 2 — card write mailbox + IFR ordered event channel: PASS

New production files: `src/fpga/core/phasor/ssi/ssi263_card.sv` (two `ssi263_voice`
+ shared `ssi263_xck_ce` + the crossings) and
`src/fpga/core/phasor/ssi/ssi263_ifr_cdc.sv`. Harness
`verilog/ssi263/tb_ssi263_card.sv` — real `timing_generator` Q3, real `via6522_v2`,
real engine tree. **57 checks, 0 errors**, deterministic over two runs.

- **Write gate** — compared against *actual engine delivery* observed at the card's
  fabric-side engine bus (`dbg_write_*`), never the mailbox's own acceptance claim:
  single, dual-select (one delivery, socket mask `2'b11`), **120 back-to-back writes
  at maximum legal rate**, and all 6 sub-cycle phase offsets — exact in count, order,
  socket mask, register and data.
- **IFR gate** — set-then-clear stays two ordered records; both sockets on one fabric
  edge coalesce into one record; an over-capacity burst **reports** overflow instead
  of hiding it; reset with a record in flight leaves no stale record and no stale
  IRQ; `ifr_valid` exactly one machine clock.
- **End-to-end** — a real engine completion (114,941 machine clocks after a `DURPHON`
  + `RATE=0xF0` + power-on sequence) crosses the channel, sets the real VIA CA1 flag
  (`IFR` reads `1000_0010`), asserts IRQ, and is dismissed by a PORTA read.

Two real RTL bugs were caught by this harness (both in new code, not the ported
engine): an inverted "still owed" compare that killed the channel after one record,
and **`ifr_set`/`ifr_clr` latched instead of returning to zero** — a stuck-high
`ifr_set[1]` made the VIA's set-wins rule suppress the CA1 clear forever, while
`ifr_valid` still looked perfectly like a single pulse.

## 3. Questions — ranked by cost of discovering later

### Q1 (most important). Is my IFR buffer depth actually sufficient?

Your brief says: use a one-entry acknowledged mailbox **only if** a second event
cannot arrive before the first is free; otherwise a small async FIFO.

I implemented **one held-payload slot + one skid slot = 2 records buffered** (plus
one inside the consumer), crossing via a single-bit handed/taken toggler pair. I
justified it as "completions are hundreds of fabric cycles apart, drain rate is one
record per ~9.3 fabric cycles".

**But my own I3b test disproves "unreachable" as a blanket claim:** 8 events on
consecutive fabric cycles lose everything past 2 — overflow asserts. The two sockets
complete phonemes *independently*, so two completions landing inside the ~10-fabric-
cycle round trip is possible. I think the rate is very low (completions ~1e5 machine
clocks apart x 2 sockets), but a lost IFR event is a dropped interrupt — an audio
glitch that will be miserable to reproduce on hardware.

- Is that probability argument sound, or should this be the small async FIFO after
  all? I would rather deepen it now than after Step 2.
- Is there a *deterministic* case I am missing — e.g. the card-mode-change D7
  re-route (`ssi263_bus_wrapper.sv:348-360`) producing two records alongside a
  normal completion?
- Should same-cycle coalescing be extended, or is "one record per fabric cycle,
  oldest first" the right invariant?

### Q2. Is the quasi-static payload read across domains airtight?

The machine side samples fabric-domain registers directly (`held_q` in
`ssi263_ifr_cdc`; `sock_hold_q`/`reg_hold_q`/`data_hold_q` in `ssi263_card`),
relying on the argument "the payload is held stable until the consumer's ack
returns, so only a 1-bit toggler truly crosses".

- Is that round-trip argument airtight given the 2-flop sync in both directions and
  the possibility of the producer advancing while the consumer's ack is in flight?
- What STA treatment do you want in Step 2 — `set_false_path` on the payload bus
  plus `set_max_delay` on the togglers, or `set_clock_groups -asynchronous` between
  `sdram_ctrl_clk` and the machine clock?
- Is there a cleaner structure (real async FIFO with Gray pointers) you would insist
  on for a shipping design despite the ALM cost?

### Q3. `overflow` semantics

Currently **sticky, cleared only by reset, and not visible to the CPU**. A loss can
happen once and be indistinguishable at runtime from "no loss ever", and my harness
had to count rising edges to make per-test checks meaningful. What contract do you
want: sticky flag plus clear-on-read, a pulse, a counter, or a CPU-readable
diagnostic register?

### Q4. Module boundary (two deviations, mine, flagged not hidden)

1. I extracted **`ssi263_ifr_cdc.sv`** as a separate production module. The brief
   named only `ssi263_card.sv`. Motivation: with `HAS_SC01=0` the engines **never**
   assert `via_ifr_clr`, so set-then-clear and simultaneous-same-bit are unprovable
   through them, and extracting it makes the ordering contract unit-testable. Cost:
   one more module in the budget.
2. I **did not** instantiate `ssi263_stereo_mixer` in the card; it publishes two
   16-bit signed mono streams + valids. Rationale: the brief's card contents are "two
   engines + shared xck_ce + CDC" and Milestone 2 gates nothing on audio timing. M3
   would add the mixer, the LRCK-derived `audio_tick`, and the held-stereo-pair I2S
   crossing. Should the mixer live inside `ssi263_card.sv`?

### Q5. Dead deferral path

M1 shows `min_enable_gap = 65`, never 62: nominal Q3 never approaches the converter
floor, so `rise_pending_q` deferral in `ssi263_xck_ce.sv` **cannot be exercised by
real traffic**. It is shipping logic that no milestone tests unless we add directed
glitch/early-edge stimulus. Is that acceptable, do you want a directed test (and if
so, what glitch model), or would you simplify the converter?

### Q6. Remaining coverage gaps we should agree on

- The thin integration test through the **real card decode** cannot run yet: `PHASOR`
  has no fabric-clock or Q3 input (Step 2 adds them). So decode -> socket mask ->
  engine ordering is proven only at the wrapper boundary today.
- **`machine_ce` pause/resume** and the **`ss_wdata[18]` savestate load of Q3** are
  still untested (M1 ties `machine_ce=1`, `ss_wren=0`).
- The brief's **"a D7 read immediately after a write returns the written value"**
  needs a decision on what "immediately" means on the Pocket model, where the bus is
  one access per cycle (`devselect` is pure combinational decode): the mailbox round
  trip adds ~2 machine clocks before the engine sees the write. Does software
  actually read D7 that fast, and if so is a latency-induced stale read acceptable?

## 4. Reproduce

```bash
cd <workspace>/apple2e-pocket-ssi263
bash verilog/ssi263/run_tb_ssi263_q3gate.sh 2>&1 | tail -32   # expect Q3GATE_PASS
bash verilog/ssi263/run_tb_ssi263_card.sh  2>&1 | tail -35   # expect CARD_M2_PASS
```

Each rebuilds (~2 min Verilator). `rc=127` with no output is this host's AV killing a
freshly linked PE — just re-run.

## 5. Verification status — explicit about what is NOT proven

- **Nothing here has been through Quartus.** Both new files are simulation-only and
  are not yet in the project source list.
- Verilator proves logic and ordering. It does **not** prove FPGA timing,
  metastability behaviour, or that `ASYNC_REG` on the Q3 pair survives the fitter.
- The ALM budget is genuinely open: the last full compile reports 14,922/18,480 (81%)
  with the SSI files registered but **uninstantiated**, so two engines + wrappers +
  CDC + mixer have not been counted against the remaining 3,558 ALMs.
- Suggested checks when you look at synthesis: `ASYNC_REG` survival on
  `q3_sync1_q`/`q3_sync2_q`, and whether the payload buses get the constraints
  decided in Q2.

## 6. TRIAGE - all four findings VERIFIED against the code (2026-12-05, read-only)

| # | claim | verdict | evidence |
|---|---|---|---|
| 1 | txn checker prints FAIL without failing the gate | **TRUE** | `tb_ssi263_card.sv:353` prints only; `checks++` runs, `errors++` does not. Verdict is `errors==0 && checks>=20` (line 696) and the runner greps only for `CARD_M2_PASS`. |
| 2 | IFR socket bits reversed vs the write interface | **TRUE, latent** | `ssi263_ifr_cdc.sv:66` builds `{ev_a,ev_b}` -> `ifr_sock[1]=A`; `ssi263_card.sv:77` declares `wr_sock` as `{B,A}` (bit0=A). The module header (line 23) says `{B,A}`, so the comment contradicts the code. R1 proves it: a socket-A completion logged `sock=10`. No test asserts individual IFR bits (only `2b11`, lines 417/540), and nothing consumes `ifr_sock` until Step 2. |
| 3 | config crossing is not coherent | **TRUE** | `ssi263_card.sv:131` 2FFs the whole byte (`cfg_pcr_q <= via_pcr; cfg_pcr_s <= cfg_pcr_q`) = one synchroniser per bit, so a multi-bit change can present a transient intermediate value. `ssi263_bus_wrapper.sv:348-351` then ACTS on `card_mode` plus `via_pcr[0]` to reroute a pending D7 -> a transient can mis-reroute. |
| 4 | reset safety only proven for simultaneous reset | **TRUE** | my own I4 comment says "then reset both domains together". `ssi263_ifr_cdc.sv`: `req_tog_q` resets under `f_rstn` (89), `ack_tog_q` under `m_rstn` (141) - independent. Machine-only reset with `req_tog_q=1` leaves `req_m1/m2` cleared, so after release the difference is re-detected and the payload recaptures -> replay. |

Nuance on #1: every transaction check printed `ok` in the passing run, so the recorded M2 numbers are
not falsified - but the gate was never self-proving, so it must not be quoted as a PASS until it fails
on a deliberately corrupted expectation.

Also accepted: my drain-rate figure (one record per ~9.3 fabric clocks) is a clock ratio, not the
handshake round trip, so Q1 capacity is UNPROVEN until the real bound is derived from the FSM. The P1
sweep moves Q3 sub-cycles only, never the machine/fabric clock phase, and the W2 "maximum legal rate"
is a cooperative requester gated on `wr_wait`, not a real-bus timing proof. Q4 and Q5 answers accepted
as written.

## 7. Fix order (expert disposition, adopted)

1. Make the verdict real: every comparison must fail the gate; add a negative control (corrupt one
   expected transaction, confirm `CARD_M2_FAIL` end to end through `run_tb_ssi263_card.sh`).
2. Pick ONE socket convention (`{B,A}` = the write interface) and fix `rec_new`; add A-only / B-only /
   both assertions against **two independently checked VIAs**, not a single VIA fed the raw mask.
3. Define configuration ordering: transfer mode/PCR coherently (ordered control channel or coherent
   handshake), state its ordering vs writes, completions and reset, and give each voice its own PCR.
4. Specify coordinated channel reset/flush incl. assert/release skew; keep it separate from SSI263AP
   warm-reset semantics - do not reset the engines merely to simplify the mailbox.
5. Prove IFR capacity from the handshake bound (enumerate events from both completions, mode reroute
   and control ops); keep two slots only if the bound supports it. Probability is not acceptable.
6. Re-verify M1+M2, then Step 2 decode integration and audio (mixer stays outside the card; stagger
   voice-valids so a mixed old/new stereo pair cannot be published).

## 8. Fix progress (2026-12-05)

**Item 1 DONE - the gate is now self-proving.** `check_transactions_at` increments
`errors` on a failed comparison (it previously only printed). The runner forwards
`SIM_ARGS` to the sim. Negative control verified end to end:

```
SIM_ARGS="+NEGCTRL" bash verilog/ssi263/run_tb_ssi263_card.sh
   NEGCTRL: corrupted exp_data[exp_base=0]
   W1: mismatch at 0 exp{s=1 r=0 d=7a} got{s=1 r=0 d=85}
=== M2 SUMMARY: checks=61 errors=1 ===
CARD_M2_FAIL errors=1 checks=61
TB-RESULT: FAIL
```

Placement of the corruption mattered: it must be **after** the writes that append
the expectations and before the check. My first attempt put it at test start, where
`exp_data[exp_base]` is still the next free slot and the corruption would simply
have been overwritten - a negative control that silently passes, which is worse than
no control because it manufactures confidence.

**Item 2 DONE for the convention.** `rec_new` is now `{ {ev_b, ev_a}, ... }` =
`{B,A}`, matching `wr_sock`. Pinned by tests rather than by comment: I1 A-only ->
`2'b01`, new **I2b** B-only -> `2'b10` (the case that distinguishes `{A,B}` from
`{B,A}`; I1 + I2 alone cannot), I2 both -> `2'b11`, and R1's real socket-A
completion -> `2'b01`. Result **61 checks, 0 errors**, plus the normal run
re-verified as PASS.

**Item 2 REMAINING:** the reviewer asked for **two independently checked VIAs**.
The card still does not route by `ifr_sock` - there is no consumer before Step 2 -
so per-socket *routing* is unproven even though the encoding now is. Deferred with
the Step 2 decode integration.

**Items 3, 4, 5 were NOT STARTED at the time of the triage above. Item 3 is now
DONE (next paragraph); 4 and 5 remain open. Q1's verdict (probability is not an
acceptable losslessness argument) still stands for items 4/5.**

**Item 3 DONE (2026-12-05 session 2).** `ssi263_card.sv` now crosses
`{apple_res, card_enabled, card_mode, via_pcr_a, via_pcr_b}` as a COHERENT SNAPSHOT:
a latest-wins value synchroniser (Munger-style) - machine side launches the 21-bit
bundle when it differs from the last launch and the ack has re-synced (payload frozen
while in flight), fabric side 2FFs the req toggle and captures the WHOLE bundle in one
fabric cycle. No tearing window exists (capture at ~3 fabric clocks after the flip;
payload cannot change until >= 18 fabric clocks after it). Sub-machine-cycle
intermediate values are skipped - justified by the documented Pocket bus model (one
access per cycle, 6502 >= 2-cycle instruction cadence), stated in the module header
rather than hidden, and flagged for hardware re-check if that model is wrong.
Per-voice PCR: the old single `via_pcr` fed both voices; now `via_pcr_a` / `via_pcr_b`
(each Step-2 VIA's `pcr_out` goes to its own voice). `ssi263_bus_wrapper.sv` gained
`mode_coherent`/`mode_change` inputs; the D7 re-route block now requires
`mode_change && mode_coherent` on the change edge - structural tautology under the
card (card_mode is combinational from the snapshot register, so a change edge IS a
mode_change cycle), an assertion against a future bypassed crossing. Ordering
vs writes/completions/reset stated in the module header (same-cycle write+config
spread < ~4 fabric clocks, accepted as within real-hardware PCR-routing ambiguity;
relaunch-not-loss after either-side reset). Verification taps `dbg_cfg_snap/
coherent/change`.

Harness (tb_ssi263_card.sv, card now wired Step-2-form: PCR A from the REAL VIA
`pcr_out`, mode via an m_clk register): C0 settle, CA1 every published snapshot was
ever a real machine value (whole run), CA2 a simultaneous mode+PCR change on ONE
machine edge crosses as EXACTLY ONE snapshot equal to {res1,en1,mode5,pcrA09,pcrB00},
CA4 stimulus proof the change really flipped mode AND pcrA bits on that edge, C1
pending-D7 re-route end-to-end (drain leftovers; MB->PHASOR asserts direct IRQ 3 m_clk
after the machine-domain edge; back-to-MB re-raises a CA1 event into the real VIA and
PORTA dismisses it), C2 per-voice PCR (pcr_a[0]=1 suppresses ONLY socket A's
completion; socket B still publishes and sets the flag). CA1 has its own negative
control (`+CA1NEG` injects a bogus snapshot -> errors=1, CARD_M2_FAIL, verified).
Result: **87 checks, 0 errors, deterministic over two full builds** (previous 61/0).
Calibration TB ties `mode_coherent/mode_change` to 1'b1 (constant config there; the
reroute block never fires) and still PASSES unchanged. Q3 gate still PASSES unchanged.
The +150000 m_clk post-P1 drain makes the ~115k-m_clk engine completions cover the
C tests' re-arm windows deterministically.

**Item 4 DONE (2026-12-05 session 2).** Coordinated channel reset spec
implemented and gated. The epoch rule is symmetric: *whichever domain resets,
both sides re-agree on the quiescent toggle state*; a reset-side flush reaches
the far side through a 2FF'd copy of that reset (the sync chain lives OUTSIDE
the flush branch - a self-referential flush condition can never exit, caught
by the first I6 run: the fabric config side stayed flushed forever). Applied
to: (a) `ssi263_ifr_cdc` - m_rstn flushes the fabric producer side (stale
record DISCARDED, never replayed - the exact replay the review predicted; I6
proves 0 new-epoch publications) and f_rstn resets the machine consumer side
(no phantom record through a stale-ack compare); (b) `ssi263_card` write
mailbox - m_rstn flushes the fabric consumer side, f_rstn ABORTS the machine
producer side (without the abort, `wr_pending_q` stuck high forever after any
fabric-only reset: the ack can never return - the deadlock I7c reproduces);
(c) the config channel - both directions: machine-only reset flushes then
RELAUNCHES the live bundle (CR1 proves relaunch == live bundle), fabric-only
reset resets the producer side (relaunch-not-loss, level-sampled bundle).
Skew contract stated in the modules: producer-domain reset must be held >= 4
machine clocks (trivially true for apple_res, thousands of cycles); the
release-safety argument is structural, not a race bet: a toggle cannot complete
its round trip inside the flush window because the ack only moves after the
window ends. Engine semantics untouched: nothing resets the engines to
simplify a mailbox (explicit review instruction); note I7b/I7c drop f_rstn
mid-session, which DOES reset the engines (f_clk-domain power interruption) -
sequenced before the completion-dependent C tests, which re-arm from whatever
state results.

Harness additions: I6 (machine-only reset with a record in flight), I7b
(fabric-only reset after a COMPLETED write - no re-fire), I7c (fabric-only
reset RACING the delivery - abort OR exactly-once, never torn/double/stuck,
channel usable after), CR1 (config relaunch proof).
Result: **102 checks, 0 errors** (was 87), negative controls still fail
(`+NEGCTRL` errors=1, `+CA1NEG` errors=1), calibration and Q3 gates unchanged.

**Item 5 DONE (2026-12-05 session 3).** Capacity proven from MEASURED
handshake behavior, per the review's 4 steps:
1. *Measured, not re-derived*: S5a drives the channel saturated (event every
   fabric clock) and timestamps publications at the ports: sustained service
   = **28.0 fabric clocks (~3.02 machine clocks) per record** - the
   reviewer's round-trip figure, not my old ~9.3 clock ratio (explicitly
   falsified by the measurement, exactly as the review demanded).
   S5b: single-event present->publish = 41 f; S5d: write-channel wr_wait
   window = 19 f (all port-tapped, no hierarchical refs).
2. *Enumerated sources*: each voice emits <=1 via_ifr_set pulse per fabric
   cycle (single register): completions (both sockets), mode/PCR reroutes
   (both voices), Votrax (dead, HAS_SC01=0). Response-table quantisation
   gives >=8192 effective ticks (~330k f) between same-socket completions;
   same-cycle multi-socket arrivals COALESCE to one record (proven through
   the real engines, S5d2: dual-select arms both -> one {B,A}=2'b11 record,
   zero loss); config reroutes need two STA instructions >=4 m_clk apart.
3. *Bound*: worst legal burst inside one service epoch = 2 interleaved
   records. S5c drives exactly that (events on adjacent fabric cycles) ->
   two intact ordered records, zero overflow. S5e drives three interleaved
   arrivals (beyond the legal envelope): overflow REPORTED exactly once,
   first two records intact, third REFUSED not torn - loss is bounded,
   visible, never silent, and any overflow under legal traffic remains a
   hard failure.
4. *Verdict*: held+skid (2 records) + 1 in the consumer **is sufficient for
   the proven legal bound**; kept, no async FIFO. The module header now
   carries the measured numbers and the enumeration instead of the old
   probability text.
RTL: the `skid_free` expression was briefly reworked (speculative-move
absorption) and REVERTED to the original - a trace showed the original
already reports (never silently drops) the third arrival, and absorbing it
would order a record ahead of an unacked launch (reset-replay hazard).
Result: **124 checks, 0 errors** (was 102); negative controls re-verified
failing (`+NEGCTRL`, `+CA1NEG`); calibration and Q3 gates unchanged.

**All five review items are now DONE.** The Step-2 gate list in §7 is
complete. Step 2 (card instantiated in `phasor.v`, `sdram_ctrl_clk`/Q3
routing, per-socket IFR→VIA, decode window $C020–$C02F, CPU-wait
backpressure) was IMPLEMENTED 2026-12-06 — see
`docs/SSI263_NEXT_SESSION_HANDOVER.md` §3a for the full contract and the
gate results; the Quartus full compile is the remaining validation step.

