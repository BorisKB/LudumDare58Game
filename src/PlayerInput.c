#include "PlayerInput.h"

#define BORDER_X 9
#define BORDER_MAX_Z 8
#define BORDER_MIN_Z -14
#define BORDER_MAX_Y 15
#define BORDER_MIN_Y 5
#define CAMERA_SPEED_MAX 10
#define CAMERA_SPEED_MIN 10
#define CAMERA_SPEED_Y 20
#define UNSELECTED 10000

const Vector3 CameraPositions[2] = {{0,15,-5}, {0,0.1f,-5}};
Vector3 mousePos;
Vector3 currentCellPos;
unsigned int currentSelectedUnit = UNSELECTED;
void DrawInput()
{
    if(currentSelectedUnit == UNSELECTED) return;
    DrawCube(currentCellPos,CELL_SIZE,0.2f,CELL_SIZE, BLUE);
    DrawSphere(mousePos,0.1f,RED);
    DrawSelectedUnitPath(currentSelectedUnit);
}
void MoveMyCamera(float delta)
{
    static float wheel;
    wheel = GetMouseWheelMove();
    if (wheel != 0.0f) 
    {
        camera.position.y -= wheel * delta * CAMERA_SPEED_Y;
        camera.position.y = camera.position.y < BORDER_MIN_Y ? BORDER_MIN_Y : camera.position.y;
        camera.position.y = camera.position.y > BORDER_MAX_Y ? BORDER_MAX_Y : camera.position.y;
    }
    static float cameraSpeed;
    cameraSpeed = Lerp(CAMERA_SPEED_MIN, CAMERA_SPEED_MAX, (camera.position.y - BORDER_MIN_Y) / (BORDER_MAX_Y - BORDER_MIN_Y));
    if(IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
    {
        camera.position.z = Clamp(camera.position.z + delta * cameraSpeed, BORDER_MIN_Z, BORDER_MAX_Z);
        camera.target.z = camera.position.z + 5;
    }
    if(IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
    {
        camera.position.z = Clamp(camera.position.z - delta * cameraSpeed, BORDER_MIN_Z, BORDER_MAX_Z);
        camera.target.z = camera.position.z + 5;
    }
    if(IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
    {
        camera.position.x = Clamp(camera.position.x + delta * cameraSpeed, -BORDER_X, BORDER_X);
        camera.target.x = camera.position.x;
    }
    if(IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
    {
        camera.position.x = Clamp(camera.position.x - delta * cameraSpeed, -BORDER_X, BORDER_X);
        camera.target.x = camera.position.x;
    }
}
char CheckUnitDetection(BoundingBox *collider, Ray *ray, RayCollision *collision)
{
    for (unsigned int i = 0; i < currentUnitCount; ++i)
    {
        GetUnitCollider(i, collider);
        *collision = GetRayCollisionBox(*ray, *collider);
        if(collision->hit)
        {
            currentSelectedUnit = i;
            SelectUnit(i);
            return 1;
        }
    }
    return 0;
}
char CheckBuildingDetection(BoundingBox *collider, Ray *ray, RayCollision *collision)
{
    GetBuildingCollider(collider);
    *collision = GetRayCollisionBox(*ray, *collider);
    if(collision->hit)
    {
        isBuildingSelected = 1;
        return 1;
    }
    return 0;
}
unsigned int CheckScrapDetection(BoundingBox *collider, Ray *ray, RayCollision *collision)
{
    for (unsigned int i = 0; i < currentScrapCount; i++)
    {
        if(IsScrapBind(i) == 1) continue;
        
        GetScrapColldier(i, collider);
        *collision = GetRayCollisionBox(*ray,*collider);
        if(collision->hit)
        {
            return i;
        }
    }
    return UNSELECTED;
}
void ChekHotKeys()
{
    for (int i = KEY_ONE; i <= KEY_NINE; ++i)
    if(IsKeyPressed(i))
    {
        if(currentUnitCount > i -KEY_ONE)
        {
            UnscelectAllUnits();
            isBuildingSelected = 0;
            currentSelectedUnit = i-KEY_ONE;
            SelectUnit(currentSelectedUnit);
        }
    }
}
void UnitCommand()
{
    static Ray ray = { 0 };
    static RayCollision collision = { 0 };  
    static BoundingBox collider = {0};
    static Vector3 position = {0};
    if(currentSelectedUnit >= currentUnitCount) 
    {
        currentSelectedUnit = UNSELECTED;
        UnscelectAllUnits();
    }
    ray = GetScreenToWorldRay(GetMousePosition(), camera);
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        currentSelectedUnit = UNSELECTED;
        UnscelectAllUnits();
        PressUnitInfoShowButton();
        if(CheckBuildingButtonPlayerInput() == 0)
        {
            isBuildingSelected = 0;
            if(CheckUnitDetection(&collider, &ray, &collision) == 1){}
            else if(CheckBuildingDetection(&collider, &ray, &collision) == 1){}
        }

    }
    if(currentSelectedUnit != UNSELECTED)
    {
            
        if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && IsUnitCanDoCommand(currentSelectedUnit) == 1)
        {
            // укаказать лутать -> вернуться на базу -> здать металлолом 
            unsigned int scrapId = CheckScrapDetection(&collider, &ray, &collision);
            if(scrapId != UNSELECTED)
            {
                //unit command to loot
                SetUnitCommandLoot(currentSelectedUnit, scrapId);
            }
            else if(currentCellPos.y != -1000)
                SetUnitCommandMove(currentSelectedUnit,currentCellPos);
        }
    }
}
void UpdateInput(float delta)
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
    if(IsKeyPressed(KEY_C))
    {
        SetTest(currentCellPos);
    }
    ChekHotKeys();
    MoveMyCamera(delta);
    UnitCommand();
    if(IsKeyPressed(KEY_P))
    {
        static char isPause = 0;
        isPause = isPause == 0 ? 1 : 0;
        if(isPause == 0) PauseMusicStream(music);
        else ResumeMusicStream(music);
    }
}