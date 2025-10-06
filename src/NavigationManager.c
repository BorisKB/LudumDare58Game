#include "NavigationManager.h"

unsigned int *buildingBindCells;
void UpdatePathfinding()
{
    UpdateAllCells();
    for (unsigned int i = 0; i < currentUnitCount; ++i)
    {
        if(GetUnitBindCellId(i) > 100000)
        {
            TraceLog(LOG_INFO,"SADASD");
        }
        SetCellWeight(GetUnitBindCellId(i), CELL_NO_WALKABLE);
    }
    GetBuilidingBindCellsIndex(&buildingBindCells);
    for (unsigned int i = 0; i < 4; ++i)
    {
        if(buildingBindCells[i] > 100000)
        {
            TraceLog(LOG_INFO,"SADASD");
        }
        SetCellWeight(buildingBindCells[i], CELL_NO_WALKABLE);
    }
    for (unsigned int i = 0; i < currentScrapCount; ++i)
    {
        if(GetScrapBindCell(i) > 100000)
        {
            TraceLog(LOG_INFO,"SADASD");
        }
        SetCellWeight(GetScrapBindCell(i), CELL_NO_WALKABLE);
    }
    for (unsigned int i = 0; i < currentBonkersCount; ++i)
    {
        if(GetBonkerBindCell(i) > 100000)
        {
            TraceLog(LOG_INFO,"SADASD");
        }
        SetCellWeight(GetBonkerBindCell(i), CELL_NO_WALKABLE);
    }
}