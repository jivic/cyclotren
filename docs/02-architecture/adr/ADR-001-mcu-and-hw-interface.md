# ADR-001: Výber mikrokontroléra a hardvérového rozhrania pre PoC (Varianta A)

**Stav:** Návrh  
**Dátum:** 2026-12-25

## Kontext

Potrebujeme nahradiť pôvodný computer (`16`) magnetického rotopedu **InSportline Jupiter** vlastnou riadiacou jednotkou, ktorá bude snímať otáčky aj tepovú frekvenciu a bezdrôtovo prenášať živú telemetriu do tabletu alebo telefónu s minimálnymi nákladmi.

Na základe kontroly originálneho návodu bolo zistené:
- Záťaž (`1–8`) je ovládaná čisto mechanicky (otočné koliesko `82` + lanká `78/79`) a do computeru nevedie žiadny motorický kábel.
- Pôvodný computer je napájaný zo 4× AA batérií (rotoped nemá sieťový adaptér).
- Pre PoC bola zvolená **Varianta A** (čisto telemetrický PoC, mechanická záťaž ostáva na koliesku).

Zvažované alternatívy MCU:
1. **WeMos D1 WiFi (ESP8266)** — už dostupné u autora projektu (0 €).
2. **ESP32 DevKit** (~4–6 €).
3. **Raspberry Pi Zero 2 W** (~15–20 €).

## Rozhodnutie

Pre PoC volíme už dostupnú dosku **WeMos D1 WiFi (ESP8266)** napájanú z bežného **5 V USB adaptéra / powerbanky**. Senzor otáčok sa pripája cez pôvodný 2-pinový kábel (`22`/`36`) na pine **`D5 (GPIO14)`**; výstup impulzov snímača tepu v rukovätiach (`J3.2 OUT/PULSE`) sa pripája na analógový vstup **`A0`** a jeho zem (`J3.1`) na `GND`.

Dôvody:
- Nulové náklady na hardvér (doska aj USB napájanie sú už k dispozícii).
- Plná podpora Wi-Fi, `LittleFS` (4 MB Flash) a WebSocket servera pre obsluhu vstavanej webovej aplikácie.
- Pre snímanie jedného impulzného senzora stačí jediný interrupt pin (`D5/GPIO14`).
- Tepový výstup sa číta cez ADC `A0`: namerané impulzy na `J3.2` majú približne `1,1 V`, čo nemusí spoľahlivo prekročiť logickú HIGH úroveň digitálneho GPIO. Digitálny vstup `D1/GPIO5` zostáva iba experimentálnou alternatívou po overení úrovní signálu.
- Žiadny H-mostík ani step-down menič nie sú v PoC Variante A potrebné.

## Dôsledky

- **Pozitívne:** Okamžitý štart PoC bez nákupu MCU a využitie existujúceho snímača tepu v rukovätiach; oba senzory sa čítajú nezávislými vstupmi (`D5` pre otáčky, `A0` pre tep).
- **Negatívne / Budúci rozvoj:** ESP8266 nemá BLE. Ak sa v budúcnosti doplní elektronické ovládanie lanka záťaže servomotorom alebo BLE FTMS (Zwift/Kinomap), je možné prejsť na ESP32 (prípadne doplniť servo na voľný PWM pin WeMos D1) bez prepisovania aplikačnej logiky.
