/** 
* 
* @KorayTemizkan
* koray.temizkan@ogr.sakarya.edu.tr 
* @17.05.2025 
* <p> 
* Kayaç gezegeninin kaynak dosyası
* </p> 
*/
#include "../../include/planet/terrestrialPlanet.h"

TerrestrialPlanet CreateTerrestrialPlanet(const char* name, int hoursPerDay, struct tm planetDate, double surfaceGravity)
{
    TerrestrialPlanet this = (TerrestrialPlanet)malloc(sizeof(struct TERRESTRIALPLANET));
    if (this == NULL)
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    this->super = CreatePlanet(name, hoursPerDay, planetDate, 0);
    this->surfaceGravity = surfaceGravity;
    this->Destroy = DestroyTerrestrialPlanet;

    return this->super;
}

double GetTerrestrialPlanetSurfaceGravity(const TerrestrialPlanet terrestrialPlanet)
{
    return terrestrialPlanet->surfaceGravity;
}

void DestroyTerrestrialPlanet(const TerrestrialPlanet terrestrialPlanet)
{
    if (terrestrialPlanet != NULL)
    {
        if (terrestrialPlanet->super != NULL)
            terrestrialPlanet->super->DestroyPlanet(terrestrialPlanet->super);

        free(terrestrialPlanet);
    }
}
