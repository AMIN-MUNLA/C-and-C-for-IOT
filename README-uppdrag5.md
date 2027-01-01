# Uppdrag 5: Makefile och mergekonflikter

Det här är ett förslag på hur vi i grupp A kan lägga upp arbetet med uppdrag 5. Vi fortsätter i samma repo och behåller alla 24 menyval från uppdrag 1–4.

Vi har två delar att göra. Först ska vi få hela verktygslådan att byggas med `make`. Sedan ska vi öva på att skapa och lösa en riktig mergekonflikt i Git. Vi behöver inte lägga till några nya menyval i det här uppdraget.

Sebastians uppgiftsblad **Grupprojekt – Uppdrag 5: Makefile och en riktig sammanslagningskonflikt** är vårt facit. Fördelningen nedan är vårt förslag, inte ett krav från läraren.

## Innan vi börjar

Vi kan planera arbetet redan nu, men uppdrag 4 måste vara färdigmergat innan vi börjar med uppdrag 5. Alla 24 menyval ska fungera tillsammans på `main`.

När det är klart uppdaterar var och en sin arbetskopia. Kolla först att du inte har egna osparade ändringar.

```bash
git status -sb
git fetch --prune origin
git switch main
git pull --ff-only
ls *.c
```

Vi ska ha följande 19 C-filer:

- `main.c`, `temperatur.c`, `geometri.c`, `multiplikation.c`, `primtal.c`, `fizzbuzz.c`, `kalkylator.c`
- `matlogg_lagg_till.c`, `matlogg_ta_bort.c`, `matlogg_skriv.c`, `matlogg_statistik.c`, `matlogg_kopiera.c`, `matlogg_frigor.c`
- `sensor_lagg_till.c`, `sensor_skriv.c`, `sensor_medelvarde.c`, `sensor_hitta.c`, `sensor_spara.c`, `sensor_lasa.c`

Om någon fil saknas behöver vi lösa det i uppdrag 4 först. Sedan bygger vi och kontrollerar att alla menyval fungerar.

## Arbetsfördelning

Vi är fem personer. Jag föreslår ett par och en trio för konfliktövningen. Uppgiftsbladets exempel för fem personer stämmer inte riktigt med antalet personer, så vi behöver bekräfta att den här indelningen fungerar innan vi kör igång.

| Person | Ansvar | Fil eller funktion | Gren |
| --- | --- | --- | --- |
| Sheriff | Del 1: Makefile och `.gitignore`. Hjälper också till att lösa konflikten i grupp 2. | `Makefile`, `.gitignore`, `geometri.c` | `main` för Makefile enligt uppgiftsbladet |
| Shady | Grupp 1, person A: använd en lokal variabel för resultatet. | `temperatur.c`, `celsius_till_fahrenheit()` | `shady/uppdrag5-konflikt-temp` |
| Amin | Grupp 1, person B: skriv beräkningen på ett annat sätt och lägg till en kort kommentar. Lös konflikten tillsammans med Shady. | `temperatur.c`, `celsius_till_fahrenheit()` | `amin/uppdrag5-konflikt-temp` |
| Andreas | Grupp 2, person A: använd en lokal variabel för arean. | `geometri.c`, `rektangelarea()` | `andreas/uppdrag5-konflikt-area` |
| Joel | Grupp 2, person B: skriv samma beräkning på ett annat sätt och lägg till en kort kommentar. Lös konflikten tillsammans med Andreas och Sheriff. | `geometri.c`, `rektangelarea()` | `joel/uppdrag5-konflikt-area` |

Alla ska förstå hur Makefilen fungerar och vara med på sluttestet. Sheriff får en egen commit för byggverktyget, och de fyra andra får egna commits i konfliktövningen. Sheriff deltar aktivt i grupp 2 när konflikten ska förstås, lösas och testas.

## Del 1: Makefile

Sheriff ansvarar för att skapa en Makefile för hela programmet medan vi andra följer med och kollar hur den fungerar. Det är en gemensam fil, så vi behöver inte skriva varsin Makefile.

