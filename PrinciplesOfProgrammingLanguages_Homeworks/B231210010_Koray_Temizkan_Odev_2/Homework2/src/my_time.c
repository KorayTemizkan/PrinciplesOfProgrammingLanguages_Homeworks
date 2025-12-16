/**
 *
 * @KorayTemizkan
 * koray.temizkan@ogr.sakarya.edu.tr
 * @17.05.2025
 * <p>
 * Zaman işlemlerinin kaynak dosyası
 * </p>
 */
#include "../include/fileReader.h"
#include "../include/my_time.h"

void CalculateArrivalDate(SpaceShip s)
{
    const char *departurePlanetName = GetDeparturePlanet(s);
    const char *arrivalPlanetName = GetArrivalPlanet(s);
    struct tm departureDate = GetDepartureDate(s);
    int kalanSaat = s->remainingHours;

    Planet dep = NULL;
    Planet arr = NULL;

    for (int i = 0; i < planetCount; i++)
    {
        if (strcmp(GetPlanetName(planets[i]), departurePlanetName) == 0)
            dep = planets[i];
        if (strcmp(GetPlanetName(planets[i]), arrivalPlanetName) == 0)
            arr = planets[i];
    }

    if (!dep || !arr)
        return;

    int cikisSaatPerDay = GetHoursPerDay(dep);
    int varisSaatPerDay = GetHoursPerDay(arr);

    struct tm cikisGezegenTarihi = GetPlanetDate(dep);
    struct tm varisGezegenTarihi = GetPlanetDate(arr);

    time_t tPlanet = mktime(&cikisGezegenTarihi);
    time_t tDeparture = mktime(&departureDate);
    int aralikGun = difftime(tDeparture, tPlanet) / (60 * 60 * 24);

    int toplamSaat = kalanSaat + (aralikGun * cikisSaatPerDay);

    int varisGunSayisi = toplamSaat / varisSaatPerDay;
    int varisSaatKalan = toplamSaat % varisSaatPerDay;

    struct tm arrivalDate = varisGezegenTarihi;
    arrivalDate.tm_mday += varisGunSayisi;
    arrivalDate.tm_hour += varisSaatKalan;
    mktime(&arrivalDate);

    SetArrivalDate(s, arrivalDate);
}

struct tm parseDate(const char *dateString)
{
    struct tm date = {0};
    int day, month, year;

    if (sscanf(dateString, "%d.%d.%d", &day, &month, &year) == 3)
    {
        date.tm_mday = day;
        date.tm_mon = month - 1;
        date.tm_year = year - 1900;

        // Normalizasyon: örneğin 31 Şubat gibi hatalı tarihleri düzeltir
        mktime(&date);
    }
    else
    {
        printf("Tarih parse edilemedi: %s\n", dateString);
    }

    return date;
}

// Gezegen türüne göre yaşlanma katsayısını al
double GetAgeFactor(Planet planet)
{
    int planetType = planet->type;
    switch (planetType)
    {
    case 0:
        return 1.0; // Kayaç gezegen: normal yaşlanma
    case 1:
        return 0.1; // Gaz devi: 10 kat daha yavaş yaşlanma
    case 2:
        return 0.5; // Buz devi: 2 kat daha yavaş yaşlanma
    case 3:
        return 0.01; // Cüce gezegen: 100 kat daha yavaş yaşlanma
    default:
        return 1.0;
    }
}

