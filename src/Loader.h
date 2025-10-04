#pragma once

#include "raylib.h"
#include "MapGeneration.h"

void LoadStuff();

void UnloadStuff();

extern RenderTexture uiTexture;

extern Mesh map;
extern Material mapMaterial;
extern Texture mapTexture;