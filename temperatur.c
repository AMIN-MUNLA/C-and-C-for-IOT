#include "verktyg.h"

/* Convert Celsius to Fahrenheit. We use 9.0 and 5.0 so C keeps
 * the decimal part when dividing. */
double celsius_till_fahrenheit(double celsius) {
    return celsius * (9.0 / 5.0) + 32.0;
}
