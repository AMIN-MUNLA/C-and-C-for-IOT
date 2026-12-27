# Uppdrag 6 – Verktygslådan blir C++

**Grupp A | Programmering i C och C++ med Git**

Vi fortsätter i samma repository som uppdrag 1–5. Alla 24 menyval ska fungera som tidigare. Uppdrag 6 har två delar som görs i den här ordningen:

1. **Del 1: hela gruppen bygger om projektet från C till C++.**
2. **Del 2: varje person skriver om sina egna menyval och sin egen modul.**

[Uppgiftsblad från Sebastian (s. 1–14)](https://drive.google.com/file/d/1qjhTfKBhBENv-1BvIz60gPuXIFPNXLSN/view)

## Del 1 – Gemensam övergång till C++ (s. 2–7)

Uppdrag 5 är färdigmergat på `main`. Vi har ett gemensamt arbetsförslag på [uppdrag6/del1-review](https://github.com/AMIN-MUNLA/C-and-C-for-IOT/tree/uppdrag6/del1-review). Det är förberett och testat, men **inte mergat till main**.

### Steg 1 – Alla hämtar samma version

Var och en öppnar samma gemensamma branch lokalt. Kontrollera först att egna ändringar är sparade.

```bash
git fetch origin
git switch --track origin/uppdrag6/del1-review
```

Om branchen redan finns lokalt, byt till den med `git switch uppdrag6/del1-review` och kör `git pull --ff-only`.

### Steg 2 – Gå igenom omställningen tillsammans

Alla granskar samma kod och kontrollerar följande ändringar enligt uppgiftsbladet. Vi behöver inte skriva fem olika versioner av omställningen.

- [ ] Samtliga 19 källfiler byter namn från `.c` till `.cpp`. `verktyg.h` behålls.
- [ ] Alla `malloc()` och `realloc()` får rätt explicita typkonverteringar. Befintlig minneshantering behålls.
- [ ] `main.cpp` får `<iostream>`, `<iomanip>`, två decimaler med `std::fixed` och `std::setprecision(2)` samt `setvbuf(stdout, NULL, _IONBF, 0)`.
- [ ] Menyvalet och indata i case 13, 19, 22, 23 och 24 använder `std::cin`; namn och filnamn använder `std::setw`. Befintlig felhantering behålls.
- [ ] Makefile använder `g++`, `-std=c++20`, `-Wall -Wextra -Wpedantic` och `.cpp`-filer.
- [ ] `make clean && make` bygger utan varningar. Samtliga 24 menyval kontrolleras; 0 avslutar.

### Steg 3 – Alla deltar i granskning och test

Detta är kontrollpunkter inom samma gemensamma arbete, inte fem individuella implementationer. Alla läser genom Del 1 och bygger samma version.

| Person | Särskild kontroll i Del 1 |
| --- | --- |
| Amin | Kontrollera filbytena och ändringar i `main.cpp`. |
| Shady | Kontrollera inmatning, formatering och att val 1, 13 och 19 fungerar i följd. |
| Joel | Kontrollera typkonverteringar och mätloggens val 13–18. |
| Andreas | Kontrollera Makefile, C++20, rent bygge och att alla 19 källfiler inkluderas. |
| Sheriff | Kontrollera sensorregistret (19–24), spara/läs fil och avslut med 0. |

Alla kan föreslå rättningar i den gemensamma versionen. Gör eventuella ändringar gemensamt, en person i taget, och kontrollera den slutliga versionen på nytt.

```bash
make clean
make
./verktygslada
```

Del 1 behåller ännu C-inmatning i case 1–12; den skrivs om i Del 2. `printf` för val 13–24 och `fscanf/fprintf` för filer behålls.

### Steg 4 – Avsluta Del 1

När alla fem har gått igenom och godkänt samma ändringar och testresultat, lägg in den gemensamma omställningen på `main` enligt uppgiftsbladet (s. 6). En person gör den gemensamma överföringen efter gruppens godkännande. Hämta senaste `main` och kontrollera att den inte har ändrats under arbetet. Använd inte force-push.

**Del 2 kan börja först när den gemensamma C++-versionen finns på main.**

## Del 2 – Individuella uppgifter (s. 7–13)

Var och en skapar sin egen branch från uppdaterade `main`. Vi behåller modulägandet från uppdrag 1–2.

| Person | Menyval | Modul | Branch |
| --- | --- | --- | --- |
| Amin | 4, 6, 10, 12 | Primtal och kalkylator | `amin/uppdrag6` |
| Shady | 1, 7 | Temperatur | `shady/uppdrag6` |
| Joel | 2, 8 | Geometri | `joel/uppdrag6` |
| Andreas | 3, 9 | Multiplikation | `andreas/uppdrag6` |
| Sheriff | 5, 11 | FizzBuzz | `sheriff/uppdrag6` |

### Steg 1 – Amin och Shady

**Amin**
- Ändra case 4, 6, 10 och 12 i `main.cpp` till `std::cout/std::cin`.
- Ändra `byt_plats()` i `verktyg.h` och `kalkylator.cpp` till referenser; anropa `byt_plats(a, b)`.
- Behåll `primtal.cpp` och `berakna()` oförändrade.
- Testa primtal, listor, räknesätt och platsbyte.

**Shady**
- Ändra case 1 och 7 i `main.cpp` till `std::cout/std::cin`.
- Behåll funktionerna i `temperatur.cpp`.
- Testa 0, 100 och −40 Celsius samt en serie temperaturer.

Amin och Shady bygger, testar och mergar sina egna branches en i taget. När båda är klara lämnar de över till Joel.

### Steg 2 – Joel
- Ändra case 2 och 8 i `main.cpp` till `std::cout/std::cin`.
- Ändra utparametrarna i `storst_rektangel()` till referenser i `verktyg.h` och `geometri.cpp`. Anpassa anropet.
- Testa en rektangel, flera rektanglar och mätloggen (13–18).
- Merga och lämna över till Andreas.

### Steg 3 – Andreas
- Ändra case 3 och 9 i `main.cpp`.
- Ändra `skriv_multiplikationstabell()` i `multiplikation.cpp` till `std::cout`.
- Testa en och flera tabeller, rent bygge och val 1–12.
- Merga och lämna över till Sheriff.

### Steg 4 – Sheriff
- Ändra case 5 och 11 i `main.cpp`.
- Ändra `skriv_fizzbuzz()` i `fizzbuzz.cpp` till `std::cout`; behåll sammanfattningsfunktionen och dess befintliga `snprintf`.
- Testa FizzBuzz och sammanfattning, sensorregistret (19–24) och spara/läs fil.
- Merga och genomför slutkontrollen tillsammans med gruppen.

### Git för varje individuell del

```bash
git switch main
git pull
git switch -c <dittnamn>/uppdrag6
```

Ändra endast dina case-block och modul(er). Ändra headern bara för din referensfunktion. Använd `std::cout` och `std::cin` utan `using namespace std;`. Behåll befintliga felkontroller.

Bygg, testa, committa egna ändringar och pusha din branch. Merga en i taget: **Amin → Shady → Joel → Andreas → Sheriff**. Nästa person hämtar senaste `main`, mergar in den i sin branch, löser eventuella konflikter, testar, mergar till `main`, testar igen och pushar. Lämna över med commit och testresultat.

## Gemensam slutkontroll (s. 14)

- [ ] Alla 19 källfiler är `.cpp` och `make clean && make` bygger utan varningar med g++ C++20.
- [ ] Alla 24 menyval fungerar och 0 avslutar.
- [ ] Val 1–12 använder `std::cout/std::cin`; decimaltal visas med två decimaler.
- [ ] All terminalinläsning i `main.cpp` använder `std::cin`.
- [ ] `storst_rektangel()` och `byt_plats()` använder referenser i header, implementation och anrop.
- [ ] Val 13–24 och filinläsning/filskrivning fungerar som tidigare.
- [ ] `git log --oneline --graph --all` visar alla fem medlemmars individuella branches och merges.

### Reflektion tillsammans före inlämning

1. Vad skiljer `byt_plats()` med pekare från referenser vid anropet och i funktionen?
2. När är referenser lättare eller svårare att läsa?
3. Vilka är fördelarna med en stor omställning jämfört med en stegvis övergång?
4. Varför är det större risk att blanda två metoder för inläsning än två för utskrift?
