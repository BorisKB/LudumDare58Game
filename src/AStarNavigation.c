#include "AstarNavigation.h"

#define INT_MAX 2147483647

typedef struct 
{
    Vector2 position;
    int gCost;
    int hCost;
    int fCost;
    int parentIndex;
    CellWeight weight;
}Cell;

typedef struct
{
    Cell cells[CELLS_COUNT_SQR * CELLS_COUNT_SQR];
}Grid;

Grid grid = {0};
Vector3 GetCellPositionByIndex(unsigned int index)
{
    Vector3 position = {0,0,0};
    if(index < CELLS_COUNT_SQR * CELLS_COUNT_SQR)
    {
        position.x = grid.cells[index].position.x;
        position.z = grid.cells[index].position.y;
    }
    return position;
}
void InitAStar()
{
    const float halfSize = CELLS_COUNT_SQR * CELL_SIZE / 2.0f;
    const float startX = -halfSize + CELL_SIZE / 2.0f; ;
    const float startZ = -halfSize + CELL_SIZE / 2.0f;;
    
    for (int i = 0; i < CELLS_COUNT_SQR; ++i)
    {
        float posX = startX;    
        float posZ = startZ + i * CELL_SIZE;
        for (int j = 0; j < CELLS_COUNT_SQR; ++j)
        {
            Cell cell = {.position = {posX,posZ}, .weight = CELL_WALKABLE,};

            grid.cells[i*CELLS_COUNT_SQR+j] = cell;

            posX += CELL_SIZE;
        }
    }
}
Vector3 GridCollisionWithMouse(Vector3 mousePosition3D)
{
    Vector3 position = {0, -1000, 0};
    static float base = CELLS_COUNT_SQR*CELL_SIZE/2.0f;
    int x = (mousePosition3D.x + base) / CELL_SIZE;
    int z = (mousePosition3D.z + base) / CELL_SIZE;
    if (x >= 0 && x < CELLS_COUNT_SQR && z >= 0 && z < CELLS_COUNT_SQR) 
    {
        Cell* cell = &grid.cells[z * CELLS_COUNT_SQR + x];
        position = (Vector3){cell->position.x , 0, cell->position.y};
    }
    return position;
}
unsigned int ReturnIndexCellByPosition(Vector3 position)
{
    unsigned int index = -1;
    static float base = CELLS_COUNT_SQR*CELL_SIZE/2.0f;
    int x = (position.x + base) / CELL_SIZE;
    int z = (position.z + base) / CELL_SIZE;
    if (x >= 0 && x < CELLS_COUNT_SQR && z >= 0 && z < CELLS_COUNT_SQR) 
    {
        index = z * CELLS_COUNT_SQR + x;
    }
    return index;
}
void ReturnAllTouchedCellsIndex(Vector3 position, float size, unsigned int cellsId[4])
{
    static float base = CELLS_COUNT_SQR * CELL_SIZE / 2.0f;
    float halfSize = size / 2.0f;
    float minX = position.x - halfSize + base;
    float maxX = position.x + halfSize + base;
    float minZ = position.z - halfSize + base;
    float maxZ = position.z + halfSize + base;

    int startX = (minX < 0) ? 0 : (int)(minX / CELL_SIZE);
    int endX = (maxX >= CELLS_COUNT_SQR * CELL_SIZE) ? CELLS_COUNT_SQR - 1 : (int)(maxX / CELL_SIZE);
    int startZ = (minZ < 0) ? 0 : (int)(minZ / CELL_SIZE);
    int endZ = (maxZ >= CELLS_COUNT_SQR * CELL_SIZE) ? CELLS_COUNT_SQR - 1 : (int)(maxZ / CELL_SIZE);
    int count = 0;
    for (int z = startZ; z <= endZ && count < 4; z++)
    {
        for (int x = startX; x <= endX && count < 4; x++)
        {
            cellsId[count] = z * CELLS_COUNT_SQR + x;
            count++;
        }
    }
    if(count != 4)
    {
        TraceLog(LOG_ERROR, "this guy * go brrrr");
        TraceLog(LOG_ERROR, "this guy * go brrrr");
    }
}
void SetCellWeight(unsigned int id, CellWeight newWeight)
{
    grid.cells[id].weight = newWeight;
}
void SetTest(Vector3 pos)
{
    int index = ReturnIndexCellByPosition(pos);
    if(index == -1) return;

    grid.cells[index].weight = CELL_NO_WALKABLE;
}
char GetCellStatus(unsigned int index)
{
    if(grid.cells[index].weight == CELL_NO_WALKABLE)return 0;
    return 1;
}
int ManhattanDistance(int idxA, int idxB) 
{
    int size = CELLS_COUNT_SQR;
    int rowA = idxA / size;
    int colA = idxA % size;
    int rowB = idxB / size;
    int colB = idxB % size;
    return abs(rowA - rowB) + abs(colA - colB);
}
void GetNeighbors(int index, int neighbors[4], int* count) 
{
    *count = 0;
    int size = CELLS_COUNT_SQR;
    int row = index / size;
    int col = index % size;

    if (row > 0) neighbors[(*count)++] = index - size;
    if (row < size-1) neighbors[(*count)++] = index + size;
    if (col > 0) neighbors[(*count)++] = index - 1;
    if (col < size-1) neighbors[(*count)++] = index + 1;
}
void UpdateAllCells()
{
    for (unsigned int i = 0; i < CELLS_COUNT_SQR * CELLS_COUNT_SQR; ++i)
    {
        grid.cells[i].weight = CELL_WALKABLE;
    }
}
unsigned int path[CELLS_COUNT_SQR * CELLS_COUNT_SQR] = {0};
unsigned int pathCount = 0;
int pathCost = 0;
void CalculatePath(Vector3 startPosition, Vector3 endPosition, PathData* pathData)
{
    pathCount = 0;
    pathCost = 0;
    
    int startCellId = ReturnIndexCellByPosition(startPosition);
    int endCellId = ReturnIndexCellByPosition(endPosition);
    if(startCellId == -1 || endCellId == -1)
    {
        pathData->pathCount = 0;
        pathData->isPathReady = 0;
        return;
    }

    for (int i = 0; i < CELLS_COUNT_SQR*CELLS_COUNT_SQR; i++) 
    {
        grid.cells[i].gCost = INT_MAX;
        grid.cells[i].fCost = INT_MAX;
        grid.cells[i].parentIndex = -1;
    }

    grid.cells[startCellId].gCost = 0;
    grid.cells[startCellId].hCost = ManhattanDistance(startCellId, endCellId);
    grid.cells[startCellId].fCost = grid.cells[startCellId].hCost;

    int openList[CELLS_COUNT_SQR*CELLS_COUNT_SQR];
    int openCount = 1;
    openList[0] = startCellId;

    while (openCount > 0) 
    {
        int minIdx = 0;
        for (int i = 1; i < openCount; i++) 
        {
            if (grid.cells[openList[i]].fCost < grid.cells[openList[minIdx]].fCost) 
            {
                minIdx = i;
            }
        }
        
        int currentIdx = openList[minIdx];
        
        if (currentIdx == endCellId)
        {
            int current = endCellId;
            while (current != startCellId)
            {
                path[pathCount++] = current;
                current = grid.cells[current].parentIndex;
            }
            path[pathCount++] = startCellId;
            
            for (int i = 0; i < pathCount/2; i++) 
            {
                int temp = path[i];
                path[i] = path[pathCount-1-i];
                path[pathCount-1-i] = temp;
            }
            
            pathCost = grid.cells[endCellId].gCost;
            pathData->pathCount = pathCount;
            pathData->isPathReady = 1;
            memcpy(pathData->path, path, sizeof(unsigned int) * CELLS_COUNT_SQR * CELLS_COUNT_SQR);
            return;
        }

        openList[minIdx] = openList[--openCount];

        int neighbors[4];
        int neighborCount;
        GetNeighbors(currentIdx, neighbors, &neighborCount);

        for (int i = 0; i < neighborCount; i++) 
        {
            int nIdx = neighbors[i];
            Cell* neighbor = &grid.cells[nIdx];
            
            if (neighbor->weight == CELL_NO_WALKABLE) continue;

            int tentativeGCost = grid.cells[currentIdx].gCost + neighbor->weight;
            
            if (tentativeGCost < neighbor->gCost) 
            {
                neighbor->parentIndex = currentIdx;
                neighbor->gCost = tentativeGCost;
                neighbor->hCost = ManhattanDistance(nIdx, endCellId);
                neighbor->fCost = neighbor->gCost + neighbor->hCost;
                
                char inOpenList = 0;
                for (int j = 0; j < openCount; j++) 
                {
                    if (openList[j] == nIdx) 
                    {
                        inOpenList = 1;
                        break;
                    }
                }
                
                if (inOpenList == 0) 
                {
                    openList[openCount++] = nIdx;
                }
            }
        }
    }
    pathData->pathCount = 0;
    pathData->isPathReady = 0;
    return;
}


