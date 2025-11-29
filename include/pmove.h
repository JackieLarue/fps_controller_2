#ifndef PMOVE_H
#define PMOVE_H

#include <raylib.h>
#include <raymath.h>

#include "input.h"

#define GRAVITY 32.0f
#define MAX_SPEED 20.0f
#define CROUCH_SPEED 5.0f
#define JUMP_FORCE 12.0f
#define MAX_ACCEL 150.0f

#define ACCEL_FORWARD   20.0f
#define ACCEL_BACKWARD  10.0f
#define ACCEL_STRAFE    14.0f
#define AIR_CONTROL     0.1f    // how much acceleration still applies in air (0 = none, 1 = full)

// Grounded drag
#define FRICTION 0.86f
// Increasing air drag, increases strafing speed
#define AIR_DRAG 0.98f
// Responsiveness for turning movement direction to looked direction
#define CONTROL 15.0f
#define CROUCH_HEIGHT 0.0f
#define STAND_HEIGHT 1.0f
#define BOTTOM_HEIGHT 0.5f

#define RENDER_WIDTH 640
#define RENDER_HEIGHT 480

#define MAX(a, b) ((a)>(b)? (a) : (b))
#define MIN(a, b) ((a)<(b)? (a) : (b))


typedef struct phys_parameters {
    float gravity;
    float maxSpeed;
    float crouchSpeed;
    float jumpForce;
    float maxAccel;
    float friction;
    float airDrag;
    float control;
    float crouchHeight;
    float standHeight;
    float bottomHeight;
    float strafeMod;
    float backpedalMod;
} phys_parameters;

typedef enum MoveState {
    MOVE_IDLE,
    MOVE_WALK,
    MOVE_SPRINT,
    MOVE_AIR,
    //MOVE_SNEAK,
    //MOVE_CRAWL,
    //MOVE_CLIMB,
    //MOVE_CLAMBER,
    //MOVE_WALL_RUN,
    //MOVE_SLIDE
} MoveState;

// PlayerStruct structure
typedef struct {
    Vector3 position;
    Vector3 velocity;
    Vector3 dir;
    bool isGrounded;

    Vector2 sensitivity;
    Vector2 lookRotation;
    float headLerp;
    Vector2 lean;

    InputStruct input;
    phys_parameters param;
    MoveState state;
} PlayerStruct;

void UpdatePlayer(PlayerStruct* body, float delta);

#endif