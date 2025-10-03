#pragma once

#include "AstarNavigation.h"
typedef struct 
{
    Vector3 position;
    Color color;
    PathData path;
}Unit;
void SetUnitPath(unsigned int id, Vector3 pos);
void DrawUnitsInfo();
void DrawSelectedUnitPath(unsigned int id);
void CreateUnit();
void DrawUnits();
void UpdateUnits(float delta);