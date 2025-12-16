/** 
* 
* @KorayTemizkan
* koray.temizkan@ogr.sakarya.edu.tr 
* @17.05.2025 
* <p> 
* Gaz gezegeninin başlık dosyası
* </p> 
*/ 

#ifndef GASPLANET_H
#define GASPLANET_H

#include "planet/planet.h"

struct GASPLANET
{
    Planet super;
    double ringSize;

    void (*Destroy)(struct GASPLANET*);
};
typedef struct GASPLANET* GasPlanet;

GasPlanet CreateGasPlanet(const char* name, int hoursPerDay, struct tm planetDate, double ringSize);
double GetGasPlanetRingSize(const GasPlanet gasPlanet);
void DestroyGasPlanet(const GasPlanet gasPlanet);

#endif
