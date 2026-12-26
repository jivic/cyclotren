# Štandardy kódu (Coding Standards) — PoC

> Tento dokument pripravuje a udržiava **Tech Lead**.

## 1. Všeobecné pravidlá

- Všetky zdrojové súbory používajú **LF** (`\n`) konce riadkov a kódovanie **UTF-8**.
- Žiadne tajomstvá (`WIFI_AP_PASSWORD`, `WIFI_STA_PASSWORD`) nesmú byť v sledovaných súboroch; používa sa iba `secrets.example.h` a lokálny `secrets.h` v `.gitignore`.

---

## 2. Firmware (C++17 / PlatformIO pre ESP8266)

### 2.1 Architektonické a pamäťové pravidlá (Embedded Safety)
- **Oddelenie jadra od HW (`cyclotren_core`):** Triedy `SensorProcessor`, `HeartRateProcessor`, `SessionManager` a `ProtocolCodec` nesmú priamo závisieť od `Arduino.h` ani `ESP8266WiFi.h`, aby sa dali spúšťať ako natívne unit testy na PC (`pio test -e native`). `main.cpp` zabezpečuje čítanie ADC z `A0` a odovzdáva vzorky jadru.
- **Žiadne dynamické alokácie v `loop()`:** Nepoužívať `Arduino String` zreťazovanie ani `new`/`malloc` v bežiacich slučkách. Používať fixné buffery (`char buf[256]`, `snprintf`) a fixné JSON dokumenty (`StaticJsonDocument<256>`).
- **Minimálna ISR rutina:** Obsluha prerušenia na `D5 (GPIO14)` musí byť označená `IRAM_ATTR` (resp. `ICACHE_RAM_ATTR`), vykonáva iba zápis `volatile` premennej a nesmie volať `Serial`, alokácie ani Wi-Fi funkcie.
- **Neblokujúce časovanie:** Zákaz `delay()` v hlavnej slučke `loop()`; časovanie riešiť výhradne cez `millis()`.

### 2.2 Konvencie pomenovania a formátovania
- Triedy a štruktúry: `PascalCase` (`SessionManager`, `TelemetryFrame`).
- Metódy a lokálne premenné: `camelCase` (`onPulseDetected()`, `elapsedSec`).
- Členské premenné tried: `camelCase_` s podčiarkovníkom (`lastPulseMs_`).
- Konštanty: `kPascalCase` (`kDebounceMs`, `kMaxFrameBytes`).
- Každá verejná metóda a trieda má stručný komentár/docstring.

### 2.3 Diagnostické logovanie
- Jednotný formát cez makro/funkciu na `Serial` (`115200 baud`): `[ms] [LEVEL] EVENT detail`.
- Logovať iba prevádzkové udalosti (`BOOT`, `WIFI_READY`, `WS_CONNECT`, `WS_DISCONNECT`, `SESSION_CHANGE`, `INVALID_CMD`, `RATE_LIMIT_DROP`), nikdy nie heslá.

---

## 3. Webová aplikácia (`LittleFS` — HTML5 / CSS3 / Vanilla JS)

- Čistý ES6+ JavaScript bez externých runtime závislostí (aplikácia musí fungovať offline v režime SoftAP bez internetu).
- Používať `const` / `let`, prísne porovnávanie (`===`), bez globálneho znečistenia menného priestoru (obaliť do IIFE alebo ES modulu).
- Explicitné ošetrenie výpadku spojenia: ak nepríde správa zo servera > `5 000 ms`, UI zobrazí stav „Odpojené“ (`AC-04`) a pokúsi sa o automatické znovupripojenie.
- Veľké dotykové tlačidlá (min. `48×48 px`) a vysoký kontrast pre čitateľnosť na tablete aj telefóne počas šliapania (`NFR-03`).
