#ifndef INPUT_H
#define INPUT_H

#include "raylib.h"
#include "raymath.h"

typedef struct InputStruct {
    Vector2 axisRaw;
    Vector2 axisNorm;
    float magnitude;
    float magRaw;
    float deadzone;
    bool crouchHold;
    bool jumpPressed;
} InputStruct;

void InitInput(InputStruct* input);
void UpdateInput(InputStruct* input);

#endif