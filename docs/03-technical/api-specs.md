# API a komunikačná špecifikácia (API Specs) — PoC (Varianta A)

> Tento dokument pripravuje a udržiava **Tech Lead**.

## 1. Sieťová topológia (PoC)

- **Režim:** `WeMos D1 WiFi (ESP8266)` štartuje v režime **Wi-Fi SoftAP** (WPA2-PSK, predvolená IP `192.168.4.1`), voliteľne s možnosťou prepnutia do STA režimu cez `config.h` / `secrets.h`.
- **Port:** `80` (HTTP pre statickú webovú aplikáciu + WebSocket upgrade na `/ws`).

---

## 2. HTTP rozhranie (Port 80)

| Metóda | Cesta | Popis | Odpoveď |
| :--- | :--- | :--- | :--- |
| `GET` | `/` | Hlavná stránka ovládacej webovej aplikácie (`LittleFS /index.html`) | `200 OK` (`text/html`) |
| `GET` | `/style.css` | Štýly aplikácie (`LittleFS /style.css`) | `200 OK` (`text/css`) |
| `GET` | `/app.js` | Klientská logika WebSocket + UI (`LittleFS /app.js`) | `200 OK` (`application/javascript`) |
| `GET` | `/health` | Diagnostický stav zariadenia | `200 OK` (`application/json`) |

### Príklad `GET /health`
```json
{
  "status": "ok",
  "uptimeMs": 45210,
  "wsClients": 1
}
```

---

## 3. WebSocket protokol (`ws://<host>/ws`)

- **Max. počet aktívnych klientov:** `1` (nové pripojenie pri obsadenom slote dostane error `BUSY` a spojenie sa uzavrie s kódom `4001`).
- **Max. veľkosť prichádzajúcej správy:** `256 bajtov`.
- **Rate limit:** max. `5 správ / sekundu` od klienta.

### 3.1 Správy Server → Klient

#### A. Telemetrický rámec (`telemetry`) — odosielaný každých `1000 ms` (1 Hz) a okamžite pri zmene stavu
```json
{
  "type": "telemetry",
  "ts": 123456,
  "rpm": 72,
  "speedKmh": 24.5,
  "distanceKm": 3.42,
  "elapsedSec": 510,
  "status": "RUNNING",
  "oldCompPower": false,
  "heartRateBpm": 72,
  "heartRateConnected": true
}
```
- `ts` (`uint32`): čas od štartu MCU v ms (`millis()`).
- `rpm` (`uint16`): aktuálna kadencia (`0–250`).
- `speedKmh` (`float`): odhadovaná rýchlosť v km/h (`0.0–99.9`).
- `distanceKm` (`float`): prejdená vzdialenosť v aktívnej relácii (`0.00–99.99`).
- `elapsedSec` (`uint32`): aktívny čas jazdy v sekundách.
- `status` (`string`): `"IDLE"` | `"RUNNING"` | `"PAUSED"`.
- `heartRateBpm` (`uint8`): odhad tepu v `bpm`; hodnota `0` znamená, že aktuálne meranie nie je platné.
- `heartRateConnected` (`bool`): `true` iba vtedy, keď sú k dispozícii aspoň dva platné impulzy a posledný impulz je mladší ako `5 000 ms`; inak `false`.

Tepové polia sú povinnou súčasťou každého telemetrického rámca. Keď `heartRateConnected` je `false`, server odošle `heartRateBpm: 0`; klient zobrazí tep ako nedostupný (napr. `--`) a nesmie ponechať starú hodnotu ako aktuálnu.

### 3.1.1 Získanie tepovej frekvencie

- Snímač v rukovätiach sa pripája výstupom `J3.2 (OUT/PULSE)` na analógový vstup `A0` a zemou `J3.1` na `GND`.
- Firmware vzorkuje `A0` v hlavnej slučke; vstup nesmie blokovať spracovanie ostatnej telemetrie.
- Detekcia impulzu používa konfigurovateľnú hysteréziu: aktivácia pri ADC hodnote `>= 200`, opätovné povolenie po poklese na `<= 120`. Jeden impulz sa započíta pri každom novom prekročení aktivačného prahu.
- Tep (`bpm`) sa vypočíta z intervalu medzi dvoma po sebe idúcimi platnými impulzmi: `60 000 / intervalMs`.
- Po štarte je meranie nedostupné, kým neprídu dva platné impulzy. Po `5 000 ms` bez nového impulzu sa meranie označí za nedostupné a tep sa nastaví na `0`.
- Konečné elektrické limity A0 a kompatibilita signálu sa musia dodržať podľa schváleného systémového návrhu; vstup sa nesmie vystaviť napätiu nad rozsah dosky.

#### B. Odpoveď na heartbeat (`pong`)
```json
{
  "type": "pong",
  "ts": 123456
}
```

#### C. Chybová správa (`error`)
```json
{
  "type": "error",
  "code": "INVALID_CMD",
  "msg": "Unknown command"
}
```
Kódy chýb: `INVALID_JSON`, `INVALID_CMD`, `RATE_LIMIT_DROP`, `BUSY`.

### 3.2 Správy Klient → Server

```json
{ "cmd": "SESSION_START" }
```

Povolené hodnoty `cmd`:
- `"SESSION_START"` — spustí alebo obnoví reláciu (`IDLE`/`PAUSED` → `RUNNING`).
- `"SESSION_PAUSE"` — pozastaví reláciu (`RUNNING` → `PAUSED`).
- `"SESSION_STOP"` — ukončí reláciu, vynuluje `elapsedSec` a `distanceKm` (`→ IDLE`).
- `"OLD_COMP_POWER_ON"` — zapne napájanie pôvodného computeru `AK070A` (`D7 = HIGH`).
- `"OLD_COMP_POWER_OFF"` — vypne napájanie pôvodného computeru `AK070A` (`D7 = LOW`, predvolený stav po štarte).
- `"PING"` — heartbeat; server odpovie správou `pong`.
