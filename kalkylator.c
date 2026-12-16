#include "verktyg.h"

double berakna(double a, double b, char operatortecken) {
    switch (operatortecken) {
        case '+':
            return a + b;
        case '-':
            return a - b;
        case '*':
            return a * b;
        case '/':
            if (b == 0.0) {
                return 0.0;
            }
            return a / b;
        default:
            return 0.0;
    }
}

// Save the first value before replacing it, then write it to the second address.
void byt_plats(double *a, double *b) {
    double temp = *a;
    *a = *b;
    *b = temp;
}
