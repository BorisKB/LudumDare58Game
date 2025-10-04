#include "Buildings.h"

Building building = {.centeredPosition = {0,0,0}, .creationPosition = {3,0,0}, .positiontoDelivery = {0,0,2}, .size = 0.5f, .timer = 5.0f};

char isBuildingSelected = 0;
void (*SpawnFunction)(Vector3 position);
void SpawnUnit()
{
    SpawnFunction(building.creationPosition);
}
Vector3 GetPositionToDelivery()
{
    return building.positiontoDelivery;
}
char PackageScrapInBuilding(float delta)
{
    building.timer -= delta;
    if(building.timer <= 0)
    {
        building.timer = 5.0f;
        return 1;
    }
    return 0;
}
void BuildingInit(void (*SpawnUnitFunction)(Vector3 position))
{
    ReturnAllTouchedCellsIndex(building.centeredPosition, building.size, building.cellsbind);
    SpawnFunction = SpawnUnitFunction;
}
void GetBuildingCollider(BoundingBox *collider)
{
    collider->min = (Vector3){-building.size +building.centeredPosition.x,-building.size+building.centeredPosition.y,-building.size+building.centeredPosition.z};
    collider->max = (Vector3){ building.size +building.centeredPosition.x, building.size+building.centeredPosition.y, building.size+building.centeredPosition.z};
}
void GetBuilidingBindCellsIndex(unsigned int **bindCells)
{
    *bindCells = building.cellsbind;
}
void DrawBuilding()
{
    DrawCube(building.centeredPosition, building.size*2,2,building.size*2, DARKGREEN);
    DrawSphere(building.creationPosition, 0.1f, RED);
    DrawSphere(building.positiontoDelivery, 0.1f, GREEN);
    if(isBuildingSelected == 1) DrawCircle3D(building.centeredPosition,building.size*2,(Vector3){1,0,0}, 90, WHITE);
}
