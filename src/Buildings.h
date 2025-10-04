#pragma once

#include "AstarNavigation.h"

typedef struct
{
    Vector3 centeredPosition;
    Vector3 creationPosition;
    Vector3 positiontoDelivery;
    float size;
    float timer;
    unsigned int cellsbind[4];
}Building;

extern char isBuildingSelected;
Vector3 GetPositionToDelivery();
char PackageScrapInBuilding(float delta);
void GetBuildingCollider(BoundingBox *collider);
void GetBuilidingBindCellsIndex(unsigned int **bindCells);
void BuildingInit(void (*SpawnUnitFunction)(Vector3 position));
void SpawnUnit();
void DrawBuilding();