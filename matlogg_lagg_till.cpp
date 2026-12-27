#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "verktyg.h"

double *lagg_till_matning(double *logg, int *antal, double varde) {
    if (*antal == INT_MAX || (size_t)*antal >= SIZE_MAX / sizeof *logg) {
        fprintf(stderr, "Matloggen ar for stor.\n");
        return logg;
    }

    size_t nytt_antal = (size_t)*antal + 1;
    // Keep the old pointer if the allocation fails.
    double *ny_logg = logg == NULL
                          ? (double *)malloc(sizeof *logg)
                          : (double *)realloc(logg, nytt_antal * sizeof *logg);
    if (ny_logg == NULL) {
        fprintf(stderr, "Kunde inte allokera minne for matloggen.\n");
        return logg;
    }

    ny_logg[*antal] = varde;
    ++*antal;
    return ny_logg;
}
