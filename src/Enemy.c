#include "Enemy.h"

#define MAX_BONKERS 10

Bonker bonkers[MAX_BONKERS];
unsigned int currentBonkersCount = 0;

unsigned int GetBonkerBindCell(unsigned int id)
{
    return bonkers[id].bindCell;
}
void CheckTargetedUnits(unsigned int id)
{
    for(unsigned int i = 0; i < currentBonkersCount; ++i)
    {
        if(i == id) continue;
        if(bonkers[i].targetedUnitId == currentUnitCount && bonkers[i].isHasTarget == 1)
        {
           bonkers[i].targetedUnitId = bonkers[id].targetedUnitId;
        }
    }
}
void SetBonkerPath(unsigned int id, Vector3 pos)
{
    bonkers[id].path.isPathReady = 1;
    bonkers[id].path.currentPath = 0;
    bonkers[id].path.pathCount = 0;
    SetCellWeight(bonkers[id].bindCell, CELL_WALKABLE);
    if(bonkers[id].isHasTarget == 1)
    {
        SetCellWeight(GetUnitBindCellId(bonkers[id].targetedUnitId), CELL_WALKABLE);
        CalculatePath(bonkers[id].position, pos, &bonkers[id].path);
        SetCellWeight(GetUnitBindCellId(bonkers[id].targetedUnitId), CELL_NO_WALKABLE);
    }
    else 
    {
        CalculatePath(bonkers[id].position, pos, &bonkers[id].path);
    }
    SetCellWeight(bonkers[id].bindCell, CELL_NO_WALKABLE);
}
void DestroyBonker(unsigned int id)
{
    if(currentBonkersCount == 0) return;
    if(id == currentBonkersCount-1)currentBonkersCount --;
    else
    {
        currentBonkersCount --;
        bonkers[id] = bonkers[currentBonkersCount];
    }
}
char BonkerAttack(unsigned int id, float delta)
{
    if(bonkers[id].timeToSentAttack <= 0) return 0;
    bonkers[id].timeToSentAttack -= delta;
    if(bonkers[id].timeToSentAttack <= 0.5f && bonkers[id].isAlreadyHit == 0)
    {
        bonkers[id].isAlreadyHit = 1;
        if(DealDamageUnit(bonkers[id].targetedUnitId, bonkers[id].damage) == 1)
        {
            bonkers[id].isHasTarget = 0;
            bonkers[id].isMovingHome = 1;
        }
    }
    if(bonkers[id].timeToSentAttack <= 0)
    {
        bonkers[id].isAlreadyHit = 0;
        if(bonkers[id].isHasTarget == 0) return 1;
    }
    return 1;
}
void CheckTargets(unsigned int id)
{
    if(bonkers[id].isHasTarget == 1)
    {
        if(Vector3DistanceSqr(bonkers[id].homePosition, GetUnitPosition(bonkers[id].targetedUnitId)) > bonkers[id].distanceToStopFollowing * bonkers[id].distanceToStopFollowing)
        {
            bonkers[id].isHasTarget = 0;
            bonkers[id].targetedUnitId = 0;
            bonkers[id].path.isPathReady = 0;
            //TraceLog(LOG_INFO, "lost target");
            return;
        }
        else
        {
            //TraceLog(LOG_INFO, "still this target");
            return;
        }
    }
    if(bonkers[id].isMovingHome == 1)return;
    for(unsigned int i = 0; i < currentUnitCount; ++i)
    {
        if(Vector3DistanceSqr(bonkers[id].homePosition, GetUnitPosition(i)) <= bonkers[id].distanceToStartFollowing * bonkers[id].distanceToStartFollowing)
        {
            bonkers[id].isHasTarget = 1;
            bonkers[id].targetedUnitId = i;
            //TraceLog(LOG_INFO, "find target");
            SetSoundPitch(ahaSound, GetRandomValue(90,110)/100.0f);
            PlaySound(ahaSound);
            break;
        }
    }
}
void UpdateBonkerAi(unsigned int id)
{
    if(bonkers[id].isHasTarget == 1)
    {
        if(Vector3DistanceSqr(bonkers[id].position, GetUnitPosition(bonkers[id].targetedUnitId)) <= 1)
        {
            //hit;
            bonkers[id].timeToSentAttack = 1.0f;
            bonkers[id].path.isPathReady = 0;
            bonkers[id].currentAnimation = 2;
            bonkers[id].currentFrame = 0;
            //TraceLog(LOG_INFO, "start hit target");
        }
        else
        {
            //check is path last cell == cell on unit
            if(bonkers[id].path.isPathReady == 0 || 
            bonkers[id].path.path[bonkers[id].path.pathCount-1] != GetUnitBindCellId(bonkers[id].targetedUnitId))
            {
                //TraceLog(LOG_INFO, "try found path to target");
                SetBonkerPath(id, GetUnitPosition(bonkers[id].targetedUnitId));
            }
        }
    }
    else
    {
        //check is in homePos
        if(bonkers[id].bindCell == ReturnIndexCellByPosition(bonkers[id].homePosition))
        {
            bonkers[id].isMovingHome = 0;
            bonkers[id].currentAnimation = 0;
            //TraceLog(LOG_INFO, "home");
            return;
        }
        else
        {
            if(bonkers[id].path.pathCount > 0)
                if(bonkers[id].path.path[bonkers[id].path.pathCount-1] == ReturnIndexCellByPosition(bonkers[id].homePosition))return;
            //if(bonkers[id].isMovingHome == 1) return;
            bonkers[id].isMovingHome = 1;
            bonkers[id].isHasTarget = 0;
            bonkers[id].targetedUnitId = 0;
            bonkers[id].path.isPathReady = 0;
            SetBonkerPath(id, bonkers[id].homePosition);
            if(bonkers[id].path.isPathReady == 0)
            {
                DestroyBonker(id);
                TraceLog(LOG_WARNING,"bonker lost home :(");
            }
            //TraceLog(LOG_INFO, "returnToHome , path count %i, ready %i", bonkers[id].path.pathCount, bonkers[id].path.isPathReady);

        }
    }
    
}
void UpdateBonker(unsigned int id, float delta)
{
    bonkers[id].currentFrame += delta * 60 * 1.5f;
    if(bonkers[id].currentFrame >= bonkerAnimation[bonkers[id].currentAnimation].frameCount)
    {
        bonkers[id].currentFrame = 0;
        if(bonkers[id].currentAnimation == 2)
        {
            bonkers[id].currentAnimation = 0;
        }
        //TraceLog(LOG_INFO, "sd");
    }
    if(BonkerAttack(id, delta) == 1) return;
    CheckTargets(id);
    UpdateBonkerAi(id);
    if(bonkers[id].path.isPathReady == 1)
    {
        bonkers[id].currentAnimation = 1;
        static Vector3 cellPos;
        cellPos = GetCellPositionByIndex(bonkers[id].path.path[bonkers[id].path.currentPath]);
        if(GetCellStatus(bonkers[id].path.path[bonkers[id].path.currentPath]) == 0 && bonkers[id].path.path[bonkers[id].path.currentPath] != bonkers[id].bindCell)
        {
            //path need changed
            TraceLog(LOG_INFO, "need new path");
            SetBonkerPath(id, GetCellPositionByIndex(bonkers[id].path.path[bonkers[id].path.pathCount-1]));
            if(bonkers[id].path.isPathReady == 0)
            {
                //path not found, Check state and clear data
            }
        }
        if(Vector3DistanceSqr(bonkers[id].position, cellPos) >= 0.01f && bonkers[id].bindCell != ReturnIndexCellByPosition(cellPos))
        {
            //move to next point
            Vector3 direction = Vector3Normalize(Vector3Subtract(cellPos,bonkers[id].position));
            bonkers[id].angle = AngleLerp(bonkers[id].angle,atan2f(direction.x, direction.z) * RAD2DEG,15.0f);
            direction = Vector3Scale(direction, delta * bonkers[id].speed);
            bonkers[id].position = Vector3Add(bonkers[id].position, direction); 
        }
        else
        {
            //reached point
            bonkers[id].bindCell = bonkers[id].path.path[bonkers[id].path.currentPath];
            if(bonkers[id].path.currentPath < bonkers[id].path.pathCount-1)
            {
                //set next point
                bonkers[id].path.currentPath ++;
            }
            else
            {
                bonkers[id].path.isPathReady = 0;
                bonkers[id].position = GetCellPositionByIndex(bonkers[id].path.path[bonkers[id].path.currentPath]);
            }
        }
    }
}
void CreateBonker(Vector3 position)
{
    static int base = CELLS_COUNT_SQR * CELL_SIZE / 2.0f;
    if(currentBonkersCount < MAX_BONKERS)
    {
        bonkers[currentBonkersCount] = (Bonker)
        {
            .position = position,
            .speed = 1.5f,
            .damage = 25,
            .distanceToStartFollowing = 2.5f,
            .distanceToStopFollowing = 6.0f,
            .isHasTarget = 0, .isMovingHome = 0,
            .path = {0,0},
            .angle = GetRandomValue(0,360),
        };
        bonkers[currentBonkersCount].bindCell = ReturnIndexCellByPosition(bonkers[currentBonkersCount].position);
        bonkers[currentBonkersCount].position = GetCellPositionByIndex(bonkers[currentBonkersCount].bindCell);
        bonkers[currentBonkersCount].homePosition = bonkers[currentBonkersCount].position;
        currentBonkersCount ++;
    }
}
void UpdateBonkers(float delta)
{
    for(unsigned int i = 0; i < currentBonkersCount; ++i)
    {
        UpdateBonker(i,delta);
    }
}
void DrawBonkers()
{
    for (unsigned int i = 0; i < currentBonkersCount; ++i) 
    {
        UpdateModelAnimation(bonkerModel, bonkerAnimation[bonkers[i].currentAnimation], (int)bonkers[i].currentFrame);
        DrawModelEx(bonkerModel, bonkers[i].position, (Vector3){0,1,0}, bonkers[i].angle, (Vector3){0.25f,0.25f,0.25f}, WHITE);
        DrawCylinder(bonkers[i].position, 0.2f, 0.4f, 0.1f, 8, SHADOW_COLOR);
        //DrawCube(bonkers[i].position, 0.5f,1,0.5f, RED);
    }
}