Filen ska heta exakt `Makefile`, utan filändelse. Följ strukturen från uppgiftsbladet:

```makefile
CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c17

KALLOR = main.c temperatur.c geometri.c multiplikation.c primtal.c \
         fizzbuzz.c kalkylator.c matlogg_lagg_till.c matlogg_ta_bort.c \
         matlogg_skriv.c matlogg_statistik.c matlogg_kopiera.c \
         matlogg_frigor.c sensor_lagg_till.c sensor_skriv.c \
         sensor_medelvarde.c sensor_hitta.c sensor_spara.c sensor_lasa.c

OBJEKT = $(KALLOR:.c=.o)

verktygslada: $(OBJEKT)
	$(CC) $(CFLAGS) $(OBJEKT) -o verktygslada

%.o: %.c verktyg.h
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -f $(OBJEKT) verktygslada verktygslada.exe
```

- `CC` väljer kompilatorn.
- `CFLAGS` innehåller våra varningsflaggor och C17.
- `KALLOR` är listan över alla C-filer.
- `OBJEKT` byter ut `.c` mot `.o` i listan.
- Mönsterregeln bygger om en objektfil när dess C-fil eller `verktyg.h` har ändrats.
- När objektfilerna är klara länkas de till programmet `verktygslada`.
- `make clean` tar bort byggda filer, inte källkoden. `.PHONY` gör att clean körs även om det finns en fil med det namnet.

Kom ihåg att raderna med kommandon under målen måste börja med ett riktigt tabbtecken, annars får vi ofta felet `missing separator`.

### .gitignore

Kontrollera att vi fortfarande har följande regler:

```gitignore
*.o
verktygslada
verktygslada.exe
```

De finns redan i den version av `main` som vi har kollat. Behåll även de andra reglerna. Om inget behöver ändras i `.gitignore` ska vi inte göra en ändring bara för sakens skull.

### Bygg och testa tillsammans

```bash
make
./verktygslada
make clean
make
make
git status --short
```

Sista `make` ska inte behöva bygga om något om vi inte har ändrat någon fil. Testa också att `make clean` tar bort objektfilerna och programmet, och att vi kan bygga upp allt igen utan varningar.

När vi har kollat att det fungerar gör Sheriff en commit direkt på `main` enligt uppgiftsbladet, efter att gruppen är överens och uppdaterad `main` har kontrollerats. Förslag på commit-meddelande:

```text
Lägg till Makefile för hela verktygslådan
```

När ändringen finns på GitHub hämtar vi andra senaste `main` innan vi börjar med konfliktövningen.

## Del 2: Mergekonflikter

I tidigare uppdrag försökte vi undvika konflikter. Den här gången ska vi medvetet ändra samma kodrad på två olika sätt för att förstå hur Git reagerar och hur vi kan lösa konflikten själva.

Vi gör grupp 1 först och grupp 2 efteråt så att det blir lättare att följa vad som händer på `main`. Inom varje grupp utgår person A och B från exakt samma commit på `main`. Båda ska ha gjort sin commit innan någon av deras grenar mergas.

### Grupp 1: Shady och Amin

Vi använder `celsius_till_fahrenheit()` i `temperatur.c`.

Shady (person A) ändrar returberäkningen till en lokal variabel:

```c
double celsius_till_fahrenheit(double celsius) {
    double fahrenheit = celsius * 9.0 / 5.0 + 32.0;
    return fahrenheit;
}
```

Amin (person B) ändrar samma returrad till en separat variant och förklarar beräkningen:

```c
double celsius_till_fahrenheit(double celsius) {
    // Convert Celsius to Fahrenheit.
    return (celsius * 9.0 / 5.0) + 32.0;
}
```

Det här är två förslag för övningen enligt lärarens exempel. Behåll relevanta befintliga kommentarer och ändra inte andra funktioner i filen.

Shady mergar först. Amin mergar därefter och löser konflikten tillsammans med Shady. Vi kan kombinera den lokala variabeln med den förklarande kommentaren och välja en gemensam slutversion.

