#pragma once
#include <string.h>
#include "raylib.h"
#include "raymath.h"
#define CELLS_COUNT_SQR 50
#define CELL_SIZE 0.5f

typedef struct 
{
    unsigned int path[CELLS_COUNT_SQR*CELLS_COUNT_SQR];
    unsigned int pathCount;
    unsigned int currentPath;
    char isPathReady;
}PathData;
typedef enum
{
    CELL_NO_WALKABLE,
    CELL_WALKABLE
}CellWeight;
void InitAStar();
Vector3 GetCellPositionByIndex(unsigned int index);
Vector3 GridCollisionWithMouse(Vector3 mousePosition3D);
void SetCellWeight(unsigned int id, CellWeight newWeight);
char GetCellStatus(unsigned int index);
unsigned int ReturnIndexCellByPosition(Vector3 position);
void ReturnAllTouchedCellsIndex(Vector3 position, float size, unsigned int cellsId[4]);
unsigned int GetFreeNeighborCell(int cellIndex);
void UpdateAllCells();
void CalculatePath(Vector3 startPosition, Vector3 endPosition, PathData* pathData);
void SetTest(Vector3 pos);
void DrawAStarGrid();