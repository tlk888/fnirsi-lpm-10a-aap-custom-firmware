# Engineering notes

[Русский](ENGINEERING.ru.md) · [Build guide](DEVELOPMENT.md) · [Validation data](validation.json)

## Where to start

| Concern | Files | Invariant |
|---|---|---|
| TX image | [builder](../src/tx/aap012.py), [base](../src/tx/aap209.py) | File offsets are relative to the update container. TX address = 0x08009000 + offset. Preserve the 4096-byte header and reset vectors. |
| TX UI | [dispatcher](../src/tx/tools012.c), [tiles](../src/tx/home010.h) | The cursor is independent of the stock mode. Each key must reach one handler. |
| TX memory | [state](../src/tx/state010.h), [audit](../src/tx/check012.py) | The PoE ring wraps at 8192 bytes. Extra uses 1516 of 1536 reclaimed bytes. Test wrap and guard bytes together. |
| RX image | [builder](../src/rx003/build.py), [code](../src/rx003/aap.c) | RX address = 0x08005800 + offset. The state at 0x200005fc must end before 0x20000630. |
| Pair | [public test](../tests/core.py), [full test](../src/rx003/paired.py) | Keep the ordinary Digital pattern and avoid early Smart Scan false lock. |

The TX scripts reconstruct 001–004 in memory before applying the 018 changes. Numeric suffixes describe the implementation lineage. The 010 headers remain part of 018. Two RLE-packed bitmaps reclaim room for code and constants. The reference build leaves 8,595 and 433 bytes respectively. RX places 528 bytes in a reused region and 3,716 bytes at file offset 0x8000. Do not treat unused padding as confirmed writable flash.

In the [home menu](../src/tx/home010.h), `outer_corners` cuts 12 pixels at 45° and `home_slot` draws the port bezel. The [navigation test](../src/tx/xt012.py) checks the outline and marker position when moving between tiles and returning from each tool.

## TX 017 · Radar / Vector

[Status](../src/tx/status017.h) reserves x=98…142 for Scan. The CPU meter counts non-idle ticks over 1,000 scheduler ticks. The [temperature sampler](../src/tx/temp017.h) uses ADC1 channels 16 and 18, discards settling samples, trims extremes and restores configuration on return or timeout. The status cache and the manual session use separate storage. Background samples skip QC and active continuity acquisition. Battery protection stays on ADC2.

[Sensor tests](../src/tx/temp017.py) exercise timeouts, out-of-range readings, calibration fallback, the manual session and the independent status cache. ADC inputs are simulated. [Status tests](../src/tx/status016.py) check glyphs, segment colours and the Scan marker. The third code region starts at file offset 0x48D00 in space reclaimed from the QC diagram. It has 49,367 bytes free in this build.

## TX 018 · Field Bot

[Field Bot](../src/tx/bot018.h) runs entirely in `.radar` (`0x48D00`) and uses 40 bytes of persistent RAM in `Extra` (1,516 of 1,536 bytes total). Tool completion hooks run strictly in task context — never from 1 ms timer interrupts — and become a no-op when `Field Bot` is toggled OFF in `AAP Settings`. On normal shutdown (`0x71AC`), the hook at `0x724A` writes a 32-byte checksummed record at `0x0807F900` inside the already-erased 2 KB settings page before locking Flash, causing zero additional Flash erase cycles. [Companion tests](../src/tx/bot018.py) verify nine tool hooks, all eight badges, telemetry mood overrides, OFF gating, reset confirmation and rejection of all 256 single-bit Flash corruptions.

## Three measurement cases

### A plug that passes on the second try

[Wire test](../src/tx/wire010.h) compares each cycle to the straight-through map. Wiggle also checks changes relative to the first result. On the [example screen](screens/wiggle.png) pin 3 has FIRST = END = 3 but ERR = 1. The error survives recovery. Reproduce in `pro012.py` with `wireloop`. A short fault entirely between samples may be missed.

In `pro012.py`, `check_wire_bars` checks every pixel of all nine bars for T568A and T568B in Cable Test, Repeat RX and Wiggle RX. The bars are 79 or 29 pixels wide. On pins 1, 3, 5 and 7 the fill alternates between white and the pair color every seven pixels.

### A dip between two equal cursor readings

[Scope](../src/tx/poe010.h) keeps an event log in addition to the displayed samples. In the [capture](screens/live_scope.png) both cursors read 48.13 V. The [event log](screens/live_dips.png) still contains a change from 48.34 to 41.89 V with 15 ms to recovery. The graph is quantized. Cursor voltage alone cannot describe the entire interval. Power removal can also register as a dip. Consult `scope012.py`.

### Errors without a link drop

Link Monitor and [Link Quality](../src/tx/quality010.h) run separate sessions with 500 ms polling. The Monitor speed target controls alerts only. At 1 Gbps, Quality reads the low byte of 0x0A for IDLE errors since the previous read. A count of 255 indicates saturation. RX ER from 0x15 is tracked separately. Each of the 60 columns spans 1, 5 or 15 seconds. The [example](screens/quality_summary.png) shows 13 errors in 301 seconds, or 2.6 per minute. The [log](screens/quality_log.png) shows burst times. Packet loss needs a separate test.

## Signal and settings

Smart Scan sends 0x8B74 with a phase accumulator. The 101 µs transmitter tick approximates 200 receiver ticks of 25.015625 µs per symbol. RX processes three repetitions and checks the raw samples for inconsistent bits. Ordinary Digital retains 0xB6B6. Direct plays ADC audio independently of code recognition. The limiting knee starts at magnitude 128.

RX 003 normalizes the obsolete selector only after checking the stored journal record. [Migration tests](../src/rx003/bench.py) write nine different records using the previous code, reboot the current code and check that unchanged settings cause no new write. The simulated journal is not a hardware endurance test.

## Key sound regression test

The factory path at offset 0x44e6 calls 0x8974 with argument 100. In TX 011 the volume flag at 0x20002cec remained set while custom routing skipped this call. TX 012 uses acknowledge() for accepted custom key events only. The [regression test](../src/tx/sound012.py) counts requests at Settings → System → home, verifies mute, and checks for extra calls on held keys. Background wake-up remains independent.
