#include "verktyg.h"

/* Convert Celsius to Fahrenheit. We use 9.0 and 5.0 so C keeps
 * the decimal part when dividing. */
double celsius_till_fahrenheit(double celsius) {
    // Convert Celsius to Fahrenheit.
    double fahrenheit = celsius * 9.0 / 5.0 + 32.0;
    return fahrenheit;
}

// Reuse the single conversion and store each result in the same array.
void konvertera_serie(double *matningar, int antal) {
    for (int i = 0; i < antal; i++) {
        matningar[i] = celsius_till_fahrenheit(matningar[i]);
    }
}
