# Akceptačné kritériá (Acceptance Criteria) — Proof of Concept (PoC, Varianta A)

> Tento dokument pripravuje a udržiava **Business Analyst**.

## 1. Akceptačné kritériá pre PoC

### AC-01: Pripojenie a stav spojenia (US-01, FR-02, FR-04)
- **Given** riadiaca jednotka trenažéra je napájaná (5 V USB) a pripravená na pripojenie,
- **When** používateľ otvorí aplikáciu v prehliadači na tablete/telefóne a pripojí sa k trenažéru,
- **Then** sa nadviaže bezdrôtové spojenie a aplikácia zobrazí stav „Pripojené“.

### AC-02: Živá telemetria počas šliapania (US-02, FR-01, NFR-01, NFR-02)
- **Given** aplikácia je pripojená a relácia beží,
- **When** jazdec šliape na trenažéri,
- **Then** sa v aplikácii minimálne raz za sekundu (1 Hz) aktualizujú hodnoty kadencie (RPM), rýchlosti (km/h), prejdenej vzdialenosti (km) a času jazdy bez falošných skokov zo zákmitov.
- **And** keď jazdec prestane šliapať, kadencia a rýchlosť v aplikácii klesnú na `0`.

### AC-03: Riadenie relácie a Auto-pauza (US-03, FR-03)
- **Given** aplikácia je pripojená k trenažéru a relácia beží (`RUNNING`),
- **When** jazdec prestane šliapať na viac ako definovaný timeout (napr. 3–5 s) alebo stlačí `Pauza`,
- **Then** sa relácia prepne do stavu `PAUSED` a meranie času aj vzdialenosti sa pozastaví.
- **When** jazdec opäť začne šliapať (pri auto-pauze) alebo stlačí `Štart`,
- **Then** meranie plynule pokračuje; po stlačení `Stop/Reset` sa počítadlá vynulujú a relácia prejde do `IDLE`.

### AC-04: Indikácia straty spojenia (US-04, FR-04)
- **Given** aplikácia je pripojená a zobrazuje telemetriu,
- **When** dôjde k strate Wi-Fi signálu alebo vypnutiu riadiacej jednotky,
- **Then** aplikácia do definovaného timeoutu zmení indikáciu na „Odpojené“ a prestane zobrazovať zastarané dáta ako živé.

### AC-05: Tepová frekvencia (US-05, FR-05, NFR-01, NFR-05)
- **Given** snímač tepovej frekvencie v rukovätiach je pripojený na `A0` a jeho signál je platný,
- **When** aplikácia prijíma telemetriu,
- **Then** zobrazuje aktuálnu tepovú frekvenciu v `bpm` a hodnotu obnovuje spolu s telemetriou minimálne raz za sekundu.
- **When** snímač nie je pripojený, neposkytuje platné impulzy alebo uplynie technicky definovaný timeout bez platného signálu,
- **Then** aplikácia zobrazí tepovú frekvenciu ako nedostupnú a nezobrazuje starú hodnotu ako aktuálnu.

---

## 2. Definícia hotového pre PoC (Definition of Done)

- [ ] Všetky PoC požiadavky (`FR-01` až `FR-05`, `NFR-01` až `NFR-05`) sú pokryté schválenou architektúrou a technickým dizajnom.
- [ ] Kód v `src/` prešiel testami v `tests/` (vrátane simulácie impulzov senzorov otáčok a tepu).
- [ ] Všetky akceptačné kritériá `AC-01` až `AC-05` boli úspešne overené na reálnom rotopede **InSportline Jupiter**.
