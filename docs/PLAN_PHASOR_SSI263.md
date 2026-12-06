# PLAN: SSI263AP speech for the Phasor card (Phase 3) — 2026-12-03

Status: **planned, not started.** Sequenced as step 2 of the Phasor work:
after the Phase 2 merge (Mockingboard removal, Phasor unconditional slot-4)
is shipped and HW-verified. New branch `feature/phasor-ssi263` from the
post-merge `main`.

## Goal

Add dual-socket SSI263AP speech synthesis to the Phasor card, matching the
physical card (both physical Phasor speech sockets contain SSI263AP devices),
using AppleTini's calibrated native-tract FPGA implementation. Guest speech
software (and the classic Speech Synthesis Card software, where address
compatible) should work unmodified.

## Source

AppleTini repo `E:\MiSTer\Apple-II_FPGAdev\appletini-one`, commit
`a336cfcdb5dfc4d870c95fde6f61d2280a4412b6` ("Credit Henri Asseily for the
SSI-263A table transcription"). **The local clone is shallow (depth 1) — at
implementation start, deepen the clone or re-verify this SHA before copying
files.**

Modules (14, 2,760 lines total, all SystemVerilog, single fabric clock):

| file | lines | role |
|---|---|---|
| `hdl/apple/ssi263_bus_wrapper.sv` | 444 | card-level: SSI reg bus, Votrax, VIA IFR injection, audio out, IRQ |
| `hdl/apple/ssi263_clock_core.sv` | 87 | independent SSI divider core |
| `hdl/apple/ssi263_control_core.sv` | 169 | SSI control path, raw phone, ROM, source state, clocks |
| `hdl/apple/ssi263_native_controller.sv` | 378 | scanner/transitions control |
| `hdl/apple/ssi263_native_engine.sv` | 127 | per-socket sequencing, DIV2, 48 kHz sample requests, deadline faults |
| `hdl/apple/ssi263_native_pitch.sv` | 142 | pitch policy |
| `hdl/apple/ssi263_native_source.sv` | 252 | source terms, held fricative-route switches |
| `hdl/apple/ssi263_native_tract.sv` | 477 | five-formant tract, 24-bit signed, reciprocal table (no general divider) |
| `hdl/apple/ssi263_parameter_rom.sv` | 17 | ROM wrapper |
| `hdl/apple/ssi263_response_timing.sv` | 156 | duration/frame counters for D7 and interrupts |
| `hdl/apple/ssi263_sc02_rom.mem` | 516 | 512-byte SSI-263A parameter ROM (readmemh; header records source SHA-256 `9C3BBA73…`) |
| `hdl/apple/ssi263_source_control.sv` | 186 | TPARM latches, source terms |
| `hdl/apple/ssi263_stereo_mixer.sv` | 178 | dual-socket → 18-bit signed L/R, volume (dB→Q14) + pan, smooth control changes |
| `hdl/apple/ssi263_voice.sv` | 65 | pass-through wrapper (instantiate `ssi263_bus_wrapper` directly instead) |
| `hdl/apple/ssi263_xck_ce.sv` | 82 | XCK from Q3 rising edges: 2FF sync + 8-cycle filter + min-62-fabric-clock spacing; `standalone` mode uses PHI0 edges |

Docs (read `SSI263_NATIVE.md` first — production path and current checks;
then `SSI263_FPGA_CANDIDATE.md` for arithmetic/clock limits/bus integration,
`SSI263_CAPTURE_COMPARISON.md` + `SSI263_ATTACK_AUDIT.md` for calibration
evidence, `SSI263_SONG_PREVIEW.md` for HW audition material):

`docs/SSI263_{NATIVE,NATIVE_IMPLEMENTATION,FPGA_CANDIDATE,CAPTURE_COMPARISON,ATTACK_AUDIT,SC02_ROM_FORMAT,SONG_PREVIEW,HOST_RENDERER}.md`

Verification assets: `hdl/sim/tb_ssi263_calibration.sv` (drives the checked
CPU-write trace from the physical calibration disk),
`scripts/sim_ssi263_calibration.py`, `scripts/analyze_ssi263_capture.py`,
host renderers `scripts/render_ssi263.py` + `scripts/ssi263_host/`.

## Facts verified 2026-12-03 (re-verify at start)

- **Single clock domain**: every SSI block runs on the fabric clock; `xck_ce`
  is a pulse, not a clock. AppleTini fabric = 133 MHz; Pocket machine =
  14.318 MHz (9× slower → internal timing is easier, not harder). Worst case
  is 121 fabric clocks from effective XCK to `tick_done` (doc: at 133 MHz the
  fastest NTSC Phasor XCK allows ≥130 — at 14.318 MHz the XCK period in
  fabric clocks is ~9× longer, so margin is large).
- **`audio_tick` = one 48 kHz PCM sample request.** Pocket I2S lrck is
  48 kHz; mclk is 12.288 MHz = 256×48 k exactly.
- **`audio_valid` can lag `audio_tick`** (the engine waits for an in-flight
  update; caller must consume on `audio_valid`, not assume same-tick arrival;
  second request while pending = fault).
- **Wrapper port list** (`ssi263_bus_wrapper`): `clk, rstn, apple_res,
  card_enabled, card_mode[2:0], audio_tick, xck_ce, ssi_write_strobe,
  ssi_reg[2:0], ssi_wdata, ssi_d7, votrax_write_strobe, votrax_wdata,
  via_pcr, via_ifr_set[6:0], via_ifr_clr[6:0], audio (signed 16),
  audio_valid, direct_irq, dbg_*`. Parameters: `SSI263_TYPE` (0=empty,
  1=P, 2=AP), `HAS_SC01`. `card_mode`: `PH_PHASOR = 3'd5` already defined.
  Physical Phasor: `SSI263_TYPE=2` (AP), no SC-01/Votrax device exposed.
- **IRQ path**: per-socket `via_ifr_set/clr[6:0]`; our `via6522_v2` already
  has the reserved `ifr_set_ext[6:0]`/`ifr_clr_ext[6:0]` ports
  (`via6522_v2.v:55-56`, wired to CA1=bit1/CA2=bit0 latches). `phasor.v:201`
  notes them as reserved for the SSI263. `direct_irq` joins the card IRQ
  line.
- **Pocket audio path**: `speaker_i2s` (`src/fpga/core/apple2e/speaker_i2s.v`)
  mixes machine-domain inputs (`spk_bit`, `mb_l/r` 10-bit, `fs_l/r` 10-bit,
  `hdv_s` signed 16) before saturation, CDC to I2S (mclk 12.288 M, sclk
  3.072 M, lrck 48 k). SSI samples (18-bit signed L/R from the stereo mixer)
  join the same way — but **valid-gated, not tick-gated** (see audio_valid).
- **Card decode**: ~~$C000–$C007~~ → **$C020–$C02F native-mode page**
  (reconciled 2026-12-06: $C000–$C00F collides with
  `tb_phasor_modeswitch` M4a's pinned native-mode bus-float at byte $C400;
  $20–$2F is free of VIA responses in native and gated off in compat).
  `ssi_reg[2:0]` = `I_ADDR[2:0]`, `ssi_sock` = `I_ADDR[3]`.
  `ssi_d7` joins the `O_DATA` mux. `card_enabled` ← `mb_inslot_m`
  (card-gate; speech silent + no IRQ when P4=0).
- **Resource baseline**: 14,884/18,480 ALM (81%) after Phase 2. Headroom
  ~3,600 ALM. AppleTini's docs state full-board resources are unproven in
  their design — **resources are the one real risk** (see mitigations).
- **ROM**: 512 bytes — M10K or LUTRAM; `$readmemh` from a repo file (Quartus
  path `rtl`-relative convention + Verilator sim copy, per repo ROM rules).

## Dry-run results (2026-12-03, Step 0 complete)

- 15 files copied to `src/fpga/core/phasor/ssi/` (sha256-verified vs
  appletini-one @ a336cfc), qsf entries added, calibration TB ported to
  `verilog/ssi263/` (`run_tb_ssi263.sh`, `--binary --timing`).
- **TB fabric clock = 133.33 MHz** (`#7.5`): the xck_ce min-spacing (62)
  only passes every raw Q3 edge when the raw period (fabric/2cpu) > 62,
  i.e. fabric >= ~127 MHz for NTSC. config.txt `fabric_hz` must match.
- TB constraint: **one stimulus event per cycle** (two events on the same
  cycle $fatals "missed trace event").
- Verilator hierarchical refs work, including generate scope
  (`sockets[N].voice.bus_wrapper_i.native_engine_i...`).
- **Audio generation verified** (synthetic trace, both sockets): 4,260/7,200
  nonzero samples, peak +/-12,603, onset ~54 ms after the restart phone
  write. Mechanical gates all pass (bus write acceptance, XCK edge count
  exact at 306,900, 7,200 = 48 kHz x 150 ms, no unknowns/faults).
- **Engine power model (learned by diagnosis, not documented in the
  AppleTini docs):**
  - CTTRAMP (reg 3) decode: `[7]` = POWER-DOWN (1 = off/muted; the AP
    resets powered-down), `[6:4]` = articulation, `[3:0]` = ampct target
    (0 = amplitude-control zero = source muted).
  - The backend starts on a DURPHON write only while the ampct target is 0
    (`start_backend` gated on `ctrl_art_amp_q & CONTROL_MASK == 0`).
  - A NEW phone write after the ampct target is set restarts the stored
    amplitude ("brief restart overshoot while VA rises" - matches the
    AppleTini amp-zero-hold calibration test comment).
  - Working synthetic sequence (both sockets): CTTRAMP 0x80 (power off) ->
    DURPHON 0x80 -> INFLECT 111 -> RATEINF 0x8E -> reg4 231 -> CTTRAMP
    0x7C (power on + ampct target 12) -> DURPHON 14 (restart).
  - Controller debug taps (phone/phone_valid/duration_left/amplitude_left/
    filter_frequency/powered_down/pw3) + engine top (ampct_zero via
    controller input, audio_valid/busy/fault/tick_done) are the right
    diagnosis path; a silent engine shows `pd=0 pw3=0 ampct0=1 avld=1
    audio=0` (powered on, publishing zeros).
- **Quartus 17 parse fix (c16acb1):** a unary minus directly in front of a
  SystemVerilog cast (`-24'(expr)`, native_source:228) is Error 10170.
  The other ~40 cast expressions (`25'($signed(...))` etc.) and unsized `'0`
  fill literals parse fine - only the minus-cast combination is unsupported.
  Fixed with a `localparam` (bit-identical, harness-verified same audio).
  Remaining A&S warnings are harmless upstream attributes Quartus ignores:
  `rom_style`, `use_dsp`, `ASYNC_REG`.
- Full physical-calibration replay (G1) still blocked on the tester
  package `SSI263-CAL-PAL-01.zip` (not in the AppleTini repo).

## Open items to verify at start

1. **Q3/PHI0 exposure**: `ssi263_xck_ce` needs `q3_raw` (+ `phi0` for
   `standalone`). Check whether `machine/apple2.v` exposes Q3/PHI0 to
   `apf_stream_video_top.v`; add output ports if not (behavior-preserving,
   run post-edit gates).
2. **VIA PCR**: the wrapper wants `via_pcr`. Check `via6522_v2` exposes the
   PCR register; add an output if not.
3. **Socket→VIA mapping**: which physical socket's interrupt goes to which
   VIA (and CA1 vs CA2) — check the physical card layout notes in
   `SSI263_NATIVE.md` / the wrapper's PH_PHASOR mode; the wrapper outputs
   per-socket `via_ifr_set/clr`, so the combination is ours to wire.
4. **`speaker_i2s` audio_valid handling**: design the valid-gated sample
   latch (hold last sample while no new valid; zero-idle when card out of
   slot or disabled — bit-identical to pre-feature build when disabled).
5. **AppleTini source SHA** (shallow clone caveat above).

## Implementation steps

### Step 0 — dry run (no card wiring) — DONE 2026-12-03 (see results above)
1. ~~Deepen/verify the AppleTini clone~~ verified: origin/main = a336cfc.
2. ~~Copy the 14 modules + ROM~~ done (15 files, sha256-verified).
3. ~~Port the calibration TB~~ done (`verilog/ssi263/`); synthetic-trace
   audio generation verified. **G1 (physical trace) still pending the
   tester package.**
4. ~~Quartus A&S on the copied-but-uninstantiated files~~ **DONE 2026-12-03
   23:32 (post c16acb1):** full compile clean. A&S successful (all 14 units
   elaborate); fit 14,922/18,480 ALM (81%), 17,164 regs - +38 ALM vs the
   Phase 2 baseline (uninstantiated dead code, as expected); STA worst
   +0.358 ns (PLL counter), TNS 0.000 all domains; RBF 1,843,000 B
   sha256 bfe10a87.... NOT staged to K: (functionally identical to the
   shipping Phase 2 build - SSI code present but not wired in).

### Step 1 — engine bring-up in isolation — DONE 2026-12-04 (G2 PASS)

Built as the AppleTini engine-direct harness (`verilog/ssi263/engine/`),
which is a stronger gate than the original wrapper-instantiation sketch:
the full audio datapath (controller/pitch/source/tract) is compared
**sample-by-sample** against the frozen C++ host reference, plus a
1M-clock timed-contract stress and fault/reset contracts.

- `engine_replay.cpp` (upstream driver, byte-identical) + `host/` (9 files,
  the C++ host model) + `ssi263_formant_pkg.sv` (table source) +
  `ssi263_host_data.py` (tables/traces; paths patched to local copies; ROM
  verified against ACTIVE_ROM_SHA256) + `gen_cases.py` (the three AppleTini
  in-repo traces) + `run_engine_replay.sh` + `sc_stub.cpp` (Verilator 5.050
  `--cc --exe` needs an `sc_time_stamp()` stub; driver never uses timing
  events) + ROM copy.
- Verilator `--cc --exe` (C++ main, no `--timing`); `-Wno-WIDTHTRUNC`
  (the VOICE_TRIM_NEG_24 constant, benign); `-I` needs a Windows path
  (cygpath) because CFLAGS pass to g++ verbatim.
- **Result: ENGINE-REPLAY PASS, all three cases, both gates:**
  - hello_four (demo, filter 231): 205,440 frames, 410,892 sample checks,
    4,347,001 ticks, max_tick_latency=121 (the documented 121-fabric-clock
    deadline, tight but passing; driver requires <128), 772 timed checks.
  - stress (all 64 phones, seeded): 4,939 frames, 9,878 sample checks,
    658 writes.
  - amp_zero_hold (hardware-calibration holdout shape): 62,400 frames,
    124,800 sample checks.
  - Frozen-renderer gate: standalone host exe PCM **byte-identical** to the
    Verilated engine PCM in every case.
- Scope note: this verifies the engine datapath. The bus wrapper (xck_ce,
  response timing, dual-socket routing, VIA ifr injection) is covered by
  the Step-0 dual-socket TB (done) and Step 2's integration; the
  `audio_valid` lag is handled by the driver's wait loop (samples may
  arrive on the tick after `audio_tick`) and by Step 0's wrapper TB.
   **Gate G2: isolated engine matches the host reference; no deadline
   faults; audio_valid handshake correct — PASS.**

