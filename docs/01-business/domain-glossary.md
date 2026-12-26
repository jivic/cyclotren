# Slovník pojmov (Domain Glossary)

> Tento dokument pripravuje a udržiava **Business Analyst**.

| Pojem | Definícia |
| :--- | :--- |
| **InSportline Jupiter** | Cieľový model magnetického rotopedu, ktorého pôvodný computer (položka `16`) sa nahrádza riešením CycloTren. |
| **PoC (Proof of Concept)** | Overovacia verzia (Varianta A) zameraná na potvrdenie snímania otáčok a tepovej frekvencie, bezdrôtovej komunikácie a zobrazenia telemetrie s nulovými dodatočnými HW nákladmi. |
| **Riadiaca jednotka (Controller)** | Nový hardvérový modul (`WeMos D1 WiFi / ESP8266`), ktorý nahrádza pôvodný computer a komunikuje s tabletom/telefónom. |
| **Senzor otáčok** | Snímač pri zotrvačníku rotopedu (položka `35`, pripojený cez kábel `36` a `22`), ktorý generuje impulzy pri otáčaní. |
| **Snímač tepovej frekvencie** | Snímače v rukovätiach, ktorých signál z kábla `3` sa privádza na analógový vstup `A0` riadiacej jednotky a používa sa na odhad tepu v úderoch za minútu (`bpm`). |
| **Záťaž (Resistance)** | Úroveň magnetického odporu v 8 stupňoch (`1–8`), v originálnom trenažéri ovládaná čisto mechanicky otočným kolieskom (`82`) a lankami (`78/79`). |
| **Kadencia (RPM)** | Počet otáčok pedálov za minútu (`0–250 RPM`). |
| **P BREAK (Auto-pauza)** | Automatické pozastavenie merania tréningu, keď jazdec prestane šliapať do pedálov. |
| **Telemetria** | Súbor živých údajov prenášaných z trenažéra do aplikácie (kadencia, rýchlosť, vzdialenosť, čas, tepová frekvencia a stav relácie). |
| **Tréningová relácia (Session)** | Časovo ohraničená jazda od spustenia (`Start`) po ukončenie (`Stop/Reset`), počas ktorej sa akumuluje čas a vzdialenosť. |
| **FTMS** | Fitness Machine Service — štandardný BLE profil pre komunikáciu s fitness trenažérmi (kandidát pre post-PoC fázu pri prechode na ESP32). |
