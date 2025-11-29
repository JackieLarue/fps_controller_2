#include "main.h"

void UpdatePlayer(PlayerStruct* body, float delta) {
    float rot = body->lookRotation.x;
    Vector2 input = (Vector2) { body->input.axisNorm.x, -body->input.axisNorm.y };
    
    input.x *= body->param.strafeMod;
    input.y *= (input.y > 0.0f) ? body->param.backpedalMod : 1.0f;
    
    body->input.magnitude = Vector2Length(input);

    if (body->isGrounded) {
        if (body->input.jumpPressed) {
            body->velocity.y = body->param.jumpForce;
            body->isGrounded = false;
        }
    } else {
        body->velocity.y -= body->param.gravity * delta;
    }

    Vector3 front = (Vector3) { sin(+rot), 0.f, cos(+rot) };
    Vector3 right = (Vector3) { cos(-rot), 0.f, sin(-rot) };

    Vector3 desiredDir = (Vector3) {
        input.x * right.x + input.y * front.x,
        0.0f,
        input.x * right.z + input.y * front.z,
    };
    body->dir = Vector3Lerp(body->dir, desiredDir, body->param.control * delta);

    float decel = (body->isGrounded ? body->param.friction : body->param.airDrag);
    Vector3 hvel = (Vector3) { body->velocity.x * decel, 0.0f, body->velocity.z * decel };

    float hvelLength = Vector3Length(hvel); // Magnitude
    if (hvelLength < (body->param.maxSpeed * 0.01f)) hvel = (Vector3) { 0 };

    if (body->isGrounded) {
        // This is what creates strafing
        float speed = Vector3DotProduct(hvel, body->dir);

        // Whenever the amount of acceleration to add is clamped by the maximum acceleration constant,
        // a Player can make the speed faster by bringing the direction closer to horizontal velocity angle
        // More info here: https://youtu.be/v3zT3Z5apaM?t=165
        float maxSpeed = (body->input.crouchHold ? body->param.crouchSpeed : body->param.maxSpeed);
        float accel = Clamp(maxSpeed - speed, 0.f, body->param.maxAccel * delta);
        hvel.x += body->dir.x * accel;
        hvel.z += body->dir.z * accel;
    }

    body->velocity.x = hvel.x;
    body->velocity.z = hvel.z;

    body->position = Vector3Add(body->position, Vector3Scale(body->velocity, delta));

    // Fancy collision system against the floor
    if (body->position.y <= 0.0f) {
        body->position.y = 0.0f;
        body->velocity.y = 0.0f;
        body->isGrounded = true; // Enable jumping
    }
}

void CheckMoves(PlayerStruct* player) {
    switch (player->state) {
        case MOVE_IDLE:
            break;
        case MOVE_WALK:
            break;
        case MOVE_SPRINT:
            break;
        case MOVE_AIR:
            break;        
    }
}

void UpdateBodyMe(PlayerStruct* player) {
    CheckMoves(player);
    switch (player->state) {
        case MOVE_IDLE:
            break;
        case MOVE_WALK:
            break;
        case MOVE_SPRINT:
            break;
        case MOVE_AIR:
            break;
    }
}
/**/