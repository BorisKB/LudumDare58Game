#pragma once

#include "raylib.h"
#include "MapGeneration.h"

void LoadStuff();

void UnloadStuff();

extern RenderTexture uiTexture;

extern Mesh map;
extern Material mapMaterial;
extern Texture mapTexture;

extern Model unitModel;

extern Model bonkerModel;

extern Model buildingModel;
extern ModelAnimation* buildingsAnimation;

extern Model scrapModel;
extern Model scrapWinModel;