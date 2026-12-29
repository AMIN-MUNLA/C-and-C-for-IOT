#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <iomanip>
#include <limits>
#include "verktyg.h"
#include "sensorobjekt_klass.h"

static bool las_sensorindex(int &index) {
    std::cout << "Vilken sensor (0-2)? ";

    if (!(std::cin >> index)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Felaktig inmatning. Ange 0, 1 eller 2.\n";
        return false;
    }

    if (index < 0 || index > 2) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ogiltigt sensorindex. Ange 0, 1 eller 2.\n";
        return false;
    }

    return true;
}

static void skriv_meny(void) {
    printf("\n=== Gruppens verktygslada ===\n");
    printf("1. Temperaturkonvertering (Celsius -> Fahrenheit)\n");
    printf("2. Rektangelns area\n");
    printf("3. Multiplikationstabell\n");
    printf("4. Kontrollera om ett tal ar ett primtal\n");
    printf("5. FizzBuzz for ett intervall\n");
    printf("6. Enkel rakning (+, -, *, /)\n");
    printf("7. Konvertera flera temperaturer (Celsius -> Fahrenheit)\n");
    printf("8. Storst rektangel i en lista\n");
    printf("9. Flera multiplikationstabeller\n");
    printf("10. Rakna primtal i en lista\n");
    printf("11. FizzBuzz-sammanfattning\n");
    printf("12. Byt plats pa tva tal\n");
    printf("13. Lagg till en matning i matloggen\n");
    printf("14. Ta bort senaste matningen\n");
    printf("15. Skriv ut matloggen\n");
    printf("16. Statistik for matloggen (min/max/medel)\n");
    printf("17. Kopiera matloggen\n");
    printf("18. Frigor matloggen\n");
    printf("19. Lagg till en sensormatning\n");
    printf("20. Skriv ut sensorregistret\n");
    printf("21. Berakna medelvarde for sensormatningarna\n");
    printf("22. Sok efter en sensor\n");
    printf("23. Spara sensorregistret till fil\n");
    printf("24. Las in sensorregistret fran fil\n");
    printf("25. Visa alla sensorer (sensorobjekt)\n");
    printf("26. Uppdatera en sensors varde\n");
    printf("27. Nollstall en sensors matningsrakning\n");
    printf("28. Kontrollera om en sensor ar inom en grans\n");
    printf("29. Byt namn pa en sensor\n");
    printf("30. Jamfor tva sensorer\n");
    printf("0. Avsluta\n");
    printf("Val: ");
}

