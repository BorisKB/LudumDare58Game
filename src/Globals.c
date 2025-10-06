#include "Globals.h"

int screen_width = 1280;
int screen_height = 720;
Camera camera = {
    .position = {0,15,-5},
    .target = {0,0,0},
    .fovy = 60.0f,
    .projection = CAMERA_PERSPECTIVE,
    .up = {0,1,0}
};
char showAllInfo = 0;