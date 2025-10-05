#include "Unit.h"
Unit allUnits[MAX_UNITS];
int currentUnitCount = 0;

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
}
void UnitActionUpdate(unsigned int id, float delta)
{
    if(allUnits[id].currentState == UNIT_STATE_IDLE)
    {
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
    }
}
void UnitMoveUpdate(unsigned int id, float delta)
{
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
void DrawUnitsInfo()
{
    DrawText(TextFormat("units count %i", currentUnitCount), 10,10,20,GREEN);
    for(unsigned int i = 0; i < currentUnitCount; ++i)
    {
        const char* stateName = GetUnitStateName(allUnits[i].currentState);
        DrawText(TextFormat("Unit %u: %s health %i", i, stateName, allUnits[i].health), 10, 30 + i * 20, 10, WHITE);
    }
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