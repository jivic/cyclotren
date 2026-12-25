# Správa tajomstiev (Secret Management) — PoC

> Tento dokument pripravuje a udržiava **Security Officer**.

## 1. Zoznam tajomstiev v PoC

V PoC Variante A existujú iba lokálne sieťové prihlasovacie údaje pre Wi-Fi:
- `WIFI_AP_SSID` a `WIFI_AP_PASSWORD` (pre režim vlastného prístupového bodu ESP8266 SoftAP).
- Voliteľne `WIFI_STA_SSID` a `WIFI_STA_PASSWORD` (ak sa ESP8266 pripája k domácej Wi-Fi).

## 2. Pravidlá pre prácu s tajomstvami

1. **Zákaz tajomstiev v Gite:** Reálne Wi-Fi heslá nesmú byť nikdy zapísané v sledovaných súboroch v `src/`, `docs/` ani `tests/`.
2. **Šablóna a lokálny súbor:**
   - V repozitári bude uložená iba vzorová šablóna (napr. `src/firmware/include/secrets.example.h`) so zástupnými hodnotami.
   - Reálne heslá sa uložia do lokálneho súboru `secrets.h` (prípadne `.env`), ktorý je pokrytý pravidlom v `.gitignore`.
3. **Minimálna sila hesla:**
   - Heslo pre `WIFI_AP_PASSWORD` (WPA2-PSK) musí mať minimálne **12 znakov** a nesmie byť jednoduché predvolené slovo (napr. `12345678`, `password`).
4. **Ochrana logov:**
   - Firmware nesmie nikdy vypisovať `WIFI_AP_PASSWORD` ani `WIFI_STA_PASSWORD` na sériovú linku (`Serial`) ani do webového rozhrania.
