#include "PlayerInput.h"

const Vector3 CameraPositions[2] = {{0,15,-5}, {0,0.1f,-5}};
Vector3 mousePos;
Vector3 currentCellPos;
unsigned int currentSelectedUnit = 0;
void DrawInput()
{
    DrawCube(currentCellPos,CELL_SIZE,0.2f,CELL_SIZE, BLUE);
    DrawSphere(mousePos,0.1f,RED);
    DrawSelectedUnitPath(currentSelectedUnit);
}
void UpdateInput()
{
    static Ray ray = { 0 };
    static RayCollision collision = { 0 };  
    static BoundingBox box =
    {
        .min = {-100,-1,-100},
        .max = {100,0,100},
    };

    ray = GetScreenToWorldRay(GetMousePosition(), camera);
    collision = GetRayCollisionBox(ray,box);
    
    mousePos = collision.point;
    currentCellPos = GridCollisionWithMouse(mousePos);
    /*if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        player = currentCellPos;
    }*/
    if(IsKeyPressed(KEY_Q))
    {
        currentSelectedUnit = currentSelectedUnit == 0 ? 1 : 0;
    }
    if(IsKeyPressed(KEY_E))
    {
        static int aboba = 0;
        aboba = aboba == 0 ? 1 : 0;
        camera.position = CameraPositions[aboba];
    }
    if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
    {
        SetUnitPath(currentSelectedUnit,currentCellPos);
    }
    if(IsKeyPressed(KEY_C))
    {
        SetTest(currentCellPos);
    }
}