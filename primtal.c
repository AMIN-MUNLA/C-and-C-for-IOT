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
