# ADR-002: Komunikačný protokol a klientska aplikácia pre PoC

**Stav:** Návrh  
**Dátum:** 2026-12-25

## Kontext

Cieľom je ovládať trenažér z tabletu alebo telefónu (Android aj iOS). Pre PoC potrebujeme riešenie s najnižšími nákladmi na vývoj, rýchlou iteráciou a bez komplikácií s distribúciou natívnych mobilných aplikácií (App Store / Google Play).

Zvažované alternatívy:
1. **Wi-Fi (ESP32 SoftAP / lokálna sieť) + WebSocket + vstavaná responzívna webová aplikácia (HTTP)** servovaná priamo z ESP32.
2. **BLE (Bluetooth Low Energy / FTMS) + Web Bluetooth** v prehliadači.
3. **BLE + natívna/multiplatformová mobilná aplikácia (Flutter / React Native)**.

## Rozhodnutie

Pre **PoC fázu** volíme **Alternatívu 1: Wi-Fi + WebSocket + vstavanú webovú aplikáciu servovanú z ESP32**, pričom komunikačná vrstva vo firmvéri bude oddelená rozhraním (`ICommTransport`), aby bolo možné neskôr doplniť BLE FTMS.

Dôvody:
- Web Bluetooth nie je natívne podporovaný v Safari na iOS (iPhone/iPad), čo by blokovalo používanie na Apple zariadeniach bez inštalácie špeciálneho prehliadača alebo natívnej aplikácie.
- Vstavaná webová aplikácia funguje okamžite v akomkoľvek modernom prehliadači na Android, iOS aj PC bez potreby buildovať a inštalovať mobilnú aplikáciu.
- WebSocket poskytuje obojsmernú komunikáciu s nízkou latenciou (< 100 ms), čo s rezervou spĺňa `NFR-01` (< 1 s) a `NFR-02` (≥ 1 Hz).

## Dôsledky

- **Pozitívne:** Minimálne náklady a čas vývoja PoC, univerzálna podpora tabletov a telefónov.
- **Negatívne / Obmedzenia:** Ak ESP32 beží v režime vlastného prístupového bodu (SoftAP), tablet/telefón pripojený k trenažéru nebude mať prístup na internet (pre PoC akceptovateľné; riešiteľné pripojením ESP32 do domácej Wi-Fi v režime STA). V post-PoC fáze bude vhodné doplniť BLE FTMS pre kompatibilitu s aplikáciami typu Zwift/Kinomap.
