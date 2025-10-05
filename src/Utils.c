#include "Utils.h"

float AngleLerp(float currentAngle,float targetAngle,float step)
{
    currentAngle = fmod(currentAngle, 360.0f);
    targetAngle = fmod(targetAngle, 360.0f);


    float delta = targetAngle - currentAngle;
    if(delta > 180.0f) delta -= 360.0f;
    else if (delta < -180.0f) delta += 360.0f;

    return fmod(currentAngle + delta * step*GetFrameTime(), 360.0f);
};