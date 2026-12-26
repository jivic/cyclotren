# Systémový návrh (System Design) — PoC (Varianta A)

> Tento dokument pripravuje a udržiava **System Architect**.

## 1. Architektonické ciele pre PoC

- **Nulové dodatočné náklady (0 € BOM):** využitie už dostupného `WeMos D1 WiFi (ESP8266)` a bežného 5 V USB napájania (nabíjačka / powerbanka).
- **Neinvazívnosť:** pripojenie cez existujúci 2-pinový konektor vrchného kábla computeru (`22`) bez poškodenia pôvodnej kabeláže (`NFR-04`).
- **Rýchle overenie na tablete aj telefóne:** vstavaná responzívna webová aplikácia servovaná z ESP8266 + živá telemetria ≥ 1 Hz cez WebSocket (`NFR-01`).

---

## 2. Hardvérová architektúra (HW)

### 2.1 Zoznam komponentov (BOM pre PoC — Varianta A)

| Komponent | Modul | Účel | Odhadovaná cena |
| :--- | :--- | :--- | :--- |
| **Riadiaca jednotka (MCU)** | **WeMos D1 WiFi (ESP8266)** *(už dostupné)* | Čítanie senzora otáčok, výpočet telemetrie, Wi-Fi HTTP/WebSocket server | 0 € (vlastný HW) |
| **Napájanie** | **5 V USB adaptér / Powerbanka** alebo **7–12 V DC adaptér** *(už dostupné)* | Stabilné napájanie ESP8266 cez `USB Micro-B` (5 V) alebo `DC Power Jack` (7–12 V) | 0 € |
| **Prepojenie senzora (vstup)** | 2× Dupont vodič (+ voliteľne 10 kΩ pull-up / 100 nF RC filter) | Neinvazívne napojenie na konektor kábla computeru (`22` ↔ `36`, senzor `35`) | ~0–1 € |
| **Simulácia impulzov pre pôvodný computer (výstup)** | Optočlen **`PC817`** *(alebo `D6` open-drain)* | Bezpečné posielanie otáčok z `D6 (GPIO12)` do pôvodného computeru `AK070A` | ~0–0,30 € |
| **Spínanie napájania `AK070A` (voliteľné)** | 5 V relé modul / high-side spínač na `+5V` vetve | Zapínanie/vypínanie `+5V` pre `AK070A` z `D7 (GPIO13)` (default `OFF` v UI) | ~1 € |

> **Dostupné DC adaptéry autora (pre `DC Power Jack` 7–12 V, stred `+`):**
> - **TP-Link `9 V / 0,6 A` (5,4 W)** — *optimálny pre DC Jack* (najmenšie zahrievanie regulátora, dostatočný prúd pre Wi-Fi špičky)
> - **CS Power Supply `12 V / 2 A`**
> - **OEM ADS10-B 120100 `12 V / 1 A`**
>
> *(Pred zapojením do DC Jacku overiť polaritu konektora: stredný kolík `+`, vonkajší plášť `-`.)*

> **Poznámka k mechanickej záťaži:** Podľa originálneho návodu sa záťaž (`1–8`) ovláda čisto mechanicky otočným kolieskom (`82`) a lankom (`78/79`). V PoC Variante A ostáva záťaž manuálna; prípadné doplnenie servomotora na lanko je mimo rozsahu PoC.
> **Overenie pred zapojením (Pre-Assembly Gate — OVERENÉ 2026-12-26):**
> - Multimetrom overené na pôvodnom computeri `AK070A`: konektor senzora otáčok pracuje s **3,0 V** logikou (bezpotenciálový Reed switch), konektor tepovej frekvencie má `0,22 V`.
> - Pôvodný computer napájaný bez AA batérií z pinu `5V`/`GND` WeMos D1 (overená funkčnosť do `5,7 V`).

### 2.2 Bloková schéma HW

```mermaid
flowchart LR
    ADP["TP-Link 9V DC (0,6A)"] -->|"DC Power Jack (7-12V)"| MCU["WeMos D1 WiFi (ESP8266)"]
    MCU -->|"5V + GND (bez AA baterií)"| OLD["Pôvodný computer AK070A"]
    REED["Senzor otáčok (35) cez kábel 36/22"] -->|"D5 (GPIO14) + GND"| MCU
    MCU -->|"D6 (GPIO12) -> PC817 / BC547 (20 ms pulz)"| OLD
    MCU <-->|"Wi-Fi (WebSocket + HTTP)"| CLIENT["Tablet / Telefón (Prehliadač)"]
```

---

## 3. Softvérová architektúra (SW)

