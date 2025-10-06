#pragma once

#include "AstarNavigation.h"
#include "Items.h"
#include "Buildings.h"
#include "Globals.h"

#define MAX_UNITS 100
#define SHADOW_COLOR (Color){30,30,60,255}


typedef enum
{
    UNIT_TYPE_FRIENDLY,
    UNIT_TYPE_ENEMY
}UnitType;
typedef enum
{
    UNIT_STATE_IDLE,
    UNIT_STATE_MOVE,
    UNIT_STATE_MOVE_TO_LOOT,
    UNIT_STATE_LOOTING,
    UNIT_STATE_DELIVERY_TO_BASE,
    UNIT_STATE_PACKAGE_SCRAP
}UnitState;
typedef struct 
{
    Vector3 position;
    Color color;
    PathData path;
    float angle;
    float currentFrame;
    float timeToShowInfo;
    unsigned int bindCellId;
    unsigned int bindScrapId;
    int health;
    UnitState currentState;
    char isHaveScrap;
    char isSelected;
    char currentAnimation;
}Unit;
extern int currentUnitCount;

extern char showInitInfo;
extern char isUnitUnfoShownButtonSelected;
void UpdateUnitInfoUI();
void PressUnitInfoShowButton();

unsigned int GetUnitBindCellId(unsigned int unitId);
Vector3 GetUnitPosition(unsigned int unitId);
char IsUnitCanDoCommand(unsigned int id);
char DealDamageUnit(unsigned int id,int amount);
void UnscelectAllUnits();
void SelectUnit(unsigned int id);
void GetUnitCollider(unsigned int id, BoundingBox *collider);
void SetUnitPath(unsigned int id, Vector3 pos);
void SetUnitCommandLoot(unsigned int id, unsigned int scrapId);
void SetUnitCommandMove(unsigned int id, Vector3 pos);
void DrawUnitsInfo();
void DrawSelectedUnitPath(unsigned int id);
void CreateUnit(Vector3 pos);
void DrawUnitsUI();
void DrawUnits();
void UpdateUnits(float delta);