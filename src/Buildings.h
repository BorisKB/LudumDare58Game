#pragma once

#include "AstarNavigation.h"
#include "Loader.h"
typedef struct
{
    Vector3 centeredPosition;
    Vector3 creationPosition;
    Vector3 positiontoDelivery;
    float size;
    float timer;
    float timeToSpawnUnit;
    float timeToPackageScrap;
    int scrapInBaseCount;
    int winScrapCount;
    unsigned int cellsbind[4];
}Building;

extern char isBuildingSelected;
int GetScrapInBuildingCount();
int GetWinScrapCountInBuilding();
float GetTimeToSpawnUnit();
Vector3 GetPositionToDelivery();
Vector3 GetBuildingPosition();
char IsBuildingCanSpawnUnit();
char PackageScrapInBuilding(float delta, char scrapType);
void GetBuildingCollider(BoundingBox *collider);
void GetBuilidingBindCellsIndex(unsigned int **bindCells);
void BuildingInit(void (*SpawnUnitFunction)(Vector3 position));
void SpawnUnit();
void UpdateBuilding(float delta);
void DrawBuilding();