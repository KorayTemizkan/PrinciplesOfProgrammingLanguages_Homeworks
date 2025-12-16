/**
 *
 * @KorayTemizkan
 * koray.temizkan@ogr.sakarya.edu.tr
 * @17.05.2025
 * <p>
 * Gezegen kaynak dosyası
 * </p>
 */
#include "../../include/planet/planet.h"

// GETTER fonksiyonları (const parametreli)
const char *GetPlanetName(const Planet planet)
{
    return planet->name;
}

int GetHoursPerDay(const Planet planet)
{
    return planet->hoursPerDay;
}

struct tm GetPlanetDate(const Planet planet)
{
    return planet->planetDate;
}

int GetCurrentHour(const Planet planet)
{
    return planet->currentHour;
}

int GetPopulation(const Planet planet)
{
    return planet->population;
}

// SETTER fonksiyonları (non-const)
void SetPlanetDate(Planet planet, struct tm newDate)
{
    planet->planetDate = newDate;
}

void SetCurrentHour(Planet planet, int currentHour)
{
    planet->currentHour = currentHour;
}

void SetPopulation(Planet planet, int population)
{
    planet->population = population;
}

void AdvancePlanetDate(Planet planet)
{
    struct tm date = GetPlanetDate(planet);
    date.tm_mday += 1;

    // Normalize et ve yeni tarih değerini al
    time_t t = mktime(&date);
    struct tm normalizedDate = *localtime(&t); // pointer içeriğini kopyaladık

    // artık normalizedDate bir struct tm, pointer değil

    SetPlanetDate(planet, normalizedDate);
}

// Belleği serbest bırakır
void DestroyPlanet(Planet planet)
{
    if (planet != NULL)
    {
        free(planet);
    }
}

// Constructor fonksiyonu
Planet CreatePlanet(const char *name, int hoursPerDay, struct tm planetDate, int type)
{
    Planet this = (Planet)malloc(sizeof(struct PLANET));
    if (this == NULL)
    {
        printf("Memory allocation failed for planet struct!\n");
        return NULL;
    }

    this->name = malloc(strlen(name) + 1); // +1 for '\0'
    if (this->name == NULL)
    {
        printf("Memory allocation failed for planet name!\n");
        free(this);
        return NULL;
    }
    strcpy(this->name, name);

    this->hoursPerDay = hoursPerDay;
    this->planetDate = planetDate;
    this->population = 0;
    this->currentHour = 0;
    this->type = type;

    // Fonksiyon pointer'larını atama
    this->GetPlanetName = GetPlanetName;
    this->GetHoursPerDay = GetHoursPerDay;
    this->GetPlanetDate = GetPlanetDate;
    this->GetCurrentHour = GetCurrentHour;
    this->GetPopulation = GetPopulation;
    this->SetPlanetDate = SetPlanetDate;
    this->SetCurrentHour = SetCurrentHour;
    this->SetPopulation = SetPopulation;
    this->AdvancePlanetDate = AdvancePlanetDate;
    this->DestroyPlanet = DestroyPlanet;
    this->PrintPlanetInfo = PrintPlanetInfo;

    return this;
}

void PrintPlanetInfo(const Planet planet)
{
    if (planet == NULL)
    {
        printf("Planet is NULL.\n");
        return;
    }

    printf("🔵 Planet Information:\n");
    printf("   Name         : %s\n", planet->name);
    printf("   Type         : %d\n", planet->type);
    printf("   Hours/Day    : %d\n", planet->hoursPerDay);

    char dateStr[20];
    strftime(dateStr, sizeof(dateStr), "%d.%m.%Y", &(planet->planetDate));
    printf("   Date         : %s\n", dateStr);

    printf("   Current Hour : %d\n", planet->currentHour);
    printf("   Population   : %d\n", planet->population);
}
