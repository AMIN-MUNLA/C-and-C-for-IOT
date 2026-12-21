#include <float.h>
#include <stdio.h>
#include "verktyg.h"

void spara_sensorregister(const char *filnamn, Sensormatning *reg, int antal) {
    // Write mode replaces any old contents with the current register.
    FILE *fil = fopen(filnamn, "w");
    if (fil == NULL) {
        printf("Kunde inte oppna filen %s.\n", filnamn);
        return;
    }

    for (int i = 0; i < antal; i++) {
        // Keep enough digits to read back the same value.
        if (fprintf(fil, "%s %.*g\n", reg[i].namn,
                    DBL_DECIMAL_DIG, reg[i].varde) < 0) {
            fclose(fil);
            printf("Kunde inte skriva till filen %s.\n", filnamn);
            return;
        }
    }

    // Buffered writes can fail when the file is closed.
    if (fclose(fil) != 0) {
        printf("Kunde inte skriva till filen %s.\n", filnamn);
        return;
    }

    printf("Sensorregistret sparades till %s.\n", filnamn);
}
