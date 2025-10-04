#include "Game.h"

void DrawCustomFPS()
{
    DrawFPS(0,0);
}
void InitGame()
{
    InitAStar();
    BuildingInit(&CreateUnit);
    GenerateNewScrap();
    GenerateNewScrap();
    GenerateNewScrap();
    GenerateNewScrap();
    GenerateNewScrap();
    map = GenerateMap(CELL_SIZE, CELLS_COUNT_SQR);
    mapMaterial.maps[MATERIAL_MAP_DIFFUSE].texture = mapTexture;
    mapMaterial.maps[MATERIAL_MAP_DIFFUSE].color = WHITE;
}
void LogicThread(float deltaTime)
{
    UpdatePathfinding();
    UpdateInput(deltaTime);
    UpdateUnits(deltaTime);
    UpdatebuildingInterfaceInput();
}
void DrawThread()
{
    DrawUI();
    BeginDrawing();
        ClearBackground(BLACK);
        BeginMode3D(camera);
        DrawAStarGrid();
        DrawInput();
        DrawMesh(map, mapMaterial,MatrixIdentity());
        DrawUnits();
        DrawBuilding();
        DrawScrap();
        EndMode3D();
        ShowUI();
        DrawCustomFPS();
    EndDrawing();
}