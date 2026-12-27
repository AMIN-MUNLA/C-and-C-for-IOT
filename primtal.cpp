#include "verktyg.h"

int ar_primtal(int tal) {
    if (tal < 2) {
        return 0;
    }

    for (int delare = 2; delare <= tal / delare; delare++) {
        if (tal % delare == 0) {
            return 0;
        }
    }

    return 1;
}

int raknar_primtal_i_array(int tal[], int antal) {
    int primtal = 0;

    for (int i = 0; i < antal; i++) {
        if (ar_primtal(tal[i])) {
            primtal++;
        }
    }

    return primtal;
}
