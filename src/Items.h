#pragma once

#include "AstarNavigation.h"


typedef struct
{
    Vector3 position;
    float timeToLoot;
    unsigned int bindCell;
    char isAnyoneBind;
}loot;

extern unsigned int currentScrapCount;
unsigned int GetScrapBindCell(unsigned int id);
void GetScrapColldier(unsigned int id, BoundingBox *collider);
char IsScrapBind(unsigned int id);
char LootingScrap(unsigned int id, float delta);
void RemoveScrap(unsigned int id);
void UnbindScrap(unsigned int id);
void BindScrap(unsigned int id);
void GenerateNewScrap();
void DrawScrap();