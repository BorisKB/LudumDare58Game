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
    InitAudioDevice();
    LoadStuff();
    InitGame();
    SetTargetFPS(60);
    PlayMusicStream(music);
    while (!WindowShouldClose())
    {
        UpdateMusicStream(music);
        Update();
    }
    UnloadStuff();
    CloseAudioDevice();
    CloseWindow();
    return 0;
}