int main(void) {
    int val;
    int exit_status = 0;

    // Start with an empty log and keep it available between menu choices.
    double *matlogg = NULL;
    int matlogg_antal = 0;
    Sensormatning *sensorregister = NULL;
    int sensorregister_antal = 0;

    Sensor sensorer[3] = {
        Sensor("Temp-ute", 18.5),
        Sensor("Temp-inne", 21.0),
        Sensor("Luftfuktighet", 45.0)
    };

    (void)sensorregister_antal; // Used by the sensor menu options once they are added.

    std::cout << std::fixed << std::setprecision(2);
    setvbuf(stdout, NULL, _IONBF, 0);

    do {
        skriv_meny();
        if (!(std::cin >> val)) {
            val = 0;
        }

        switch (val) {
            case 1: {
                double celsius;

                std::cout << "Ange temperatur i Celsius: ";

                if (!(std::cin >> celsius)) {
                    exit_status = 1;
                    goto cleanup;
                }

                std::cout << celsius << " C = "
                          << celsius_till_fahrenheit(celsius)
                          << " F\n";

                break;
            }

            case 2: {
                double bredd, hojd;

                std::cout << "Ange bredd och hojd: ";

                if (!(std::cin >> bredd >> hojd)) {
                    exit_status = 1;
                    goto cleanup;
                }

                std::cout << "Arean ar " << rektangelarea(bredd, hojd) << "\n";
                break;
            }

            // Menyval 3: Multiplikationstabell
            case 3: {
                int tal;

                std::cout << "Ange ett tal: ";
                if (!(std::cin >> tal)) {
                    goto cleanup;
                }

                skriv_multiplikationstabell(tal);
                break;
            }

            case 4: {
                int tal;
                std::cout << "Ange ett heltal: ";
                if (!(std::cin >> tal)) {
                    goto cleanup;
                }
                if (ar_primtal(tal)) {
                    std::cout << tal << " ar ett primtal.\n";
                } else {
                    std::cout << tal << " ar inte ett primtal.\n";
                }
                break;
            }

            case 5: {
                int fran, till;
                std::cout << "Ange start och slut (t.ex. 1 20): ";
                if (!(std::cin >> fran >> till)) {
                    exit_status = 1;
                    goto cleanup;
                }
                skriv_fizzbuzz(fran, till);
                break;
            }

            case 6: {
                double a, b;
                char operatortecken;
                std::cout << "Ange uttryck, t.ex. \"4 + 2\": ";
                if (!(std::cin >> a >> operatortecken >> b)) {
                    goto cleanup;
                }
                std::cout << "Resultat: " << berakna(a, b, operatortecken) << "\n";
                break;
            }

            case 7: {
                double matningar[20];
                int antal;

                std::cout << "Hur manga matningar vill du mata in (max 20)? ";

                if (!(std::cin >> antal)) {
                    exit_status = 1;
                    goto cleanup;
                }

                // Check the count before using it as an array limit.
                if (antal < 1 || antal > 20) {
                    std::cout << "Ange ett antal mellan 1 och 20.\n";
                    break;
                }

                for (int i = 0; i < antal; i++) {
                    std::cout << "Matning " << i + 1 << " (Celsius): ";

                    if (!(std::cin >> matningar[i])) {
                        exit_status = 1;
                        goto cleanup;
                    }
                }

                konvertera_serie(matningar, antal);

                std::cout << "I Fahrenheit: ";

                for (int i = 0; i < antal; i++) {
                    std::cout << matningar[i] << " ";
                }

                std::cout << "\n";
                break;
            }

            case 8: {
                double bredder[20], hojder[20];
                int antal;
                double storsta_area;
                int index;

                std::cout << "Hur manga rektanglar vill du jamfora (max 20)? ";

                if (!(std::cin >> antal) || antal < 1 || antal > 20) {
                    exit_status = 1;
                    goto cleanup;
                }

                for (int i = 0; i < antal; i++) {
                    std::cout << "Rektangel " << (i + 1) << ", bredd och hojd: ";
                    if (!(std::cin >> bredder[i] >> hojder[i])) {
                        exit_status = 1;
                        goto cleanup;
                    }
                }

                storst_rektangel(bredder, hojder, antal, storsta_area, index);

                std::cout << "Storst area ar " << storsta_area 
                << ", rektangel nummer " << (index + 1) << "\n";
                break;
            }

            // Menyval 9: Flera multiplikationstabeller
            case 9: {
                int tal[20];
                int antal;

                std::cout << "Hur manga tabeller vill du skriva ut (max 20)? ";

                if (!(std::cin >> antal)) {
                    goto cleanup;
                }

                if (antal < 1 || antal > 20) {
                    std::cout << "Ange ett antal mellan 1 och 20.\n";
                    break;
                }

                for (int i = 0; i < antal; i++) {
                    std::cout << "Tal " << i + 1 << ": ";

                    if (!(std::cin >> tal[i])) {
                        goto cleanup;
                    }
                }

                skriv_flera_tabeller(tal, antal);
                break;
            }

            case 10: {
                int tal[20];
                int antal;

                std::cout << "Hur manga tal vill du kontrollera (max 20)? ";
                if (!(std::cin >> antal)) {
                    goto cleanup;
                }

                if (antal < 0 || antal > 20) {
                    std::cout << "Ange ett antal mellan 0 och 20.\n";
                    break;
                }

                for (int i = 0; i < antal; i++) {
                    std::cout << "Tal " << (i + 1) << ": ";
                    if (!(std::cin >> tal[i])) {
                        goto cleanup;
                    }
                }

                std::cout << "Antal primtal: "
                          << raknar_primtal_i_array(tal, antal) << "\n";
                break;
            }

            case 11: {
                int fran, till;
                char sammanfattning[100];

                std::cout << "Ange start och slut (t.ex. 1 20): ";
                if (!(std::cin >> fran >> till)) {
                    exit_status = 1;
                    goto cleanup;
                }

                fizzbuzz_sammanfattning(fran, till, sammanfattning);
                std::cout << sammanfattning << "\n";
                break;
            }

            case 12: {
                double a, b;

                std::cout << "Ange tva tal, t.ex. \"3 7\": ";
                if (!(std::cin >> a >> b)) {
                    exit_status = 1;
                    goto cleanup;
                }

                std::cout << "Fore: a = " << a << ", b = " << b << "\n";
                byt_plats(a, b);
                std::cout << "Efter: a = " << a << ", b = " << b << "\n";
                break;
            }

            case 13: {
                double varde;
                printf("Ange matvarde att lagga till: ");
                if (!(std::cin >> varde)) {
                    // Clear the bad input so the next menu choice can be read.
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    printf("Ogiltigt matvarde.\n");
                    break;
                }

                matlogg = lagg_till_matning(matlogg, &matlogg_antal, varde);
                printf("Matloggen innehaller nu %d matning(ar).\n", matlogg_antal);
                break;
            }

            case 14:
                matlogg = ta_bort_senaste_matning(matlogg, &matlogg_antal);
                printf("Matloggen innehaller nu %d matning(ar).\n", matlogg_antal);
                break;

            case 15:
                skriv_matlogg(matlogg, matlogg_antal);
                break;

            case 16: {
                double min, max, medel;
                berakna_loggstatistik(matlogg, matlogg_antal, &min, &max, &medel);
                printf("Min: %.2f, Max: %.2f, Medel: %.2f\n", min, max, medel);
                break;
            }

            case 17: {
                int kopia_antal = matlogg_antal;
                double *kopia = kopiera_matlogg(matlogg, matlogg_antal);
                if (kopia == NULL && kopia_antal > 0) {
                    printf("Kunde inte kopiera matloggen.\n");
                    break;
                }
                printf("Kopierade %d matning(ar) till en ny logg:\n", kopia_antal);
                skriv_matlogg(kopia, kopia_antal);
                frigor_matlogg(kopia);
                printf("(Kopian ar nu frigjord igen -- den var bara for testet.)\n");
                break;
            }

            case 18:
                if (matlogg_antal == 0) {
                    printf("Matloggen ar redan tom.\n");
                    break;
                }
                frigor_matlogg(matlogg);
                // Reset the log so we can add new measurements after clearing it.
                matlogg = NULL;
                matlogg_antal = 0;
                printf("Matloggen har frigjorts.\n");
                break;

            case 19: {
                char namn[50];
                double varde;

                printf("Namn pa sensorn (utan mellanslag): ");
                if (!(std::cin >> std::setw(50) >> namn)) {
                    printf("Ogiltigt namn.\n");
                    break;
                }

                printf("Matvarde: ");
                if (!(std::cin >> varde)) {
                    // Clear the bad input so the next menu choice can be read.
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    printf("Ogiltigt matvarde.\n");
                    break;
                }

                sensorregister = lagg_till_sensormatning(sensorregister,
                                                         &sensorregister_antal,
                                                         namn, varde);
                printf("Sensorregistret innehaller nu %d post(er).\n",
                       sensorregister_antal);
                break;
            }

            case 20:
                skriv_sensorregister(sensorregister, sensorregister_antal);
                break;

            case 21:
                if (sensorregister_antal == 0) {
                    printf("Sensorregistret ar tomt.\n");
                } else {
                    printf("Medelvardet ar %.2f\n",
                           medelvarde_sensorregister(sensorregister, sensorregister_antal));
                }
                break;

            case 22: {
                char namn[50];
                printf("Ange sensorns namn: ");
                if (!(std::cin >> std::setw(50) >> namn)) {
                    printf("Ogiltigt namn.\n");
                    break;
                }

                int index = hitta_sensor(sensorregister, sensorregister_antal, namn);
                if (index == -1) {
                    printf("Sensorn %s finns inte i registret.\n", namn);
                } else {
                    printf("Sensorn %s finns pa index %d med vardet %.2f\n",
                           namn, index, sensorregister[index].varde);
                }
                break;
            }

            case 23: {
                // Let the user choose a filename instead of using a fixed one.
                char filnamn[100];
                printf("Ange filnamn: ");

                // Read up to 99 characters to leave space for the null terminator.
                // If the input fails, return to the menu without saving.
                if (!(std::cin >> std::setw(100) >> filnamn)) {
                    printf("Kunde inte lasa filnamnet.\n");
                    break;
                }

                // Pass the filename, sensor register and number of measurements
                // to the function that saves them to a file.
                spara_sensorregister(filnamn, sensorregister, sensorregister_antal);

                break;
            }

            case 24: {
                char filnamn[100];
                printf("Ange filnamn: ");
                if (!(std::cin >> std::setw(100) >> filnamn)) {
                    printf("Kunde inte lasa filnamnet.\n");
                    break;
                }

                // Replace the old register with the contents of the file.
                free(sensorregister);
                sensorregister = lasa_sensorregister(filnamn, &sensorregister_antal);
                printf("Sensorregistret innehaller nu %d post(er).\n", sensorregister_antal);
                break;
            }

            case 25:
                for (int i = 0; i < 3; i++) {
                    std::cout << i << ": ";
                    sensorer[i].skrivUt();
                }
                break;

            case 26: {
                int index;
                double nyttVarde;

                if (!las_sensorindex(index)) {
                    break;
                }

                std::cout << "Nytt varde: ";

                if (!(std::cin >> nyttVarde)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Felaktigt varde.\n";
                    break;
                }

                sensorer[index].uppdateraVarde(nyttVarde);
                sensorer[index].skrivUt();
                break;
            }

            case 27: {
                int index;

                if (!las_sensorindex(index)) {
                    break;
                }

                sensorer[index].nollstallRakning();
                sensorer[index].skrivUt();
                break;
            }

            case 28: {
                int index;
                double min, max;

                if (!las_sensorindex(index)) {
                    break;
                }

                std::cout << "Undre och ovre grans: ";

                if (!(std::cin >> min >> max)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Felaktig grans.\n";
                    break;
                }

                if (min > max) {
                    std::cout << "Den undre gransen kan inte vara storre an den ovre.\n";
                    break;
                }

                if (sensorer[index].arInomGrans(min, max)) {
                    std::cout << "Ja, senaste vardet ligger inom gransen.\n";
                } else {
                    std::cout << "Nej, senaste vardet ligger utanfor gransen.\n";
                }
                break;
            }

            case 29: {
                int index;
                char nyttNamn[50];

                if (!las_sensorindex(index)) {
                    break;
                }

                std::cout << "Nytt namn (utan mellanslag): ";

                if (!(std::cin >> std::setw(50) >> nyttNamn)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Felaktigt namn.\n";
                    break;
                }

                sensorer[index].bytNamn(nyttNamn);
                sensorer[index].skrivUt();
                break;
            }

            case 30: {
                int index1, index2;

                std::cout << "Forsta sensorn (0-2): ";

                if (!(std::cin >> index1)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Felaktig inmatning.\n";
                    break;
                }

                if (index1 < 0 || index1 > 2) {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Ogiltigt sensorindex. Ange 0, 1 eller 2.\n";
                    break;
                }

                std::cout << "Andra sensorn (0-2): ";

                if (!(std::cin >> index2)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Felaktig inmatning.\n";
                    break;
                }

                if (index2 < 0 || index2 > 2) {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Ogiltigt sensorindex. Ange 0, 1 eller 2.\n";
                    break;
                }

                if (sensorer[index1].harHogreVarde(sensorer[index2])) {
                    std::cout << "Sensor " << index1
                              << " har ett hogre varde an sensor "
                              << index2 << ".\n";
                } else {
                    std::cout << "Sensor " << index1
                              << " har inte ett hogre varde an sensor "
                              << index2 << ".\n";
                }
                break;
            }

            case 0:
                printf("Avslutar.\n");
                break;

            default:
                printf("Ogiltigt val, forsok igen.\n");
        }

    } while (val != 0);

cleanup:
    frigor_matlogg(matlogg);
    free(sensorregister);
    return exit_status;
}
