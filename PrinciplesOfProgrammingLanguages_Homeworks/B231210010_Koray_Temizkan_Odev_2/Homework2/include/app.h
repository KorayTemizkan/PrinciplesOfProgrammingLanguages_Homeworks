/** 
* 
* @KorayTemizkan
* koray.temizkan@ogr.sakarya.edu.tr 
* @17.05.2025 
* <p> 
* Ana programın başlık dosyası
* </p> 
*/ 
#ifndef APP_H
#define APP_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h> // clock() fonksiyonu için
#include "spaceShip.h"

// Fonksiyon bildirimi
void Clear(void);                        // Ekranı temizleme fonksiyonu
int isSimulationFinished(void);           // Simülasyonun bitip bitmediğini kontrol etme fonksiyonu
void CalculateArrivalDate(SpaceShip s);

#endif
