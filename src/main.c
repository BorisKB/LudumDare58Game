#include "Game.h"

volatile bool threadRunning = false;
HANDLE logicThread; 
DWORD WINAPI LogicThreadInit(LPVOID param) {
    LARGE_INTEGER frequency, start, end;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);

    const float targetFrameTime = 1.0f / 60.0f;
    int logicFrames = 0;
    float accumulatedTime = 0.0f;
    double lastFPSTime = 0.0; // Используем QPC везде
    
    while (threadRunning) {
        QueryPerformanceCounter(&end);
        
        // Замер времени через QPC
        double elapsed = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
        start = end;
        accumulatedTime += (float)elapsed;

        // Защита от переполнения
        if (accumulatedTime > 0.25f)
            accumulatedTime = 0.25f;

        // Обработка логики
        while (accumulatedTime >= targetFrameTime) {
            logicFrames++;
            LogicThread(targetFrameTime);
            accumulatedTime -= targetFrameTime;
        }

        // Подсчёт FPS через QPC
        double currentTime = (double)end.QuadPart / frequency.QuadPart;
        if (currentTime - lastFPSTime >= 1.0) {
            logicFPS = logicFrames;
            logicFrames = 0;
            lastFPSTime = currentTime;
        }
    }
    return 0;
}
int main(void)
{
    InitWindow(screen_width, screen_height, WINDOW_TITLE);

    LoadStuff();
    InitGame();
    SetTargetFPS(60);
    threadRunning = true;
    logicThread = CreateThread(NULL,0,LogicThreadInit,NULL,0,NULL);

    while (!WindowShouldClose())
    {
        DrawThread();
    }
    threadRunning = false;
    WaitForSingleObject(logicThread, 1000);
    CloseHandle(logicThread);
    UnloadStuff();
    CloseWindow();
    return 0;
}