#include "Items.h"
#define MAX_SCRAP 50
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
char LootingScrap(unsigned int id, float delta, char *placeForScrap)
{   
    scrap[id].timeToLoot -= delta;
    scrap[id].timeToShowInfo = 5.0f;
    if(scrap[id].timeToLoot <= 0)
    {
        *placeForScrap = scrap[id].scrapType;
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
        if(scrap[currentScrapCount].isAnyoneBind == 1)
        {
            TraceLog(LOG_ERROR,"reaplaced scrap tht bind");
            UnbindScrap(currentScrapCount);
        }
        scrap[id] = scrap[currentScrapCount];
    }
}
void GenerateNewScrap(char newScrapType, Vector3 position)
{
    if(currentScrapCount < MAX_SCRAP)
    {
        scrap[currentScrapCount] = (loot)
        {
            .position = position,
            .timeToLoot = 2.0f,
            .isAnyoneBind = 0,
            .angle = GetRandomValue(0,360),
            .scrapType = newScrapType
        };
        scrap[currentScrapCount].bindCell = ReturnIndexCellByPosition(scrap[currentScrapCount].position);
        scrap[currentScrapCount].position = GetCellPositionByIndex(scrap[currentScrapCount].bindCell);
        currentScrapCount ++;
    }
}
void UpdateScrap(float delta)
{
    for (unsigned int i = 0; i < currentScrapCount; ++i)
    {
        if(scrap[i].timeToShowInfo > 0)
        {
            scrap[i].timeToShowInfo -= delta;
        }
    }
}
void DrawScrapUI()
{
    for (unsigned int i = 0; i < currentScrapCount; ++i)
    {
        if(scrap[i].timeToShowInfo > 0 || showAllInfo == 1)
        {
            Vector2 pos;
            //DrawSomthing
            pos = GetWorldToScreen(scrap[i].position, camera);
            pos.x = pos.x / screen_width *640;
            pos.y = pos.y / screen_height * 360;
            pos.y -= 15;
            DrawRectangle(pos.x-(15/2), pos.y, 15, 3, DARKGRAY);
            DrawRectangle(pos.x-(15/2), pos.y, 15*scrap[i].timeToLoot/2.0f, 3, WHITE);
        }
    }
}
void DrawScrap()
{
    for (unsigned int i = 0; i < currentScrapCount; ++i)
    {
        DrawModelEx((scrap[i].scrapType == 1 ? scrapModel : scrapWinModel), scrap[i].position, (Vector3){0,1,0}, scrap[i].angle, (Vector3){0.25f,0.25f,0.25f}, WHITE);
    }
}