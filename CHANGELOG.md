# TX 018 + RX 003

[Current validation record / Протокол проверки](docs/validation.json)

| Image / Образ | Bytes | SHA-256 |
|---|---:|---|
| TX 2.0.9-aap-018 | 393216 | `03be7c19c5064c9206ed66f1c366c133b1ccd7041261f8243a39f568f4b86669` |
| RX 3.0.1-aap-003 | 36864 | `6bccd77c29c26f6ae4dc47f2805b774959ed22331a34ff291fd63a7987831cec` |

## English

- **TX 018** introduces **Field Bot**, a built-in engineer-robot companion under System → Field Bot (and via Hold ↑ on the main menu). Real tests across Cable Test, Repeat/Wiggle RX, QC Test XT, Scan, Flash, Length/Cable Diag, PoE/PoE Scope, Link Monitor/Quality and MCU Temp award XP, advance 6 visual ranks (Lv 1–99), track shift/career stats and unlock 8 field badges. The robot reacts to USB charging, low battery, MCU temperature, caught defects and streaks. Radar and Vector themes display a mini-bot in the home HUD. Toggle Field Bot ON/OFF in System → AAP Settings. A 32-byte checksummed profile saves on normal shutdown inside the existing 2 KB settings page (`0x0807F900`) with zero extra Flash erases. RX 003 stays unchanged. Both field guides expand to 23 pages.
- **Checks** · 184 TX scenarios and captures, 24 themed tool routes, 81 settings cases, 1,600 paired signal phases, and the full `bot018` suite (9 tool hooks, 8 badges, 3 themes, EN/RU, OFF gate, reset confirmation and 256 single-bit Flash CRC checks) in emulation.

- **TX 017** adds FNIRSI/AAP, AAP Radar and AAP Vector under System → AAP Settings → Theme. Radar and Vector show CPU load, MCU temperature and battery voltage. System Info gains page 3 for sensor readings. QC Test XT switches T568A/B with ← →. Language moves to Settings. RX 003 stays unchanged. Both field guides now have 22 pages.
- **Checks** · 184 TX scenarios and captures, 24 themed tool routes, 81 settings cases and 1,600 paired signal phases in emulation. The owner confirmed TX 017 on the project kit after earlier temperature checks on a test build, including a return to room temperature after cooldown.

- **TX 015** splits Link Monitor and Link Quality into two four-page tools. Adds 1/5/15 min IDLE charts, a burst log and adjustable alerts. Updates the status LED, English and Russian bitmap fonts, page headers and the GitHub link in About. RX 003 is unchanged.

- **TX 014** updates the home menu. The frame has 12-pixel corners cut at 45°. All three green port markers have gray bezels. The side markers have a two-pixel black outline against the tile. RX 003 is unchanged.

- **TX 013** fixes wire colors in Repeat RX and Wiggle RX. Pins 1, 3, 5 and 7 alternate white and the pair color every seven pixels, matching Cable Test for T568A and T568B. The emulator checked every bar in all six views. RX 003 is unchanged.

- **TX 012** restores short key sounds on custom routes when Volume is enabled. Holds, auto-repeat and background activity do not request the extra click.
- **TX 011 / RX 003** use a single Smart Scan code equivalent to TX 010 ID 1. With an older RX 002 select any ID or 1. RX 003 ignores the old ID field, keeps other settings and adds adaptive Isolate and softer limiting in Direct. RX menu item 7 reports three beeps.
- **TX 010** moved tools into twelve tiles, added the System submenu and a five-minute Link Quality chart.
- **TX 009** added settings persistence, Repeat and Wiggle, pair spread, link events, selectable port flashing and PoE dip history.
- **TX 008 / RX 002** introduced Smart Scan with selectable IDs. Their menu numbering is obsolete.

**TX-011-01 · Fixed in TX 012.** The owner reported silent keys after leaving Settings in TX 011. The emulator reproduced the missing call and verified 25 button events on TX 012. The test tracks requests to the factory buzzer routine. It does not record physical audio.

