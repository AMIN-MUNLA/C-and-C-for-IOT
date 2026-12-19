# Uppdrag 4: Sensorregistret

Det här är grupp A:s gemensamma arbetsinstruktion för uppdrag 4. Här finns uppdelningen, vad var och en ska bygga, turordningen för merge och sluttestet. Vi fortsätter i samma repo och behåller menyval 1–18. Val 19–24 arbetar med ett eget sensorregister, skilt från mätloggen i uppdrag 3.

[Sebastians uppgiftsblad](https://drive.google.com/file/d/1w4Sw3MowTO2y9rhZQcfmsY-RZPnsdnSH/view) är facit för filnamn, signaturer och menyval. Vem som gör vad och ordningen nedan är vår plan.

## Innan du börjar

Den gemensamma grunden ligger på `main`: typen `Sensormatning` med `char namn[50]` och `double varde`, ett sensorregister som börjar på `NULL` med antalet 0 samt frigöring vid avslut. Ändra inte grunden i varje gren.

| Person | Menyval | Fil | Grenförslag |
|---|---|---|---|
| Sheriff | 19: lägg till | `sensor_lagg_till.c` | `sheriff/uppdrag4` |
| Andreas | 20: visa, 21: medelvärde | `sensor_skriv.c`, `sensor_medelvarde.c` | `andreas/uppdrag4` |
| Joel | 22: sök | `sensor_hitta.c` | `joel/uppdrag4` |
| Shady | 23: spara | `sensor_spara.c` | `shady/uppdrag4-val23` (finns redan) |
| Amin | 24: läs in | `sensor_lasa.c` | `amin/uppdrag4` |

```bash
git switch main
git pull --ff-only
git switch -c dittnamn/uppdrag4
```

Byt ut `dittnamn` mot ditt namn. Har du redan en gren för fyran fortsätter du på den. Alla kan koda samtidigt. Lägg till din `.c`-fil, deklarationen före `#endif` i `verktyg.h` och ditt menyval och `case` före val 0 i `main.c`. Lägg din rad på rätt plats i nummerordningen när andra val kommit in. Lägg inte till de andras val eller testdata i din commit.

Alla sensorfiler inkluderar `verktyg.h`. Inmatning i menyn ska kontrolleras innan inlästa variabler används. Behåll den gemensamma städningen vid avslut så att varken mätloggen eller sensorregistret lämnas kvar i minnet.

## Sheriff: val 19, lägg till en mätning

Fil: `sensor_lagg_till.c`.

```c
Sensormatning *lagg_till_sensormatning(Sensormatning *reg, int *antal,
                                      const char *namn, double varde);
```

- Läs in namn utan mellanslag med en gräns på 49 tecken och läs värdet som `double`. I `case 19` sparar du pekaren som funktionen returnerar tillbaka i `sensorregister`.
- Använd `malloc` för den första posten och `realloc` för nästa. Spara resultatet i en tillfällig pekare. Om allokeringen misslyckas ska det gamla registret och antalet vara kvar.
- Kopiera namnet med `strncpy`, sätt sista tecknet i namnfältet till `'\0'`, lägg in värdet och öka antalet först när posten är sparad.
- Testa att lägga in `Temp-ute 18.5` i ett tomt register och sedan `Temp-inne 21.0`. Antalet ska bli 1 och sedan 2 utan att den första posten försvinner. Kolla också att ett namn på 49 tecken avslutas korrekt.

## Andreas: val 20 och 21, visa och räkna medelvärde

Filer: `sensor_skriv.c` och `sensor_medelvarde.c`. Båda valen kan ligga på samma gren.

```c
void skriv_sensorregister(Sensormatning *reg, int antal);
double medelvarde_sensorregister(Sensormatning *reg, int antal);
```

- **20:** Skriv ut posterna i registerordning, en per rad i formatet `namn: varde`. Skriv värdet med två decimaler. För tomt register ska programmet skriva att sensorregistret är tomt.
- **21:** Summera alla `varde` och dela med antalet. Returnera `0` om registret är tomt, så att du inte delar med noll. Skriv ut medelvärdet med två decimaler från `case 21`.
- Testa ett tomt register och sedan `Temp-ute 18.5` och `Temp-inne 21.0`. Val 20 ska visa båda i samma ordning, och val 21 ska ge `19.75`.

## Joel: val 22, sök på namn

Fil: `sensor_hitta.c`.

```c
int hitta_sensor(Sensormatning *reg, int antal, const char *namn);
```

- Jämför hela namnet med `strcmp`. Returnera index för matchen, räknat från 0, eller `-1` om det saknas.
- I `case 22`: fråga efter namnet och visa index och värde om sensorn finns. Om funktionen ger `-1` ska du visa ett meddelande och inte läsa ur arrayen.
- Testa första och andra posten, ett namn som inte finns och ett tomt register. `Temp` ska inte matcha `Temp-ute`.

## Shady: val 23, spara registret

Fil: `sensor_spara.c`.

```c
void spara_sensorregister(const char *filnamn, Sensormatning *reg, int antal);
```

- I `case 23`: fråga användaren efter filnamnet, läs det med `%99s` i en buffert med 100 tecken, och skicka det som första argument. Lås inte filnamnet till `sensorregister.txt`. Uppgiftsbladets deklaration har returtypen `void`; matcha den både i `verktyg.h` och i `.c`-filen.
- Öppna med `fopen(filnamn, "w")`. Om filen inte går att öppna, skriv ut ett felmeddelande och returnera. Skriv med `fprintf` och stäng filen med `fclose`.
- Filen ska innehålla ett namn utan mellanslag och ett tal per rad, separerade med mellanslag. Inga kolon eller rubriker. Exempel: `Temp-ute 18.50`. Skilj på formatet i filen och utskriften på skärmen i val 20.
- Testa två poster, tomt register och en sökväg i en katalog som inte finns. Öppna en sparad fil i en texteditor och kolla ordningen och innehållet.

Fortsätt i [PR #11](https://github.com/AMIN-MUNLA/C-and-C-for-IOT/pull/11). Behåll textformatet därifrån, men kontrollera de två ändringarna ovan innan merge: menyvalet frågar efter filnamnet och funktionen har uppgiftsbladets `void`-signatur. Skriv inte ut att filen sparades om öppningen eller skrivningen misslyckades.

## Amin: val 24, läs in registret

Fil: `sensor_lasa.c`.

```c
Sensormatning *lasa_sensorregister(const char *filnamn, int *antal_ut);
```

- Öppna filen med `fopen(filnamn, "r")`. Om öppningen misslyckas, skriv ett felmeddelande, sätt `*antal_ut` till 0 och returnera `NULL`.
- Läs namn och värde med `fscanf(fil, "%49s %lf", namn, &varde)`. Så länge två fält läses, använd funktionen från val 19 för att lägga in posten. Stäng filen, sätt antalet och returnera det nya registret.
- I `case 24`: fråga efter filnamnet med samma längdgräns som val 23. Frigör det gamla registret innan du ersätter det med resultatet från inläsningen, enligt uppgiftsbladet.
- Testa två poster, tom fil, saknad fil och att läsa in två gånger i samma körning. Återanvänd funktionen från val 19 i stället för att lägga en egen kopia av den i produktionskoden. Det slutliga testet använder den riktiga funktionen från 19 och en fil skapad med 23.

## När du är klar med din del

1. Bygg och testa på din gren. Kolla med `git diff` att bara din del har ändrats. Lägg till dina filer, gör en commit och pusha din egen gren med `git push -u origin HEAD` första gången. Därefter räcker `git push`. Om du öppnar en PR, använd den för testresultat och kodgranskning. Du kan pusha och öppna en PR innan det är din tur att merga.
2. Vi mergar **en gren i taget**: **Sheriff (19) → Andreas (20 och 21) → Joel (22) → Shady (23) → Amin (24)**. Val 19 måste ligga på `main` före 24 eftersom 24 anropar funktionen från 19. Kolla på GitHub att föregående dels ändringar verkligen finns på `main`; en push till en egen gren räknas inte som merge.
3. När det är din tur, hämta senaste `main` och merga in den i **din gren**. Bygg och testa igen, pusha vid behov och merga sedan till `main`. Merga inte om bygget eller testet misslyckas.
4. Om en lokal merge ger konflikt, avbryt med `git merge --abort` och be Sebastian om hjälp, enligt uppgiftsbladet. Om GitHub visar en konflikt, merga inte där.

Exempel när det är din tur. Byt ut `dittnamn/uppdrag4` mot din faktiska gren:

```bash
git fetch origin
git switch dittnamn/uppdrag4
git merge origin/main
# Bygg och testa här innan du fortsätter.
git push
```

Merga därefter din PR på GitHub, eller följ uppgiftsbladets lokala Git-steg om ni mergar i terminalen. Välj ett sätt, inte båda. Kolla till sist att ändringen ligger på `main` innan nästa person går vidare.

## Sluttest på main

När alla delar är mergade bygger vi från senaste `main` utan varningar:

```bash
gcc -Wall -Wextra -Wpedantic -std=c17 main.c temperatur.c geometri.c \
  multiplikation.c primtal.c fizzbuzz.c kalkylator.c \
  matlogg_lagg_till.c matlogg_ta_bort.c matlogg_skriv.c \
  matlogg_statistik.c matlogg_kopiera.c matlogg_frigor.c \
  sensor_lagg_till.c sensor_skriv.c sensor_medelvarde.c \
  sensor_hitta.c sensor_spara.c sensor_lasa.c -o verktygslada
./verktygslada
```

1. Prova val **1–24**, så att inget från de tidigare uppdragen har försvunnit.
2. Lägg till `Temp-ute 18.5` och `Temp-inne 21.0` med 19. Visa dem med 20, kolla medelvärdet `19.75` med 21 och sök med 22.
3. Spara med 23 till en testfil utanför repot, med ett filnamn utan mellanslag. Kontrollera de två raderna i en texteditor. Avsluta med 0, starta om och läs tillbaka samma fil med 24. Visa med 20 och jämför namn, ordning och värden med det du sparade.
4. Prova att läsa en fil som inte finns. Programmet ska inte krascha. Kontrollera även att 0 avslutar både med ett tomt register och med poster kvar.
5. Kör `git status --short` efter bygget; det ska inte visa några ändringar. Håll testfiler utanför repot. Kör också `git log --oneline --graph --all` och kontrollera att allas arbete finns med.

Innan inlämning pratar vi kort om uppgiftsbladets tre frågor: vad som finns kvar efter omstart jämfört med uppdrag 3, vad som händer om sparning och inläsning använder olika format, och vad man vinner eller förlorar med binärt format i stället för text.
