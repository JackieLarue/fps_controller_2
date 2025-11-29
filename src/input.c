#include "main.h"

void InitInput(InputStruct* input) {
    input->deadzone = 0.05f;
}

void UpdateInput(InputStruct* input) {
    char sideway = (IsKeyDown(KEY_D) - IsKeyDown(KEY_A));
    char forward = (IsKeyDown(KEY_W) - IsKeyDown(KEY_S));
    input->crouchHold = IsKeyDown(KEY_LEFT_CONTROL);
    input->jumpPressed = IsKeyPressed(KEY_SPACE);

    input->axisRaw = (Vector2) { (float)sideway, (float)forward };
    input->magRaw = Vector2Length(input->axisRaw);

    input->axisNorm = Vector2Normalize(input->axisRaw);
}
