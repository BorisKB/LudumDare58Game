#if defined(_WIN32)
#define NOGDI
#define NOUSER
#endif
#define WIN32_LEAN_AND_MEAN
#define RAYLIB_NO_WINDOWS_H
#include "windows.h"
#if defined(_WIN32)
#undef near
#undef far
#endif
#include "raylib.h"
#define RAYMATH_IMPLEMENTATION
#include "raymath.h"

#include "Loader.h"
#include "Globals.h"
#include "BaseUI.h"
#include "AstarNavigation.h"
#include "PlayerInput.h"
#include "MapGeneration.h"
#include "NavigationManager.h"
#include "Manager.h"
#include "Particle.h"
#include "Menu.h"