# Systémový návrh (System Design) — PoC (Varianta A)

> Tento dokument pripravuje a udržiava **System Architect**.

## 1. Architektonické ciele pre PoC

- **Nulové dodatočné náklady (0 € BOM):** využitie už dostupného `WeMos D1 WiFi (ESP8266)` a bežného 5 V USB napájania (nabíjačka / powerbanka).
- **Neinvazívnosť:** pripojenie k existujúcim konektorom senzora otáčok (`22`/`36`) aj snímača tepu v rukovätiach (kábel `3`) bez poškodenia pôvodnej kabeláže (`NFR-04`).
- **Rýchle overenie na tablete aj telefóne:** vstavaná responzívna webová aplikácia servovaná z ESP8266 + živá telemetria ≥ 1 Hz cez WebSocket (`NFR-01`).

---

## 2. Hardvérová architektúra (HW)

### 2.1 Zoznam komponentov (BOM pre PoC — Varianta A)

| Komponent | Modul | Účel | Odhadovaná cena |
| :--- | :--- | :--- | :--- |
| **Riadiaca jednotka (MCU)** | **WeMos D1 WiFi (ESP8266)** *(už dostupné)* | Čítanie senzorov otáčok a tepu, výpočet telemetrie, Wi-Fi HTTP/WebSocket server | 0 € (vlastný HW) |
| **Napájanie** | **5 V USB adaptér / Powerbanka** alebo **7–12 V DC adaptér** *(už dostupné)* | Stabilné napájanie ESP8266 cez `USB Micro-B` (5 V) alebo `DC Power Jack` (7–12 V) | 0 € |
| **Prepojenie senzorov (vstupy)** | Dupont vodiče; voliteľne 10 kΩ pull-up / 100 nF RC filter pre senzor otáčok | Neinvazívne napojenie na konektor senzora otáčok (`22` ↔ `36`, senzor `35`) a výstup snímača tepu (`J3.2`/`J3.1`) | ~0–1 € |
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
> - **Namerané na doske snímača tepovej frekvencie:**
>   - `J3.1 = 0 V` stále → pevná zem (`GND`);
>   - `J3.2 = 0 V` v pokoji, približne `1,1 V` pri dotyku `J2.2` → výstupný pulz (`OUT` / `PULSE`);
>   - ďalšie kontakty `J3.3/J3.4` dosahujú približne `2,7 V`; ich presné pomenovanie musí potvrdiť meranie proti `J3.1/GND`.
> - Meranie potvrdzuje, že zosilňovač reaguje na vstupnú elektródu `J2.2` a generuje pulzný signál na `J3.2`. Signálový výstup neprekonáva 2,7 V a je kompatibilný s 3,3 V vstupmi ESP8266; odporový delič však zostáva odporúčanou ochrannou rezervou, ak sa maximálna špička v priamom pulzovom meraní môže približiť 3,3 V.
> - Pri nameranej špičke približne `1,1 V` je primárne rozhranie `J3.2 -> A0`, pretože táto úroveň nemusí dosiahnuť logickú HIGH úroveň GPIO ESP8266. `A0` má vstupný rozsah `0–3,2 V`, a preto pulz zachytí s rezervou; detekcia použije prahový okraj, napríklad `analogRead(A0) > 200`.
> - Digitálny vstup `D1/GPIO5` sa použije iba ako experiment po overení dostatočnej špičkovej úrovne a prepínania `0/1` pomocou osciloskopu alebo Serial Plottera. `D7/GPIO13` je bežne používaný na voliteľné ovládanie napájania `AK070A`, preto sa jeho zdieľanie s tepovým signálom nepoužíva súčasne; funkciu D7 môže architektúra premapovať iba po explicitnom vypnutí AK070A výstupu a aktualizácii firmvéru.

### 2.2 Bloková schéma HW

```mermaid
flowchart LR
    ADP["TP-Link 9V DC (0,6A)"] -->|"DC Power Jack (7-12V)"| MCU["WeMos D1 WiFi (ESP8266)"]
    MCU -->|"5V + GND (bez AA baterií)"| OLD["Pôvodný computer AK070A"]
    REED["Senzor otáčok (35) cez kábel 36/22"] -->|"D5 (GPIO14) + GND"| MCU
    MCU -->|"D6 (GPIO12) -> PC817 / BC547 (20 ms pulz)"| OLD
    HR["Snímač tepovej frekvencie (J1/J2/J3)"] -->|"J3.2 OUT/PULSE -> A0 (primárny vstup)"| MCU
    MCU <-->|"Wi-Fi (WebSocket + HTTP)"| CLIENT["Tablet / Telefón (Prehliadač)"]
```

---

## 3. Softvérová architektúra (SW)

### 3.1 Firmware (WeMos D1 / ESP8266 — C++ / PlatformIO)

