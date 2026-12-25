# Systémový návrh (System Design)

> Tento dokument pripravuje a udržiava **System Architect**.

## 1. Prehľad komponentov (HW + SW)

- *Doplní System Architect po schválení biznis požiadaviek.*

## 2. Diagram toku dát

```mermaid
flowchart LR
    T["Cyklotrenažér (Senzory + Motor záťaže)"] <--> HW["Riadiaca jednotka (MCU)"]
    HW <-->|BLE / Wi-Fi| APP["Aplikácia (Tablet / Telefón)"]
```
