#include "NavigationManager.h"

unsigned int *buildingBindCells;
void UpdatePathfinding()
{
    UpdateAllCells();
    for (unsigned int i = 0; i < currentUnitCount; ++i)
    {
        SetCellWeight(GetUnitBindCellId(i), CELL_NO_WALKABLE);
    }
    GetBuilidingBindCellsIndex(&buildingBindCells);
    for (unsigned int i = 0; i < 4; ++i)
    {
        SetCellWeight(buildingBindCells[i], CELL_NO_WALKABLE);
    }
    for (unsigned int i = 0; i < currentScrapCount; ++i)
    {
        SetCellWeight(GetScrapBindCell(i), CELL_NO_WALKABLE);
    }
    for (unsigned int i = 0; i < currentBonkersCount; ++i)
    {
        SetCellWeight(GetBonkerBindCell(i), CELL_NO_WALKABLE);
    }
}