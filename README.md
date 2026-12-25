# CycloTren

Hardvérové a softvérové riešenie (HW + SW) pre nahradenie zastaralého ovládania cyklotrenažéra **InSportline Jupiter IN 650** moderným ovládaním cez tablet alebo telefón.

- **Repozitár:** [github.com/jivic/cyclotren](https://github.com/jivic/cyclotren)
- **GitHub Project:** [CycloTren Project Board](https://github.com/users/jivic/projects/2/views/1)

Systém je vyvíjaný na základe schválených špecifikácií (**Spec-Driven & Multi-Agent Development**).

## 1. Koncepcia projektu a riadenie agentov

Projekt funguje na princípe **Spec-Driven Development** (vývoj riadený špecifikáciami) a práce rozdelenej medzi špecializované roly. Používateľ vyberá agenta podľa fázy a pred pokračovaním do ďalšej fázy schvaľuje výstup. Žiaden kód v produkčnom priečinku `src/` sa nevytvára bez predchádzajúceho definovania a schválenia požiadaviek v príslušných špecifikačných vrstvách.

Celý životný cyklus je rozdelený medzi špecializované roly agentov:

| Fáza | Agent / Rola | Vstup (Číta) | Výstup (Zapisuje) | Brána (Approval Gate) |
| :--- | :--- | :--- | :--- | :--- |
| **1. Biznis** | **Business Analyst** | Zadanie od používateľa | `docs/01-business/` | Schválenie biznis logiky a cieľov |
| **2. Architektúra** | **System Architect** | `docs/01-business/` | `docs/02-architecture/` | Schválenie systémového návrhu a ADR |
| **3. Bezpečnosť** | **Security Officer** | `docs/01-business/`, `docs/02-architecture/` | `docs/04-security/` | Schválenie bezpečnostných pravidiel a limitov |
| **4. Technický dizajn** | **Tech Lead** | `docs/01-business/`, `docs/02-architecture/`, `docs/04-security/` | `docs/03-technical/` | Schválenie technického rozpadu a rozhraní |
| **5. Vývoj** | **Software Engineer** | Všetky `docs/` | `src/` | Code review a súlad so špecifikáciou |
| **6. QA & Testy** | **QA Engineer** | `docs/`, `src/` | `tests/` | Úspešné zbehnutie testov a reporty |
| **7. Nasadenie** | **DevOps Engineer** | `src/`, `tests/` | `deploy/` | Konfigurácia kontajnerov, firmware buildov a CI/CD |
| **8. Portál & Príručky** | **Technical Writer** | Všetky `docs/`, `src/` | `mkdocs.yml`, príručky | Schválenie portálu a publikovanie |

## 2. Inštalácia dokumentačného portálu

```bash
python -m venv .venv
source .venv/bin/activate  # alebo .\.venv\Scripts\activate na Windows
pip install -r requirements.txt
mkdocs serve
```
