#include "Loader.h"

RenderTexture uiTexture;

Mesh map;
Material mapMaterial;
Texture mapTexture;

Model unitModel;

Model bonkerModel;

Model buildingModel;
ModelAnimation* buildingsAnimation;
int buidlingAnimCount;

Model scrapModel;
Model scrapWinModel;

void LoadMyRenderTextures()
{
    uiTexture = LoadRenderTexture(640,360);
}
void UnloadMyRenderTextures()
{
    UnloadRenderTexture(uiTexture);
}
void LoadMyTextures()
{
    mapTexture = LoadTexture("Assets/Textures/grid.png");
}
void UnloadMyTextures()
{
    UnloadTexture(mapTexture);
}
void LoadMyShaders()
{
    mapMaterial = LoadMaterialDefault();
}
void UnloadMyShaders()
{
    UnloadMaterial(mapMaterial);
}
void LoadMyModels()
{
    unitModel = LoadModel("Assets/Models/unit.glb");
    bonkerModel = LoadModel("Assets/Models/bonker.glb");
    buildingModel = LoadModel("Assets/Models/building.glb");
    buildingsAnimation = LoadModelAnimations("Assets/Models/building.glb", &buidlingAnimCount);
    scrapModel = LoadModel("Assets/Models/scrap.glb");
    scrapWinModel = LoadModel("Assets/Models/scrapWin.glb");
}
void UnloadMyModels()
{
    UnloadModel(unitModel);
    UnloadModelAnimations(buildingsAnimation, buidlingAnimCount);
    UnloadModel(buildingModel);
    UnloadModel(scrapModel);
    UnloadModel(scrapWinModel);
    UnloadMesh(map);
}
void LoadStuff()
{
    LoadMyTextures();
    LoadMyRenderTextures();
    LoadMyShaders();
    LoadMyModels();
}
void UnloadStuff()
{
    UnloadMyModels();
    UnloadMyShaders();
    UnloadMyRenderTextures();
    UnloadMyTextures();
}
