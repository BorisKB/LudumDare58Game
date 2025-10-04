#include "BuildingUI.h"

Rectangle button = {.x = 400,.y = 320,.width = 20,.height = 20};
char isButtonSelected = 0;
void SpawnUnitButton()
{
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
    if(isBuildingSelected == 0) return;
    DrawRectangle(640/2, 300, 320,40, (Color){200,200,200,155});
    DrawRectangle(button.x, button.y,button.width,button.height,isButtonSelected == 1 ? BLUE:DARKBLUE);
}