### Step 2 — card integration
1. `phasor.v`: decode $C000–$C007 (writes → `ssi_write_strobe`/`ssi_reg`/
   `ssi_wdata`; readback `ssi_d7` → `O_DATA` mux); two wrapper instances
   (ssi0/ssi1, both AP); `card_enabled` ← `mb_inslot_m`; `direct_irq` →
   `O_IRQ_L`; `via_pcr` ← VIA PCR; per-socket `via_ifr_set/clr` → the
   reserved `ifr_set_ext/clr_ext` ports (open item 3 for the mapping).
2. `ssi263_stereo_mixer` instance: volume/pan hardwired to defaults
   (OSD options are out of scope for this phase).
3. `speaker_i2s`: add `ssi_l`/`ssi_r` (signed 18, machine domain) +
   `ssi_valid` inputs; valid-gated latch; mixed pre-saturation; zero when
   card gated out (bit-identical idle).
4. Q3/PHI0 exposure (open item 1) if needed.
5. **Gate G3: `tb_phasor` + `tb_phasor_modeswitch` unchanged outcomes
   (5 known native-audio D3 failures, none new); new speech unit checks
   (register write → speech onset; IRQ → VIA IFR; card-gate silence) pass;
   full-machine Verilator smoke passes.**

### Step 3 — compile + fit
1. Quartus A&S: parse + resource delta (expect the dual-tract engines to be
   the bulk; watch M10K for the ROM + 24-bit state).
