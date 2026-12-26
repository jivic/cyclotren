# Dátový model (Data Model) — PoC (Varianta A)

> Tento dokument pripravuje a udržiava **System Architect**.

Pre PoC verziu nie je potrebná trvalá databáza na disku — stav relácie a telemetria sa držia v operačnej pamäti MCU (`WeMos D1 / ESP8266`) a kalibračné konštanty v konfigurácii firmvéru alebo `LittleFS`.

## 1. Doménové entity (In-Memory)

```mermaid
classDiagram
    class CalibrationProfile {
        +uint8_t pulsesPerRevolution = 1
        +uint16_t debounceMs = 20
        +uint16_t autoPauseTimeoutMs = 4000
        +float metersPerPulse
    }

    class SessionState {
        +SessionStatus status
        +uint32_t elapsedSeconds
        +float distanceKm
        +uint16_t currentRpm
        +float currentSpeedKmh
    }

    class TelemetryFrame {
        +uint32_t timestampMs
        +uint16_t cadenceRpm
        +float speedKmh
        +float distanceKm
        +uint32_t elapsedSeconds
        +SessionStatus status
        +uint8_t heartRateBpm
        +bool heartRateConnected
    }

    class CommandMessage {
        +CommandType type
    }

    SessionState --> CalibrationProfile : uses constants
    SessionState --> TelemetryFrame : emits 1 Hz
    CommandMessage --> SessionState : updates
```

`TelemetryFrame` obsahuje `heartRateBpm` a `heartRateConnected` v každom rámci. Tep je platný až po dvoch po sebe idúcich impulzoch; ak od posledného platného impulzu uplynie aspoň `5 000 ms`, rámec nesie `heartRateBpm = 0` a `heartRateConnected = false`. Klient tieto údaje zobrazuje ako nedostupné, nie ako poslednú známu tepovú hodnotu.

---

## 2. Definícia stavov a príkazov

### `SessionStatus`
- `IDLE`: Relácia nebeží, počítadlá sú vynulované.
- `RUNNING`: Aktívny tréning, meria sa čas aj vzdialenosť.
- `PAUSED`: Tréning pozastavený (manuálne alebo automaticky pri zastavení pedálov), hodnoty ostávajú zachované.

### `CommandType`
- `SESSION_START`: Spustí alebo obnoví reláciu.
- `SESSION_PAUSE`: Manuálne pozastaví reláciu.
- `SESSION_STOP`: Ukončí reláciu, vynuluje čas a vzdialenosť a prejde do `IDLE`.
- `PING`: Heartbeat pre overenie živého spojenia.
