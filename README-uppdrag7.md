# Uppdrag 7 – Gruppens första klass: Sensor

**Grupp A | Programmering i C och C++ med Git | Förslag till arbetsplan**  
Utgångspunkt: fungerande `main` från uppdrag 6 (`47f4a4f`). Uppdraget följer Sebastians instruktioner för lektion 11. Arbetsfördelningen är ett förslag tills gruppen har godkänt den.

## 1. Arbetsordning

| Del | Vem | Vad |
|---|---|---|
| Del 1 | Hela gruppen | Gemensam grund: Sensor-typen, konstruktorer, destruktor, meny och Makefile. |
| Del 2 | Varje medlem | Egna medlemsfunktioner på egen branch. |
| Slutkontroll | Hela gruppen | Bygg, testa alla menyval, gå igenom reflektionsfrågorna. |

Del 1 ska vara klar, gemensamt genomgången och pushad till `main` innan Del 2 börjar. Eftersom vi är fem personer och det finns sex medlemsfunktioner tar Amin de två korta funktionerna som hör ihop (uppdatering och nollställning). Övriga får en funktion var. Alla deltar i Del 1. Ingen har en ledarroll.

## 2. Del 1 – gemensam grund (avsnitt 4 i instruktionen)

1. Alla uppdaterar från `main` med `git switch main` och `git pull`.
2. Skapa `sensorobjekt_klass.h` enligt avsnitt 4.2:
   - `struct Sensor` med `char namn[50]`, `double senasteVarde` och `int antalMatningar`.
   - Deklarera två konstruktorer, en destruktor och alla sex medlemsfunktioner enligt uppgiften. Behåll de angivna `const`- och referensparametrarna.
3. Skapa `sensorobjekt_klass.cpp` enligt avsnitt 4.3:
   - Standardkonstruktor: namn Namnlos, värde 0, antal 0.
   - Konstruktor med namn och startvärde: kopiera namnet säkert, startvärde och antal 1.
   - Båda skriver skapandemeddelande; destruktorn skriver avslutningsmeddelande.
4. Förbered `main.cpp` enligt avsnitt 4.4:
   - Inkludera den nya headerfilen.
   - Skapa tre Sensor-objekt: Temp-ute (18.5), Temp-inne (21.0), Luftfuktighet (45.0).
   - Lägg till menyval 25–30 och respektive case-block före case 0.
   - Som enkel säkerhetskontroll, se till att index alltid är 0–2 innan en sensor används och att felaktig inmatning hanteras. Behåll befintlig inmatningshantering och två decimaler.
   - Ändra inte gamla sensorregistret (Sensormatning, menyval 19–24) eller funktionerna i menyval 1–24.
5. Lägg till exakt dessa sju källfiler i Makefile:
   - `sensorobjekt_klass.cpp`
   - `sensorobjekt_uppdatera.cpp`
   - `sensorobjekt_nollstall.cpp`
   - `sensorobjekt_grans.cpp`
   - `sensorobjekt_bytnamn.cpp`
   - `sensorobjekt_skriv.cpp`
   - `sensorobjekt_jamfor.cpp`
   Behåll g++, C++20 och befintliga varningsflaggor.
6. Alla går igenom den gemensamma ändringen och godkänner den. En person gör den gemensamma committen och pushar till `main`; alla andra uppdaterar därefter med `git pull`.

**Viktigt:** Precis som Sebastian skriver i avsnitt 4.6 går det inte att bygga hela programmet förrän samtliga sex medlemsfunktioner finns. Det är förväntat efter Del 1. Lägg inte till tomma ersättningsfunktioner i andras filer.

### Gemensam granskning av Del 1

Alla granskar samma gemensamma version; detta är kontrollansvar, inte fem separata implementationer.

| Person | Särskild kontroll i Del 1 |
|---|---|
| Amin | Kontrollera `sensorobjekt_klass.h`: attribut, två konstruktorer, destruktor, samtliga sex signaturer. |
| Joel | Kontrollera konstruktorerna och destruktorn i `sensorobjekt_klass.cpp`, inklusive säker kopiering av namn. |
| Andreas | Kontrollera de tre objekten och menyval 25–30 i `main.cpp`, samt hantering av index och inmatning. |
| Sheriff | Kontrollera Makefile, sju nya källfiler, kompilatorflaggor och att befintliga källfiler ingår. |
| Shadi | Kontrollera att menyval 1–24, gammalt sensorregister och filhantering inte ändras; granska hela den gemensamma versionen. |

När alla har sett samma version och godkänt den, gör en person den gemensamma committen enligt avsnitt 4.6. Ingen behöver skapa en individuell branch för Del 1. Innan commit: kör `git status` och kontrollera att bara uppdragets avsedda filer följer med.

```bash
git add sensorobjekt_klass.h sensorobjekt_klass.cpp main.cpp Makefile
git commit -m "Forbered Sensor-typen med konstruktorer och destruktor"
git push
```

Alla uppdaterar därefter från main. Om någon inte hunnit granska ännu väntar vi med att godkänna den gemensamma grunden. Det spelar ingen roll om vi befinner oss på olika platser när vi granskar.

