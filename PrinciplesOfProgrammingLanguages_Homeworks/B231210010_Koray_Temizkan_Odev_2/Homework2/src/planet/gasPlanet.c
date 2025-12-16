/** 
* 
* @KorayTemizkan
* koray.temizkan@ogr.sakarya.edu.tr 
* @17.05.2025 
* <p> 
* Gaz gezegeninin kaynak dosyası
* </p> 
*/ 
#include "../../include/planet/gasPlanet.h"

GasPlanet CreateGasPlanet(const char* name, int hoursPerDay, struct tm planetDate, double ringSize)
{
    GasPlanet this = (GasPlanet)malloc(sizeof(struct GASPLANET));
    if (this == NULL)
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    this->super = CreatePlanet(name, hoursPerDay, planetDate, 1);
    this->ringSize = ringSize;
    this->Destroy = DestroyGasPlanet;

    return this->super;
}

double GetGasPlanetRingSize(const GasPlanet gasPlanet)
{
    return gasPlanet->ringSize;
}

void DestroyGasPlanet(const GasPlanet gasPlanet)
{
    if (gasPlanet != NULL)
    {
        if (gasPlanet->super != NULL)
            gasPlanet->super->DestroyPlanet(gasPlanet->super);

        free(gasPlanet);
    }
}
