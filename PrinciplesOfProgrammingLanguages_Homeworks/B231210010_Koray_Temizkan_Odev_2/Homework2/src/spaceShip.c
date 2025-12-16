/** 
* 
* @KorayTemizkan
* koray.temizkan@ogr.sakarya.edu.tr 
* @17.05.2025 
* <p> 
* Uzay aracı kaynak dosyası
* </p> 
*/
#include "../include/spaceShip.h"

// Fonksiyonlar

const char *GetSpaceshipName(const SpaceShip ship)
{
    return ship->name;
}

const char *GetDeparturePlanet(const SpaceShip ship)
{
    return ship->departurePlanet;
}

const char *GetArrivalPlanet(const SpaceShip ship)
{
    return ship->arrivalPlanet;
}

struct tm GetDepartureDate(const SpaceShip ship)
{
    return ship->departureDate;
}

int GetRemainingHours(const SpaceShip ship)
{
    return ship->remainingHours;
}

void SetRemainingHours(SpaceShip ship, int remainingHours)
{
    ship->remainingHours = remainingHours;
}

const char *GetStatus(const SpaceShip ship)
{
    return ship->status;
}

void SetStatus(SpaceShip ship, const char *status)
{
    strncpy(ship->status, status, sizeof(ship->status) - 1);
    ship->status[sizeof(ship->status) - 1] = '\0';
}

struct tm GetArrivalDate(const SpaceShip ship)
{
    return ship->arrivalDate;
}

void SetArrivalDate(SpaceShip ship, struct tm arrivalDate)
{
    ship->arrivalDate = arrivalDate;
}

void DestroySpaceShip(SpaceShip ship)
{
    if (ship != NULL)
    {
        free(ship);
    }
}

SpaceShip CreateSpaceShip(const char *name, const char *departurePlanet, const char *arrivalPlanet, struct tm departureDate, int travelHours)
{
    SpaceShip ship = (SpaceShip)malloc(sizeof(struct SPACESHIP));
    if (ship == NULL)
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    strncpy(ship->name, name, sizeof(ship->name) - 1);
    ship->name[sizeof(ship->name) - 1] = '\0';

    strncpy(ship->departurePlanet, departurePlanet, sizeof(ship->departurePlanet) - 1);
    ship->departurePlanet[sizeof(ship->departurePlanet) - 1] = '\0';

    strncpy(ship->arrivalPlanet, arrivalPlanet, sizeof(ship->arrivalPlanet) - 1);
    ship->arrivalPlanet[sizeof(ship->arrivalPlanet) - 1] = '\0';

    ship->departureDate = departureDate;
    ship->remainingHours = travelHours;

    strncpy(ship->status, "Bekliyor", sizeof(ship->status) - 1);
    ship->status[sizeof(ship->status) - 1] = '\0';

    // arrivalDate'i sıfırlıyoruz (yok anlamında)
    ship->arrivalDate.tm_year = 0;

    // Fonksiyon pointerları atanıyor
    ship->GetSpaceshipName = GetSpaceshipName;
    ship->GetDeparturePlanet = GetDeparturePlanet;
    ship->GetArrivalPlanet = GetArrivalPlanet;
    ship->GetDepartureDate = GetDepartureDate;
    ship->GetRemainingHours = GetRemainingHours;
    ship->SetRemainingHours = SetRemainingHours;
    ship->GetStatus = GetStatus;
    ship->SetStatus = SetStatus;
    ship->GetArrivalDate = GetArrivalDate;
    ship->SetArrivalDate = SetArrivalDate;
    ship->DestroySpaceShip = DestroySpaceShip;
    ship->PrintSpaceshipInfo = PrintSpaceshipInfo;

    return ship;
}


void PrintSpaceshipInfo(const SpaceShip ship)
{
    if (ship == NULL)
    {
        printf("Spaceship is NULL.\n");
        return;
    }

    printf(" Spaceship Information:\n");
    printf("   Name             : %s\n", ship->name);
    printf("   Departure Planet : %s\n", ship->departurePlanet);
    printf("   Arrival Planet   : %s\n", ship->arrivalPlanet);

    char departureStr[20], arrivalStr[20] = "N/A";
    strftime(departureStr, sizeof(departureStr), "%d.%m.%Y", &ship->departureDate);

    if (ship->arrivalDate.tm_year > 0)
        strftime(arrivalStr, sizeof(arrivalStr), "%d.%m.%Y", &ship->arrivalDate);

    printf("   Departure Date   : %s\n", departureStr);
    printf("   Arrival Date     : %s\n", arrivalStr);
    printf("   Remaining Hours  : %d\n", ship->remainingHours);
    printf("   Status           : %s\n", ship->status);
}
