/** 
* 
* @KorayTemizkan
* koray.temizkan@ogr.sakarya.edu.tr 
* @17.05.2025 
* <p> 
* Kayaç gezegeninin başlık dosyası
* </p> 
*/ 

#ifndef TERRESTRIALPLANET_H
#define TERRESTRIALPLANET_H

#include "planet/planet.h"

struct TERRESTRIALPLANET
{
    Planet super;
    double surfaceGravity;

    void (*Destroy)(struct TERRESTRIALPLANET*);
};
typedef struct TERRESTRIALPLANET* TerrestrialPlanet;

TerrestrialPlanet CreateTerrestrialPlanet(const char* name, int hoursPerDay, struct tm planetDate, double surfaceGravity);
double GetTerrestrialPlanetSurfaceGravity(const TerrestrialPlanet terrestrialPlanet);
void DestroyTerrestrialPlanet(const TerrestrialPlanet terrestrialPlanet);

#endif
