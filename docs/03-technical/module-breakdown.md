# Rozpad modulov (Module Breakdown) — PoC (Varianta A)

> Tento dokument pripravuje a udržiava **Tech Lead**.

## 1. Štruktúra zdrojového kódu v `src/`

```text
src/
└── firmware/
    ├── platformio.ini                  # Konfigurácia PlatformIO ([env:d1_mini] + [env:native])
    ├── include/
    │   ├── config.h                    # Piny (D5/GPIO14), debounce (20 ms), auto-pauza (4000 ms), kalibrácia
    │   ├── secrets.example.h           # Šablóna pre Wi-Fi SSID/heslo
    │   └── secrets.h                   # Lokálne heslá (v .gitignore, necommitovať)
    ├── lib/
    │   └── cyclotren_core/             # Čisté C++ moduly nezávislé od ESP8266 (testovateľné na PC)
    │       ├── Types.h                 # SessionStatus, CommandType, TelemetryFrame, CalibrationProfile
    │       ├── SensorProcessor.h/.cpp  # Debounce, výpočet RPM, speedKmh, distanceKm
    │       ├── HeartRateProcessor.h/.cpp # Filtrácia ADC signálu A0, detekcia pulzu, výpočet bpm
    │       ├── SessionManager.h/.cpp  # Stavový automat IDLE/RUNNING/PAUSED + auto-pauza (P BREAK)
    │       └── ProtocolCodec.h/.cpp    # Validácia CommandMessage, serializácia JSON, rate-limiter
    ├── src/
    │   ├── main.cpp                    # Setup Wi-Fi, LittleFS, ISR na D5, vzorkovanie A0, neblokujúci 1 Hz tick
    │   └── CommServer.h/.cpp           # HTTP statika + AsyncWebSocket (/ws), limit 1 klienta
    └── data/                           # Súbory pre LittleFS flash (klientska Web UI)
        ├── index.html                  # Responzívny dashboard (RPM, km/h, km, čas, bpm, ovládanie)
        ├── style.css                   # Mobilné/tabletové štýly (veľké dotykové prvky)
        └── app.js                      # WebSocket klient, reconnect, 5s timeout detekcia
```

---

## 2. Zodpovednosti modulov

| Modul | Vstupy | Výstupy / Zodpovednosť | Pokrytie požiadaviek |
| :--- | :--- | :--- | :--- |
| **`SensorProcessor`** | Časové značky impulzov (`ms`) | Filtrácia zákmitov (`20 ms`), výpočet `rpm`, `speedKmh`, prírastku vzdialenosti, nulovanie pri nečinnosti | `FR-01`, `NFR-02` |
| **`HeartRateProcessor`** | Vzorky ADC z `A0` a čas v `ms` | Hysterézna detekcia impulzov (`>= 200` aktivácia, `<= 120` opätovné povolenie), výpočet `bpm` z intervalu impulzov a zneplatnenie po `5 000 ms` bez pulzu | `FR-05`, `NFR-05`, `AC-05` |
| **`SessionManager`** | Príkazy (`START`/`PAUSE`/`STOP`), čas posledného impulzu | Riadenie stavov `IDLE`/`RUNNING`/`PAUSED`, auto-pauza pri nešliapaní, akumulácia `elapsedSec` a `distanceKm` | `FR-03`, `AC-03` |
| **`ProtocolCodec`** | Raw JSON správy (`≤ 256 B`), `TelemetryFrame` | Parsovanie a validácia príkazov, rate-limit (`5 msg/s`), serializácia telemetrie (vrátane povinných `heartRateBpm` a `heartRateConnected`) a chýb | `FR-02`, `FR-05`, Security limity |
| **`CommServer`** | HTTP požiadavky, WebSocket rámce | Servovanie Web UI z `LittleFS`, `/health`, správa max. 1 WS klienta, odosielanie telemetrie `1 Hz` | `FR-02`, `NFR-01` |
| **`Web UI (data/)`** | WebSocket `TelemetryFrame`, dotyky používateľa | Zobrazenie metrík vrátane tepu alebo indikácie nedostupného merania, tlačidlá `Štart`/`Pauza`/`Stop`, indikácia stavu spojenia a 5 s výpadku | `FR-04`, `FR-05`, `NFR-03`, `NFR-05`, `AC-01`, `AC-04`, `AC-05` |
