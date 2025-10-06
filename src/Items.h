#pragma once

#include "AstarNavigation.h"
#include "Loader.h"
#include "Utils.h"
#include "Globals.h"
typedef struct 
{
    float timeToShowInfo;
}InfoSystem;
typedef struct
{
    Vector3 position;
    float timeToLoot;
    float angle;
    float timeToShowInfo;
    unsigned int bindCell;
    char isAnyoneBind;
    char scrapType;
}loot;

extern unsigned int currentScrapCount;
unsigned int GetScrapBindCell(unsigned int id);
void GetScrapColldier(unsigned int id, BoundingBox *collider);
char IsScrapBind(unsigned int id);
char LootingScrap(unsigned int id, float delta, char *placeForScrap);
void RemoveScrap(unsigned int id);
void UnbindScrap(unsigned int id);
void BindScrap(unsigned int id);
void GenerateNewScrap(char newScrapType, Vector3 position);
void UpdateScrap(float delta);
void DrawScrapUI();
void DrawScrap();