**Del 1 är klar först när den gemensamma versionen finns på main.**

## 3. Del 2 – individuell arbetsfördelning (avsnitt 5)

Alla får börja implementera sin egen funktion när den gemensamma grunden ligger på main. Merge sker däremot en person i taget i följande ordning.

| Mergeordning | Person | Fil | Medlemsfunktion | Menyval |
|---:|---|---|---|---:|
| 1 | Amin | `sensorobjekt_uppdatera.cpp` | `uppdateraVarde(double nyttVarde)` | 26 |
| 1 | Amin | `sensorobjekt_nollstall.cpp` | `nollstallRakning()` | 27 |
| 2 | Joel | `sensorobjekt_grans.cpp` | `arInomGrans(double min, double max) const` | 28 |
| 3 | Andreas | `sensorobjekt_bytnamn.cpp` | `bytNamn(const char *nyttNamn)` | 29 |
| 4 | Sheriff | `sensorobjekt_jamfor.cpp` | `harHogreVarde(const Sensor &annan) const` | 30 |
| 5 | Shadi | `sensorobjekt_skriv.cpp` | `skrivUt() const` | 25 |

### 1. Amin – uppdatera och nollställa
- Branch: `amin/uppdrag7`.
- `uppdateraVarde`: ersätt senasteVarde med nyttVarde och öka antalMatningar med ett.
- `nollstallRakning`: sätt antalMatningar till 0 utan att ändra senasteVarde eller namn.
- Test: uppdatera ett värde två gånger, kontrollera räknaren, nollställ och kontrollera att värdet finns kvar. Menyval 26 och 27.
- Merga först och lämna över till Joel.

### 2. Joel – gränskontroll
- Branch: `joel/uppdrag7`.
- `arInomGrans`: returnera true när senasteVarde ligger mellan gränserna inklusive ändpunkterna; annars false. Ändra inga attribut.
- Test: värde inom, utanför och exakt på båda gränserna. Menyval 28.
- Merga efter Amin och lämna över till Andreas.

### 3. Andreas – byta namn
- Branch: `andreas/uppdrag7`.
- `bytNamn`: kopiera nyttNamn till namn med `strncpy` och säkerställ nollterminering enligt avsnitt 5.2. Ändra inte värde eller räknare.
- Test: nytt namn, namn på 49 tecken, kontrollera att värde och antal är oförändrade. Menyval 29.
- Merga efter Joel och lämna över till Sheriff.

### 4. Sheriff – jämföra sensorer
- Branch: `sheriff/uppdrag7`.
- `harHogreVarde`: jämför senasteVarde med den andra sensorns senasteVarde via const-referens. Returnera true bara om första värdet är strikt större.
- Test: större, mindre och lika värde. Menyval 30.
- Merga efter Andreas och lämna över till Shadi.

### 5. Shadi – skriva ut sensorn
- Branch: `shady/uppdrag7`.
- `skrivUt`: skriv namn, aktuellt värde och antal mätningar med `std::cout`, i formatet i instruktionen (t.ex. Temp-ute: 18.50 (1 matning(ar) totalt)).
- Test: menyval 25 visar alla tre sensorer. Kontrollera även utskriften efter uppdatering, nollställning och namnbyte (26, 27, 29).
- Merga sist. När alla sex funktionerna finns kan hela programmet byggas, och hela gruppen gör slutkontrollen.

## 4. Git – samma arbetsgång för alla

När Del 1 ligger på main skapar varje medlem sin egen branch:

```bash
git switch main
git pull
git switch -c <dittnamn>/uppdrag7
```

Skapa bara dina egna filer från tabellen. Den gemensamma headerfilen och main är redan förberedda. Om en ändring där behövs, kom överens om den i gruppen innan den görs.

`make` kan misslyckas tills alla sex funktionerna finns. En enskild källfil kan kontrolleras med till exempel `g++ -Wall -Wextra -Wpedantic -std=c++20 -c sensorobjekt_uppdatera.cpp`. Testa funktionen när beroendena finns. Committa egna filer, inte andras ändringar eller genererade objektfiler:

```bash
git add sensorobjekt_klass.h <dinfil>.cpp
git commit -m "Implementera medlemsfunktion for Sensor"
git push -u origin <dittnamn>/uppdrag7
```

Amin lägger till båda sina filer i samma commit eller i två tydliga commits.

**Mergeordning:** Amin → Joel → Andreas → Sheriff → Shadi.

Första personen:

```bash
git switch main
git pull
git merge amin/uppdrag7
git push
```

Nästa person och alla därefter:

```bash
git switch main
git pull
git switch <dittnamn>/uppdrag7
git merge main
# Kontrollera dina filer; bygg/testa när alla funktioner finns.
git switch main
git merge <dittnamn>/uppdrag7
# När alla funktioner finns: make clean && make, testa programmet.
git push
```

Om en konflikt uppstår, stanna och lös den innan du pushar. Meddela nästa person när din merge är klar. Alla uppdaterar main efter sista merge. Ta inte bort brancherna innan gruppen har kontrollerat historiken (branchstädning är frivillig).

