#!/usr/bin/env python3
"""Generate the Step-1 engine-replay cases (Pocket port of AppleTini's
test_ssi263_native_engine.py trace generators).

Cases (identical to the AppleTini in-repo traces @ a336cfc):
  hello_four  - make_demo("hello_four", filter_frequency=231)
  stress      - stress_trace() (seeded RNG, all 64 phones, both sockets)
  amp_zero_hold - amp_zero_hold_trace() (hardware-calibration holdout shape)

Writes cases/<name>/events.txt in SSIHOST1 format plus a shared tables.txt.
Run from this directory (python ssi263_host_data.py imports are local).
"""
import random
from pathlib import Path

from ssi263_host_data import Event, Trace, make_demo, write_tables

HERE = Path(__file__).resolve().parent


def stress_trace() -> Trace:
    # All phones, register aliases, stereo independence, all clock endpoints,
    # zero/nonzero AMP, CTL, and both immediate/transitioned inflection modes.
    rng = random.Random(263)
    events = []
    for s in (0, 1):
        for reg, val in ((0, 0xc0 if s else 0x80), (1, 255), (2, 255),
                         (4, 255), (3, 0x7f)):
            events.append(Event(0, s, reg, val))
    for phone in range(64):
        at = 256 + phone * 1536
        for s in (0, 1):
            events += [Event(at + s, s, 0, (rng.randrange(4) << 6) | phone),
                       Event(at + 41 + s, s, 2, rng.randrange(256)),
                       Event(at + 82 + s, s, 1, rng.randrange(256)),
                       Event(at + 123 + s, s, 3, rng.choice((0, 0x0f, 0x7f, 0x80, 0x5c))),
                       Event(at + 164 + s, s, 4 + phone % 4, (0, 128, 231, 254, 255)[phone % 5])]
    # A final dense fastest-clock interval must finish each update on time.
    for s in (0, 1):
        events += [Event(99000 + s, s, 3, 0x7f), Event(99002 + s, s, 4, 255),
                   Event(99004 + s, s, 2, 255), Event(99006 + s, s, 1, 255)]
    events.sort(key=lambda e: e.tick)
    return Trace(events, 1020484, 105000, {"name": "native_stress"})


def amp_zero_hold_trace() -> Trace:
    # Hardware calibration holdout: steady AH at AMP=12, AMP=0, then AMP=1
    # without another phone write. The stored amplitude creates a brief
    # restart overshoot while VA rises; the later AMP=1 level is unchanged.
    hz = 1015625
    events = []
    for socket in (0, 1):
        for reg, value in ((3, 0x80), (0, 0x80), (1, 111), (2, 0x8e),
                           (4, 231), (3, 0x7c), (0, 14)):
            events.append(Event(0, socket, reg, value))
        for at, value in ((0.35, 0x70), (0.65, 0x71), (0.95, 0xf1), (1.10, 0x71)):
            events.append(Event(round(at * hz), socket, 3, value))
    events.sort(key=lambda event: event.tick)
    return Trace(events, hz, round(1.30 * hz), {"name": "amp_zero_hold"})


def main() -> None:
    tables_path = HERE / "cases" / "tables.txt"
    tables_path.parent.mkdir(parents=True, exist_ok=True)
    metadata = write_tables(tables_path)
    print(f"tables: {metadata['table_sha256'][:16]}... "
          f"package={metadata['package_sha256'][:16]}...")

    cases = {
        "hello_four": make_demo("hello_four", filter_frequency=231),
        "stress": stress_trace(),
        "amp_zero_hold": amp_zero_hold_trace(),
    }
    for name, trace in cases.items():
        trace.validate()
        out = HERE / "cases" / name
        out.mkdir(parents=True, exist_ok=True)
        events = out / "events.txt"
        events.write_text(
            f"SSIHOST1 {trace.xck_hz} 0 {trace.duration_ticks} {len(trace.events)}\n"
            + "".join(f"{e.tick} {e.socket} {e.register} {e.value}\n" for e in trace.events),
            encoding="ascii")
        print(f"case {name}: xck_hz={trace.xck_hz} duration_ticks={trace.duration_ticks} "
              f"events={len(trace.events)}")


if __name__ == "__main__":
    main()
