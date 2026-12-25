# Pokyny pre GitHub Copilot

Tento repozitár používa špecifikáciami riadený vývoj (Spec-Driven Development) pre projekt **CycloTren** (HW+SW náhrada ovládania cyklotrenažéra InSportline Jupiter IN 650 ovládaním cez tablet/telefón).

## Pracovný postup
- Pred zmenou si prečítaj relevantné schválené dokumenty a dodrž rolu zvoleného custom agenta.
- Pracuj iba v rozsahu danej úlohy. Jedinou výnimkou mimo výstupného priečinka roly je aktualizácia vlastnej fázy v tickete `tasks/TASK-YYYYMM-NNN.md`, ktorý používateľ výslovne priradil.
- Schválenie výstupu jednej etapy je potrebné pred pokračovaním ďalšou rolou. Agenti sa vyberajú ručne.
- Pre úlohu používaj jeden centrálny súbor `tasks/TASK-YYYYMM-NNN.md`; nikdy ho medzi agentmi nepremiestňuj ani nepremenúvaj.
- Aktualizuj iba vlastnú fázu tasku: stav práce, stručné zhrnutie a odkazy na svoje výstupy. Pole schválenia mení iba používateľ.
- Git commit alebo push vykonaj iba na výslovnú požiadavku používateľa.
