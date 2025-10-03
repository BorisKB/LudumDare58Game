#pragma once 

#include "raylib.h"
#include "raymath.h"

Mesh CreateGridMesh(float cellSize,int mapSize);
Mesh GenerateMap(float cellSize, int mapSize);