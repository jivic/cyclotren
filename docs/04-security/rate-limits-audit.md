# Limity a audit (Rate Limits & Audit) — PoC (Varianta A)

> Tento dokument pripravuje a udržiava **Security Officer**.

## 1. Sieťové a protokolové limity (Ochrana ESP8266)

| Parameter | Hodnota pre PoC | Dôvod |
| :--- | :--- | :--- |
| **Max. počet WebSocket klientov** | `1` aktívny klient | Ochrana RAM ESP8266 a jednoznačné riadenie relácie; ďalšie pokusy o pripojenie sú odmietnuté alebo nahradia neaktívne spojenie po timeout-e. |
| **Max. veľkosť prichádzajúceho WebSocket rámca** | `256 bajtov` | Zabránenie vyčerpaniu pamäte pri neplatnom alebo podvrhnutom vstupe. |
| **Rate limit prichádzajúcich príkazov** | max. `5 správ / sekundu` | Ochrana pred zahltením spracovania JSON príkazov (`START`, `PAUSE`, `STOP`, `PING`). |
| **Frekvencia odosielania telemetrie** | `1 Hz` (1× za sekundu) + okamžite pri zmene stavu | Spĺňa `NFR-01` bez zbytočného zahltenia Wi-Fi stacku. |
| **Connection / Heartbeat timeout** | `5 000 ms` (5 s) | Ak klient prestane prijímať telemetriu alebo neodpovedá na `PING`, UI zobrazí stav „Odpojené“ (`AC-04`) a server uvoľní neaktívny socket. |

## 2. Hardvérové limity (Ochrana ISR)

| Parameter | Hodnota pre PoC | Dôvod |
| :--- | :--- | :--- |
| **Debounce senzora otáčok (`D5/GPIO14`)** | `20 ms` | Eliminuje mechanické zákmity jazýčkového kontaktu (`NFR-02`) a obmedzuje frekvenciu prerušení na max. 50 Hz (ekvivalent 3000 RPM, čo bezpečne pokrýva rozsah `0–250 RPM`). |
| **Timeout pre zastavenie pedálov (Auto-pauza)** | `3 000 – 5 000 ms` | Ak nepríde impulz v limite, `kadencia` a `rýchlosť` sa vynulujú a relácia prejde do `PAUSED` (`AC-02`, `AC-03`). |

## 3. Auditné a diagnostické logovanie

Pre ladenie a audit PoC zapisuje firmware udalosti cez `Serial` (`115200 baud`) v jednotnom formáte `[ms] [LEVEL] EVENT detail`:
- `BOOT` — štart MCU a verzia firmvéru
- `WIFI_READY` — inicializácia Wi-Fi (len SSID a IP adresa, **nikdy nie heslo**)
- `WS_CONNECT` / `WS_DISCONNECT` — pripojenie/odpojenie klienta (s ID/IP)
- `SESSION_CHANGE` — prechod stavov (`IDLE` / `RUNNING` / `PAUSED`)
- `INVALID_CMD` / `RATE_LIMIT_DROP` — odmietnutý príkaz alebo prekročenie limitu správ
