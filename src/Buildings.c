#include "Buildings.h"

#define SCRAP_TO_SPAWN_UNIT 2
Building building = {.centeredPosition = {0,0.01f,0}, .creationPosition = {0.5f,0,0}, .positiontoDelivery = {0,0,0.5f}, .size = 0.5f, .timer = 5.0f, .timeToPackageScrap = 5.0f, .timeToSpawnUnit = -1, .scrapInBaseCount = 10};

char currentAnimation = 0;
float currentFrame =0;
char isBuildingSelected = 0;
void (*SpawnFunction)(Vector3 position);
void SpawnUnit()
{
    if(IsBuildingCanSpawnUnit() == 1)
    {
        building.timeToSpawnUnit = 5.0f;
        currentAnimation = 1;
        building.scrapInBaseCount -=SCRAP_TO_SPAWN_UNIT;
    }
}
int GetScrapInBuildingCount()
{
    return building.scrapInBaseCount;
}
int GetWinScrapCountInBuilding()
{
    return building.winScrapCount;
}
Vector3 GetPositionToDelivery()
{
    return building.positiontoDelivery;
}
Vector3 GetBuildingPosition()
{
    return building.centeredPosition;
}
char IsBuildingCanSpawnUnit()
{
    if (building.scrapInBaseCount >= SCRAP_TO_SPAWN_UNIT && building.timeToSpawnUnit <= 0) {
        return 1;
    }
    return 0;
}
char PackageScrapInBuilding(float delta, char scrapType)
{
    building.timeToPackageScrap -= delta;
    currentAnimation = 1;
    if(building.timeToPackageScrap <= 0)
    {
        building.timeToPackageScrap = 5.0f;
        if(scrapType == 1)
            building.scrapInBaseCount++;
        else
            building.winScrapCount ++;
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
void UpdateBuilding(float delta)
{
    currentFrame += delta * 60;
    if(currentFrame >= buildingsAnimation[currentAnimation].frameCount) currentFrame = 0;
    if(building.timeToSpawnUnit <= 0) 
    {
        if(building.timeToPackageScrap >= 5.0f)
        {
            currentAnimation = 0;
        }
        return;
    }
    building.timeToSpawnUnit -= delta;
    if(building.timeToSpawnUnit <= 0)
    {
        
        SpawnFunction(building.creationPosition);
    }
}
void DrawBuldingInfo()
{
    DrawText(TextFormat("scrap : %i \ntime: %0.2f \ncan spawn: %i", building.scrapInBaseCount, building.timeToSpawnUnit, IsBuildingCanSpawnUnit()),200,10,10,BLUE);
}
void DrawBuilding()
{
    UpdateModelAnimation(buildingModel, buildingsAnimation[currentAnimation], (int)currentFrame);
    DrawModelEx(buildingModel, building.centeredPosition, (Vector3){0,1,0}, 90, (Vector3){0.25f,0.25f,0.25f}, WHITE);
    DrawSphere(building.creationPosition, 0.1f, RED);
    DrawSphere(building.positiontoDelivery, 0.1f, GREEN);
    if(isBuildingSelected == 1) DrawCircle3D(building.centeredPosition,building.size*2,(Vector3){1,0,0}, 90, WHITE);
}