**Hardware coverage.** The owner confirmed TX 012, key sounds on TX 013, TX 015, TX 017 and RX 003 on the project kit; TX 018 is emulator-verified and pending hardware confirmation. USB recovery has not been verified. [Download the TX and RX ZIPs](https://github.com/tlk888/fnirsi-lpm-10a-aap-custom-firmware/releases/tag/tx018-rx003).

## Русский

- **TX 018** добавляет **Напарника (`Field Bot`)** — встроенного инженера-робота-тестера в меню Система → Напарник (а также по удержанию ↑ с главного экрана). Реальные замеры в Cable Test, Repeat/Wiggle RX, QC Test XT, Scan, Flash, Length/Cable Diag, PoE/PoE Scope, Link Monitor/Quality и Темп. МК приносят XP, повышают 6 визуальных рангов (LV 1–99), ведут статистику смены/карьеры и открывают 8 достижений. Робот реагирует на зарядку по USB, низкий АКБ, температуру МК, пойманные дефекты и серии. В темах Radar и Vector мини-бот отображается в HUD главного меню. Переключатель Вкл/Выкл находится в Система → Опции AAP. Профиль (32 байта с контрольной суммой) сохраняется при штатном выключении в ту же 2 КБ страницу настроек (`0x0807F900`) без лишних циклов стирания Flash. RX 003 без изменений. Оба руководства расширены до 23 страниц.
- **Проверки** · 184 сценария и кадра TX, 24 маршрута по утилитам, 81 проверка настроек, 1600 фаз сигнала и полный набор `bot018` (9 хуков инструментов, 8 значков, 3 темы, EN/RU, режим Выкл, подтверждение сброса и 256 однобитных проверок CRC во Flash) в эмуляторе.

- **TX 017** добавляет выбор FNIRSI/AAP, AAP Radar и AAP Vector в System → AAP Settings → Theme. В Radar и Vector видны загрузка CPU, температура МК и напряжение батареи. В System Info добавлена третья страница с датчиком. В QC Test XT стрелки ← → переключают T568A/B. Язык выбирается в Settings. RX 003 без изменений. Оба руководства расширены до 22 страниц.
- **Проверки** · 184 сценария и кадра TX, 24 маршрута по утилитам, 81 проверка настроек и 1600 фаз сигнала в эмуляторе. Владелец подтвердил работу TX 017 на своём приборе; ранее датчик температуры МК проверен на тестовой сборке, включая возврат к комнатной температуре после остывания.

- **TX 015** разделяет Link Monitor и Link Quality на две утилиты по четыре страницы. Добавлены графики IDLE за 1/5/15 мин, журнал всплесков и выбор порога. Обновлены индикация под экраном, шрифты EN/RU и заголовки страниц. В About добавлена ссылка на GitHub. RX 003 без изменений.

- **TX 014** обновляет главное меню. Углы рамки срезаны под 45° на 12 пикселей. У всех трёх зелёных индикаторов разъёмов появилась серая рамка. Боковые индикаторы отделены от плитки чёрной линией толщиной 2 пикселя. RX 003 без изменений.

- **TX 013** исправляет цвета жил в Repeat RX и Wiggle RX. На жилах 1, 3, 5 и 7 белый и цвет пары чередуются через 7 пикселей, как в Cable Test для T568A и T568B. В эмуляторе попиксельно проверены все шесть экранов. RX 003 без изменений.

- **TX 012** возвращает звук коротких нажатий на страницах AAP при включённом Volume. Удержание, автоповтор и фоновые задачи не добавляют щелчков.
- **TX 011 / RX 003** работают с одним кодом Smart Scan, соответствующим ID 1 в TX 010. На старом RX 002 выберите любой ID или 1. RX 003 игнорирует старый номер и сохраняет остальные настройки. Изменены Isolate и ограничение пиков Direct. В пункте 7 щуп сообщает номер сборки тремя сигналами.
- **TX 010** перенесла инструменты в 12 плиток, добавила System и пятиминутный график Link Quality.
- **TX 009** добавила сохранение настроек, Repeat и Wiggle, разброс пар, события линка, ритмы Flash и журнал просадок PoE.
- **TX 008 / RX 002** впервые получили Smart Scan с выбором ID. Старая нумерация меню больше не применяется.

**TX-011-01 · Исправлено в TX 012.** На TX 011 владелец обнаружил пропуск звука после выхода из Settings. В эмуляторе воспроизвели пропущенный вызов и проверили 25 событий на TX 012. Тест регистрирует обращения к штатной функции звука. Реальную громкость он не измеряет.

**Проверка на приборе.** Владелец подтвердил работу TX 012, звука на TX 013, TX 015, TX 017 и RX 003 на своём комплекте; TX 018 проверена в эмуляторе и ожидает подтверждения на приборе. Восстановление по USB не подтверждено. [Скачать архивы TX и RX](https://github.com/tlk888/fnirsi-lpm-10a-aap-custom-firmware/releases/tag/tx018-rx003).