### 3.1 Firmware (WeMos D1 / ESP8266 — C++ / PlatformIO)

> **Poznámka k pinom ESP8266:** Pre vstup senzora otáčok sa použije bezpečný pin **`D5 (GPIO14)`** s interným alebo externým pull-up rezistorom proti `GND`, pre výstup simulácie impulzov pin **`D6 (GPIO12)`** (open-drain) a pre spínanie napájania `AK070A` pin **`D7 (GPIO13)`** (default `LOW = OFF`, spína `+5V` vetvu, `GND` ostáva trvalo spojené). Bootovacím pinom (`D3/GPIO0`, `D4/GPIO2`, `D8/GPIO15`) sa vyhneme.

Firmware je rozdelený do oddelených modulov s jasnou hardvérovou abstrakciou (HAL):

1. **SensorManager:**
   - Spracúva prerušenia (`FALLING` interrupt) zo senzora otáčok na pine `D5 (GPIO14)` so softvérovým debounce (ochrana proti zákmitom, `NFR-02`).
   - Počíta aktuálnu kadenciu (`0–250 RPM`), rýchlosť (`0–99,9 km/h`) a prírastok vzdialenosti (`0–99,9 km`) podľa kalibračného obvodu (`FR-01`).
   - Pri nečinnosti dlhšej ako timeout (napr. 3 s bez impulzu) nastaví RPM a rýchlosť na `0`.
2. **SessionManager:**
   - Stavový automat tréningovej relácie: `IDLE` → `RUNNING` ↔ `PAUSED` → `IDLE` (`FR-03`).
   - Podporuje manuálne príkazy (`START`, `PAUSE`, `STOP/RESET`) aj automatickú pauzu pri zastavení pedálov (`P BREAK`).
   - Akumuluje aktívny čas jazdy a prejdenú vzdialenosť iba v stave `RUNNING`.
3. **CommServer (HTTP + WebSocket):**
   - Poskytuje statickú webovú aplikáciu cez HTTP z pamäte `LittleFS` (ESP8266 SoftAP alebo lokálna Wi-Fi).
   - Odosiela živú telemetriu cez WebSocket minimálne 1× za sekundu (`1 Hz`, `NFR-01`) a prijíma povely relácie (`FR-02`).
   - Zabezpečuje transportné rozhranie `ICommTransport` pre budúci prechod na BLE FTMS.
4. **PulseRepeater (`D6 / GPIO12`):**
   - Pri každom platnom impulze zo `SensorManager` vygeneruje neblokujúci `20 ms` pulz (`HIGH` → `LOW` cez `millis()`) na pine `D6 (GPIO12)`.
   - Cez optočlen `PC817` (alebo NPN `BC547`) tak presne zopakuje zopnutie senzora pre pôvodný computer `AK070A`.

### 3.2 Klientska aplikácia (Tablet / Telefón)

- **Responzívna webová aplikácia (HTML/CSS/JS)** servovaná priamo z pamäte ESP8266 (`LittleFS`).
- Funguje v bežnom prehliadači na Android aj iOS zariadeniach bez inštalácie z App Store / Google Play.
- Zobrazuje: stav spojenia (vrátane detekcie výpadku spojenia cez timeout), kadenciu (RPM), rýchlosť (km/h), vzdialenosť (km), čas relácie, stav (`RUNNING` / `PAUSED` / `IDLE`) a dotykové tlačidlá `Štart` / `Pauza` / `Stop`.

---

## 4. Sekvenčný diagram (Telemetria a relácia)

```mermaid
sequenceDiagram
    participant S as Senzor otáčok (D5)
    participant SM as SensorManager + SessionManager
    participant WS as CommServer (ESP8266)
    participant U as Jazdec (Tablet/Telefón)

    U->>WS: WebSocket Connect
    WS-->>U: Stav: Pripojené (IDLE)
    U->>WS: SESSION_START
    WS->>SM: Stav -> RUNNING
    loop Každých <= 1000 ms
        S-->>SM: Impulzy (RPM, vzdialenosť)
        SM-->>WS: TelemetryFrame (JSON)
        WS-->>U: Živá telemetria (1 Hz)
    end
    Note over S,SM: Ak nepríde impulz > 3–5 s -> Auto-pauza (PAUSED)
    U->>WS: SESSION_STOP
    WS->>SM: Vynulovať počítadlá -> IDLE
```

---

## 5. Poznámky pre budúci rozvoj (Post-PoC)

- **Elektronické ovládanie záťaže / BLE FTMS:** Doplnenie hobby serva na mechanické lanko záťaže (`78/79`), prípadne prechod na `ESP32` pre podporu BLE FTMS (Zwift/Kinomap).
