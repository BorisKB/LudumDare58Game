#include "Unit.h"
#define MAX_UNITS 100
Unit allUnits[MAX_UNITS];
int currentUnitCount = 0;
void CreateUnit()
{  
    if(currentUnitCount >= 100) return;
    currentUnitCount++;
    allUnits[currentUnitCount-1] = (Unit){
        .position = {0,0,0},
        .color = {GetRandomValue(0,255),GetRandomValue(0,255),GetRandomValue(0,255),255},
        .path = {0,0}
    };
}
void SetUnitPath(unsigned int id, Vector3 pos)
{
    allUnits[id].path.isPathReady = 1;
    allUnits[id].path.currentPath = 0;
    allUnits[id].path.pathCount = 0;
    CalculatePath(allUnits[id].position, pos, &allUnits[id].path);
}
void DrawUnit(unsigned int id)
{
    DrawCube((Vector3){allUnits[id].position.x, allUnits[id].position.y, allUnits[id].position.z}, 0.5f,1.0f,0.5f,allUnits[id].color);
}
void UpdateUnit(unsigned int id, float delta)
{
    //SetTest(allUnits[id].position);
    if(allUnits[id].path.isPathReady == 0) return;

    static Vector3 cellPos;
    cellPos = GetCellPositionByIndex(allUnits[id].path.path[allUnits[id].path.currentPath]);
    if(GetCellStatus(allUnits[id].path.path[allUnits[id].path.currentPath]) == 0)
    {
        SetUnitPath(id, GetCellPositionByIndex(allUnits[id].path.path[allUnits[id].path.pathCount-1]));
    }
    if(Vector3DistanceSqr(allUnits[id].position, cellPos) >= 0.01f)
    {
        Vector3 direction = Vector3Normalize(Vector3Subtract(cellPos,allUnits[id].position));
        direction = Vector3Scale(direction, delta * 1);
        allUnits[id].position = Vector3Add(allUnits[id].position, direction); 
    }
    else
    {
        if(allUnits[id].path.currentPath < allUnits[id].path.pathCount-1)
        {
            allUnits[id].path.currentPath ++;
        }
        else
        {
            allUnits[id].path.isPathReady = 0;
            allUnits[id].position = GetCellPositionByIndex(allUnits[id].path.path[allUnits[id].path.currentPath]);
        }
    }
}
void DrawSelectedUnitPath(unsigned int id)
{
    if(allUnits[id].path.isPathReady == 0) return;
    for(unsigned int i = allUnits[id].path.currentPath; i < allUnits[id].path.pathCount; ++i)
    {
        DrawCube(GetCellPositionByIndex(allUnits[id].path.path[i]),CELL_SIZE,0.2f,CELL_SIZE, PURPLE);
    }
    DrawCube(GetCellPositionByIndex(allUnits[id].path.path[allUnits[id].path.pathCount-1]),CELL_SIZE,0.2f,CELL_SIZE, RED);
}
void DrawUnitsInfo()
{
    DrawText(TextFormat("units count %i", currentUnitCount), 10,10,20,GREEN);
}
void DrawUnits()
{
    for(unsigned int i = 0; i < currentUnitCount; ++i)
    {
        DrawUnit(i);
    }
}
void UpdateUnits(float delta)
{
    for(unsigned int i = 0; i < currentUnitCount; ++i)
    {
        UpdateUnit(i, delta);
    }
}