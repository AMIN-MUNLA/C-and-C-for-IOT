#include "sensorobjekt_klass.h"
#include <cstring>

void Sensor::bytNamn(const char *nyttNamn)
{
    std::strncpy(namn, nyttNamn, sizeof(namn) - 1);
    namn[sizeof(namn) - 1] = '\0';
}