# Uppdrag 8 - Sensor kapslas in

Grupp A | Programmering i C och C++ med Git | Arbetsförslag

Vi utgår från senaste fungerande `main` efter uppdrag 7 (`4b202f3`). Planen följer Sebastians uppdragsbeskrivning för lektion 12, avsnitt 4-8. Vi stämmer av fördelningen tillsammans innan vi börjar.

## 1. Arbetsordning

| Del | Ansvar | Vad vi gör |
|---|---|---|
| Del 1 | Amin och Shadi förbereder, hela gruppen granskar | Inkapsla Sensor, uppdatera menyn och Makefile. En gemensam commit till main. |
| Del 2 | Alla fem | Implementera sex medlemsfunktioner på egna brancher och merga en i taget. |
| Slutkontroll | Hela gruppen | Bygga, testa, kontrollera Git-historiken och gå igenom reflektionsfrågorna. |

Del 1 är enligt uppgiften gemensam för hela gruppen. Amin och Shadi tar fram underlaget, men Joel, Andreas och Sheriff ska också gå igenom och godkänna samma version innan en person committar. Ingen påbörjar Del 2 innan den gemensamma grunden ligger på main.

## 2. Del 1 - gemensam grund (avsnitt 4)

Alla uppdaterar först:

```bash
git switch main
git pull
```

### Amin: klassens gränssnitt och Makefile

- Ändra `sensorobjekt_klass.h` från struct till class med `private:` för `char namn[50]`, `double senasteVarde` och `int antalMatningar`.
- Flytta alla befintliga konstruktorer, destruktorn och medlemsfunktioner till `public:`. Behåll deras signaturer utom `bytNamn`, som nu ska returnera bool.
- Deklarera de fem nya funktionerna exakt enligt avsnitt 4.2:

```cpp
const char *hamtaNamn() const;
double hamtaSenasteVarde() const;
int hamtaAntalMatningar() const;
bool sattAntalMatningar(int nyttAntal);
bool arGiltig() const;
```

- Ändra deklarationen till `bool bytNamn(const char *nyttNamn);`.
- Lägg till exakt fem nya källfiler i `KALLOR` i Makefile:
  - `sensorobjekt_hamtanamn.cpp`
  - `sensorobjekt_hamtavarde.cpp`
  - `sensorobjekt_hamtaantal.cpp`
  - `sensorobjekt_sattantal.cpp`
  - `sensorobjekt_giltig.cpp`
- `sensorobjekt_bytnamn.cpp` finns redan. Lägg inte till den två gånger. Behåll g++, C++20, befintliga varningsflaggor och beroenden.

### Shadi: main.cpp

- Uppdatera case 29 så att programmet kontrollerar bool-resultatet från `bytNamn`: skriv ut sensorn vid lyckat namnbyte, annars ett felmeddelande.
- Lägg menyval 31, 32 och 33 i `skriv_meny()` efter 30, och respektive case före 0.
  - 31: välj sensor och visa namn, senaste värde och antal mätningar via de tre getters.
  - 32: välj sensor, läs nytt antal, anropa `sattAntalMatningar`, skriv meddelande om resultatet och visa sensorn. Ett negativt antal ska nå settern och avvisas där.
  - 33: välj sensor, anropa `arGiltig` och visa om sensorn är giltig.
- Återanvänd `las_sensorindex(index)` från uppdrag 7 i samtliga tre nya case. Behåll den i case 29. Index måste vara 0-2 före arrayåtkomst.
- Kontrollera att inläsning av nytt antal lyckas. Vid felaktig indata, använd befintlig hantering med `cin.clear()` och `cin.ignore(...)` så att programmet återgår till menyn.
- Behåll namnbegränsning, befintlig utskriftsformatering, skapandemeddelanden och gamla menyval. Ändra inte Sensormatning eller tidigare verktyg.

### Gemensam granskning

| Vem | Vad som ska kontrolleras |
|---|---|
| Amin | Private/public, alla signaturer, Makefile och att fem nya filer listas exakt en gång. |
| Shadi | Case 29 och 31-33, korrekt indexkontroll och inmatning. |
| Joel | Getters deklareras med const och gamla konstruktorer/destruktorn är oförändrade. |
| Andreas | Bool-signaturen för bytNamn och att case 29 hanterar både true och false. |
| Sheriff | Alla sex uppgifter finns förberedda; ingen gammal funktion eller gammalt menyval har tagits bort. |

Innan commit: kontrollera diff och `git status --short`. Utgå från samma gemensamma version. En person gör gemensam commit enligt avsnitt 4.6:

```bash
git add sensorobjekt_klass.h main.cpp Makefile
git commit -m "Kapsla in Sensor med private och lagg till getters och setter"
git push
```

Alla andra uppdaterar main med `git pull`.

**Obs:** Det är förväntat att hela programmet inte bygger efter Del 1. Fem nya funktioner saknar implementation och den gamla definitionen av bytNamn returnerar fortfarande void. Det åtgärdas i Del 2. Skapa inte tomma reservfunktioner, och ändra inte en annan persons fil för att få bygget att lyckas i förtid.

