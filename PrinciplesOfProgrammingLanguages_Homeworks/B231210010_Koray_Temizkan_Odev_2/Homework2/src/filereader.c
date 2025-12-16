#include "../include/fileReader.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>  // atoi için

Human humans[1000];
int humanCount = 0;

SpaceShip spaceShips[1000];
int spaceShipCount = 0;

Planet planets[1000];
int planetCount = 0;

// Satır sonundaki '\n' temizleme
void trimNewline(char* line) {
    size_t len = strlen(line);
    if (len > 0 && line[len-1] == '\n')
        line[len-1] = '\0';
}

// Baş ve sondaki boşlukları kaldırır
void trimSpacesInPlace(char* str) {
    char *start = str;
    char *end;

    while (isspace((unsigned char)*start)) start++;

    if (start != str) {
        memmove(str, start, strlen(start)+1);
    }

    end = str + strlen(str) - 1;
    while (end >= str && isspace((unsigned char)*end)) {
        *end = '\0';
        end--;
    }
}

// Boş satır kontrolü
int isLineEmpty(const char* line) {
    for (int i=0; line[i] != '\0'; i++) {
        if (!isspace((unsigned char)line[i])) {
            return 0;
        }
    }
    return 1;
}

void ReadHumans(const char *filename)
{
    humanCount = 0;
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Failed to open file: %s\n", filename);
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        trimNewline(line);
        if (isLineEmpty(line)) continue;

        char *rest = line;
        char *token;

        char name[50] = {0};
        char ageStr[20] = {0};
        char lifetimeStr[20] = {0};
        char currentSpaceShip[50] = {0};

        token = strtok_r(rest, "#", &rest);
        if (!token) continue;
        strncpy(name, token, sizeof(name)-1);
        trimSpacesInPlace(name);

        token = strtok_r(NULL, "#", &rest);
        if (!token) continue;
        strncpy(ageStr, token, sizeof(ageStr)-1);
        trimSpacesInPlace(ageStr);

        token = strtok_r(NULL, "#", &rest);
        if (!token) continue;
        strncpy(lifetimeStr, token, sizeof(lifetimeStr)-1);
        trimSpacesInPlace(lifetimeStr);

        token = strtok_r(NULL, "#", &rest);
        if (!token) continue;
        strncpy(currentSpaceShip, token, sizeof(currentSpaceShip)-1);
        trimSpacesInPlace(currentSpaceShip);

        int age = atoi(ageStr);
        int lifetime = atoi(lifetimeStr);

        humans[humanCount] = CreateHuman(name, age, lifetime, currentSpaceShip);
        humanCount++;
    }

    fclose(file);
}

void ReadSpaceShips(const char *filename)
{
    spaceShipCount = 0;
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Failed to open file: %s\n", filename);
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        trimNewline(line);
        if (isLineEmpty(line)) continue;

        char *rest = line;
        char *token;

        char name[50] = {0};
        char departurePlanet[50] = {0};
        char arrivalPlanet[50] = {0};
        char departureDateStr[20] = {0};
        char travelHoursStr[20] = {0};

        token = strtok_r(rest, "#", &rest);
        if (!token) continue;
        strncpy(name, token, sizeof(name)-1);
        trimSpacesInPlace(name);

        token = strtok_r(NULL, "#", &rest);
        if (!token) continue;
        strncpy(departurePlanet, token, sizeof(departurePlanet)-1);
        trimSpacesInPlace(departurePlanet);

        token = strtok_r(NULL, "#", &rest);
        if (!token) continue;
        strncpy(arrivalPlanet, token, sizeof(arrivalPlanet)-1);
        trimSpacesInPlace(arrivalPlanet);

        token = strtok_r(NULL, "#", &rest);
        if (!token) continue;
        strncpy(departureDateStr, token, sizeof(departureDateStr)-1);
        trimSpacesInPlace(departureDateStr);

        token = strtok_r(NULL, "#", &rest);
        if (!token) continue;
        strncpy(travelHoursStr, token, sizeof(travelHoursStr)-1);
        trimSpacesInPlace(travelHoursStr);

        struct tm departureDate = parseDate(departureDateStr);
        int travelHours = atoi(travelHoursStr);

        spaceShips[spaceShipCount] = CreateSpaceShip(name, departurePlanet, arrivalPlanet, departureDate, travelHours);
        spaceShipCount++;
    }

    fclose(file);
}

void ReadPlanets(const char *filename)
{
    planetCount = 0;
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Failed to open file: %s\n", filename);
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        trimNewline(line);
        if (isLineEmpty(line)) continue;

        char *rest = line;
        char *token;

        char name[50] = {0};
        char typeStr[10] = {0};
        char hoursPerDayStr[20] = {0};
        char planetDateStr[20] = {0};

        token = strtok_r(rest, "#", &rest);
        if (!token) continue;
        strncpy(name, token, sizeof(name)-1);
        trimSpacesInPlace(name);

        token = strtok_r(NULL, "#", &rest);
        if (!token) continue;
        strncpy(typeStr, token, sizeof(typeStr)-1);
        trimSpacesInPlace(typeStr);

        token = strtok_r(NULL, "#", &rest);
        if (!token) continue;
        strncpy(hoursPerDayStr, token, sizeof(hoursPerDayStr)-1);
        trimSpacesInPlace(hoursPerDayStr);

        token = strtok_r(NULL, "#", &rest);
        if (!token) continue;
        strncpy(planetDateStr, token, sizeof(planetDateStr)-1);
        trimSpacesInPlace(planetDateStr);

        int type = atoi(typeStr);
        int hoursPerDay = atoi(hoursPerDayStr);
        struct tm planetDate = parseDate(planetDateStr);

        switch (type)
        {
            case 0:
                planets[planetCount] = (Planet)CreateTerrestrialPlanet(name, hoursPerDay, planetDate, 9.81);
                break;
            case 1:
                planets[planetCount] = (Planet)CreateGasPlanet(name, hoursPerDay, planetDate, 50000.0);
                break;
            case 2:
                planets[planetCount] = (Planet)CreateIceGiantPlanet(name, hoursPerDay, planetDate, -180.0);
                break;
            case 3:
                planets[planetCount] = (Planet)CreateDwarfPlanet(name, hoursPerDay, planetDate, 1500.0);
                break;
            default:
                printf("Bilinmeyen gezegen türü: %d\n", type);
                continue;
        }

        planetCount++;
    }

    fclose(file);
}
