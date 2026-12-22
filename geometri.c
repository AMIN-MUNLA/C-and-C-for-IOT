#include "verktyg.h"

double rektangelarea(double bredd, double hojd) {
    // Arean ar bredden ganger hojden
    double area = bredd * hojd;
    return area;
}

void storst_rektangel(double bredder[], double hojder[], int antal, double *storsta_area_ut, int *index_ut)
{
    *storsta_area_ut = 0;
    *index_ut = 0;
    for (int i = 0; i < antal; i++) {
        double area = rektangelarea(bredder[i], hojder[i]);
        if (area > *storsta_area_ut) {
            *storsta_area_ut = area;
            *index_ut = i;
        }
    }
}
