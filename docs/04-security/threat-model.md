# Model hrozieb (Threat Model) — PoC (Varianta A)

> Tento dokument pripravuje a udržiava **Security Officer**.

## 1. Kontext a bezpečnostný profil PoC

Architektúra PoC (Varianta A) využíva `WeMos D1 WiFi (ESP8266)` napájaný z 5 V USB, pripojený k bezpotenciálovému senzoru otáčok (`D5/GPIO14`) a komunikujúci lokálne cez Wi-Fi (HTTP + WebSocket). V PoC sa nepoužíva motorické ovládanie záťaže ani pripojenie do verejného internetu, čo výrazne znižuje fyzické aj sieťové riziká.

## 2. Analýza rizík (STRIDE)

| Kategória | Hrozba | Dopad | Závažnosť | Mitigácia pre PoC |
| :--- | :--- | :--- | :--- | :--- |
| **Spoofing** | Neoprávnené pripojenie cudzieho zariadenia k Wi-Fi AP alebo WebSocketu trenažéra | Neoprávnené čítanie telemetrie alebo reset relácie | Stredná | Povinné **WPA2-PSK** heslo na Wi-Fi SoftAP (žiadny otvorený AP); v PoC povolený max. 1 aktívny WebSocket klient. |
| **Tampering** | Podvrhnuté alebo poškodené JSON správy cez WebSocket | Pád alebo nekonzistentný stav `SessionManager` | Stredná | Striktná validácia dĺžky správy (max. 256 B), JSON štruktúry a povolených hodnôt `CommandType`. |
| **Tampering (HW)** | Prepätie alebo nesprávne napätie na pine `D5 (GPIO14)` | Poškodenie ESP8266 | Vysoká | Pred zapojením overiť multimetrom, že konektor `22` je čistý bezpotenciálový kontakt (Reed switch) bez externého napätia. |
| **Repudiation** | Nejasná príčina odpojenia alebo neočakávaného resetu relácie | Ťažká diagnostika chýb pri testovaní PoC | Nízka | Diagnostické logovanie zmien stavu (`BOOT`, `WS_CONNECT`, `WS_DISCONNECT`, `SESSION_*`) cez `Serial`. |
| **Information Disclosure** | Únik Wi-Fi prihlasovacích údajov (SSID/heslo) v Git repozitári | Prezradenie domáceho Wi-Fi hesla | Vysoká | Zákaz ukladania reálnych tajomstiev do `src/` v Gite; použitie `secrets.h` v `.gitignore` a šablóny `secrets.example.h`. |
| **Denial of Service** | Zahltenie ESP8266 (obmedzená RAM) viacerými WebSocket spojeniami alebo záplavou správ | Zamrznutie alebo WDT reštart ESP8266 | Stredná | Limit počtu WebSocket klientov (`1`), rate-limiting prichádzajúcich správ (`5 msg/s`), limit veľkosti rámca (`256 B`), debounce `20 ms` na `D5`. |
| **Elevation of Privilege** | Zneužitie OTA aktualizácie alebo debug rozhrania po sieti | Neoprávnené nahratie firmvéru | Nízka (v PoC) | Sieťové OTA aktualizácie sú v PoC **vypnuté** (mimo rozsahu); nahrávanie firmvéru iba fyzicky cez USB. |

## 3. Akceptované obmedzenia pre PoC

- **Nešifrovaný lokálny prenos (`HTTP` / `WS` bez TLS):** ESP8266 má obmedzenú operačnú pamäť pre spoľahlivé TLS pri súbežnom WebSockete a `LittleFS`. Pre izolovanú domácu sieť / SoftAP v PoC je toto riziko akceptované za podmienky, že zariadenie **nesmie byť vystavené do verejného internetu** (žiadny port-forwarding).
