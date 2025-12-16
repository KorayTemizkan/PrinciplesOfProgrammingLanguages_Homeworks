/** 
* 
* @KorayTemizkan
* koray.temizkan@ogr.sakarya.edu.tr 
* @17.05.2025 
* <p> 
* Buz gezegeninin kaynak dosyası
* </p> 
*/ 
#include "../../include/planet/iceGiantPlanet.h"

IceGiantPlanet CreateIceGiantPlanet(const char* name, int hoursPerDay, struct tm planetDate, double temperature)
{
    IceGiantPlanet this = (IceGiantPlanet)malloc(sizeof(struct ICEGIANTPLANET));
    if (this == NULL)
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    this->super = CreatePlanet(name, hoursPerDay, planetDate, 2);
    this->temperature = temperature;
    this->Destroy = DestroyIceGiantPlanet;

    return this->super;
}

double GetIceGiantPlanetTemperature(const IceGiantPlanet iceGiantPlanet)
{
    return iceGiantPlanet->temperature;
}

void DestroyIceGiantPlanet(const IceGiantPlanet iceGiantPlanet)
{
    if (iceGiantPlanet != NULL)
    {
        if (iceGiantPlanet->super != NULL)
            iceGiantPlanet->super->DestroyPlanet(iceGiantPlanet->super);

        free(iceGiantPlanet);
    }
}