## 5. Slutkontroll – hela gruppen

```bash
git switch main
git pull
make clean
make
./verktygslada
git log --oneline --graph --all
```

- [ ] Alla 26 C++-källfiler kompilerar utan fel eller varningar med `-Wall -Wextra -Wpedantic -std=c++20`.
- [ ] Tre skapandemeddelanden visas före första menyn.
- [ ] Menyval 25 visar tre sensorobjekt med rätt namn, startvärden och räknare.
- [ ] Menyval 26 uppdaterar värde och räknare.
- [ ] Menyval 27 nollställer endast räknaren.
- [ ] Menyval 28 kontrollerar gränser inklusive ändpunkter.
- [ ] Menyval 29 byter namn och behåller värde/räknare.
- [ ] Menyval 30 jämför två sensorer, även lika värden.
- [ ] Index 0–2 fungerar; ogiltiga index används aldrig för arrayåtkomst.
- [ ] Alla gamla menyval 1–24 fungerar fortfarande, särskilt 19–24 och spara/läs fil.
- [ ] Menyval 0 avslutar, och tre destruktormeddelanden visas.
- [ ] Båda konstruktorerna och alla sex medlemsfunktioner finns i rätt filer.
- [ ] Alla fem personliga brancher och deras commits finns i Git-historiken och är integrerade i main.

### Gemensamt testprotokoll

Starta programmet från början före följande sammanhängande test. Sensorerna har index 0, 1 och 2.

| Test | Inmatning / menyval | Förväntat resultat |
|---|---|---|
| Start | Starta programmet | Tre skapandemeddelanden före menyn. |
| Visa | 25 | Temp-ute 18.50, Temp-inne 21.00, Luftfuktighet 45.00; alla har 1 mätning. |
| Uppdatera | 26, index 0, värde 20 | Temp-ute 20.00, 2 mätningar. |
| Uppdatera igen | 26, index 0, värde 19 | Temp-ute 19.00, 3 mätningar. |
| Nollställ | 27, index 0 | Temp-ute 19.00, 0 mätningar. |
| Gränskontroll | 28, index 0, gränser 19 och 19 | Ja (inklusive gränser). |
| Gränskontroll | 28, index 0, gränser 20 och 25 | Nej. |
| Byt namn | 29, index 0, nytt namn Utomhus | Utomhus, 19.00, 0 mätningar. |
| Jämför | 30, index 1 och 0 | Sensor 1 har högre värde än sensor 0. |
| Jämför | 30, index 0 och 1 | Sensor 0 har inte högre värde än sensor 1. |
| Jämför lika | 30, index 0 och 0 | Inte högre. |
| Kontrollera slutläget | 25 | Utomhus 19.00, 0 mätningar; övriga oförändrade. |
| Regression | 1–24, särskilt 19–24 | Samma beteende som uppdrag 6; kontrollera filens sparning och inläsning. |
| Avsluta | 0 | Tre destruktormeddelanden i omvänd skapandeordning. |

Gör även en separat enkel kontroll av standardkonstruktorn (namn Namnlos, senasteVarde 0, antalMatningar 0). Kontrollera felaktig inmatning och index −1 samt 3 utan att komma åt arrayen utanför dess gränser. Valgrind är en frivillig extra kontroll om det finns installerat; rapportera resultatet endast om det faktiskt körts.

### Överlämning mellan medlemmar

När din del är mergad berättar du vilken commit som innehåller den, vilka filer du har ändrat och vad du har kunnat testa. Säg uttryckligen om hela bygget ännu inte är möjligt. Nästa person börjar sin merge först när den föregående ligger på main. Alla kan däremot förbereda sin egen branch samtidigt efter Del 1. Den sista personen bygger och testar tillsammans med hela gruppen. Ingen gör någon force-push eller skriver över andras kod.

| Kontrollpunkt | Status |
|---|---|
| Gemensam Del 1 granskad av alla och pushad | ☐ |
| Amin mergad | ☐ |
| Joel mergad | ☐ |
| Andreas mergad | ☐ |
| Sheriff mergad | ☐ |
| Shadi mergad | ☐ |
| Gemensam slutkontroll och reflektion | ☐ |

### Reflektion – tillsammans före inlämning (sida 11)

1. I vilken ordning körs destruktorerna när programmet avslutas, och hur skiljer det sig från skapandeordningen? Testa i programmet.
2. Vad kan hända om någon sätter antalMatningar till ett negativt tal direkt utifrån när structens attribut är publika?
3. Vilka fördelar har Sensor (data och medlemsfunktioner tillsammans) jämfört med Sensormatning och separata funktioner från uppdrag 4?

När varje punkt är kontrollerad och reflektionen genomförd är uppdrag 7 redo för inlämning.

Underlag: [Sebastians instruktion – grupprojekt-uppdrag7.pdf](https://drive.google.com/file/d/1j74qlv0EFarU7WzkXk5Ur_pmrFePrTRY/view), särskilt avsnitt 4–8.
