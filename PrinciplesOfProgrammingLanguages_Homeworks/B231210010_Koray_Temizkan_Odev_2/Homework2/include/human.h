/** 
* 
* @KorayTemizkan
* koray.temizkan@ogr.sakarya.edu.tr 
* @17.05.2025 
* <p> 
* İnsan başlık dosyası
* </p> 
*/ 
#ifndef HUMAN_H
#define HUMAN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct HUMAN
{
    char *name;
    int age;
    double lifetime;
    char currentSpaceShip[50];
    char currentPlanetName[50];  // bu alanı ekle


    // GETTER fonksiyonları (veri değiştirmez)
    const char* (*GetHumanName)(const struct HUMAN*);
    int (*GetAge)(const struct HUMAN*);
    double (*GetLifeTime)(const struct HUMAN*);
    const char* (*GetCurrentSpaceShip)(const struct HUMAN*);
    void (*SetCurrentSpaceShip)(struct HUMAN*, const char*);

    const char* (*GetCurrentPlanet)(const struct HUMAN*);
    void (*SetCurrentPlanet)(struct HUMAN*, const char*);
    // SETTER ve yok edici fonksiyonlar (veri değiştirir)
    void (*SetLifeTime)(struct HUMAN*, int);
    void (*DestroyHuman)(struct HUMAN*);

    void (*PrintHumanInfo)(const struct HUMAN*);
};
typedef struct HUMAN* Human;

// Constructor
Human CreateHuman(const char* name, int age, int lifetime, const char* currentSpaceShip);

// GETTER fonksiyonları (const parametre)
const char* GetHumanName(const Human human);
int GetAge(const Human human);
double GetLifeTime(const Human human);
const char* GetCurrentSpaceShip(const Human human);
void SetCurrentSpaceShip(Human human, const char* shipName);

const char* GetCurrentPlanet(const Human human);
void SetCurrentPlanet(Human human, const char* currentPlanetName);

// SETTER ve yok edici
void SetLifeTime(Human human, int kalan_omur);
void DestroyHuman(Human human);

void PrintHumanInfo(const Human human);

#endif