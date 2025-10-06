#include "BuildingUI.h"

#define SCRAP_ICON (Rectangle){60,0,30,30}
#define SCRAP_WIN_ICON (Rectangle){30,0,30,30}
#define UNIT_ICON (Rectangle){0,0,30,30}
#define UNIT_BACKGROUND_ICON (Rectangle){0,120,40,40}
#define BUILDING_BACKGROUD_ICON (Rectangle){0,30,140,90}
Rectangle button = {.x = 500+(640-500)/2 -12,.y = 310,.width = 30,.height = 30};
char isButtonSelected = 0;
void SpawnUnitButton()
{
    if(IsBuildingCanSpawnUnit() == 1)
        SpawnUnit();
}
char CheckBuildingButtonPlayerInput()
{
    if(isBuildingSelected == 0) return 0;
    if(isButtonSelected == 1)
    {
        SpawnUnitButton();
        return 1;
    }
    return 0;
}
void UpdatebuildingInterfaceInput()
{
    if(isBuildingSelected == 0) return;
    isButtonSelected = 0;
    Vector2 mousePosition = GetMousePosition();
    mousePosition.x = mousePosition.x / screen_width * 640;
    mousePosition.y = mousePosition.y / screen_height * 360;
    if((button.x <= mousePosition.x && mousePosition.x <= button.x + button.width 
    && button.y <= mousePosition.y && mousePosition.y <= button.y + button.height))
    {
        isButtonSelected = 1;
    }
    if(IsKeyPressed(KEY_O))
    {
        SpawnUnitButton();
    }
}
void DrawBuildingInterface()
{
    Vector2 position = {400,20};
    DrawTextureRec(atlasTexture, UNIT_BACKGROUND_ICON, (Vector2){position.x-5,position.y-5}, WHITE);
    DrawTextureRec(atlasTexture, SCRAP_ICON,position, WHITE);    
    DrawText(TextFormat("%i", GetScrapInBuildingCount()), position.x+50, position.y+5, 20,WHITE);
    position.x += 120;
    DrawTextureRec(atlasTexture, UNIT_BACKGROUND_ICON, (Vector2){position.x-5,position.y-5}, WHITE);
    DrawTextureRec(atlasTexture, SCRAP_WIN_ICON,position, WHITE);    
    DrawText(TextFormat("%i / 3", GetWinScrapCountInBuilding()), position.x+50, position.y+5, 20,WHITE);
    if(isBuildingSelected == 0) return;
    DrawTextureRec(atlasTexture, BUILDING_BACKGROUD_ICON, (Vector2){500, 270}, WHITE);
    //DrawRectangle(500, 270, 140,90, (Color){200,200,200,155});
    DrawText(TextFormat("cost %i scrap \n5 seconds to create", 2), 520,280,10,WHITE);
    Color buttonTint = isButtonSelected == 1 ? WHITE:(Color){230,230,230,255};
    DrawTextureRec(atlasTexture, UNIT_BACKGROUND_ICON, (Vector2){button.x-5, button.y-5}, WHITE);
    DrawTextureRec(atlasTexture, UNIT_ICON, (Vector2){button.x, button.y}, buttonTint);

    //DrawRectangle(button.x, button.y,button.width,button.height,buttonTint);
    buttonTint = IsBuildingCanSpawnUnit() == 1 ? (Color){0,0,0,0}:(Color){40,40,40,100};
    DrawRectangle(button.x, button.y,button.width,button.height,buttonTint);
    DrawRectangle(button.x, button.y,button.width * GetTimeToSpawnUnit()/ 5.0f,button.height,WHITE);
}