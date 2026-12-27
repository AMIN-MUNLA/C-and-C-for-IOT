
#include <stdio.h>
#include "verktyg.h"

// Från uppdrag 1
void skriv_multiplikationstabell(int tal) {
    for (int i = 1; i <= 10; i++) {
        printf("%d x %d = %d\n", tal, i, tal * i);
    }
}

// Ny funktion från uppdrag 2
void skriv_flera_tabeller(int tal[], int antal) {
    for (int i = 0; i < antal; i++) {
        skriv_multiplikationstabell(tal[i]);
    }
}
