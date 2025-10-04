#include "Game.h"

void Update()
{
    LogicThread(GetFrameTime());
    DrawThread();
}
int main(void)
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);

    InitWindow(screen_width, screen_height, WINDOW_TITLE);

    LoadStuff();
    InitGame();
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        Update();
    }
    UnloadStuff();
    CloseWindow();
    return 0;
}