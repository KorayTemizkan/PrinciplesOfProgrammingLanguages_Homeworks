/** 
* 
* @KorayTemizkan
* koray.temizkan@ogr.sakarya.edu.tr 
* @17.05.2025 
* <p> 
* İnsan kaynak dosyası
* </p> 
*/
#include "../include/human.h"

const char* GetHumanName(const Human human)
{
    return human->name;
}

int GetAge(const Human human)
{
    return human->age;
}

double GetLifeTime(const Human human)
{
    return human->lifetime;
}

const char* GetCurrentSpaceShip(const Human human)
{
    return human->currentSpaceShip;
}

void SetCurrentSpaceShip(Human human, const char* shipName)
{
    strncpy(human->currentSpaceShip, shipName, sizeof(human->currentSpaceShip) - 1);
    human->currentSpaceShip[sizeof(human->currentSpaceShip) - 1] = '\0';
}

void SetLifeTime(Human human, int lifetime)
{
    human->lifetime = lifetime;
}

void DestroyHuman(Human human)
{
    if (human != NULL)
    {
        free(human);
    }
}

const char* GetCurrentPlanet(const Human human)
{
    return human->currentPlanetName;
}

void SetCurrentPlanet(Human human, const char* currentPlanetName)
{
    // Güvenli kopyalama, taşmayı önlemek için
    strncpy(human->currentPlanetName, currentPlanetName, sizeof(human->currentPlanetName) - 1);

    // Son karakteri null karakter yap (güvenlik)
    human->currentPlanetName[sizeof(human->currentPlanetName) - 1] = '\0';
}


Human CreateHuman(const char* name, int age, int lifetime, const char* currentSpaceShip)
{
    Human this = (Human)malloc(sizeof(struct HUMAN));
    if (this == NULL)
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    this->name = malloc(strlen(name) + 1);  // +1 for '\0'
    if (this->name == NULL)
    {
        printf("Memory allocation failed for planet name!\n");
        free(this);
        return NULL;
    }
    
    strcpy(this->name, name);
    this->age = age;
    this->lifetime = lifetime;

    strncpy(this->currentSpaceShip, currentSpaceShip, sizeof(this->currentSpaceShip) - 1);
    this->currentSpaceShip[sizeof(this->currentSpaceShip) - 1] = '\0';

    // Fonksiyon pointer'larını atama
    this->GetHumanName = GetHumanName;
    this->GetAge = GetAge;
    this->GetLifeTime = GetLifeTime;
    this->GetCurrentSpaceShip = GetCurrentSpaceShip;
    this->SetLifeTime = SetLifeTime;
    this->DestroyHuman = DestroyHuman;
    this->SetCurrentSpaceShip = SetCurrentSpaceShip;
    this->SetCurrentPlanet = SetCurrentPlanet;

    this->GetCurrentPlanet = GetCurrentPlanet;

    this->PrintHumanInfo = PrintHumanInfo;

    return this;
}


void PrintHumanInfo(const Human human)
{
    if (human == NULL)
    {
        printf("Human is NULL.\n");
        return;
    }

    printf("   Human Information:\n");
    printf("   Name              : %s\n", human->name);
    printf("   Age               : %d\n", human->age);
    printf("   Lifetime          : %d\n", human->lifetime);
    printf("   Current SpaceShip : %s\n", human->currentSpaceShip);
    printf("   CurrentPlanet     : %s\n",human->currentPlanetName);
}
