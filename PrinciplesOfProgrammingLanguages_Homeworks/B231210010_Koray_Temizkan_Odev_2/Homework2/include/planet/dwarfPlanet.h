/** 
* 
* @KorayTemizkan
* koray.temizkan@ogr.sakarya.edu.tr 
* @17.05.2025 
* <p> 
* Cüce gezegenin başlık dosyası
* </p> 
*/ 

#ifndef DWARFPLANET_H
#define DWARFPLANET_H

#include "planet/planet.h"

struct DWARFPLANET
{
    Planet super;
    double radius;

    void (*Destroy)(struct DWARFPLANET*);
};
typedef struct DWARFPLANET* DwarfPlanet;

DwarfPlanet CreateDwarfPlanet(const char* name, int hoursPerDay, struct tm planetDate, double radius);
double GetDwarfPlanetRadius(const DwarfPlanet dwarfPlanet);
void DestroyDwarfPlanet(const DwarfPlanet dwarfPlanet);

#endif
