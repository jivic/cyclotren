# PlatformIO native testy

Testovacie sady v tomto priečinku obalia existujúce samostatné C++ testy, aby ich
PlatformIO mohlo zostaviť a spustiť oddelene. Pôvodná konfigurácia firmvéru ostáva
v `src/firmware/platformio.ini`; tento profil ju načíta a pridá native test runner.

## Požiadavky

- PlatformIO Core
- Hostiteľský C++17 kompilátor dostupný ako `g++` v `PATH`

Na Windows možno použiť GCC z MSYS2 UCRT64. Po inštalácii pridaj
`C:\msys64\ucrt64\bin` do `PATH` aktuálneho terminálu (uprav cestu podľa umiestnenia
MSYS2).

## Spustenie

Z koreňa repozitára spusti:

```powershell
pio test -d src/firmware -c tests/platformio/platformio.ini -e native
```

Testy sa vykonávajú na hostiteľskom počítači; nenahrávajú sa do zariadenia.