Testa menyval 1 med 0, 100 och -40 grader Celsius. Vi ska få 32, 212 och -40 Fahrenheit. Testa även menyval 7, eftersom den återanvänder temperaturfunktionen.

### Grupp 2: Andreas, Joel och Sheriff

Vi använder `rektangelarea()` i `geometri.c`.

Andreas (person A):

```c
double rektangelarea(double bredd, double hojd) {
    double area = bredd * hojd;
    return area;
}
```

Joel (person B):

```c
double rektangelarea(double bredd, double hojd) {
    // Multiply the width by the height to get the area.
    return (bredd * hojd);
}
```

Andreas mergar först. Joel mergar sedan sin gren och löser konflikten tillsammans med Andreas och Sheriff. Sheriff hjälper till att läsa konfliktmarkeringarna, kontrollera slutversionen och testa så att vi inte har ändrat funktionen av misstag.

Testa menyval 2 med bredd 4 och höjd 5. Resultatet ska vara 20. Testa också menyval 8 med flera rektanglar så att funktionen fortfarande går att återanvända.

### Så gör vi med Git i båda grupperna

1. A och B hämtar samma uppdaterade `main` och kollar att de har samma start-commit med `git rev-parse HEAD`.
2. Var och en skapar sin gren, gör sin ändring, bygger och testar.
3. Var och en committar sin egen fil och pushar sin gren innan någon av grenarna mergas.
4. A uppdaterar `main`, mergar A:s gren, testar och pushar den första sammanslagningen.
5. B hämtar senaste `main` och mergar B:s gren på `main`. Nu ska Git visa en konflikt.

Exempel på stegen för person B efter att A:s ändring finns på GitHub (byt gren efter grupp):

```bash
git switch main
git pull --ff-only
git merge amin/uppdrag5-konflikt-temp
git status
```

Öppna filen och leta efter `<<<<<<<`, `=======` och `>>>>>>>`. Diskutera vilken kod som ska vara kvar. Ta bort markeringarna och spara den gemensamma lösningen. Välj inte bara ena sidan utan att läsa och förstå båda.

När konflikten är löst:

```bash
git add temperatur.c
git diff --cached --check
git commit
make
./verktygslada
git status -sb
```

I grupp 2 använder vi `geometri.c` i stället. När bygget och testerna är godkända pushar B den lösta sammanslagningen enligt uppgiftsbladet och gruppens överenskommelse. Vi behåller merge-commit i historiken.

Om Git inte visar någon konflikt har vi förmodligen inte ändrat exakt samma rader. Stanna upp och gör ett nytt kontrollerat försök på separata grenar tillsammans. Vi använder inte reset --hard eller force push på delad historik.

## Sluttest när båda grupperna är klara

Alla hämtar senaste `main`.

- [ ] `make` bygger utan varningar.
- [ ] `make clean` tar bort alla förväntade byggfiler.
- [ ] `make clean && make` bygger från grunden utan varningar.
- [ ] Ett nytt `make` utan ändringar bygger inte om i onödan.
- [ ] `./verktygslada` fungerar.
- [ ] Samtliga menyval 1–24 fungerar fortfarande.
- [ ] Minst en riktig konflikt har uppstått och lösts för hand.
- [ ] Båda grupperna har gjort konfliktövningen.
- [ ] Alla fem har egna commits kopplade till uppdrag 5.
- [ ] `git log --oneline --graph --all` visar sammanslagningarna.
- [ ] `git status --short` är tom efter byggning.

## Innan vi lämnar in

Vi diskuterar de tre frågorna från uppgiftsbladet tillsammans:

1. Hur var det att lösa en konflikt på riktigt jämfört med att bara läsa om hur man gör?
2. Hur hade vi kunnat undvika konflikten genom att prata med varandra och planera arbetet?
3. Vad hjälper Makefilen oss med, mer än att vi slipper skriva hela gcc-kommandot?

Ingen ska behöva gissa vad nästa steg är. Om något är oklart, skriv till gruppen så löser vi det tillsammans. Vi börjar inte med uppdrag 5 förrän uppdrag 4 fungerar och vi är överens om arbetsfördelningen.
