#include "Loader.h"

RenderTexture uiTexture;
RenderTexture unitShownTexture;

Mesh map;
Material mapMaterial;
Texture mapTexture;

Texture particleTexture;

Texture atlasTexture;

Texture menuTexture;

Model unitModel;
ModelAnimation* unitAnimation;
int unitAnimCount;

Model bonkerModel;
ModelAnimation* bonkerAnimation;
int bonkerAnimCount;

Model buildingModel;
ModelAnimation* buildingsAnimation;
int buidlingAnimCount;

Model scrapModel;
Model scrapWinModel;

Shader instancedShader;
Material particleMat;
Mesh particleMesh;
Model particleModel;

Sound ahaSound;
Sound bipBopSound;
Sound bonkSound;
Music music;
void LoadMySound()
{
    ahaSound = LoadSound("Assets/Audio/Aha.mp3");
    bipBopSound = LoadSound("Assets/Audio/PibBop.mp3");
    bonkSound = LoadSound("Assets/Audio/Bonk.mp3");
    music = LoadMusicStream("Assets/Audio/Music.mp3");
    SetMusicVolume(music, 0.8f);
    SetSoundVolume(bipBopSound, 1.4f);
    SetSoundVolume(ahaSound, 1.2f);
}
void UnloadMySound()
{
    UnloadSound(ahaSound);
    UnloadSound(bipBopSound);
    UnloadSound(bonkSound);
    UnloadMusicStream(music);
}
void LoadMyRenderTextures()
{
    uiTexture = LoadRenderTexture(640,360);
    unitShownTexture = LoadRenderTexture(100,100);
}
void UnloadMyRenderTextures()
{
    UnloadRenderTexture(uiTexture);
    UnloadRenderTexture(unitShownTexture);
}
void LoadMyTextures()
{
    menuTexture = LoadTexture("Assets/Textures/MenuScreen.png");
    mapTexture = LoadTexture("Assets/Textures/grid.png");
    atlasTexture = LoadTexture("Assets/Textures/Texture.png");

    Image image = GenImageColor(1,1,(Color){80,125,70,255});
    particleTexture = LoadTextureFromImage(image);
    UnloadImage(image);
}
void UnloadMyTextures()
{
    UnloadTexture(mapTexture);
    UnloadTexture(atlasTexture);
    UnloadTexture(particleTexture);
}
void LoadMyShaders()
{
    instancedShader = LoadShader("Assets/Shaders/InstancedShader.vs","Assets/Shaders/InstancedShader.fs");
    instancedShader.locs[SHADER_LOC_MATRIX_MVP] = GetShaderLocation(instancedShader, "mvp");
    instancedShader.locs[SHADER_LOC_VECTOR_VIEW] = GetShaderLocation(instancedShader, "viewPos");
    instancedShader.locs[SHADER_LOC_MATRIX_MODEL] = GetShaderLocationAttrib(instancedShader, "instanceTransform");
    mapMaterial = LoadMaterialDefault();
    particleMat = LoadMaterialDefault();
    particleMat.shader = instancedShader;

}
void UnloadMyShaders()
{
    UnloadMaterial(mapMaterial);
    UnloadMaterial(particleMat);
}
void LoadMyModels()
{
    unitModel = LoadModel("Assets/Models/unit.glb");
    unitAnimation = LoadModelAnimations("Assets/Models/unit.glb", &unitAnimCount);

    bonkerModel = LoadModel("Assets/Models/bonker.glb");
    bonkerAnimation = LoadModelAnimations("Assets/Models/bonker.glb", &bonkerAnimCount);

    buildingModel = LoadModel("Assets/Models/building.glb");
    buildingsAnimation = LoadModelAnimations("Assets/Models/building.glb", &buidlingAnimCount);
    scrapModel = LoadModel("Assets/Models/scrap.glb");
    scrapWinModel = LoadModel("Assets/Models/scrapWin.glb");

    particleMesh = GenMeshCube(1,1,1);
    particleModel = LoadModelFromMesh(particleMesh);
    particleModel.materials[0].shader = instancedShader;
}
void UnloadMyModels()
{
    UnloadModelAnimations(unitAnimation, unitAnimCount);
    UnloadModel(unitModel);
    UnloadModelAnimations(bonkerAnimation, bonkerAnimCount);
    UnloadModel(bonkerModel);
    UnloadModelAnimations(buildingsAnimation, buidlingAnimCount);
    UnloadModel(buildingModel);
    UnloadModel(scrapModel);
    UnloadModel(scrapWinModel);
    UnloadMesh(map);
    UnloadMesh(particleMesh);
}
void LoadStuff()
{
    LoadMySound();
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
    UnloadMySound();
}
