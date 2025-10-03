#pragma once 

#include "EntryPoint.h"

void DrawCustomFPS();
void InitGame();
void LogicThread(float deltaTime);
void DrawThread();
extern volatile int logicFPS;