2. **If over budget**: ship single-socket first (one wrapper
   `SSI263_TYPE=2`, the other `0`=empty — the wrapper supports
   per-instance type; the empty socket reads/writes behave per the doc),
   document the second socket as follow-up.
   [2026-12-06: the card exposes ONE `SSI263_TYPE` for both voices; the
   single-socket fallback therefore needs either a card-level
   per-voice-type parameter added, or shipping `SSI263_TYPE=2` dual and
   leaving voice B idle (its window bytes $28-$2F can be undecoded).]
3. Full compile (user-run). STA: machine domain (14.318 M) worst slack —
   the engine's 111-clock tract chain has 9× the time AppleTini's 133 MHz
   fabric had, expect closure.
   **Gate G4: fit + STA clean, or single-socket fallback shipped.**

### Step 4 — hardware
1. Stage bitstream + interact.json pair to K: (manifests unchanged this
   phase — no new OSD options).
2. Boot, DSK/WOZ regression, Phasor card regression (Sound Mix default).
3. Speech audition: guest speech software on the Pocket (check
   `SSI263_SONG_PREVIEW.md` for the test disk AppleTini used); listen for
   intelligible speech, correct onset/decay, no click on card gate.
   **Gate G5: HW speech verified.**

## Out of scope (follow-ups)

