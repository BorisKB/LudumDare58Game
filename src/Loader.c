#include "Loader.h"

RenderTexture uiTexture;
void LoadMyRenderTextures()
{
    uiTexture = LoadRenderTexture(640,360);
}
void UnloadMyRenderTextures()
{
    UnloadRenderTexture(uiTexture);
}
void LoadMyShaders()
{

}
void UnloadMyShaders()
{

}
void LoadMyModels()
{

}
void UnloadMyModels()
{

}
void LoadStuff()
{
    LoadMyRenderTextures();
    LoadMyShaders();
    LoadMyModels();
}
void UnloadStuff()
{
    UnloadMyModels();
    UnloadMyShaders();
    UnloadMyRenderTextures();
}
