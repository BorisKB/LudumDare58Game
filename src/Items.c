#include "Items.h"
#define MAX_SCRAP 10
loot scrap[MAX_SCRAP];
unsigned int currentScrapCount = 0;
unsigned int GetScrapBindCell(unsigned int id)
{
    return scrap[id].bindCell;
}
void GetScrapColldier(unsigned int id, BoundingBox *collider)
{
    collider->min = (Vector3){-0.5f +scrap[id].position.x,-0.5f+scrap[id].position.y,-0.5f+scrap[id].position.z};
    collider->max = (Vector3){ 0.5f +scrap[id].position.x, 0.5f+scrap[id].position.y, 0.5f+scrap[id].position.z};
}
char LootingScrap(unsigned int id, float delta)
{   
    scrap[id].timeToLoot -= delta;
    if(scrap[id].timeToLoot <= 0)
    {
        RemoveScrap(id);
        return 1;
    }
    return 0;
}
char IsScrapBind(unsigned int id)
{
    if(scrap[id].isAnyoneBind == 0) return 0;
    return 1;
}
void UnbindScrap(unsigned int id)
{
    scrap[id].isAnyoneBind = 0;
}
void BindScrap(unsigned int id)
{
    if(scrap[id].isAnyoneBind == 1)
    {
        TraceLog(LOG_ERROR,"scrap is already bind");
        return;
    }
    scrap[id].isAnyoneBind = 1;
}
void RemoveScrap(unsigned int id)
{
    if(currentScrapCount == 0) return;
    if(id == currentScrapCount-1)currentScrapCount --;
    else
    {
        currentScrapCount --;
        scrap[id] = scrap[currentScrapCount];
    }
}
void GenerateNewScrap()
{
    static int base = CELLS_COUNT_SQR * CELL_SIZE / 2.0f;
    if(currentScrapCount < MAX_SCRAP)
    {
        scrap[currentScrapCount] = (loot)
        {
            .position = {GetRandomValue(-base, base), 0, GetRandomValue(-base,base)},
            .timeToLoot = 1.0f,
            .isAnyoneBind = 0,
        };
        scrap[currentScrapCount].bindCell = ReturnIndexCellByPosition(scrap[currentScrapCount].position);
        scrap[currentScrapCount].position = GetCellPositionByIndex(scrap[currentScrapCount].bindCell);
        currentScrapCount ++;
    }
}
void DrawScrap()
{
    for (unsigned int i = 0; i < currentScrapCount; ++i)
    {
        DrawCube(scrap[i].position, 0.25f,0.25f,0.25f, BLACK);
    }
}