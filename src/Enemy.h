#pragma once

#include "Unit.h"
typedef enum
{
    ENEMY_STATE_IDLE,
    ENEMY_STATE_FOLLOWING,
    ENEMY_STATE_MOVE_HOME
}EnemyState;
typedef struct 
{
    Vector3 position;
    Vector3 homePosition;
    float speed;
    float distanceToStartFollowing;
    float distanceToStopFollowing;
    float timeToSentAttack;
    float angle;
    PathData path;
    EnemyState currentState;
    unsigned int targetedUnitId;
    int damage;
    unsigned int bindCell;
    char isHasTarget;
    char isMovingHome;
}Bonker;
extern unsigned int currentBonkersCount;
unsigned int GetBonkerBindCell(unsigned int id);
void CreateBonker(Vector3 position);
void UpdateBonkers(float delta);
void DrawBonkers();
