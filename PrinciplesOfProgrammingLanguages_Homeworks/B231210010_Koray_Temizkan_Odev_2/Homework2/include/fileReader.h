#ifndef FILEREADER_H
#define FILEREADER_H

#ifdef __cplusplus
extern "C" {
#endif

#include "human.h"
#include "spaceship.h"
#include "planet/planet.h"
#include "planet/terrestrialPlanet.h"
#include "planet/gasPlanet.h"
#include "planet/iceGiantPlanet.h"
#include "planet/dwarfPlanet.h"
#include "my_time.h"

#include <stdio.h>
#include <stdlib.h>

// Global listeler
extern Human humans[1000];
extern int humanCount;

extern SpaceShip spaceShips[1000];
extern int spaceShipCount;

extern Planet planets[1000];
extern int planetCount;

// Dosya okuma fonksiyonları
void ReadHumans(const char* filename);
void ReadSpaceShips(const char* filename);
void ReadPlanets(const char* filename);

// Yardımcı fonksiyonlar
void trimNewline(char* line);
void trimSpacesInPlace(char* str);
int isLineEmpty(const char* line);

#ifdef __cplusplus
}
#endif

#endif // FILEREADER_H