> **Poznámka k pinom ESP8266:** Pre vstup senzora otáčok sa použije bezpečný pin **`D5 (GPIO14)`** s interným alebo externým pull-up rezistorom proti `GND`, pre výstup simulácie impulzov pin **`D6 (GPIO12)`** (open-drain) a pre spínanie napájania `AK070A` pin **`D7 (GPIO13)`** (default `LOW = OFF`, spína `+5V` vetvu, `GND` ostáva trvalo spojené). Bootovacím pinom (`D3/GPIO0`, `D4/GPIO2`, `D8/GPIO15`) sa vyhneme.

Firmware je rozdelený do oddelených modulov s jasnou hardvérovou abstrakciou (HAL):

1. **SensorProcessor (senzor otáčok):**
   - Spracúva prerušenia (`FALLING` interrupt) zo senzora otáčok na pine `D5 (GPIO14)` so softvérovým debounce (ochrana proti zákmitom, `NFR-02`).
   - Počíta aktuálnu kadenciu (`0–250 RPM`), rýchlosť (`0–99,9 km/h`) a prírastok vzdialenosti (`0–99,9 km`) podľa kalibračného obvodu (`FR-01`).
   - Pri nečinnosti dlhšej ako timeout (napr. 3 s bez impulzu) nastaví RPM a rýchlosť na `0`.
2. **HeartRateProcessor (snímač tepu):**
   - V hlavnej slučke vzorkuje analógový vstup `A0`, na ktorý je pripojený `J3.2 (OUT/PULSE)`; `J3.1` sa pripája na spoločnú zem `GND`.
   - Deteguje pulzy s konfigurovateľnou hysterézou (`ADC >= 200` pre aktívny stav, `ADC <= 120` na opätovné povolenie) a počíta `bpm` z intervalu medzi dvoma po sebe idúcimi impulzmi.
   - Označí meranie ako nedostupné do získania dvoch platných impulzov a po `5 000 ms` bez nového impulzu; pri nedostupnom meraní poskytuje `heartRateBpm = 0` a `heartRateConnected = false` (`FR-05`, `NFR-05`).
3. **SessionManager:**
   - Stavový automat tréningovej relácie: `IDLE` → `RUNNING` ↔ `PAUSED` → `IDLE` (`FR-03`).
   - Podporuje manuálne príkazy (`START`, `PAUSE`, `STOP/RESET`) aj automatickú pauzu pri zastavení pedálov (`P BREAK`).
   - Akumuluje aktívny čas jazdy a prejdenú vzdialenosť iba v stave `RUNNING`.
4. **CommServer (HTTP + WebSocket):**
   - Poskytuje statickú webovú aplikáciu cez HTTP z pamäte `LittleFS` (ESP8266 SoftAP alebo lokálna Wi-Fi).
   - Odosiela živú telemetriu cez WebSocket minimálne 1× za sekundu (`1 Hz`, `NFR-01`) a prijíma povely relácie (`FR-02`).
   - Každý telemetrický rámec obsahuje `heartRateBpm` a `heartRateConnected`; neplatný alebo neaktuálny tep sa posiela ako `0`/`false`.
   - Zabezpečuje transportné rozhranie `ICommTransport` pre budúci prechod na BLE FTMS.
5. **PulseRepeater (`D6 / GPIO12`):**
   - Pri každom platnom impulze zo `SensorProcessor` vygeneruje neblokujúci `20 ms` pulz (`HIGH` → `LOW` cez `millis()`) na pine `D6 (GPIO12)`.
   - Cez optočlen `PC817` (alebo NPN `BC547`) tak presne zopakuje zopnutie senzora pre pôvodný computer `AK070A`.

### 3.2 Klientska aplikácia (Tablet / Telefón)

- **Responzívna webová aplikácia (HTML/CSS/JS)** servovaná priamo z pamäte ESP8266 (`LittleFS`).
- Funguje v bežnom prehliadači na Android aj iOS zariadeniach bez inštalácie z App Store / Google Play.
- Zobrazuje: stav spojenia (vrátane detekcie výpadku spojenia cez timeout), kadenciu (RPM), rýchlosť (km/h), vzdialenosť (km), čas relácie, tep (`bpm`, alebo `--` pri nedostupnom meraní), stav (`RUNNING` / `PAUSED` / `IDLE`) a dotykové tlačidlá `Štart` / `Pauza` / `Stop`.

---

## 4. Sekvenčný diagram (Telemetria a relácia)

```mermaid
sequenceDiagram
    participant S as Senzor otáčok (D5)
    participant HR as Snímač tepu (A0)
    participant SM as SensorProcessor + HeartRateProcessor + SessionManager
    participant WS as CommServer (ESP8266)
    participant U as Jazdec (Tablet/Telefón)

    U->>WS: WebSocket Connect
    WS-->>U: Stav: Pripojené (IDLE)
    U->>WS: SESSION_START
    WS->>SM: Stav -> RUNNING
    loop Každých <= 1000 ms
        S-->>SM: Impulzy (RPM, vzdialenosť)
        HR-->>SM: Analógový pulz na A0 (vzorkovanie a výpočet bpm)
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
