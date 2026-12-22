#include <stdio.h>
#include <stdlib.h>
#include "verktyg.h"

Sensormatning *lasa_sensorregister(const char *filnamn, int *antal_ut) {
    *antal_ut = 0;
    FILE *fil = fopen(filnamn, "r");
    if (fil == NULL) {
        printf("Kunde inte oppna filen %s.\n", filnamn);
        return NULL;
    }

    Sensormatning *reg = NULL;
    char namn[50];
    double varde;
    int antal = 0;

    // Read the same name and value format as the save function.
    while (fscanf(fil, "%49s %lf", namn, &varde) == 2) {
        int tidigare_antal = antal;
        reg = lagg_till_sensormatning(reg, &antal, namn, varde);
        if (antal == tidigare_antal) {
            free(reg);
            fclose(fil);
            return NULL;
        }
    }

    if (ferror(fil)) {
        printf("Kunde inte lasa filen %s.\n", filnamn);
        free(reg);
        fclose(fil);
        return NULL;
    }

    fclose(fil);
    *antal_ut = antal;
    return reg;
}
