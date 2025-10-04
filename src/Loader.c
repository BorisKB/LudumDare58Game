#include "Loader.h"

RenderTexture uiTexture;

Mesh map;
Material mapMaterial;
Texture mapTexture;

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

}
void UnloadMyModels()
{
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
