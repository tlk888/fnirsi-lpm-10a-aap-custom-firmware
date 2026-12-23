# Research backlog / План исследований

| Priority | English | Русский | Acceptance / Критерий |
|---|---|---|---|
| P1 | Check theme switching and MCU readings | Проверить темы и датчик МК | Radar + Vector · Scan · CPU 0–100% · cold start and steady load |
| P1 | Check TX 017 wire colors on the display | Проверить цвета жил TX 017 на экране | Cable Test, Repeat RX, Wiggle RX · T568A / T568B · 1, 3, 5, 7 |
| P1 | Check TX 017 LED states and display labels | Сверить светодиод и подписи на экранах TX 017 | Scan → Cable Test → QC Test → Flash → PoE → System |
| P1 | Measure adjacent cable rejection | Оценить отбор в пучке | Fixed knob and distance. Compare Locate and Isolate on the same bundle. / Одинаковые расстояние и положение ручки. |
| P1 | Validate MDI/X and IDLE semantics | Уточнить значения регистров PHY | Log switch model, negotiated rate, elapsed time and control cable. / Записать порт, скорость, время и контрольный кабель. |
| P1 | Verify RX settings persistence | Проверить сохранение настроек RX | Separate results by PCB revision and cold boot. / Указывать ревизию и холодный запуск. |
| P2 | Improve field guides | Проверить русскую и английскую печать | Photograph a paper proof next to a ruler, with identifiers removed. / Проверить пробную печать по линейке. |

Start with a trace or test case. Hardware experiments are optional. Do not infer universal compatibility from one working unit.

Начинать можно с воспроизводимого сценария в эмуляторе. Участие не требует экспериментов на устройстве. Один удачный запуск не подтверждает совместимость всей серии.
