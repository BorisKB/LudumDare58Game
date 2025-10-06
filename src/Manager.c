#include "Manager.h"


void GenerateWorld(int winScrapCount, int chanceSpawnBonker)
{
    static int base = CELLS_COUNT_SQR * CELL_SIZE / 2.0f;
    Vector3 pos;
    BuildingInit(&CreateUnit);
    for(int i = 0; i < winScrapCount*4; ++i)
    {
        pos = (Vector3){GetRandomValue(-base+1,base-1),0,GetRandomValue(-base+1,base-1)};
        GenerateNewScrap(1, pos);
    }
    for(int i = 0; i < winScrapCount; ++i)
    {
        pos.x = GetRandomValue(base/2, base-3.0f) * (GetRandomValue(0,1) == 0 ? -1 : 1);
        pos.z = GetRandomValue(base/2, base-3.0f) * (GetRandomValue(0,1) == 0 ? -1 : 1);
        GenerateNewScrap(2, pos);
        if(GetRandomValue(1,chanceSpawnBonker) == 1)
        {
            pos = GetCellPositionByIndex(GetFreeNeighborCell(ReturnIndexCellByPosition(pos)));
            pos.x += (GetRandomValue(0,10)/10.0f) * (GetRandomValue(0,1) == 0 ? -1 : 1);

            float v = (GetRandomValue(0,10)/10.0f) * (GetRandomValue(0,1) == 0 ? -1 : 1);
            if(v > 0 && v < 0.7f) v = 1.5f;
            pos.z += v;
            CreateBonker(pos);
        }
    }
    CreateUnit((Vector3){3,0,0});
}
void UpdateManager()
{
    if(GetWinScrapCountInBuilding() == 3)
    {
        isMenuOpen = 1;
        isWin = 1;
    }
}
