#include <float.h>
#include <stdio.h>
#include "verktyg.h"

int spara_sensorregister(const Sensormatning *registerdata, int antal,
                        const char *filnamn) {
    FILE *fil = fopen(filnamn, "w");
    if (fil == NULL) {
        return 0;
    }

    for (int i = 0; i < antal; i++) {
        // Keep enough digits for the loader to read the same value back.
        if (fprintf(fil, "%s %.*g\n", registerdata[i].namn,
                    DBL_DECIMAL_DIG, registerdata[i].varde) < 0) {
            fclose(fil);
            return 0;
        }
    }

    // A buffered write can also fail when the file is closed.
    return fclose(fil) == 0;
}
