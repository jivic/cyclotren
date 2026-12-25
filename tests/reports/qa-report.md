# QA Report — CycloTren PoC (Varianta A)

**Dátum:** 2026-12-25  
**Task:** `TASK-202612-001`  
**Stav:** Čiastočne overené lokálne (Web UI & kontrakt: PASS; C++ unit/integračné testy pripravené pre CI/PlatformIO; HW verifikácia čaká na fyzické zapojenie)

---

## 1. Spustené testy a výsledky

| Test / Príkaz | Rozsah | Výsledok | Poznámka |
| :--- | :--- | :--- | :--- |
| `node tests/integration/test_webui_contract.mjs` | Offline HTML/CSS/JS kontrakt, syntax `app.js`, WebSocket `/ws`, 5 s timeout, príkazy, hygiena tajomstiev | **PASS** | `test_webui_contract: ALL CHECKS PASSED` |
| C++ unit testy (`tests/unit/*.cpp`) | `SensorProcessor`, `SessionManager`, `ProtocolCodec`, `RateLimiter` | **NEBEŽALI LOKÁLNE** | Na lokálnom stroji chýba `g++` / `pio`; pripravené na spustenie v CI / Docker (`DevOps`). |
| C++ integračný test (`tests/integration/test_end_to_end_session.cpp`) | Simulácia jazdy s pulzami (60 RPM), JSON telemetria, auto-pauza | **NEBEŽAL LOKÁLNE** | Pripravené na spustenie s `g++ -std=c++17` alebo `pio test -e native`. |

---

## 2. Matica pokrytia (Traceability)

| Požiadavka / AC | Testy |
| :--- | :--- |
| **AC-01** (Pripojenie a stav spojenia) | `test_webui_contract.mjs` (`connBadge`, `/ws`) + fyzický test |
| **AC-02** (Živá telemetria 1 Hz, debounce, 0 RPM) | `test_sensor_processor.cpp`, `test_end_to_end_session.cpp`, `ride_profile_sample.json` |
| **AC-03** (Relácia Start/Pause/Stop + auto-pauza) | `test_session_manager.cpp`, `test_end_to_end_session.cpp` |
| **AC-04** (Detekcia straty spojenia 5 s) | `test_webui_contract.mjs` (`WS_TIMEOUT_MS = 5000`) + fyzický test |
| **Bezpečnosť** (Rate limit, max 256 B, `secrets.h`) | `test_protocol_codec.cpp`, `test_webui_contract.mjs` |

---

## 3. Kontrolný zoznam pre fyzické overenie na InSportline Jupiter IN 650

- [ ] **Pre-Assembly Gate:** Multimetrom overené, že kábel `22` je bezpotenciálový kontakt (Reed switch) bez externého napätia.
- [ ] Vytvorený lokálny `src/firmware/include/secrets.h` so silným heslom (min. 12 znakov).
- [ ] Nahratý firmware (`pio run -t upload`) a Web UI (`pio run -t uploadfs`) do `WeMos D1 WiFi`.
- [ ] Overené `AC-01` až `AC-04` na reálnom rotopede cez tablet/telefón.
