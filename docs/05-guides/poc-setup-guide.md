# Príručka pre montáž a používanie PoC (Varianta A)

Táto príručka popisuje postup zapojenia dosky **WeMos D1 WiFi (ESP8266)** k rotopedu **InSportline Jupiter IN 650**, nahratie firmvéru a ovládanie cez tablet alebo telefón.

---

## 1. Overenie hardvéru pred zapojením

!!! warning "Bezpečnostná kontrola pred zapojením"
    Pred pripojením k doske WeMos D1 over multimetrom 2-pinový konektor horného kábla computeru (`22`), že ide o čistý bezpotenciálový kontakt (Reed switch / jazýčkový spínač), ktorý pri otáčaní spína obvod bez vlastného externého napätia.

---

## 2. Zapojenie na doske WeMos D1 R1 (WiFi)

![Schéma zapojenia WeMos D1 WiFi pre PoC](../02-architecture/arduino-d1-wifi-wiring.jpg)

| Signál z rotopedu / napájanie | Pin na WeMos D1 R1 | Poznámka |
| :--- | :--- | :--- |
| **Senzor otáčok** (1. vodič kábla `22/36`) | **`D5` (`D13/SCK/D5`, `GPIO14`)** | Vstup s interným `INPUT_PULLUP` |
| **Senzor otáčok** (2. vodič kábla `22/36`) | **`GND`** | Spoločná zem |
| **Tepová frekvencia `J3.2` (`OUT/PULSE`)** | **`A0`** | Primárny analógový vstup; nameraná špička približne `1,1 V`, prah detekcie ADC `200` |
| **Tepová zem `J3.1`** | **`GND`** | Spoločná zem tepovej dosky a D1 mini |
| **Experimentálny digitálny tepový vstup** | **`D1` (`GPIO5`)** | Alternatíva iba po overení jasného prepínania `0/1`; odporový delič nie je pri 1,1 V povinný |
| **Ovládanie napájania pôvodného computeru** | **`D7` (`GPIO13`)** | Voliteľný výstup pre spínanie napájania `AK070A`; pri aktívnom výstupe sa D7 nepoužíva ako tepový vstup, premapovanie je možné iba po vypnutí tejto funkcie a úprave firmvéru |
| **Napájanie dosky** | **`USB Micro-B Port`** alebo **`DC Power Jack`** | **5 V USB adaptér / powerbanka** do Micro-B, prípadne **7–12 V DC adaptér** do DC Jacku |
| **Mechanická záťaž (`1–8`)** | *Nezapája sa* | V PoC Variante A ostáva na pôvodnom otočnom koliesku |

> **Dostupné DC adaptéry pre `DC Power Jack` (overiť polaritu stred `+`):**
> - **TP-Link `9 V / 0,6 A` (5,4 W)** *(odporúčaný — najmenej zahrieva regulátor)*
> - **CS Power Supply `12 V / 2 A`**
> - **OEM ADS10-B 120100 `12 V / 1 A`**

---

## 3. Príprava tajomstiev a nahratie firmvéru

1. Skopíruj `src/firmware/include/secrets.example.h` na `src/firmware/include/secrets.h` (súbor je ignorovaný v `.gitignore`).
2. V `secrets.h` nastav vlastné `WIFI_AP_PASSWORD` (minimálne 12 znakov).
3. Pripoj WeMos D1 k počítaču cez dátový Micro-USB kábel a spusti:

```powershell
.\deploy\ci-cd\flash-d1.ps1
```

Skript skompiluje a nahrá `firmware.bin` aj webovú aplikáciu (`littlefs.bin`) do dosky.

---

## 4. Ovládanie cez tablet alebo telefón

1. Na tablete alebo telefóne sa pripoj k Wi-Fi sieti **`CycloTren-PoC`** (heslo zo `secrets.h`).
2. V prehliadači otvor adresu **`http://192.168.4.1`**.
3. Over, že vpravo hore svieti stav **`Pripojené`** a **`IDLE`**.
4. Uchop obe snímacie plochy na rukovätiach a over, že karta **Tepová frekvencia** zobrazí hodnotu v `bpm` po zachytení aspoň dvoch platných pulzov.
   - Ak sa tep nezobrazuje, over zapojenie `J3.2 -> A0` a `J3.1 -> GND` a drž obe snímacie plochy v kontakte.
   - Pri strate signálu alebo po **5 sekundách** bez platného pulzu sa tep zobrazí ako nedostupný (`--`).
5. Stlač **`Štart`** a začni šliapať — zobrazí sa kadencia (RPM), rýchlosť (km/h), čas jazdy a prejdená vzdialenosť (km).
   - Ak prestaneš šliapať na viac ako **4 sekundy**, relácia sa automaticky pozastaví (**`PAUSED`**).
   - Tlačidlom **`Stop / Reset`** reláciu ukončíš a vynuluješ počítadlá.
   - Ak sa spojenie preruší na viac ako **5 sekúnd**, aplikácia zobrazí stav **`Odpojené`** a automaticky sa pokúsi znova pripojiť.
