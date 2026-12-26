# Základné požiadavky (Requirements) — Proof of Concept (PoC, Varianta A)

> Tento dokument pripravuje a udržiava **Business Analyst**.

## 1. Kontext a cieľ projektu

Cieľom projektu **CycloTren** je nahradiť pôvodný zastaralý computer (položka `16` v návode) magnetického rotopedu **InSportline Jupiter** moderným ovládaním a zobrazením tréningu cez tablet alebo telefón.

Na základe technickej kontroly originálneho návodu bolo potvrdené, že rotoped používa **čisto mechanickú reguláciu záťaže** (otočné koliesko `82` + lanká `78/79`, stupne `1–8`) a pôvodný computer je napájaný zo 4× AA batérií (bez sieťového adaptéra).

### Cieľ Proof-of-Concept (PoC) verzie — Varianta A
Overiť na reálnom trenažéri základný end-to-end tok s **nulovými dodatočnými HW nákladmi**:
1. Snímanie pohybu (otáčok) z pôvodného senzora trenažéra (kábel `22`/`36`).
2. Snímanie tepovej frekvencie zo snímača v rukovätiach (kábel `3`) cez analógový vstup `A0`.
3. Bezdrôtový prenos živej telemetrie do aplikácie v tablete/telefóne.
4. Základné riadenie tréningovej relácie vrátane automatickej pauzy pri zastavení šliapania.

### Rozsah PoC (In Scope / Out of Scope)
- **V rozsahu PoC:**
  - Pripojenie k riadiacej jednotke z tabletu/telefónu a zobrazenie stavu spojenia.
  - Zobrazenie živej telemetrie: čas jazdy, kadencia (`0–250 RPM`), rýchlosť (`0–99,9 km/h`), prejdená vzdialenosť (`0–99,9 km`) a tepová frekvencia (`bpm`) zo snímača v rukovätiach pripojeného na `A0`.
  - Riadenie tréningovej relácie (`Štart`, `Pauza`, `Stop/Reset`) vrátane automatickej pauzy pri zastavení šliapania (ekvivalent pôvodného `P BREAK`).
  - Neinvazívne napojenie na konektory senzorov otáčok a tepovej frekvencie a USB napájanie riadiacej jednotky.
- **Mimo rozsahu PoC (budúce fázy):**
  - Elektronické ovládanie mechanického lanka záťaže (napr. pridaním servomotora) — v PoC sa záťaž `1–8` mení pôvodným mechanickým kolieskom.
  - Výpočet spálených kalórií.
  - Používateľské účty, história tréningov, tréningové programy.
  - Integrácia s externými aplikáciami (Zwift, Kinomap, Strava) cez BLE FTMS a OTA aktualizácie.

---

## 2. Používateľské príbehy (User Stories)

| ID | Rola | Používateľský príbeh | Priorita |
| :--- | :--- | :--- | :--- |
| **US-01** | Jazdec | Ako jazdec chcem na tablete alebo telefóne vidieť dostupný trenažér a pripojiť sa k nemu, aby som mohol sledovať jazdu bez pôvodného computeru. | Must Have |
| **US-02** | Jazdec | Ako jazdec chcem v reálnom čase vidieť čas jazdy, aktuálnu kadenciu (RPM), rýchlosť (km/h) a prejdenú vzdialenosť (km), aby som mal prehľad o svojom výkone. | Must Have |
| **US-03** | Jazdec | Ako jazdec chcem spustiť, pozastaviť a ukončiť/vynulovať tréningovú reláciu, pričom keď prestanem šliapať, relácia sa automaticky pozastaví. | Must Have |
| **US-04** | Jazdec | Ako jazdec chcem v aplikácii jasne vidieť, ak dôjde k strate spojenia s trenažérom, a po obnovení spojenia pokračovať alebo reláciu zresetovať. | Must Have |
| **US-05** | Jazdec | Ako jazdec chcem počas jazdy vidieť tepovú frekvenciu snímanú zo senzorov v rukovätiach. | Must Have |

---

## 3. Funkčné požiadavky

| ID | Názov | Popis |
| :--- | :--- | :--- |
| **FR-01** | Snímanie otáčok a výpočet telemetrie | Riadiaca jednotka sníma impulzy zo senzora otáčok trenažéra (`22`/`36`), počíta aktuálnu kadenciu (`0–250 RPM`), rýchlosť (`0–99,9 km/h`) a prírastok vzdialenosti (`0–99,9 km`). |
| **FR-02** | Bezdrôtová komunikácia | Riadiaca jednotka komunikuje bezdrôtovo s klientskou aplikáciou v tablete/telefóne a prenáša živú telemetriu a stavy relácie. |
| **FR-03** | Riadenie relácie a Auto-pauza | Aplikácia umožňuje spustiť, pozastaviť a ukončiť/vynulovať meranie tréningu. Čas a vzdialenosť sa počítajú iba počas aktívneho šliapania; pri zastavení pedálov (timeout bez impulzu) sa relácia automaticky pozastaví (`PAUSED`). |
| **FR-04** | Indikácia stavu spojenia | Aplikácia jasne zobrazuje stav pripojenia (odpojené, pripájanie, pripojené) a upozorní na výpadok spojenia. |
| **FR-05** | Snímanie a zobrazenie tepovej frekvencie | Riadiaca jednotka sníma impulzy zo snímača tepovej frekvencie v rukovätiach (kábel `3`) cez analógový vstup `A0`, odhaduje tepovú frekvenciu v `bpm` a prenáša ju do aplikácie spolu so stavom dostupnosti merania. |

---

## 4. Nefunkčné požiadavky

| ID | Kategória | Požiadavka |
| :--- | :--- | :--- |
| **NFR-01** | Frekvencia telemetrie | Živá telemetria v aplikácii sa aktualizuje minimálne **1× za sekundu** (1 Hz) počas aktívneho spojenia. |
| **NFR-02** | Presnosť odčítania impulzov | Snímanie impulzov zo senzora otáčok musí byť ošetrené proti zákmitom (debounce), aby nedochádzalo k falošným špičkám RPM. |
| **NFR-03** | Použiteľnosť (UX) | Rozhranie aplikácie musí byť prehľadné a pohodlne čitateľné aj ovládateľné dotykom na obrazovke telefónu aj tabletu počas šliapania. |
| **NFR-04** | Neinvazívnosť zapojenia | PoC riešenie sa pripája k existujúcim konektorom senzorov otáčok a tepovej frekvencie bez trvalého poškodenia pôvodnej kabeláže trenažéra. |
| **NFR-05** | Platnosť tepovej telemetrie | Aplikácia nesmie zobrazovať poslednú nameranú tepovú frekvenciu ako aktuálnu po strate alebo neplatnosti signálu; v takom prípade zobrazí hodnotu ako nedostupnú. Stav dostupnosti musí vychádzať z časového limitu definovaného technickým návrhom. |
