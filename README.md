# LPM-10A AAP

[Русский](README.ru.md) · [Full guide · 23 pages](docs/pdf/en/01_LPM-10A_AAP_018_003_EN.pdf) · [Build and test](docs/DEVELOPMENT.md) · [Contribute](CONTRIBUTING.md) · [![Emulator checks](https://github.com/tlk888/fnirsi-lpm-10a-aap-custom-firmware/actions/workflows/core.yml/badge.svg?branch=main)](https://github.com/tlk888/fnirsi-lpm-10a-aap-custom-firmware/actions/workflows/core.yml)

**FNIRSI LPM-10A · AAP firmware by [A.A. Penkovskiy](https://t.me/tlk888).** Cable tracing, intermittent contact testing, PoE startup capture, gigabit link monitoring and the built-in Field Bot engineer companion.

**Repositories:** [GitHub](https://github.com/tlk888/fnirsi-lpm-10a-aap-custom-firmware) · [GitVerse](https://gitverse.ru/tlk/fnirsi-lpm-10a-aap-custom-firmware)

## Download firmware

| Device | Ready-to-install ZIP | File to copy over USB |
|---|---|---|
| TX · Transmitter | [**Download TX 018**](https://github.com/tlk888/fnirsi-lpm-10a-aap-custom-firmware/releases/download/tx018-rx003/AAP-LPM-10A-TX-018.zip) | `LPM-10A_TX_V2.0.9_260907.bin` |
| RX · Receiver | [**Download RX 003**](https://github.com/tlk888/fnirsi-lpm-10a-aap-custom-firmware/releases/download/tx018-rx003/AAP-LPM-10A-RX-003.zip) | `UPDATE.bin` |

[**Download all eight PDFs**](https://github.com/tlk888/fnirsi-lpm-10a-aap-custom-firmware/releases/download/tx018-rx003/AAP-LPM-10A-Manuals.zip) · [SHA256SUMS](https://github.com/tlk888/fnirsi-lpm-10a-aap-custom-firmware/releases/download/tx018-rx003/SHA256SUMS) · [GitHub release](https://github.com/tlk888/fnirsi-lpm-10a-aap-custom-firmware/releases/tag/tx018-rx003) · [GitVerse releases](https://gitverse.ru/tlk/fnirsi-lpm-10a-aap-custom-firmware/releases)

Extract the ZIP, read **INSTALL.txt** and copy the matching BIN with its original name. If your probe already runs RX 003, update TX only.

## TX 018 · Field Bot — engineer-robot companion

**System → Field Bot** (or **Hold ↑** from the main menu) · A lightweight living companion built right into the tester. Your pixel-art robot-tester turns everyday field diagnostics into steady progression without ever interrupting or slowing down measurements.

| Trainee · Lv 1 (classic) | Net Arch · Lv 15 (Vector) | Charging · live telemetry |
|:---:|:---:|:---:|
| ![Field Bot Lv 1](docs/screens/bot_main.png) | ![Field Bot Lv 15](docs/screens/bot_rank5.png) | ![Field Bot Charging](docs/screens/bot_charging.png) |

| Bot Stats · 2/3 | Field Badges · 3/3 | System menu · 4th row |
|:---:|:---:|:---:|
| ![Bot Stats](docs/screens/bot_stats.png) | ![Field Badges](docs/screens/bot_badges.png) | ![System Menu Radar](docs/screens/bot_system_radar.png) |

- **Real work = XP & 6 visual ranks** · Every real tool awards XP automatically: `Cable Test` (+8 PASS / +10 caught fault), `Repeat/Wiggle RX` (+4 / +12 glitch), `QC Test XT` (+6), `Scan / Smart Scan` (+5 per ≥10 s trace), `Flash` (+6), `Length / Cable Diag` (+8 / +12 spread + career meters), `PoE / PoE Scope` (+8 / +12 dip ≥3 V), `Link Monitor / Quality` (+6 / +12 Gigabit / +10 drop or IDLE burst), and `MCU Temp` (+3). As you climb from **Trainee** → **Crimper** → **Installer** → **SCS Tech** → **Link Pro** → **Net Arch** (Lv 1–99), the robot upgrades its antenna, utility belt, crimper, signal probe and crown.
- **Living reactions, zero punishment** · Reacts to USB charging, low battery, warm/cold MCU temperature, caught defects, active streaks and idle snooze. Press `[M]` on page 1/3 for a quick **Hi-5**. Never dies, never decays progress, and never blocks any measurement.
- **8 field badges** · `First Crimp`, `Fault Hunter` (5+ defects), `First Gigabit`, `PoE Hunter`, `Wiggle Pro`, `1 km Club` (1,000 m measured), `Line Tracer` (5+ scans/flashes) and `Shift Hero` (10+ tests in one shift or 50+ total). Each badge grants +20 bonus XP.
- **Toggleable & Flash-safe** · In `AAP Radar` and `AAP Vector`, a live mini-robot appears in the home HUD. Turn **System → AAP Settings → Field Bot** to `OFF` anytime for a strict service mode (hides the HUD and pauses XP without erasing stats). The 32-byte checksummed profile saves on normal shutdown inside the existing 2 KB settings page (`0x0807F900`) with zero extra Flash erases. Hold `[M]` on page 3/3 to reset progress. See [field guide, page 23](docs/pdf/en/01_LPM-10A_AAP_018_003_EN.pdf#page=23).

## Three display themes & MCU Temp

**System → AAP Settings → Theme** · Select with ← →. Hold Power for a normal shutdown to save the theme.

| FNIRSI/AAP · classic tiles | AAP Radar · list | AAP Vector · tiles |
|:---:|:---:|:---:|
| ![FNIRSI/AAP](docs/screens/classic_menu.png) | ![Radar](docs/screens/radar_menu.png) | ![Vector](docs/screens/vector_menu.png) |

**Radar** · ↑ ↓ selects a tool. ← → jumps four entries. **Vector** · bright selection and a cut-corner tile grid. Both show sound, CPU load, MCU temperature, voltage, a ten-segment battery and the optional Field Bot mini-avatar. The centre stays clear for the Scan jack marker.

| QC Test XT · ← → T568A/B | MCU Temp · System Info 3/3 | Theme selector |
|:---:|:---:|:---:|
| ![QC Test on Radar](docs/screens/radar_qc.png) | ![MCU Temp](docs/screens/mcu_temp.png) | ![AAP Settings](docs/screens/radar_theme.png) |

**MCU Temp** · Open System Info, press ←, then [M] to start or stop. The status bar shows whole degrees. The page shows tenths, min/max and raw ADC channels. Readings reflect chip temperature. See [field guide, pages 21–22](docs/pdf/en/01_LPM-10A_AAP_018_003_EN.pdf#page=21).

## Screens side by side

Emulator captures at 240 × 320. Each pair shows stock TX 2.0.9 on the left and AAP TX 018 on the right.

| FNIRSI 2.0.9 | AAP TX 018 | FNIRSI 2.0.9 | AAP TX 018 |
|:---:|:---:|:---:|:---:|
| **Cable Test**<br>![FNIRSI 2.0.9 · Cable Test](docs/screens/fnirsi_wire.png) | **Cable Test**<br>![AAP TX 018 · Cable Test](docs/screens/en_rx.png) | **Main menu**<br>![FNIRSI 2.0.9 · Main menu](docs/screens/fnirsi_menu.png) | **Main menu**<br>![AAP TX 018 · Main menu](docs/screens/tile01.png) |
| **Scan**<br>![FNIRSI 2.0.9 · Scan](docs/screens/fnirsi_scan.png) | **Smart Scan**<br>![AAP TX 018 · Smart Scan](docs/screens/smart_auto.png) | **Flash**<br>![FNIRSI 2.0.9 · Flash](docs/screens/fnirsi_flash.png) | **Flash · Custom**<br>![AAP TX 018 · Flash · Custom](docs/screens/pulse.png) |
| **Length**<br>![FNIRSI 2.0.9 · Length](docs/screens/fnirsi_length.png) | **Length**<br>![AAP TX 018 · Length](docs/screens/aap_length.png) | **Speed**<br>![FNIRSI 2.0.9 · Speed](docs/screens/fnirsi_speed.png) | **Speed**<br>![AAP TX 018 · Speed](docs/screens/en_stock_speed.png) |
| **PoE**<br>![FNIRSI 2.0.9 · PoE](docs/screens/fnirsi_poe.png) | **PoE**<br>![AAP TX 018 · PoE](docs/screens/en_stock_poe.png) | **Settings**<br>![FNIRSI 2.0.9 · Settings](docs/screens/fnirsi_settings.png) | **System**<br>![AAP TX 018 · System](docs/screens/open11.png) |

**Length** · Same input on pair 1–2. The stock display reads 13 m, AAP reads 12.5 m.

### Additional AAP screens

Two independent tools, four pages each. **Link Monitor** logs outages and speed changes. **Link Quality** tracks IDLE errors at 1 Gbps.

| Scan · top | Cable Test · upper side | PoE · lower side |
|:---:|:---:|:---:|
| ![Scan](docs/screens/tile00.png) | ![Cable Test](docs/screens/tile01.png) | ![PoE](docs/screens/tile06.png) |

**Repeat RX and Wiggle RX** · Pins 1, 3, 5 and 7 alternate white and the pair color, matching Cable Test.

| Repeat RX · T568A | Wiggle RX · T568B |
|:---:|:---:|
| ![Repeat RX · T568A](docs/screens/repeatA.png) | ![Wiggle RX · T568B](docs/screens/wiggle.png) |

| Cable Diag | Link Monitor | Link Quality |
|:---:|:---:|:---:|
| ![AAP · Cable Diag](docs/screens/tdr.png) | ![AAP · Link Monitor](docs/screens/link9_1.png) | ![AAP · Link Quality](docs/screens/quality301.png) |
| Pair 4–5 is 11.50 m below the median. | 1000 → 100 Mbps, link down, recovery in 1 s. | Three IDLE errors in the last minute. |

| PoE Scope | PoE Scope · Dips | System Info · Battery |
|:---:|:---:|:---:|
| ![AAP · PoE Scope](docs/screens/live_scope.png) | ![AAP · PoE Scope · Dips](docs/screens/live_dips.png) | ![AAP · System Info · Battery](docs/screens/battery9.png) |
| A/B cursors, 280 ms apart. | 48.34 → 41.89 V. Recovery in 15 ms. | 64 samples. Voltage span of 240 mV. |

[Measurement details](docs/ENGINEERING.md) · [Pocket card](docs/pdf/en/02_Case_90x160mm.pdf) · [TX label](docs/pdf/en/03_TX_47x118mm.pdf) · [RX label](docs/pdf/en/04_RX_120x20mm.pdf)

## Stock firmware vs. AAP

**FNIRSI** — TX 2.0.9 and RX 3.0.1. **AAP** — TX 018 and RX 003 with R3 changes by shtaba09.

### Cable tracing and probe controls

| Tool | FNIRSI | AAP |
|---|---|---|
| **Scan** | Normal and anti-interference modes | Digital and Analog. Optional RX auto search alternates between the two. |
| **Smart Scan** | — | Smart Scan on TX → Digital on RX. One code, checked over three repeats. |
| **Locate · Isolate** | — | Locate traces the route. Isolate tracks the peak to pick one cable. Ten signal levels control beep rate and SCAN flash duration. |
| **WideScan** | — | TX Analog offers six frequencies. On RX, use WideScan for 400, 1000, 2000 and 3000 Hz, Analog for 817 and 825 Hz. |
| **Direct** | — | Live ADC audio with soft peak limiting. Six volume levels. |
| **RX audio menu** | — | Eight items, saved settings, auto power-off and quiet startup. |

**RX controls** — five tones set separately for Digital and Analog, four NCV profiles and three flashlight modes. Tap `[Power]` to check the battery.

### Wire map, termination and length

| Tool | FNIRSI | AAP |
|---|---|---|
| **Cable Test** | Continuity check | Colour-coded T568A/B map. Local and remote pin numbers, shield, median of 11 ADC samples per conductor. |
| **QC Test XT** | T568B | ← → switches T568A/B. Pin colours follow the selected scheme in QC Test and Cable Test. |
| **Repeat RX · Wiggle RX** | — | Repeat checks straight-through wiring continuously. Wiggle also checks against the first map. Per-pin counters retain intermittent faults. |
| **Length** | Pair lengths in metres, yards and inches | Metres by default, centimetres or inches. Median and range per pair over the last five tests. |
| **Cable Diag** | — | Four readings per set, automatic repeat, min and max. **Pair spread** highlights deviations from the pair median exceeding both 2 m and 10%. |
| **TDR calibration** | — | Set **NVP** from a known cable length. Use **ZERO** to subtract 0–2 m of adapter lead. |

### Switch ports, gigabit links and PoE

| Tool | FNIRSI | AAP |
|---|---|---|
| **Flash** | Blink the switch port LED | Five patterns — Normal, Double, Triple, Slow and Custom. Adjustable 1–9 s pause in Custom. The green dot tracks the local link. |
| **Speed** | Speed, duplex, auto-negotiation | Negotiated rate alongside modes advertised by the switch. MDI/MDIX, downshift and IDLE errors. |
| **Link Monitor** | — | 500 ms polling. Last 16 events, downtime, recovery times and advertised modes at both ends. Auto / 100 / 1000 Mbps alert target. |
| **YT8521SC PHY diagnostics** | — | Advertised modes and EEE capabilities at both ends, Pause, Master/Slave, receiver status, RX ER increments and MII registers 11/0A. |
| **Link Quality** | — | Gigabit IDLE errors. 1, 5 or 15 min chart, clean intervals, burst log and PHY registers. Alert at 1, 5 or 20 errors per poll. |
| **PoE** | Voltage, pairs, standard and class | Polarity by pin. First and current class, confirmation after eight identical samples, class change history. |
| **PoE Scope** | — | Startup trace, zoom, A/B cursors for Δt and ΔV. Min, mean and max. Last six dips of 3 V or more with recovery times. |
| **Display themes** | — | FNIRSI/AAP, AAP Radar and AAP Vector. |
| **MCU Temp** | — | Die temperature, min/max, ADC readings, reference and sample counter. |
| **Field Bot** | — | Animated engineer-robot companion: XP from real tests, 6 ranks, live reactions, career stats, 8 badges and ON/OFF toggle. |

### TX menu and power

- **Navigation** · 12 entries grouped by jack. The green marker points to the connector. XT marks extended factory tests, AAP marks added tools. Hold ↑ from the main menu to open Field Bot directly.
- **Display** · EN/RU in System → Settings → Language. Theme and Field Bot ON/OFF in System → AAP Settings. Bitmap fonts in menus and tools. About includes the project QR code.
- **Status LED** — blue for menus and waiting, green for success, red for faults. In Flash the LED follows the on-screen indicator.
- **Saved on shutdown** — theme, language (EN/RU), T568A/B, NVP, ZERO, Analog frequency, audible alerts, speed threshold and the Field Bot profile (XP, stats, badges, ON/OFF).
- **Battery** — ten steps, red at 20% or less. **System Info** shows up to 64 voltage samples, min and max, uptime and PHY ID.
- **Low battery** — stock TX starts a 30 s countdown after one reading below 3150 mV. AAP requires three consecutive readings. Recovery to 3250 mV or connecting a charger cancels the countdown.

## For developers

[TX interface](src/tx/tools012.c) · [RX signal processing](src/rx003/aap.c) · [Paired tests](src/rx003/paired.py) · [Build guide](docs/DEVELOPMENT.md)

Python 3.11 · Zig 0.13.0 · ARM Cortex-M4 · Unicorn. Run these commands in a virtual environment.

```sh
python -m pip install -r requirements.txt
python -B dev.py core
```

`core` builds both extensions and checks 1,600 Digital and Smart Scan signal phases, six Direct gain settings and memory budgets. [Test record](docs/validation.json) · [Documentation](docs/INDEX.md)

## Contributions and custom work

[Research roadmap](docs/ROADMAP.md) · [Share a field report](.github/ISSUE_TEMPLATE/report.md) · [Submit a change](CONTRIBUTING.md)

Used AAP in the field? Give the project a ★ on [GitHub](https://github.com/tlk888/fnirsi-lpm-10a-aap-custom-firmware) or [GitVerse](https://gitverse.ru/tlk/fnirsi-lpm-10a-aap-custom-firmware).

**Custom firmware development** — [A.A. Penkovskiy · @tlk888](https://t.me/tlk888). Include the model, hardware revision, intended behaviour and acceptance test.
