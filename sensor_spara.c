#include <float.h>
#include <stdio.h>
#include "verktyg.h"

// Save the sensor register to a text file so we can load it again later.
void spara_sensorregister(const char *filnamn, Sensormatning *reg, int antal) {

    // Open the file in write mode. If the file already exists,
    // its old contents will be replaced with the current register.
    FILE *fil = fopen(filnamn, "w");

    // Check that the file opened successfully before writing anything.
    if (fil == NULL) {
        printf("Kunde inte oppna filen %s.\n", filnamn);
        return;
    }

    // Go through the register and save each sensor in its original order.
    for (int i = 0; i < antal; i++) {

        // Save the sensor name and value on the same line.
        // Keep enough digits so we can read back the same value later.
        if (fprintf(fil, "%s %.*g\n", reg[i].namn,
                    DBL_DECIMAL_DIG, reg[i].varde) < 0) {

            // Close the file and stop if something goes wrong while writing.
            fclose(fil);
            printf("Kunde inte skriva till filen %s.\n", filnamn);
            return;
        }
    }

    // Some writing errors can appear when we close the file.
    // Check the result before telling the user that everything was saved.
    if (fclose(fil) != 0) {
        printf("Kunde inte skriva till filen %s.\n", filnamn);
        return;
    }

    // Show a confirmation after the data has been saved successfully.
    printf("Sensorregistret sparades till %s.\n", filnamn);
}