unsigned int GetFreeNeighborCell(int cellIndex)
{
    unsigned int neighbors[4];
    unsigned int count = 0;
    int size = CELLS_COUNT_SQR;
    int row = cellIndex / size;
    int col = cellIndex % size;

    if (row > 0) neighbors[count++] = cellIndex - size;
    if (row < size-1) neighbors[count++] = cellIndex + size;
    if (col > 0) neighbors[count++] = cellIndex - 1;
    if (col < size-1) neighbors[count++] = cellIndex + 1;

    for (unsigned int i = 0; i < count; ++i)
    {
        if(grid.cells[neighbors[i]].weight == CELL_WALKABLE) return neighbors[i];
    }
    if(count == 0)
    {
        TraceLog(LOG_INFO,"dont find free neighborcell (");
    }
    return INT_MAX;
}
static const Color colors[5] =
{
    {200,112,255,255},
    {255,255,255,255},
    {255,0,0,255},
    {0,255,0,255},
    {0,0,255,255},
};
void DrawAStarGrid()
{
    Vector3 pos;
    pos.y = 0;
    for (int i = 0; i < CELLS_COUNT_SQR*CELLS_COUNT_SQR; ++i)
    {
        pos.x = grid.cells[i].position.x;
        pos.z = grid.cells[i].position.y;
        Color color = grid.cells[i].weight == CELL_NO_WALKABLE ? RED : WHITE;
        DrawCube(pos, CELL_SIZE,0.01f,CELL_SIZE, color);
        DrawCubeWires(pos, CELL_SIZE,0.1f,CELL_SIZE, BLACK);
    }
}