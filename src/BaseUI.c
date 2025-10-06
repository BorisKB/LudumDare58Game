#include "BaseUI.h"

void DrawTextCentered(const char* text, Vector2 pos, float fontSize, Color color)
{
	const Vector2 textSize = MeasureTextEx(GetFontDefault(), text, fontSize, 1);
    pos.x -= textSize.x / 2.0f;
	DrawText(text, pos.x, pos.y, fontSize, color);
}

void DrawUI()
{
    BeginTextureMode(uiTexture);
        ClearBackground((Color){0,0,0,0});
        //DrawTextCentered("let`s begin!", (Vector2){320,180}, 20, RED);
        DrawUnitsUI();
        DrawScrapUI();
        DrawBuildingInterface();
        DrawUnitsInfo();
        //DrawFPS(10,5);
    EndTextureMode();
}
void ShowUI()
{
    DrawTexturePro(uiTexture.texture, (Rectangle){0,0,uiTexture.texture.width, -uiTexture.texture.height},
    (Rectangle){0,0,screen_width,screen_height}, (Vector2){0,0}, 0, WHITE);
}