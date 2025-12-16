/** 
* 
* @KorayTemizkan
* koray.temizkan@ogr.sakarya.edu.tr 
* @17.05.2025 
* <p> 
* Zaman işlemlerinin başlık dosyası
* </p> 
*/ 
#ifndef TIME_H
#define TIME_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "planet/planet.h"

// Yaşlanma faktörünü gezegen türüne göre döndüren fonksiyon
double GetAgeFactor(Planet planet);

// Kişinin yaşını gezegenin türüne göre günceller
void UpdatePersonAge(Human *h, Planet planet);

// Gerçek takvimle uyumlu olarak bir saat ilerletir
void AdvanceOneHour();

// Kişi verisini tarih formatında çözer
struct tm parseDate(const char *dateString);

void CalculateArrivalDate(SpaceShip ship);
#endif