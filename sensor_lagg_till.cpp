#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "verktyg.h"

Sensormatning *lagg_till_sensormatning(Sensormatning *reg, int *antal,
        const char *namn, double varde) {
    Sensormatning *ny_reg;

    if (reg == NULL) {
        ny_reg = (Sensormatning *)malloc(sizeof(Sensormatning));
    } else {
        ny_reg = (Sensormatning *)realloc(reg, (*antal + 1) * sizeof(Sensormatning));
    }

    // keep the old register if we run out of memory
    if (ny_reg == NULL) {
        printf("Kunde inte allokera minne for sensorregistret.\n");
        return reg;
    }

    // strncpy does not add '\0' if the name is too long, so set it by hand
    strncpy(ny_reg[*antal].namn, namn, sizeof(ny_reg[*antal].namn) - 1);
    ny_reg[*antal].namn[sizeof(ny_reg[*antal].namn) - 1] = '\0';
    ny_reg[*antal].varde = varde;
    (*antal)++;

    return ny_reg;
}