- Votrax (wrapper supports it; physical Phasor exposes none — ports left
  unconnected).
- SC-01 (`HAS_SC01=0`; the physical card is SC-02/263A).
- OSD volume/pan options (wrapper inputs hardwired to defaults).
- The second socket, if the single-socket fallback is taken.
- Native right-channel audio fix (known open item, unrelated).

## Risk register

| risk | likelihood | mitigation |
|---|---|---|
| Resource overrun (dual 5-formant engines, ~3,600 ALM headroom) | medium | A&S delta in Step 3; single-socket fallback; host renderers to audition before committing |
| `audio_valid` lag mishandled (dropped/doubled samples) | low | explicit lag check in Step 1; valid-gated latch; G2 gate |
| XCK derivation drift (Q3-divider approximation) | low | `ssi263_xck_ce` is AppleTini's production module, calibrated against silicon; min-spacing enforced |
| IRQ mapping wrong (socket→VIA→CA) | low | open item 3 resolved against physical-card notes before Step 2 |
| Shallow-clone source drift | low | Step 0 re-verifies the SHA |
| `speaker_i2s` change disturbs existing mix | low | zero-idle when gated; bit-identical-off requirement; G3 gates |

## Provenance

- AppleTini: `appletini-one` @ `a336cfc` (shallow; re-verify at start).
- Pocket facts verified 2026-12-03: `via6522_v2.v:55-56` (reserved ext
  ports), `phasor.v:201` (reservation note), `speaker_i2s.v:27-46`
  (audio interface), `apf_stream_video_top.v:2660,3042,2316` (Phasor audio
  path), Phase-2 fit 14,884/18,480 ALM.
- AppleTini evidence: `docs/SSI263_*.md` (8 docs), physical SSI-263A
  calibration captures, `tb_ssi263_calibration.sv`.
