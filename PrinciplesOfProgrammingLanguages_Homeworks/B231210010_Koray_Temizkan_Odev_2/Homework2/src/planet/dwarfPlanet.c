/** 
* 
* @KorayTemizkan
* koray.temizkan@ogr.sakarya.edu.tr 
* @17.05.2025 
* <p> 
* Cüce gezegenin kaynak dosyası
* </p> 
*/ 

#include "../../include/planet/dwarfPlanet.h"

// DwarfPlanet nesnesi oluşturur
DwarfPlanet CreateDwarfPlanet(const char* name, int hoursPerDay, struct tm planetDate, double radius)
{
    DwarfPlanet this = (DwarfPlanet)malloc(sizeof(struct DWARFPLANET));
    if (this == NULL)
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    this->super = CreatePlanet(name, hoursPerDay, planetDate, 3);
    this->radius = radius;
    this->Destroy = DestroyDwarfPlanet;

    return this->super;
}

// Radius değerini döndürür
double GetDwarfPlanetRadius(const DwarfPlanet dwarfPlanet)
{
    return dwarfPlanet->radius;
}

// Nesneyi yok eder
void DestroyDwarfPlanet(const DwarfPlanet dwarfPlanet)
{
    if (dwarfPlanet != NULL)
    {
        if (dwarfPlanet->super != NULL)
            dwarfPlanet->super->DestroyPlanet(dwarfPlanet->super);

        free(dwarfPlanet);
    }
}
