/** 
* 
* @KorayTemizkan
* koray.temizkan@ogr.sakarya.edu.tr 
* @17.05.2025 
* <p> 
* Gezegen başlık dosyası
* </p> 
*/ 
#ifndef PLANET_H
#define PLANET_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct PLANET
{
    char *name;
    int type;
    int hoursPerDay;
    struct tm planetDate;
    int currentHour;
    int population;

    // GETTER fonksiyonları (veri değiştirmez)
    const char* (*GetPlanetName)(const struct PLANET*);
    int (*GetHoursPerDay)(const struct PLANET*);
    struct tm (*GetPlanetDate)(const struct PLANET*);
    int (*GetCurrentHour)(const struct PLANET*);
    int (*GetPopulation)(const struct PLANET*);

    // SETTER ve diğer fonksiyonlar (veri değiştirir)
    void (*SetPlanetDate)(struct PLANET*, struct tm);
    void (*SetCurrentHour)(struct PLANET*, int);
    void (*SetPopulation)(struct PLANET*, int);
    void (*DestroyPlanet)(struct PLANET*);
    void (*AdvancePlanetDate)(struct PLANET*);
    void (*PrintPlanetInfo)(const struct PLANET*);
};
typedef struct PLANET* Planet;

// Constructor
Planet CreatePlanet(const char* name, int hoursPerDay, struct tm planetDate, int type);

// GETTER fonksiyonları (const struct PLANET*)
const char* GetPlanetName(const Planet planet);
int GetHoursPerDay(const Planet planet);
struct tm GetPlanetDate(const Planet planet);
int GetCurrentHour(const Planet planet);
int GetPopulation(const Planet planet);

// SETTER ve diğer fonksiyonlar
void SetPlanetDate(Planet planet, struct tm newDate);
void SetCurrentHour(Planet planet, int currentHour);
void SetPopulation(Planet planet, int population);
void DestroyPlanet(Planet planet);
void AdvancePlanetDate(Planet planet);

void PrintPlanetInfo(const Planet planet);

#endif
