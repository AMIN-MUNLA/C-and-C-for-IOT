# Uppdrag 6 – Verktygslådan blir C++

**Grupp A | JENSEN YH | Programmering i C och C++ med Git**

Vi fortsätter i samma repository. Uppdrag 5 är färdigmergat på `main` och de 24 menyvalen är testade. Nu byter vi från C till C++ utan att lägga till nya funktioner.

[Uppgiftsblad från Sebastian, s. 1–14](https://drive.google.com/file/d/1qjhTfKBhBENv-1BvIz60gPuXIFPNXLSN/view) · [Gruppens repo](https://github.com/AMIN-MUNLA/C-and-C-for-IOT)

## Arbetsfördelning

| Person | Del 1 – Gemensamt | Del 2 – Eget arbete | Extra ansvar |
| --- | --- | --- | --- |
| **Amin** | Börjar med omställningen tillsammans med Shady | Primtal och kalkylator, val 4, 6, 10, 12 | Första överlämningen med Shady |
| **Shady** | Börjar med omställningen tillsammans med Amin | Temperatur, val 1, 7 | Första överlämningen med Amin |
| Joel | Deltar i omställningen och kontrollen | Geometri, val 2, 8 | Kontrollera mätloggen (13–18) efter sin merge |
| Andreas | Deltar i omställningen och kontrollen | Multiplikation, val 3, 9 | Kontrollera rent bygge och val 1–12 |
| Sheriff | Deltar i omställningen och kontrollen | FizzBuzz, val 5, 11 | Kontrollera sensorregistret (19–24), spara/läs fil och slutlig checklista |

**Arbetsordning och överlämning**

1. Amin och Shady börjar med Del 1 tillsammans med hela gruppen. Den gemensamma C++-basen ska vara klar på `main` innan vi går vidare.
2. Amin och Shady gör sina egna uppgifter i Del 2 på varsin branch, testar och mergar en i taget. När båda är klara lämnar de över till Joel med aktuell commit och testresultat.
3. Joel gör sin del och kontrollerar mätloggen. När han har mergat lämnar han över till Andreas.
4. Andreas gör sin del, kontrollerar bygget och val 1–12, mergar och lämnar över till Sheriff.
5. Sheriff gör sin del, kontrollerar sensorregistret och genomför slutkontrollen tillsammans med gruppen.

Alla ansvarar för sin egen kod, sina tester och sin merge. När en person har lämnat över tar nästa person ansvar för sin egen del. Om en fråga uppstår hjälps vi åt. De extra kontrollerna fördelar arbetet jämnare eftersom Amin och Shady tar den första omställningen.

Fördelningen är vårt förslag. Sebastian kräver att hela gruppen gör Del 1 tillsammans. Amin och Shady börjar med omställningen tillsammans med övriga, utan att Del 1 delas upp i fem individuella branches. Vi behåller samma modulägare som i uppdrag 1–2.

## Del 1 – Bygg om hela projektet till C++ (s. 2–7)

**Amin och Shady börjar. Alla fem deltar.** En gemensam ändring på `main`.

- [ ] Hämta senaste `main` (`git switch main`, `git pull`). Kontrollera först `git status`.
- [ ] Byt namn på alla 19 `.c`-filer till `.cpp` med `git mv`. Behåll `verktyg.h`.
- [ ] Sök efter `malloc()` och `realloc()` i hela projektet och lägg till rätt explicita typkonverteringar. Behåll `free()` och befintlig minneshantering.
- [ ] Lägg till `<iostream>` och `<iomanip>` i `main.cpp`. Ställ in två decimaler (`std::fixed`, `std::setprecision(2)`) och `setvbuf(stdout, NULL, _IONBF, 0)` enligt uppgiftsbladet.
- [ ] Byt inläsningen av menyvalet och indata i case 13, 19, 22, 23 och 24 till `std::cin`. Begränsa namn/filnamn med `std::setw(50)`/`std::setw(100)`. Behåll befintliga felkontroller och anpassa inmatningsrensning till `std::cin`.
- [ ] Ändra Makefile till `CXX = g++`, `CXXFLAGS = -Wall -Wextra -Wpedantic -std=c++20`, `.cpp` i käll- och objektreglerna.
- [ ] Bygg från grunden, prova alla 24 val och kontrollera att inget har försvunnit. Del 2 gör klart inläsningen i val 1–12; testa igen när alla har mergat.
- [ ] När hela gruppen har godkänt Del 1: gör en gemensam commit, pusha `main` och meddela gruppen.

```bash
make clean
make
./verktygslada
```

**Ingen börjar Del 2 förrän Del 1 finns på `main`.**

De 19 filerna som byter ändelse är `main`, `temperatur`, `geometri`, `multiplikation`, `primtal`, `fizzbuzz`, `kalkylator`, `matlogg_lagg_till`, `matlogg_ta_bort`, `matlogg_skriv`, `matlogg_statistik`, `matlogg_kopiera`, `matlogg_frigor`, `sensor_lagg_till`, `sensor_skriv`, `sensor_medelvarde`, `sensor_hitta`, `sensor_spara` och `sensor_lasa`. Exempel: `git mv main.c main.cpp`.

## Del 2 – Individuella uppgifter (s. 7–13)

Alla byter sina egna case-block i `main.cpp` från `printf/scanf` till `std::cout/std::cin`. Skriv ut `std::`, använd inte `using namespace std;`. Behåll befintliga kontroller och funktionalitet.

### 1. Amin – Primtal och kalkylator (`amin/uppdrag6`)

- [ ] `main.cpp`: case **4, 10, 6, 12**. Använd C++-inmatning och utskrift.
- [ ] `primtal.cpp`: behåll funktionerna `ar_primtal()` och `raknar_primtal_i_array()` oförändrade.
- [ ] `kalkylator.cpp` och `verktyg.h`: ändra `byt_plats()` från två pekare till två referenser. Ändra anropet i case 12 så att det blir `byt_plats(a, b)`. Behåll `berakna()`.
- [ ] Testa 7 och 8 som primtalstest, en tallista, `4 + 2` och byte av 3 och 7.

### 2. Shady – Temperatur (`shady/uppdrag6`)

- [ ] `main.cpp`: case **1, 7**. Byt terminalens in-/utmatning till C++.
- [ ] `temperatur.cpp`: behåll `celsius_till_fahrenheit()` och `konvertera_serie()`.
- [ ] Testa 0, 100 och −40 Celsius samt en serie temperaturer.

### 3. Joel – Geometri (`joel/uppdrag6`)

- [ ] `main.cpp`: case **2, 8**. Byt terminalens in-/utmatning till C++.
- [ ] `geometri.cpp` och `verktyg.h`: ändra utparametrarna i `storst_rektangel()` till referenser (`double &`, `int &`), anpassa funktionen och ta bort `&` vid anropet.
- [ ] Testa 4 × 5 och en lista med flera rektanglar. Kontrollera största area och index.

### 4. Andreas – Multiplikation (`andreas/uppdrag6`)

- [ ] `main.cpp`: case **3, 9**. Byt terminalens in-/utmatning till C++.
- [ ] `multiplikation.cpp`: lägg till `<iostream>` och byt utskriften i `skriv_multiplikationstabell()` till `std::cout`.
- [ ] Testa en tabell och flera tabeller.

### 5. Sheriff – FizzBuzz (`sheriff/uppdrag6`)

- [ ] `main.cpp`: case **5, 11**. Byt terminalens in-/utmatning till C++.
- [ ] `fizzbuzz.cpp`: lägg till `<iostream>` och byt utskrifterna i `skriv_fizzbuzz()` till `std::cout`. Behåll `fizzbuzz_sammanfattning()` med `sprintf()`.
- [ ] Testa intervallet 1–15 och sammanfattningen.

## Git – Så gör vi efter Del 1

Var och en börjar från samma C++-bas på `main`, skapar sin egen branch, bygger, testar, committar sina egna ändringar och pushar.

```bash
git switch main
git pull
git switch -c <dittnamn>/uppdrag6
```

Ändra bara dina case-block och din modul. Ändra `verktyg.h` endast för din referensfunktion om det behövs. Lägg till dina ändrade filer i commit, inte byggfiler.

**Föreslagen mergeordning:** Amin → Shady → Joel → Andreas → Sheriff. Amin och Shady lämnar över tillsammans när båda är klara. Övriga tar sedan sitt eget ansvar i turordning.

1. Första personen hämtar senaste `main`, mergar sin branch, bygger, testar och pushar. Meddela nästa person.
2. Nästa person hämtar senaste `main`, mergar den i sin egen branch, löser eventuella konflikter och testar. Merga sedan den egna branchen till `main`, bygg och testa igen, pusha och meddela nästa.
3. Upprepa tills alla fem egna branches är mergade. Behåll individuella commits. Ingen pushar över någon annans arbete.

## Slutkontroll – Hela gruppen (s. 14)

- [ ] Alla 19 källfiler är `.cpp`, `verktyg.h` är kvar och Makefile använder C++20/g++.
- [ ] `make clean && make` bygger utan fel eller varningar med alla lärarens flaggor.
- [ ] Alla 24 menyval fungerar som tidigare; 0 avslutar. Val 1–12 använder `std::cout`/`std::cin` och decimaltal visas med två decimaler.
- [ ] All terminalinläsning i `main.cpp` använder `std::cin`, inte `scanf` eller `getchar`.
- [ ] `storst_rektangel()` och `byt_plats()` använder referenser i header, kod och anrop.
- [ ] Val 13–24 behåller `printf` för utskrift; `fscanf`/`fprintf` behålls för filer. Testa mätlogg, sensorregister, spara/läs fil och val 1, 13, 19 i följd.
- [ ] `git log --oneline --graph --all` visar alla fem medlemmars arbete och merges.

### Reflektion tillsammans före inlämning

1. Vad skiljer anropet och implementationen av `byt_plats()` med pekare respektive referenser?
2. Vad är lättare eller svårare att läsa med referenser?
3. Vad talar för en stor omställning på en gång respektive en stegvis övergång?
4. Varför är det större risk att blanda två metoder för inläsning än två för utskrift?

**Discord:** Den som blir klar meddelar nästa person direkt och skickar branch/commit samt testresultat. Ingen ska behöva jaga nästa person eller göra om någon annans tester. Om du fastnar eller väntar på något, säg till direkt. Uppdrag 7 börjar först när Uppdrag 6 är klart.
