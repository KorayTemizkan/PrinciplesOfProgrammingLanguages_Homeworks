/**
 *
 * @KorayTemizkan
 * koray.temizkan@ogr.sakarya.edu.tr
 * @17.05.2025
 * <p>
 * Ana programın kaynak dosyası
 * </p>
 */
#include "../include/app.h"
#include "../include/fileReader.h"
#include "../include/simulation.h"

int main()
{
    ReadHumans("data/Kisiler.txt");
    ReadPlanets("data/Gezegenler.txt");
    ReadSpaceShips("data/Araclar.txt");

    clock_t start_time, end_time;
    double elapsed_time;

    for (int i = 0; i < spaceShipCount; i++)
    {
        CalculateArrivalDate(spaceShips[i]);
    }

    while (1)
    {
        start_time = clock();
        Clear();          // Ekranı temizle
        AdvanceOneHour(); // 1 saat ilerlet
        Display();        // Simülasyon durumunu yazdır

        if (isSimulationFinished())
        {
            printf("\nSimulasyon tamamlandi!\n");
            break;
        }
        end_time = clock();
        elapsed_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    }

    return 0;
}

int isSimulationFinished()
{
    for (int i = 0; i < spaceShipCount; i++)
    {
        if (strcmp(GetStatus(spaceShips[i]), "Bekliyor") == 0 || strcmp(GetStatus(spaceShips[i]), "Yolda") == 0)
        {
            return 0;
        }
    }
    return 1;
}

void Clear()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
