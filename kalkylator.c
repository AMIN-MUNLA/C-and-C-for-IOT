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
