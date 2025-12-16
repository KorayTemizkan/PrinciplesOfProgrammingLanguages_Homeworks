/** 
* 
* @KorayTemizkan
* koray.temizkan@ogr.sakarya.edu.tr 
* @17.05.2025 
* <p> 
* Uzay aracı başlık dosyası
* </p> 
*/ 

#ifndef SPACESHIP_H
#define SPACESHIP_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//typedef enum Bool {false, true} boolean;

struct SPACESHIP
{
    char name[50];
    char departurePlanet[50];
    char arrivalPlanet[50];
    struct tm departureDate;
    struct tm arrivalDate;
    char status[20];
    int remainingHours;

    const char* (*GetSpaceshipName)(struct SPACESHIP*);

    const char* (*GetDeparturePlanet)(struct SPACESHIP*);
    const char* (*GetArrivalPlanet)(struct SPACESHIP*);

    struct tm (*GetDepartureDate)(struct SPACESHIP*);
    void (*SetArrivalDate)(struct SPACESHIP*, struct tm);
    struct tm (*GetArrivalDate)(struct SPACESHIP*);

    int (*GetRemainingHours)(struct SPACESHIP*);
    void (*SetRemainingHours)(struct SPACESHIP*, int);

    const char* (*GetStatus)(struct SPACESHIP*);
    void (*SetStatus)(struct SPACESHIP*, const char*);

    void (*DestroySpaceShip)(struct SPACESHIP*);
    void (*PrintSpaceshipInfo)(struct SPACESHIP*);
};
typedef struct SPACESHIP* SpaceShip;

SpaceShip CreateSpaceShip(const char* name, const char* departurePlanet, const char* arrivalPlanet, struct tm departureDate, int travelHours);

const char* GetSpaceshipName(const SpaceShip ship);

const char* GetDeparturePlanet(const SpaceShip ship);
const char* GetArrivalPlanet(const SpaceShip ship);

struct tm GetDepartureDate(const SpaceShip ship);
struct tm GetArrivalDate(const SpaceShip ship);
void SetArrivalDate(SpaceShip ship, struct tm arrivalDate);

int GetRemainingHours(const SpaceShip ship);
void SetRemainingHours(SpaceShip ship, int remainingHours);

const char* GetStatus(const SpaceShip ship);
void SetStatus(SpaceShip ship, const char* status);

void DestroySpaceShip(SpaceShip ship);

void PrintSpaceshipInfo(const SpaceShip ship);
#endif