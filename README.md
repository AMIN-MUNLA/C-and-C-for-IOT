# Gruppens verktygslåda

Uppdrag 1 i Programmering i C och C++, grupp A. Programmet samlar sex små verktyg i en terminalmeny. Välj 0 för att avsluta.

## Fördelning

Sheriff lade in de gemensamma startfilerna `.gitignore`, `verktyg.h` och `main.c`. Vi utgår från de givna versionerna av `verktyg.h` och `main.c` i uppdrag 1.

| Gruppmedlem | Menyval | Fil |
| --- | --- | --- |
| Shady | 1. Temperaturkonvertering | `temperatur.c` |
| Joel | 2. Rektangelns area | `geometri.c` |
| Andreas | 3. Multiplikationstabell | `multiplikation.c` |
| Amin | 4. Primtalskontroll | `primtal.c` |
| Sheriff | 5. FizzBuzz | `fizzbuzz.c` |
| Amin | 6. Enkel räkning | `kalkylator.c` |

Var och en gör commit för sin egen kod i gruppens gemensamma repo.

## Bygg och kör

Kör från projektets rot när alla sex modulfiler finns på plats:

```sh
gcc -Wall -Wextra -Wpedantic -std=c17 main.c temperatur.c geometri.c multiplikation.c primtal.c fizzbuzz.c kalkylator.c -o verktygslada
./verktygslada
```

Innan vi går vidare provar vi alla sex menyval och avslutar med 0. Exempel: 100 grader Celsius ska ge 212 Fahrenheit, 7 ska kännas igen som ett primtal och `4 + 2` ska ge 6.
