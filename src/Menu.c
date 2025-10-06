#include "Menu.h"

char isSelectedbutton = 0;
char isMenuOpen = 1;
char isWin = 0;
void UpdateMenu()
{
    if(isWin == 1) return;
    isSelectedbutton = 0;
    Vector2 mousePosition = GetMousePosition();
    mousePosition.x = mousePosition.x / screen_width * 640;
    mousePosition.y = mousePosition.y / screen_height * 360;
    if((640/2-50 <= mousePosition.x && mousePosition.x <= 640/2-50 + 100
    && 160 <= mousePosition.y && mousePosition.y <= 160 + 30))
    {
        isSelectedbutton = 1;
    }



    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if(isSelectedbutton == 1)
        {
            isMenuOpen = 0;
        }
    }
    if(IsKeyPressed(KEY_P))
    {
        static char isPause = 0;
        isPause = isPause == 0 ? 1 : 0;
        if(isPause == 0) PauseMusicStream(music);
        else ResumeMusicStream(music);
    }
}

void DrawMenu()
{
    BeginTextureMode(uiTexture);
        ClearBackground(DARKGRAY);
            DrawTexture(menuTexture, 0, 0,WHITE);
            if(isWin == 0)
            {
                Color tint = isSelectedbutton == 1 ? WHITE: (Color){230,230,230,255};
                DrawRectangle(640/2-50, 160, 100,30,tint);
                DrawText("PLAY!", 640/2-40, 160, 30,BLACK);
            }
            else
            {
                DrawText("WIN!", 640/2-40, 160, 30,GREEN);
            }
    EndTextureMode();   
}

void ShowMenu()
{
    BeginDrawing();
    DrawTexturePro(uiTexture.texture, (Rectangle){0,0,uiTexture.texture.width, -uiTexture.texture.height},
    (Rectangle){0,0,screen_width,screen_height}, (Vector2){0,0}, 0, WHITE);
    EndDrawing();
}