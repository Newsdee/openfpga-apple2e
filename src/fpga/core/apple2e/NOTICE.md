# joystick_input.sv - donor import from the MiSTer Apple II core

**Byte-identical** port of the MiSTer Apple II core's joystick handler.
No modifications: the Pocket-side integrations (OSK gate, face-button
centering, paddle timer) live in `apf_stream_video_top.v` around this
module, so the donor file stays diff-able against the upstream tree.

```
source: E:/MiSTer/Apple-II_FPGAdev/Apple-II_MiSTer/rtl/joystick_input.sv
donor head at import (2026-10-25): 7ed980d
```

## SHA-256 pin (verified 2026-10-25)

| File                 | SHA-256 | Status |
|----------------------|---------|--------|
| `joystick_input.sv`  | `f5576c8936eedb736ad84ca97ca839bcb1b25e2fe42807a3e6e3229892695591` | byte-identical |

Re-verify:

```bash
sha256sum src/fpga/core/apple2e/joystick_input.sv
# expect f5576c8936eedb736ad84ca97ca839bcb1b25e2fe42807a3e6e3229892695591
cmp src/fpga/core/apple2e/joystick_input.sv \
    E:/MiSTer/Apple-II_FPGAdev/Apple-II_MiSTer/rtl/joystick_input.sv
```

Line endings: CRLF throughout (as in the donor file) - do not normalize.

## Integration notes (Pocket side, in `apf_stream_video_top.v`)

- Runs in the machine domain on a GATED slice of `clk_core_14318`
  (143.18 MHz): 100% / 50% / 25% clock pass-through implements the
  Relative fast / normal / slow steps (0.5 / 1 / 2 ms per update at
  `RELATIVE_UPDATE_CYCLES = 71591`), and the gate closes while the
  OSK is visible (`osk_visible`) - freeze, not zero.
- `joystick_analog` / `paddle` / `swap_axes` / `paddle_as_*` /
  `x_center` are tied off (Pocket pad has no analog sticks, v1);
  `relative_mode` comes from the "Joystick" Core Settings option.
- `joy[6]` (face X) is the "centre paddles" override applied in the top
  before the `pdl_timer`; `joy[4]/[5]/[7]` are PB0/PB1/PB2, merged with
  the OSK apple buttons into `GAMEPORT` (OSK-visible = gated to OSK).

# savestate_manager.sv - donor import from the MiSTer Apple II core

**Byte-identical** import of the MiSTer Apple II core savestate FSM
(`Apple-II_MiSTer/rtl/savestates/savestate_manager.sv`). No modifications:
the Pocket-side integration (slot <-> SDRAM owner bridge, handshake
contract, word-0 preload) lives in `savestate_slot.v`, so the donor file
stays diff-able against the upstream tree.

```
source: E:/MiSTer/Apple-II_FPGAdev/Apple-II_MiSTer/rtl/savestates/savestate_manager.sv
donor head at import (2026-11-11): 96881ff-era (Apple-II_MiSTer working tree)
```

## SHA-256 pin (verified 2026-11-11)

| File                   | SHA-256                                                        | Status          |
|------------------------|----------------------------------------------------------------|-----------------|
| `savestate_manager.sv` | `b03fde24fbf64342d293afcbf1dc4a2f1cc8e68ffe4a6a68a0e189ca8d3cb52f` | byte-identical |

Re-verify:

```bash
sha256sum src/fpga/core/apple2e/savestate_manager.sv
# expect b03fde24fbf64342d293afcbf1dc4a2f1cc8e68ffe4a6a68a0e189ca8d3cb52f
cmp src/fpga/core/apple2e/savestate_manager.sv \r
    E:/MiSTer/Apple-II_FPGAdev/Apple-II_MiSTer/rtl/savestates/savestate_manager.sv
```

Line endings: CRLF throughout (as in the donor file) - do not normalize.

## Integration notes (Pocket side)

- Instantiated in `savestate_slot.v` (machine domain). Its `ss_*` ports
  match the pinned `machine/apple2.v` exactly; `ram_*` connect to the
  top-level `ram_main`/`ram_aux` arrays.
- The `slot_*` port is re-targeted from the donor `savestate_ddr` to the
  SDRAM blob (word base 0x400000) via the `sdram_word_owner` clients
  `ss_rd`/`ss_wr`. See `docs/EXPERT_BRIEF_SAVESTATE_MANAGER_2026-11-11.md`.

# .a2o modules - Pocket-local, key design decisions

`a2o_loader.v`, `a2o_text_cache.v` and `a2o_game_ctrl.v` are Pocket-local
(not donor imports). Design decisions that must not be silently reverted
are recorded here; the controller/overlay hooks live in
`machine/osk/NOTICE.md`.

## Bounded current-page key cache (M4b, 2026-12-19)

`a2o_text_cache` stores the FULL key sequence per command cell: 12 cells x
8 keys = 768 FF (+576 vs the old key1/key2 pair storage). v3 commands
with K=3..8 (accepted by the loader since M4a) dispatch through the M4
paced sequencer via `cmd_keyseq_b`; `cmd_key_b`/`cmd_key2_b` remain the
key1/key2 repack for the renderer and the legacy 1/2-key paths. Slots
beyond klen are zeroed per command, so a short sequence never exposes a
stale byte (the key2==0 single-key marker and the display-only cell rely
on it).

The alternative - fetching key bytes from the loader byte port on demand -
was rejected: the validator owns that port while it walks, so dispatch
would need a byte-port arbiter, fetch-wait states, and stale-identity
logic to prove a fetched byte belongs to the focused cell, to save ~576
FF. The bounded current-page cache reuses the existing walker (which
already streams the K key bytes), has no stale-fetch path, and gives the
dispatcher zero-latency access to any key of any cell.

## Paced multi-key dispatch (M4c, 2026-12-19)

`a2o_game_ctrl` dispatches v3 key sequences of 3..8 keys one key at a time,
proving each key's delivery with the real guest handshake instead of a fixed
delay: press (`a2o_press`) -> wait `kbd_key_ready` with a matching
`kbd_key_code` (the keyboard latched OUR code) -> wait the `kbd_reads` strobe
to consume it -> release -> ~20 ms gap (the v2 two-key precedent) -> next key.
The inputs come from `apple2e_osk`: the keyboard instance's K[7]/K[6:0] and
its `reads` strobe (all machine domain - no CDC). klen 1/2 keep the legacy
pending/SEQ_K1/GAP/K2 timing verbatim; klen 0 stays a total no-op.

Per-phase timeout ~250 ms (3,579,500 cycles): on timeout the suffix stops,
the held key is released, and a one-shot `game_abort` pulse goes to the
overlay (~1 s border blink, M4d). No retry, no faked ack. Navigation and
Confirm are ignored during a paced sequence (the v2 SEQ_GAP/SEQ_K2 nav
behavior is unchanged); `seq_busy` covers the paced states, so SELECT is
ignored mid-sequence. Cancel (eject / replacement / cache invalidation /
leaving game mode) is silent: release the held key, stop, no abort pulse. The
controller's eject branch releases the held dispatch key itself (see
`machine/osk/NOTICE.md`, M4c) because `game_active` falls on the same edge as
the cancel pulse.

One collision is handled explicitly: if the guest's read strobe lands on the
very edge that accepts the press (key_ready with a matching code), the key is
already consumed - the FSM skips the clear-wait phase and releases as usual
instead of waiting for a proof that already happened.
