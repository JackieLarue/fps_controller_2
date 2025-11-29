#ifndef MAIN_H
#define MAIN_H

#include "raylib.h"
#include "raymath.h"
#include <stdio.h>

#include "pmove.h"
#include "input.h"
#include "stateMachine.h"

//----------------------------------------------------------------------------------
// Module Functions Declaration
//----------------------------------------------------------------------------------
void DrawLevel(void);
void UpdateCameraFPS(Camera* camera, PlayerStruct* player);

#endif