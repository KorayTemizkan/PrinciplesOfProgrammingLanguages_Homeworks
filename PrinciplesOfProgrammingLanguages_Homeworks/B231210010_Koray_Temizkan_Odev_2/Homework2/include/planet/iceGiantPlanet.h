/** 
* 
* @KorayTemizkan
* koray.temizkan@ogr.sakarya.edu.tr 
* @17.05.2025 
* <p> 
* Buz gezegeninin başlık dosyası
* </p> 
*/ 

#ifndef ICEGIANTPLANET_H
#define ICEGIANTPLANET_H

#include "planet/planet.h"

struct ICEGIANTPLANET
{
    Planet super;
    double temperature;

    void (*Destroy)(struct ICEGIANTPLANET*);
};
typedef struct ICEGIANTPLANET* IceGiantPlanet;

IceGiantPlanet CreateIceGiantPlanet(const char* name, int hoursPerDay, struct tm planetDate, double temperature);
double GetIceGiantPlanetTemperature(const IceGiantPlanet iceGiantPlanet);
void DestroyIceGiantPlanet(const IceGiantPlanet iceGiantPlanet);

#endif