void AdvanceOneHour()
{
    // 1. Update planet time and date
    for (int i = 0; i < planetCount; i++)
    {
        Planet p = planets[i];
        int currentHour = GetCurrentHour(p);
        int hoursPerDay = GetHoursPerDay(p);

        if ((currentHour + 1) == hoursPerDay)
        {
            AdvancePlanetDate(p);
            SetCurrentHour(p, 0);
        }
        else
        {
            SetCurrentHour(p, currentHour + 1);
        }
    }

    for (int i = 0; i < humanCount; i++)
    {
        Human h = humans[i];
        if (GetLifeTime(h) <= 0)
            continue;

        const char *currentShip = GetCurrentSpaceShip(h);
        int isOnShip = 0;
        SpaceShip s = NULL;
        const char *planetName = GetCurrentPlanet(h);

        for (int j = 0; j < spaceShipCount; j++)
        {
            if (strcmp(GetSpaceshipName(spaceShips[j]), currentShip) == 0)
            {
                s = spaceShips[j];
                isOnShip = 1;
                break;
            }
        }

        if (isOnShip && s != NULL)
        {
            const char *status = GetStatus(s);

            if (strcmp(status, "Yolda") == 0)
            {
                h->lifetime -= 1.0;
            }
            else if (strcmp(status, "Bekliyor") == 0)
            {
                const char *planetName = GetDeparturePlanet(s);
                for (int j = 0; j < planetCount; j++)
                {
                    if (strcmp(GetPlanetName(planets[j]), planetName) == 0)
                    {
                        double factor = GetAgeFactor(planets[j]);
                        h->lifetime -= 1.0 * factor;
                        break;
                    }
                }
            }

            
        }

        else if (currentShip != NULL && strcmp(currentShip, "") == 0)
        {
            // Kişi gezegende

            //   printf("Bulundugu gezegen: %s\n", planetName); // Burada gezegen adı yazdırılıyor

            for (int j = 0; j < planetCount; j++)
            {
                if (strcmp(GetPlanetName(planets[j]), planetName) == 0)
                {
                    double factor = GetAgeFactor(planets[j]);
                    h->lifetime -= 1.0 * factor;
                    break;
                }
            }
        }

        if (h->lifetime <= 0)
        {
            SetCurrentSpaceShip(h, "");

            for (int p = 0; p < planetCount; p++)
            {
                if (strcmp(GetPlanetName(planets[p]), planetName) == 0)
                {
                    int newPop = GetPopulation(planets[p]) - 1;
                    if (newPop < 0)
                        newPop = 0;
                    SetPopulation(planets[p], newPop);
                    break;
                }
            }
        }
    }

    // 3. Update spaceship status
    for (int i = 0; i < spaceShipCount; i++)
    {
        SpaceShip s = spaceShips[i];
        // BEKLİYOR → YOLDA geçişi
        if (strcmp(GetStatus(s), "Bekliyor") == 0)
        {
            const char *planetName = GetDeparturePlanet(s);

            for (int j = 0; j < planetCount; j++)
            {
                if (strcmp(GetPlanetName(planets[j]), planetName) == 0)
                {
                    struct tm planetDate = GetPlanetDate(planets[j]);
                    struct tm departureDate = GetDepartureDate(s);

                    // Sadece GÜN karşılaştırması
                    if (planetDate.tm_mday == departureDate.tm_mday &&
                        planetDate.tm_mon == departureDate.tm_mon &&
                        planetDate.tm_year == departureDate.tm_year)
                    {
                        SetStatus(s, "Yolda");
                    }

                    break;
                }
            }
        }

        // YOLDA → TAMAMLANDI geçişi
        else if (strcmp(GetStatus(s), "Yolda") == 0)
        {
            int remainingHours = GetRemainingHours(s);
            if (remainingHours > 1)
            {
                SetRemainingHours(s, remainingHours - 1);
            }

            else
            {
                SetRemainingHours(s, 0);
                SetStatus(s, "Vardi");

                const char *targetPlanetName = GetArrivalPlanet(s);

                for (int j = 0; j < planetCount; j++)
                {
                    if (strcmp(GetPlanetName(planets[j]), targetPlanetName) == 0)
                    {
                        for (int k = 0; k < humanCount; k++)
                        {
                            if (strcmp(GetCurrentSpaceShip(humans[k]), GetSpaceshipName(s)) == 0 &&
                                GetLifeTime(humans[k]) > 0)
                            {
                                SetPopulation(planets[j], GetPopulation(planets[j]) + 1);
                                SetCurrentSpaceShip(humans[k], ""); // kişi artık gezegende
                                SetCurrentPlanet(humans[k], targetPlanetName);
                            }
                        }
                        break;
                    }
                }
            }
        }

        // YOLDA iken hiç yaşayan kalmadıysa → İMHA
        if (strcmp(GetStatus(s), "Yolda") == 0)
        {
            int aliveCount = 0;
            for (int j = 0; j < humanCount; j++)
            {
                if (strcmp(GetCurrentSpaceShip(humans[j]), GetSpaceshipName(s)) == 0 && GetLifeTime(humans[j]) > 0)
                {
                    //  printf("Kac tane insan var : %d\n",aliveCount);
                    aliveCount++;
                }
            }

            if (aliveCount == 0)
            {
                SetStatus(s, "IMHA");
            }
        }
    }
}