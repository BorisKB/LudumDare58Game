#include "Unit.h"

#define BACKGROUND_UNIT_COUNT_ICON (Rectangle){40,120,190,30}
#define BACKGROUND_UNIT_SHOW_INFO_ICON (Rectangle){40,150,150,10}
#define BACKGROUND_UNIT_UNSHOW_INFO_ICON (Rectangle){40,160,150,10}
#define BACKGROUND_UNIT_INFO_ICON (Rectangle){40,170,150,20}
Unit allUnits[MAX_UNITS];
int currentUnitCount = 0;
char showInitInfo = 0;
unsigned int GetUnitBindCellId(unsigned int unitId)
{
    return allUnits[unitId].bindCellId;
}
Vector3 GetUnitPosition(unsigned int unitId)
{
    return allUnits[unitId].position;
}
void RemoveUnit(unsigned int id)
{
    if(currentUnitCount == 0) return;
    if(id == currentUnitCount-1)currentUnitCount --;
    else
    {
        currentUnitCount --;
        if(allUnits[currentUnitCount].currentState == UNIT_STATE_MOVE_TO_LOOT || allUnits[currentUnitCount].currentState == UNIT_STATE_LOOTING)
        {
            UnbindScrap(allUnits[currentUnitCount].bindScrapId);
        }
        allUnits[id] = allUnits[currentUnitCount];
    }
}   
char DealDamageUnit(unsigned int id,int amount)
{
    allUnits[id].health = allUnits[id].health - amount >= 0 ? allUnits[id].health - amount : 0;
    allUnits[id].timeToShowInfo = 10;
    SetSoundPitch(bonkSound, GetRandomValue(90,110)/100.0f);
    PlaySound(bonkSound);
    if(allUnits[id].health == 0)
    {
        RemoveUnit(id);
        return 1;
    }
    return 0;
}
char IsUnitCanDoCommand(unsigned int id)
{
    if(allUnits[id].currentState == UNIT_STATE_LOOTING || allUnits[id].currentState == UNIT_STATE_PACKAGE_SCRAP)
    {
        return 0;
    }
    return 1;
}
void UnscelectAllUnits()
{
    for (unsigned int i = 0; i < currentUnitCount; ++i)
    {
        allUnits[i].isSelected = 0;
    }
}
void SelectUnit(unsigned int id)
{
    allUnits[id].isSelected = 1;
    if(GetRandomValue(0,3)>= 2)
    {
        SetSoundPitch(bipBopSound, GetRandomValue(90,110)/100.0f);
        PlaySound(bipBopSound);
    }
}
void GetUnitCollider(unsigned int id, BoundingBox *collider)
{
    collider->min = (Vector3){-0.5f +allUnits[id].position.x,-0.5f+allUnits[id].position.y,-0.5f+allUnits[id].position.z};
    collider->max = (Vector3){ 0.5f +allUnits[id].position.x, 0.5f+allUnits[id].position.y, 0.5f+allUnits[id].position.z};
}
void CreateUnit(Vector3 pos)
{  
    if(currentUnitCount >= 100) return;
    allUnits[currentUnitCount] = (Unit){
        .position = pos,
        .color = {GetRandomValue(0,255),GetRandomValue(0,255),GetRandomValue(0,255),255},
        .path = {0,0},
        .health = 100
    };
    allUnits[currentUnitCount].bindCellId = ReturnIndexCellByPosition(allUnits[currentUnitCount].position);
    allUnits[currentUnitCount].position = GetCellPositionByIndex(allUnits[currentUnitCount].bindCellId);
    currentUnitCount++;
}
void SetUnitPath(unsigned int id, Vector3 pos)
{
    allUnits[id].path.isPathReady = 1;
    allUnits[id].path.currentPath = 0;
    allUnits[id].path.pathCount = 0;
    CalculatePath(allUnits[id].position, pos, &allUnits[id].path);
}
void CheckBindScrap(unsigned int id)
{
    for(unsigned int i = 0; i < currentUnitCount; ++i)
    {
        if(i == id) continue;
        if((allUnits[i].currentState == UNIT_STATE_MOVE_TO_LOOT || allUnits[i].currentState == UNIT_STATE_LOOTING)
        && allUnits[i].bindScrapId == currentScrapCount)
        {
            allUnits[i].bindScrapId = allUnits[id].bindScrapId;
        }
    }
}
void SetUnitCommandLoot(unsigned int id, unsigned int scrapId)
{
    if(allUnits[id].isHaveScrap > 0) return;
    if(allUnits[id].currentState == UNIT_STATE_MOVE_TO_LOOT)
    {
        UnbindScrap(allUnits[id].bindScrapId);
    }
    unsigned int cellDestinationId = GetFreeNeighborCell(GetScrapBindCell(scrapId));
    if(cellDestinationId >= 20000) 
    {TraceLog(LOG_ERROR, "Unit cant find path to loot"); return;}
    BindScrap(scrapId);
    allUnits[id].bindScrapId = scrapId;
    allUnits[id].currentState = UNIT_STATE_MOVE_TO_LOOT;
    SetUnitPath(id, GetCellPositionByIndex(cellDestinationId));
}
void SetUnitCommandMove(unsigned int id, Vector3 pos)
{
    if(allUnits[id].currentState == UNIT_STATE_MOVE_TO_LOOT)
    {
        UnbindScrap(allUnits[id].bindScrapId);
    }
    allUnits[id].currentState = UNIT_STATE_MOVE;
    SetUnitPath(id, pos);
}
void DrawUnit(unsigned int id)
{
    Vector3 pos = allUnits[id].position;
    DrawModelEx(unitModel, pos,(Vector3){0,1,0}, allUnits[id].angle, (Vector3){0.25f,0.25f,0.25f}, WHITE);
    pos.y +=0.1f;
    if(allUnits[id].isSelected == 1) DrawCircle3D(pos, 0.5f,(Vector3){1,0,0}, 90, WHITE);
    if(allUnits[id].isHaveScrap > 0)
    {
        pos.y += 1;
        DrawModelEx((allUnits[id].isHaveScrap == 1 ? scrapModel : scrapWinModel),pos,(Vector3){0,1,0}, allUnits[id].angle, (Vector3){0.2f,0.2f,0.2f}, WHITE);
    }
    DrawCylinder(allUnits[id].position, 0.2f, 0.3f, 0.1f, 8, SHADOW_COLOR);
}
void UnitActionUpdate(unsigned int id, float delta)
{
    if(allUnits[id].currentState == UNIT_STATE_IDLE)
    {
        allUnits[id].currentAnimation = 0;
        if(allUnits[id].isHaveScrap > 0)
        {
            allUnits[id].currentState = UNIT_STATE_DELIVERY_TO_BASE;
            SetUnitPath(id, GetPositionToDelivery());
            if(allUnits[id].path.isPathReady == 0)
            {
                unsigned int freeCell = GetFreeNeighborCell(ReturnIndexCellByPosition(GetPositionToDelivery()));
                SetUnitPath(id, GetCellPositionByIndex(freeCell));
                allUnits[id].currentState = UNIT_STATE_MOVE;
            }
        }
    }

    else if(allUnits[id].currentState == UNIT_STATE_LOOTING)
    {
         allUnits[id].currentAnimation = 2;
        Vector3 cellPos = GetCellPositionByIndex(GetScrapBindCell(allUnits[id].bindScrapId));
        Vector3 direction = Vector3Normalize(Vector3Subtract(cellPos,allUnits[id].position));
        allUnits[id].angle = AngleLerp(allUnits[id].angle,atan2f(direction.x, direction.z) * RAD2DEG,15.0f);
        if(LootingScrap(allUnits[id].bindScrapId, delta, &allUnits[id].isHaveScrap) == 1)
        {
            CheckBindScrap(id);
            allUnits[id].currentState = UNIT_STATE_DELIVERY_TO_BASE;
            SetUnitPath(id, GetPositionToDelivery());
        }
    }
    else if(allUnits[id].currentState == UNIT_STATE_PACKAGE_SCRAP)
    {
         allUnits[id].currentAnimation = 2;
        Vector3 buildingPos = GetBuildingPosition();
        Vector3 direction = Vector3Normalize(Vector3Subtract(buildingPos,allUnits[id].position));
        allUnits[id].angle = AngleLerp(allUnits[id].angle,atan2f(direction.x, direction.z) * RAD2DEG,15.0f);
        if(PackageScrapInBuilding(delta, allUnits[id].isHaveScrap) == 1)
        {
            allUnits[id].currentState = UNIT_STATE_MOVE;
            allUnits[id].isHaveScrap = 0;
            unsigned int freeCell = GetFreeNeighborCell(ReturnIndexCellByPosition(GetPositionToDelivery()));
            SetUnitPath(id, GetCellPositionByIndex(freeCell));
        }
    }
    else{
        allUnits[id].currentState = UNIT_STATE_IDLE;
        allUnits[id].currentAnimation = 0;
    }
}
void UnitMoveUpdate(unsigned int id, float delta)
{
    allUnits[id].currentAnimation = 1;
    static Vector3 cellPos;
    cellPos = GetCellPositionByIndex(allUnits[id].path.path[allUnits[id].path.currentPath]);
    if(GetCellStatus(allUnits[id].path.path[allUnits[id].path.currentPath]) == 0 && allUnits[id].path.path[allUnits[id].path.currentPath] != allUnits[id].bindCellId)
    {
        //path need changed
        TraceLog(LOG_INFO, "need new path");
        SetUnitPath(id, GetCellPositionByIndex(allUnits[id].path.path[allUnits[id].path.pathCount-1]));
        if(allUnits[id].path.isPathReady == 0)
        {
            //path not found, Check state and clear data
            switch (allUnits[id].currentState)
            {
            case UNIT_STATE_MOVE_TO_LOOT:
                UnbindScrap(allUnits[id].bindScrapId);
                allUnits[id].currentState = UNIT_STATE_IDLE;
                break;
            default:
                allUnits[id].currentState = UNIT_STATE_IDLE;
                break;
            }
        }
    }
    if(Vector3DistanceSqr(allUnits[id].position, cellPos) >= 0.01f)
    {
        //move to next point
        Vector3 direction = Vector3Normalize(Vector3Subtract(cellPos,allUnits[id].position));
        allUnits[id].angle = AngleLerp(allUnits[id].angle,atan2f(direction.x, direction.z) * RAD2DEG,15.0f);
        direction = Vector3Scale(direction, delta * 1);
        allUnits[id].position = Vector3Add(allUnits[id].position, direction); 
    }
    else
    {
        //reached point
        allUnits[id].bindCellId = allUnits[id].path.path[allUnits[id].path.currentPath];
        if(allUnits[id].path.currentPath < allUnits[id].path.pathCount-1)
        {
            //set next point
            allUnits[id].path.currentPath ++;
        }
        else
        {
            switch (allUnits[id].currentState)
            {
                case UNIT_STATE_MOVE_TO_LOOT:
                    allUnits[id].currentState = UNIT_STATE_LOOTING;
                    break;
                case UNIT_STATE_DELIVERY_TO_BASE:
                    allUnits[id].currentState = UNIT_STATE_PACKAGE_SCRAP;
                    break;
                default:
                    allUnits[id].currentState = UNIT_STATE_IDLE;
                    break;
            }
            allUnits[id].path.isPathReady = 0;
            allUnits[id].position = GetCellPositionByIndex(allUnits[id].path.path[allUnits[id].path.currentPath]);
        }
    }
}
void UpdateUnit(unsigned int id, float delta)
{
    if(allUnits[id].path.isPathReady == 0)  UnitActionUpdate(id,delta);
    else UnitMoveUpdate(id, delta);
    allUnits[id].currentFrame += delta * 60;
    if(allUnits[id].currentFrame >= unitAnimation[allUnits[id].currentAnimation].frameCount) allUnits[id].currentFrame = 0;
}
void DrawSelectedUnitPath(unsigned int id)
{
    if(allUnits[id].path.isPathReady == 0) return;
    for(unsigned int i = allUnits[id].path.currentPath; i < allUnits[id].path.pathCount; ++i)
    {
        DrawSphere(GetCellPositionByIndex(allUnits[id].path.path[i]),0.05f, BLUE);
    }
    DrawSphere(GetCellPositionByIndex(allUnits[id].path.path[allUnits[id].path.pathCount-1]),0.2f, RED);
}
const char* GetUnitStateName(UnitState state)
{
    switch (state)
    {
        case UNIT_STATE_IDLE: return "Idle";
        case UNIT_STATE_MOVE_TO_LOOT: return "Moving to Loot";
        case UNIT_STATE_LOOTING: return "Looting";
        case UNIT_STATE_DELIVERY_TO_BASE: return "Delivering to Base";
        case UNIT_STATE_PACKAGE_SCRAP: return "Packaging Scrap";
        case UNIT_STATE_MOVE: return "Moving";
        default: return "Unknown";
    }
}
static Rectangle showButton = {.x = 20, .y = 25, .width = 150, .height = 10};
char isUnitUnfoShownButtonSelected = 0;
void UpdateUnitInfoUI()
{   
    isUnitUnfoShownButtonSelected = 0;
    Vector2 mousePosition = GetMousePosition();
    mousePosition.x = mousePosition.x / screen_width * 640;
    mousePosition.y = mousePosition.y / screen_height * 360;
    if((showButton.x <= mousePosition.x && mousePosition.x <= showButton.x + showButton.width 
    && showButton.y <= mousePosition.y && mousePosition.y <= showButton.y + showButton.height))
    {
        isUnitUnfoShownButtonSelected = 1;
    }
    
}
void PressUnitInfoShowButton()
{
    if(isUnitUnfoShownButtonSelected == 1)
        showInitInfo = showInitInfo == 0 ? 1 : 0;
    showAllInfo = showInitInfo;
}
void DrawUnitsInfo()
{
    Vector2 pos = {0,0};
    DrawTextureRec(atlasTexture, BACKGROUND_UNIT_COUNT_ICON, pos,WHITE);
    //DrawRectangle(0,0,190,30,RED);
    DrawText(TextFormat("units %i", currentUnitCount), 65,5,20,WHITE);
    if(showInitInfo == 0)
    {
        pos = (Vector2){20,25};
        DrawTextureRec(atlasTexture, BACKGROUND_UNIT_SHOW_INFO_ICON, pos,isUnitUnfoShownButtonSelected == 0 ?(Color){230,230,230,255}:WHITE);
    }
    else 
    {
        pos = (Vector2){20,25};
        DrawTextureRec(atlasTexture, BACKGROUND_UNIT_UNSHOW_INFO_ICON, pos,isUnitUnfoShownButtonSelected == 0 ?(Color){230,230,230,255}:WHITE);
        pos.y += 10;
        for(unsigned int i = 0; i < currentUnitCount; ++i)
        {
            DrawTextureRec(atlasTexture, BACKGROUND_UNIT_INFO_ICON, pos,WHITE);
            const char* stateName = GetUnitStateName(allUnits[i].currentState);
            DrawText(TextFormat("Unit %u: %s", i+1, stateName), 25, 40 + i * 20, 10, WHITE);
            pos.y += 20;
        }
    }
}
void DrawUnitsUI()
{
    for(unsigned int i = 0; i < currentUnitCount; ++i)
    {
        if(allUnits[i].isSelected == 1)
        {
            DrawTextureRec(atlasTexture, (Rectangle){140,0,120,120}, (Vector2){0,250-10}, WHITE);
            DrawTextureRec(unitShownTexture.texture, (Rectangle){0,0,100,100}, (Vector2){10,250}, WHITE);
            DrawRectangle(30,260, 60,10,(Color){80,20,30,255});
            DrawRectangle(30,260,60*allUnits[i].health/100,10,GREEN);
            DrawText(TextFormat("%i/100", allUnits[i].health), 45,260,10,WHITE);
            //DrawRectangle(40,240,100,100,WHITE);
        }
        if(allUnits[i].timeToShowInfo > 0 || showAllInfo == 1)
        {
            Vector2 pos;
            //DrawSomthing  
            pos = GetWorldToScreen(allUnits[i].position, camera);
            pos.x = pos.x / screen_width *640;
            pos.y = pos.y / screen_height * 360;
            pos.y -= 20;
            DrawRectangle(pos.x-(20/2), pos.y, 20, 3, (Color){100,30,40,255});
            DrawRectangle(pos.x-(20/2), pos.y, 20*allUnits[i].health/100, 3, GREEN);
        }
    }
}
void DrawUnits()
{
    for(unsigned int i = 0; i < currentUnitCount; ++i)
    {
        UpdateModelAnimation(unitModel, unitAnimation[allUnits[i].currentAnimation], allUnits[i].currentFrame);
        DrawUnit(i);
    }
}
void UpdateUnits(float delta)
{
    for(unsigned int i = 0; i < currentUnitCount; ++i)
    {
        UpdateUnit(i, delta);
        if(allUnits[i].timeToShowInfo > 0) allUnits[i].timeToShowInfo -= delta;
    }
}
