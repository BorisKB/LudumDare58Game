#include "Game.h"

void InitGame()
{
    InitAStar();
    InitParticle();
    GenerateWorld(3,1);
    //map = GenerateMap(CELL_SIZE, CELLS_COUNT_SQR);
    map = CreateGridMesh(CELL_SIZE, CELLS_COUNT_SQR);
    mapMaterial.maps[MATERIAL_MAP_DIFFUSE].texture = mapTexture;
    mapMaterial.maps[MATERIAL_MAP_DIFFUSE].color = WHITE;
}
void LogicThread(float deltaTime)
{
    if(isMenuOpen == 1)
    {
        UpdateMenu();
        return;
    }
    UpdatePathfinding();
    UpdateInput(deltaTime);
    UpdateBuilding(deltaTime);
    UpdateUnits(deltaTime);
    UpdateBonkers(deltaTime);
    UpdateScrap(deltaTime);
    UpdatebuildingInterfaceInput();
    UpdateUnitInfoUI();
    UpdateParticle(deltaTime);
    UpdateManager();
}
static Camera cameraUnitShow = {
    .fovy = 60.0f,
    .position = {-0.5f,2.5f,4},
    .target = {0.5,2.5f,-1},
    .up = {0,-1,0},
    .projection = CAMERA_PERSPECTIVE
};
void DrawThread()
{
    if(isMenuOpen == 1)
    {
        DrawMenu();
        ShowMenu();
        return;
    }
    BeginTextureMode(unitShownTexture);
        ClearBackground((Color){20,20,60,255});
        BeginMode3D(cameraUnitShow);
            static float frame = 0;
            frame += GetFrameTime() *60;
            if(frame >= unitAnimation[0].frameCount) frame =0;
            UpdateModelAnimation(unitModel, unitAnimation[0], (int)frame);
            DrawModel(unitModel,Vector3Zero(), 1.0f, WHITE);
            DrawModel(particleModel,Vector3Zero(), 1.0f, WHITE);
        EndMode3D();
    EndTextureMode();
    DrawUI();
    BeginDrawing();
        ClearBackground(BLACK);
        BeginMode3D(camera);
        //DrawAStarGrid();
            DrawInput();
            DrawMesh(map, mapMaterial,MatrixIdentity());
            DrawUnits();
            DrawBuilding();
            DrawScrap();
            DrawBonkers();
            DrawParticle();
        EndMode3D();
        ShowUI();
    EndDrawing();
}