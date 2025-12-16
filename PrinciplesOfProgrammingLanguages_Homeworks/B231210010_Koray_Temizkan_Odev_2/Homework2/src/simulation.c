/**
 *
 * @KorayTemizkan
 * koray.temizkan@ogr.sakarya.edu.tr
 * @17.05.2025
 * <p>
 * Ekran arayüzünün kaynak dosyası
 * </p>
 */
#include "../include/simulation.h"
void Display()
{
    printf("Gezegenler:\n\n");

    int colWidth = 11; 
    printf("           ");
    for (int i = 0; i < planetCount; i++)
    {
        Planet planet = planets[i];
        printf("-- %-2s --    ", planet->name); 
    }
    printf("\n");

    printf("%-*s", colWidth, "Tarih");
    for (int i = 0; i < planetCount; i++)
    {
        Planet planet = planets[i];
        struct tm date = planet->planetDate;
        char dateStr[20];
        strftime(dateStr, sizeof(dateStr), "%d.%m.%Y", &date);

        printf("%-*s ", colWidth, dateStr);
    }
    printf("\n");

    printf("%-*s", colWidth, "Nufus");
    for (int i = 0; i < planetCount; i++)
    {
        Planet planet = planets[i];
        printf("%-*d ", colWidth, planet->population);
    }
    printf("\n\n");

    printf("Uzay Araclari:\n");
    printf("%-12s %-10s %-10s %-10s %-18s %-20s\n",
           "Arac Adi", "Durum", "Cikis", "Varis", "Kalan Saat", "Varis Tarihi");
    for (int i = 0; i < spaceShipCount; i++)
    {
        SpaceShip ship = spaceShips[i];
        char remainingStr[10];
        char arrivalStr[20];

        if (strcmp(ship->status, "IMHA") == 0)
        {
            //  İmha edildi: ikisi de "--"
            strcpy(remainingStr, "--");
            strcpy(arrivalStr, "--");
        }
        else
        {
            //  Diğer durumlarda varış tarihi her zaman yazılır
            strftime(arrivalStr, sizeof(arrivalStr), "%d.%m.%Y", &ship->arrivalDate);

            if (strcmp(ship->status, "Vardi") == 0)
            {
                // Hedefe vardıysa, kalan saat "0"
                strcpy(remainingStr, "0");
            }
            else
            {
                //  Diğer durumlarda kalan saat normal şekilde yazılır
                snprintf(remainingStr, sizeof(remainingStr), "%d", ship->remainingHours);
            }
        }

        printf("%-12s %-10s %-10s %-10s %-18s %-20s\n",
               ship->name,
               ship->status,
               ship->departurePlanet,
               ship->arrivalPlanet,
               remainingStr,
               arrivalStr);
    }
}
