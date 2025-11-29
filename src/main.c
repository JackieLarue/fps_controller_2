#include "main.h"

int GetIntegerScale(int width, int height) {
    int scaleX = width / RENDER_WIDTH;
    int scaleY = height / RENDER_HEIGHT;
    int scale = scaleX < scaleY ? scaleX : scaleY;
    return (scale < 1) ? 1 : scale;
}

Rectangle CalcDestRectangle(int width, int height) {
    int scale = GetIntegerScale(width, height);
    int scaledWidth = RENDER_WIDTH * scale;
    int scaledHeight = RENDER_HEIGHT * scale;

    int offsetX = (width - scaledWidth) / 2;
    int offsetY = (height - scaledHeight) / 2;

    return (Rectangle) {
        (float)offsetX,
        (float)offsetY,
        (float)scaledWidth,
        (float)scaledHeight
    };
}

phys_parameters GetParameters(void) {
    return (phys_parameters) {
        .gravity = 32.0f,
        .maxSpeed = 20.0f,
        .crouchSpeed = 5.0f,
        .jumpForce = 12.0f,
        .maxAccel = 150.0f,
        .friction = 0.86f,
        .airDrag = 1.0f,
        .control = 15.0f,
        .crouchHeight = 0.0f,
        .standHeight = 1.0f,
        .bottomHeight = 0.5f,
        .strafeMod = 0.75f,
        .backpedalMod = 0.5f
    };
}

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void) {
    // Initialization
    //--------------------------------------------------------------------------------------
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(1920, 1080, "fps controller 2");
    SetWindowMinSize(320, 200);

    // Load render texture to draw all our objects
    RenderTexture2D target = LoadRenderTexture(RENDER_WIDTH, RENDER_HEIGHT);
    SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);

    // The target's height is flipped (in the source Rectangle), due to OpenGL reasons
    Rectangle sourceRec = { 0.0f,
                            0.0f,
                            (float)target.texture.width,
                            -(float)target.texture.height };
    
    PlayerStruct player = { 0 };
    player.param = GetParameters();
    player.state = MOVE_IDLE;
    player.sensitivity = (Vector2) { 0.001f, 0.001f };
    player.headLerp = STAND_HEIGHT;
    InitInput(&player.input);
    // Initialize camera variables
    // NOTE: UpdateCameraFPS() takes care of the rest
    Camera camera = { 0 };
    camera.fovy = 70.0f;
    camera.projection = CAMERA_PERSPECTIVE;
    camera.position = (Vector3) {
        player.position.x,
        player.position.y + (BOTTOM_HEIGHT + player.headLerp),
        player.position.z,
    };

    Camera2D screenSpaceCamera = { 0 };
    screenSpaceCamera.zoom = 1.0f;

    UpdateCameraFPS(&camera, &player); // Update camera parameters

    DisableCursor();          // Limit cursor to relative movement inside the window

    SetTargetFPS(60);         // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    // Main game loopvelocity
    while (!WindowShouldClose()) {
        float delta = GetFrameTime();
        
        if (IsKeyPressed(KEY_F11)) ToggleBorderlessWindowed();
        Vector2 mouseDelta = GetMouseDelta();
        player.lookRotation.x -= mouseDelta.x * player.sensitivity.x;
        player.lookRotation.y += mouseDelta.y * player.sensitivity.y;
        
        UpdateInput(&player.input);
        UpdatePlayer(&player, delta);

        player.headLerp = Lerp(player.headLerp, (player.input.crouchHold ? CROUCH_HEIGHT : STAND_HEIGHT), 20.0f * delta);
        camera.position = (Vector3) {
            player.position.x,
            player.position.y + (BOTTOM_HEIGHT + player.headLerp),
            player.position.z,
        };

        player.lean.x = Lerp(player.lean.x, player.input.axisNorm.x * 0.020f, 10.0f * delta);
        player.lean.y = Lerp(player.lean.y, player.input.axisNorm.y * 0.015f, 10.0f * delta);

        Rectangle destRec = CalcDestRectangle(GetScreenWidth(), GetScreenHeight());

        UpdateCameraFPS(&camera, &player);
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginTextureMode(target);
            ClearBackground(WHITE);

            BeginMode3D(camera);
                DrawLevel();
            EndMode3D();
        EndTextureMode();

        BeginDrawing();
            ClearBackground(BLACK);
            BeginMode2D(screenSpaceCamera);
                DrawTexturePro(target.texture, sourceRec, destRec, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
                DrawText(
                    TextFormat(
                        "X: %.2f Y: %.2f Z: %.2f", 
                        player.velocity.x, 
                        player.velocity.y,
                        player.velocity.z
                    ), 0, 0, 30, RED);
                DrawText(
                    TextFormat(
                        "MagRaw: %.2f MagMod: %.2f", 
                        player.input.magRaw, 
                        player.input.magnitude
                        //player.input.magvec
                    ), 0, 30, 30, RED);
            EndMode2D();
        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    UnloadRenderTexture(target);
    CloseWindow(); // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}

// Update camera for FPS behaviour
void UpdateCameraFPS(Camera* camera, PlayerStruct* player) {
    const Vector3 up = (Vector3){ 0.0f, 1.0f, 0.0f };
    const Vector3 targetOffset = (Vector3){ 0.0f, 0.0f, -1.0f };

    // Rotate only around Y axis (yaw)
    Vector3 yaw = Vector3RotateByAxisAngle(targetOffset, up, player->lookRotation.x);

    // Apply lean only to camera up vector
    camera->up = Vector3RotateByAxisAngle(up, yaw, player->lean.x);
    camera->target = Vector3Add(camera->position, yaw);
}

// Draw game level
void DrawLevel(void) {
    const int floorExtent = 25;
    const float tileSize = 5.0f;
    const Color tileColor1 = (Color) { 150, 200, 200, 255 };

    // Floor tiles
    for (int y = -floorExtent; y < floorExtent; y++) {
        for (int x = -floorExtent; x < floorExtent; x++) {
            if ((y & 1) && (x & 1)) {
                DrawPlane(
                    (Vector3) { x * tileSize, 0.0f, y * tileSize },
                    (Vector2) { tileSize, tileSize },
                    tileColor1
                );
            } else if (!(y & 1) && !(x & 1)) {
                DrawPlane(
                    (Vector3) { x * tileSize, 0.0f, y * tileSize },
                    (Vector2) { tileSize, tileSize },
                    LIGHTGRAY
                );
            }
        }
    }

    const Vector3 towerSize = (Vector3) { 16.0f, 32.0f, 16.0f };
    const Color towerColor = (Color) { 150, 200, 200, 255 };

    Vector3 towerPos = (Vector3) { 16.0f, 16.0f, 16.0f };
    DrawCubeV(towerPos, towerSize, towerColor);
    DrawCubeWiresV(towerPos, towerSize, DARKBLUE);

    towerPos.x *= -1;
    DrawCubeV(towerPos, towerSize, towerColor);
    DrawCubeWiresV(towerPos, towerSize, DARKBLUE);

    towerPos.z *= -1;
    DrawCubeV(towerPos, towerSize, towerColor);
    DrawCubeWiresV(towerPos, towerSize, DARKBLUE);

    towerPos.x *= -1;
    DrawCubeV(towerPos, towerSize, towerColor);
    DrawCubeWiresV(towerPos, towerSize, DARKBLUE);

    // Red sun
    DrawSphere((Vector3) { 300.0f, 300.0f, 0.0f }, 100.0f, (Color) { 255, 0, 0, 255 });
}
