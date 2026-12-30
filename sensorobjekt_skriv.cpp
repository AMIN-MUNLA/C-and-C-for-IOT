#include "sensorobjekt_klass.h"
#include <iostream>

// Display the sensor information without changing its values.
void Sensor::skrivUt() const {
    std::cout << namn << ": " << senasteVarde
              << " (" << antalMatningar << " matning(ar) totalt)\n";
}
