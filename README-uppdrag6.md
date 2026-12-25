# Uppdrag 6: Verktygslådan blir C++

**Grupp A | JENSEN YH | Programmering i C och C++ med Git**

Lärare: Sebastian Öhman  
Repository: [C-and-C-for-IOT](https://github.com/AMIN-MUNLA/C-and-C-for-IOT)  
Underlag: [Gruppprojekt - Uppdrag 6, version 1.0, s. 1-14](https://drive.google.com/file/d/1qjhTfKBhBENv-1BvIz60gPuXIFPNXLSN/view)  
Status: **Arbetsplan, inte genomfört.** Fördelningen är ett förslag som gruppen bekräftar innan vi börjar.

## 1. Förutsättning: avsluta uppdrag 5

Uppdrag 6 bygger vidare på samma repository och samma 24 menyval. Uppdrag 5 måste först vara färdigt i `main`.

Vid kontrollen den 25 december var [Shadys PR #16](https://github.com/AMIN-MUNLA/C-and-C-for-IOT/pull/16) fortfarande öppen och inte mergad. Amin och Shady slutför temperaturkonflikten enligt uppdrag 5. Gruppen kontrollerar därefter att alla 24 menyval fungerar och att Makefile bygger projektet. Ingen börjar ändra filändelser på sin egen branch innan den gemensamma basen är klar.

## 2. Del 1: Gemensam övergång från C till C++ (s. 2-7)

**Amin och Shady samordnar och leder det första gemensamma momentet.** Sebastian anger att Del 1 ska göras tillsammans av hela gruppen, inte som separata individuella uppgifter. Alla fem deltar i genomgången och kontrollen. En person i taget gör de gemensamma ändringarna; vi undviker parallella ändringar av samma filer.

| Steg | Vad gruppen gör | Kontroll |
| --- | --- | --- |
| 1 | Uppdatera `main` med `git switch main` och `git pull`. | Samma fungerande utgångspunkt efter uppdrag 5. |
| 2 | Byt filändelse på alla 19 källfiler från `.c` till `.cpp` med `git mv`. | `verktyg.h` behåller sitt namn. Git-historiken finns kvar. |
| 3 | Sök efter alla `malloc(` och `realloc(` och lägg till rätt explicita typkonverteringar enligt PDF:n. | Kontrolleras särskilt i mätloggen och sensorregistret. Behåll befintlig minneshantering. |
| 4 | Förbered `main.cpp`: `<iostream>`, `<iomanip>`, två decimaler med `std::fixed` och `std::setprecision(2)`, samt `setvbuf(stdout, NULL, _IONBF, 0)`. Läs menyval och indata i case 13, 19, 22, 23 och 24 med `std::cin`; använd `std::setw` enligt PDF:n för namn och filnamn. | Befintliga kontroller och beteenden får inte försvinna. Case 1-12 görs om av respektive ägare i Del 2; slutversionen har ingen terminalinläsning med `scanf`. |
| 5 | Uppdatera Makefile till `CXX = g++`, `CXXFLAGS = -Wall -Wextra -Wpedantic -std=c++20`, `.cpp`-källor och rätt objektregel. | `make clean` fungerar även för byggda binärer. |
| 6 | Bygg och regressionstesta samtliga 24 menyval och avsluta med 0. | Inga fel eller kompilatorvarningar, samma funktionalitet som före omställningen. |
| 7 | När gruppen har godkänt resultatet: en gemensam commit, push till `main` och meddela övriga att de kan hämta den gemensamma basen. | Alla börjar Del 2 från samma nya C++-version. |

### Filer som byter ändelse

`main.c`, `temperatur.c`, `geometri.c`, `multiplikation.c`, `primtal.c`, `fizzbuzz.c`, `kalkylator.c`, `matlogg_lagg_till.c`, `matlogg_ta_bort.c`, `matlogg_skriv.c`, `matlogg_statistik.c`, `matlogg_kopiera.c`, `matlogg_frigor.c`, `sensor_lagg_till.c`, `sensor_skriv.c`, `sensor_medelvarde.c`, `sensor_hitta.c`, `sensor_spara.c`, `sensor_lasa.c`.

Exempel: `git mv main.c main.cpp`. Följ hela listan i PDF:n (s. 3).

### Viktigt om nuvarande kod

I den befintliga versionen av `main.c` finns redan felkontroller runt flera `scanf`-anrop och viss rensning av indata med `getchar`. När motsvarande inläsning skrivs om i C++ behöver den befintliga felhanteringen bevaras med lämplig hantering av `std::cin`, utan att läsa från terminalen med två olika metoder i slutversionen. Kopiera inte PDF-exemplen på ett sätt som tar bort befintliga kontroller.

Fortsätt använda `printf` för utskrifter i case 13-24 och i mätlogg-/sensorfilerna enligt PDF:n. Behåll `fscanf` och `fprintf` för filinläsning/filskrivning. Inga nya funktioner, klasser, `std::vector` eller andra ändringar från senare uppdrag.

Bygg från repots rot:

```sh
make clean
make
./verktygslada
```

På Windows används kursmiljöns motsvarande Make-kommando om det behövs. Kör `./verktygslada.exe` om binären får den ändelsen.

## 3. Del 2: Individuella moduler (s. 7-13)

Vi behåller modulägandet från uppdrag 1-2, i enlighet med PDF:n. Sex moduler för fem medlemmar innebär att Amin har två moduler. Var och en arbetar på egen branch och gör egna commits. Ändra bara de egna case-blocken i `main.cpp` och den egna modulen; ändra `verktyg.h` enbart när den egna referensfunktionen kräver det.

| Person | Branch (förslag) | Modul | Menyval | Krav |
| --- | --- | --- | --- | --- |
| Amin | `amin/uppdrag6` | `primtal.cpp` och `kalkylator.cpp` | 4, 10, 6, 12 | Skriv om in-/utmatningen i fyra case-block. Ändra `byt_plats` till referenser i header, implementation och anrop. `ar_primtal`, `raknar_primtal_i_array` och `berakna` behöver inte skrivas om. |
| Shady | `shady/uppdrag6` | `temperatur.cpp` | 1, 7 | Skriv om in-/utmatningen i de två case-blocken. Temperaturfunktionerna är oförändrade. |
| Joel | `joel/uppdrag6` | `geometri.cpp` | 2, 8 | Skriv om in-/utmatningen. Ändra `storst_rektangel` till referenser i header, implementation och anrop. |
| Andreas | `andreas/uppdrag6` | `multiplikation.cpp` | 3, 9 | Skriv om in-/utmatningen i case-blocken och utskriften i `skriv_multiplikationstabell` till `std::cout`. |
| Sheriff | `sheriff/uppdrag6` | `fizzbuzz.cpp` | 5, 11 | Skriv om in-/utmatningen och `skriv_fizzbuzz` till `std::cout`. Behåll `fizzbuzz_sammanfattning` med `sprintf`. |

För alla: använd `std::cout` och `std::cin` med utskrivet `std::`; undvik `using namespace std;`. De två funktionerna med referenser ska ha överensstämmande deklaration, definition och anrop. Skriv inte om andras funktioner.

### Individuellt arbetsflöde

1. Vänta tills Del 1 är färdig, uppdatera `main`, skapa egen branch.
2. Gör ändringarna enligt fördelningen och PDF:n.
3. Bygg, testa egna menyval och att övriga fortfarande fungerar.
4. Committa endast relevanta filer under eget namn och pusha branchen.
5. Meddela gruppen att delen är redo för merge. Ingen annan tar över din commit eller merge.

```sh
git switch main
git pull
git switch -c <dittnamn>/uppdrag6
```

## 4. Mergeordning

Förslag: **Amin > Shady > Joel > Andreas > Sheriff**. Vi kan byta ordning om gruppen kommer överens, men endast **en person åt gången** mergar. För varje efterföljande medlem: uppdatera `main`, merga nya `main` i den egna branchen, lös eventuella konflikter och testa. Merga sedan den egna branchen till `main`, bygg igen, testa igen, pusha och meddela nästa person. Behåll historiken och individuella commits.

## 5. Slutkontroll enligt Sebastian (s. 14)

- [ ] Samtliga 19 källfiler heter `.cpp`; `verktyg.h` är kvar.
- [ ] Makefile bygger med `g++`, `-std=c++20`, `-Wall -Wextra -Wpedantic`.
- [ ] `make clean && make` fungerar utan kompilatorvarningar eller fel.
- [ ] Alla 24 menyval fungerar; 0 avslutar programmet korrekt.
- [ ] Menyval 1-12 använder `std::cout/std::cin` och visar två decimaler där det behövs.
- [ ] All användarinmatning i `main.cpp` sker via `std::cin`.
- [ ] `storst_rektangel` och `byt_plats` tar referenser i både `verktyg.h` och respektive modul; rätt anrop.
- [ ] Menyval 13-24, mätlogg och sensorregister fungerar fortfarande som tidigare; spara/läs fil kontrolleras.
- [ ] Prova menyval 1, 13 och 19 efter varandra; utskrifterna kommer i rätt ordning och värdena stämmer.
- [ ] `git log --oneline --graph --all` visar varje medlems individuella arbete från Del 2.
- [ ] Alla har förstått och diskuterat reflektionsfrågorna.

### Reflektionsfrågor (diskuteras gemensamt, inga färdiga svar här)

1. Vad skiljer anropet till `byt_plats` med pekare från anropet med referenser, och vad skiljer sig inuti funktionen?
2. När är referenser enklare eller svårare att läsa än pekare?
3. Vad talar för en stor omställning på en gång jämfört med en stegvis övergång?
4. Varför är det större risk med att blanda `scanf` och `std::cin` för inläsning än `printf` och `std::cout` för utskrift?

## 6. Status i gruppen

| Moment | Status |
| --- | --- |
| Uppdrag 5: återstående temperaturkonflikt och sluttest | Väntar på gemensamt avslut |
| Del 1: Amin och Shady samordnar hela gruppen | Inte påbörjad |
| Del 2: individuella branches | Inte påbörjade |
| Sluttest och reflektion | Inte påbörjade |

Vi använder Discord för att bekräfta ansvar, meddela blockeringar och tala om när nästa person kan merga. Inga påståenden om färdiga tester förrän de faktiskt har körts. Uppdrag 7 påbörjas först när uppdrag 6 är klart i `main`.
