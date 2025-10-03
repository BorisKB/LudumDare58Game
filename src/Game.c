#include "Game.h"
volatile int logicFPS = 0; 
Mesh map;
Material mat;
Texture texture;
void DrawCustomFPS()
{
    DrawFPS(0,0);
    DrawText(TextFormat("%i FPS", logicFPS),0,20,20,BLUE);
}
void InitGame()
{
    InitAStar();
    CreateUnit();
    CreateUnit();
    map = CreateGridMesh(CELL_SIZE, CELLS_COUNT_SQR);
    mat = LoadMaterialDefault();
    texture = LoadTexture("Assets/Textures/grid.png");
    mat.maps[MATERIAL_MAP_DIFFUSE].texture = texture; // Применяем текстуру
    mat.maps[MATERIAL_MAP_DIFFUSE].color = WHITE;
}
void LogicThread(float deltaTime)
{
    UpdateInput();
    UpdateUnits(deltaTime);
}
void DrawThread()
{
    DrawUI();
    BeginDrawing();
        ClearBackground(BLACK);
        BeginMode3D(camera);
        //DrawAStarGrid();
        DrawInput();
        DrawUnits();
        DrawMesh(map, mat,MatrixIdentity());
        EndMode3D();
        ShowUI();
        DrawCustomFPS();
    EndDrawing();
}