## 3. Del 2 - individuella uppgifter (avsnitt 5)

Vi är fem personer men uppdraget innehåller sex funktioner. Amin tar två av de små getters som hör ihop. Alla gör egen commit på egen branch. När Del 1 ligger på main kan alla arbeta parallellt, men merge sker i nedanstående ordning.

| Ordning | Person | Branch | Fil och funktion | Menyval |
|---:|---|---|---|---:|
| 1 | Amin | `amin/uppdrag8` | `sensorobjekt_hamtanamn.cpp` - hamtaNamn | 31 |
| 1 | Amin | `amin/uppdrag8` | `sensorobjekt_hamtavarde.cpp` - hamtaSenasteVarde | 31 |
| 2 | Shadi | `shady/uppdrag8` | `sensorobjekt_sattantal.cpp` - sattAntalMatningar | 32 |
| 3 | Joel | `joel/uppdrag8` | `sensorobjekt_hamtaantal.cpp` - hamtaAntalMatningar | 31 |
| 4 | Andreas | `andreas/uppdrag8` | `sensorobjekt_bytnamn.cpp` - bytNamn | 29 |
| 5 | Sheriff | `sheriff/uppdrag8` | `sensorobjekt_giltig.cpp` - arGiltig | 33 |

### 1. Amin - namn och värde

- Implementera `const char *Sensor::hamtaNamn() const` så att den returnerar namn.
- Implementera `double Sensor::hamtaSenasteVarde() const` så att den returnerar senasteVarde.
- Inkludera `sensorobjekt_klass.h` i båda filerna. Inget attribut får ändras.
- Testa standardnamn och startvärde, samt värde efter menyval 26 och namn efter 29 när beroendena finns. Kontrollera menyval 31 tillsammans med Joels getter.
- Merga först och meddela Shadi.

### 2. Shadi - validera antal mätningar

- Implementera `bool Sensor::sattAntalMatningar(int nyttAntal)` i `sensorobjekt_sattantal.cpp`.
- Negativt värde: returnera false utan att ändra räknaren. Annars: uppdatera räknaren och returnera true. Namn och senaste värde ska vara oförändrade.
- Testa 0, ett positivt antal och -1 efter ett giltigt antal. Kontrollera att det tidigare antalet finns kvar efter avvisning. Menyval 32.
- Merga efter Amin och meddela Joel.

### 3. Joel - antal mätningar

- Implementera `int Sensor::hamtaAntalMatningar() const`. Returnera antalMatningar utan att ändra objekttillstånd.
- Testa standardkonstruktorns 0, startvärdets 1, uppdatering via 26, nollställning via 27 och ändring via 32.
- När alla tre getters finns ska menyval 31 visa alla uppgifter korrekt.
- Merga efter Shadi och meddela Andreas.

### 4. Andreas - validera namnbyte

- Ersätt den gamla void-definitionen i `sensorobjekt_bytnamn.cpp` med `bool Sensor::bytNamn(const char *nyttNamn)` enligt avsnitt 5.2.
- Avvisa en tom sträng (första tecknet är '\0') med false innan namnet ändras. Kopiera ett giltigt namn begränsat till 49 tecken, nollterminera och returnera true. Inkludera headern och <cstring>.
- Testa giltigt namn, 49 tecken, ett längre namn vid direkt funktionsanrop och tom sträng. Efter misslyckat namnbyte ska originalnamn, värde och räknare vara oförändrade.
- Menyval 29 använder ordinmatning med `cin >>`; att bara trycka Enter skickar därför inte en tom sträng. Testa tom sträng direkt mot medlemsfunktionen, inte genom att ändra main permanent.
- Merga efter Joel och meddela Sheriff.

### 5. Sheriff - kontrollera giltighet

- Implementera `bool Sensor::arGiltig() const` i `sensorobjekt_giltig.cpp`.
- Returnera true endast om namnet inte är tomt och antalMatningar är minst 0. Ändra inga attribut. Negativa mätvärden i sig ska inte göra sensorn ogiltig.
- Testa standardobjekt, normalt objekt, 0 mätningar och objekt med tomt namn skapat via konstruktorn i ett separat test. Kontrollera även att avvisade setters inte förstör ett giltigt objekt.
- Merga sist. Kör därefter slutkontrollen tillsammans med resten av gruppen.

## 4. Git - arbetsgång för varje person

Skapa din branch först när den gemensamma ändringen är pushad:

```bash
git switch main
git pull
git switch -c <dittnamn>/uppdrag8
```

Ändra bara filerna i din egen uppgift. Om en gemensam fil behöver rättas, kom överens om det först. Testa din källfil separat om hela bygget inte går att köra, exempelvis:

```bash
g++ -Wall -Wextra -Wpedantic -std=c++20 -c sensorobjekt_hamtanamn.cpp
```

Försök `make` och `./verktygslada` enligt avsnitt 5.3 när beroendena finns. Hela bygget fungerar först när samtliga sex funktioner finns med. Rapportera ärligt vilka tester som kunnat köras.

