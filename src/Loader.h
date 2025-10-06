#pragma once

#include "raylib.h"
#include "MapGeneration.h"

void LoadStuff();

void UnloadStuff();

extern RenderTexture uiTexture;
extern RenderTexture unitShownTexture;

extern Mesh map;
extern Material mapMaterial;
extern Texture mapTexture;

extern Texture menuTexture;

extern Texture atlasTexture;

extern Model unitModel;
extern ModelAnimation* unitAnimation;

extern Model bonkerModel;
extern ModelAnimation* bonkerAnimation;

extern Model buildingModel;
extern ModelAnimation* buildingsAnimation;

extern Model scrapModel;
extern Model scrapWinModel;

extern Shader instancedShader;
extern Material particleMat;
extern Mesh particleMesh;
extern Model particleModel;

extern Sound ahaSound;
extern Sound bipBopSound;
extern Sound bonkSound;

extern Music music;