```bash
git status --short
git add sensorobjekt_klass.h <dinfil>.cpp
git commit -m "Implementera medlemsfunktion for Sensor"
git push -u origin <dittnamn>/uppdrag8
```

Amin lägger till sina två .cpp-filer. Committa inte byggfiler, testprogram eller någon annans kod.

**Mergeordning:** Amin, Shadi, Joel, Andreas, Sheriff.

Första personen:

```bash
git switch main
git pull
git merge amin/uppdrag8
git push
```

Nästa person och alla därefter:

```bash
git switch main
git pull
git switch <dittnamn>/uppdrag8
git merge main
# Kontrollera ändringen och testa det som går att testa.
git switch main
git merge <dittnamn>/uppdrag8
git push
```

Vid konflikt: lös den tillsammans och kontrollera diff innan push. Om den inte går att lösa säkert, avbryt och be om hjälp. Ingen force-push. Meddela nästa person när ändringen ligger på main. Behåll brancherna tills gruppen har kontrollerat Git-historiken; städning är frivillig enligt avsnitt 5.5.

## 5. Gemensam slutkontroll (avsnitt 6-8)

När alla sex funktioner finns:

```bash
git switch main
git pull
make clean
make
./verktygslada
git status --short
git log --oneline --graph --all
```

På Windows används kursmiljöns motsvarande make-kommando och .exe om det behövs.

| Test | Vad vi testar | Förväntat |
|---|---|---|
| Start / 25 | Tre skapade sensorer | Namn, startvärden och antal som i uppdrag 7. |
| 31 | Index 0, 1, 2 | Temp-ute 18.50/1, Temp-inne 21.00/1, Luftfuktighet 45.00/1 vid start. |
| 26 + 31 | Index 0, nytt värde 20 | Värde 20, antal 2. |
| 27 + 31 | Index 0 | Antal 0, värde 20 kvar. |
| 32 + 31 | Index 0, nytt antal 5 | Antal 5, namn och värde kvar. |
| 32 + 31 | Index 0, nytt antal -1 | Felmeddelande; antal fortfarande 5. |
| 32 + 31 | Index 0, nytt antal 0 | Accepteras, antal 0. |
| 29 + 31 | Index 0, nytt namn Utomhus | Nytt namn, värde och räknare oförändrade. |
| Direkt funktionsanrop | bytNamn("") | false, originalnamnet kvar. |
| 33 | Alla tre sensorer | Giltiga även efter ändring och avvisat negativt antal. |
| Direkt funktionsanrop | arGiltig på objekt med tomt namn | false. |
| 28, 30 | Gränser samt större/mindre/lika | Samma beteende som uppdrag 7. |
| Felaktig inmatning | Index -1, 3 och bokstäver i 29/31/32/33; bokstäver som antal i 32 | Inget index utanför arrayen, ingen krasch, tillbaka till menyn. |
| Regression | Menyval 1-24, inklusive spara/läsa fil | Tidigare funktioner oförändrade. |
| 0 | Avsluta | Tre destruktormeddelanden i omvänd skapandeordning. |

Kontrollera även inkapslingen separat: försök kompilera en temporär testfil med `sensorer[0].antalMatningar = -5;` där sensorer är en Sensor-array. Det ska inte kompilera på grund av private. Lägg inte in den avsiktligt felaktiga raden i den inlämnade koden.

### Checklista före inlämning

- [ ] Del 1 granskad av hela gruppen och finns på main.
- [ ] Amin, Shadi, Joel, Andreas och Sheriff har egna brancher och mergehistorik.
- [ ] Fem nya .cpp-filer och den uppdaterade bytNamn-filen finns. Totalt 31 .cpp-filer.
- [ ] Rent bygge med g++ och `-Wall -Wextra -Wpedantic -std=c++20`, utan varningar.
- [ ] De tre attributen är privata och en direkt extern tilldelning av antalMatningar kan inte kompilera.
- [ ] Båda setters avvisar ogiltiga värden utan att ändra befintliga giltiga data.
- [ ] Menyval 25-33 fungerar, tidigare menyval 1-24 fungerar och 0 avslutar.
- [ ] Felaktiga index och inmatning hanteras.
- [ ] Git-status är ren efter bygget; allas bidrag syns.
- [ ] Alla tre reflektionsfrågor har diskuterats.
- [ ] Inlämning enligt projektkompendiet och Learnpoint.

### Reflektion tillsammans (sida 9-10)

1. Jämför den inkapslade Sensor-klassen med den publika Sensormatning-strukturen. Vad vinner vi, och vad kostar det i kod och design?
2. Vem ansvarar för att antalMatningar inte blir negativt? Visa hur private och settern gör det i vår kod.
3. Hur skulle en BankKonto-klass utformas på samma sätt? Diskutera privata attribut, publika funktioner och vilka ogiltiga uttag klassen behöver förhindra.

Underlag: grupprojekt-uppdrag8.pdf, lektion 12, Systementor Education, avsnitt 4-8. Den ursprungliga uppdragsbeskrivningen finns i kursmaterialet. Den här README:n fördelar arbetet men ersätter inte lärarens instruktioner.
