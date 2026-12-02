#include <iostream>

#include "raylib.h"
#include "raymath.h"
static constexpr int width = 1000;
static constexpr int height = 650;
static const char* window_title = "Shader";
static const Vector2 pos = {.x = 500, .y = 500};
int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    InitWindow(width, height, window_title);
    SetTargetFPS(60);
    Camera3D camera = {
        .position = {.x = .0f, .y = 25.f, .z = 25.f},
        .target = Vector3Zero(),
        .up = Vector3UnitY,
        .fovy = 60.f,
        .projection = CAMERA_PERSPECTIVE
    };
    Shader shader = LoadShader("../resources/shader_rectangle/vertex.glsl", "../resources/shader_rectangle/fragment.glsl");
    const Texture2D texture = LoadTexture("../resources/texture/metallic.png");
    const int u_time = GetShaderLocation(shader, "u_time");
    const int u_resolution = GetShaderLocation(shader, "u_resolution");
    const int u_mouse = GetShaderLocation(shader, "u_mouse");
    const int currentColor = GetShaderLocation(shader, "currentColor+");
    const int posSphere = GetShaderLocation(shader, "posSphere");
    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_R)) {
            shader = LoadShader("../resources/shader_rectangle/vertex.glsl", "../resources/shader_rectangle/fragment.glsl");
        }
        const float deltaTime = GetFrameTime();
        if (IsKeyDown(KEY_W)) pos.y -= 500 * deltaTime;
        if (IsKeyDown(KEY_S)) pos.y += 500 * deltaTime;
        if (IsKeyDown(KEY_A)) pos.x -= 500 * deltaTime;
        if (IsKeyDown(KEY_D)) pos.x += 500 * deltaTime;

        const auto time = static_cast<float>(GetTime());
        SetShaderValue(shader, u_time, &time, SHADER_UNIFORM_FLOAT);
        const auto resolution = Vector2{.x = static_cast<float>(GetScreenWidth()), .y = static_cast<float>(GetScreenHeight())};
        SetShaderValue(shader, u_resolution, &resolution, SHADER_UNIFORM_VEC2);
        const Vector2 mouse = GetMousePosition();
        SetShaderValue(shader, u_mouse, &mouse, SHADER_UNIFORM_VEC2);
        Vector4 color = {.x = 1.0, .y = 1.0, .z = 1.0, .w = 1.0};
        SetShaderValue(shader, currentColor, &color, SHADER_UNIFORM_VEC3);

        SetShaderValue(shader, posSphere, &pos, SHADER_UNIFORM_VEC2);
        const int centerX = (GetScreenWidth() - texture.width) / 2.f;
        const int centerY = (GetScreenHeight() - texture.height) / 2.f;
        BeginDrawing();
           ClearBackground(BLACK);
             BeginShaderMode(shader);
              DrawTexture(texture, centerX, centerY, WHITE);
             EndShaderMode();
        DrawFPS(10, 10);
        EndDrawing();
    }
    UnloadShader(shader);
    UnloadTexture(texture);
    CloseWindow();
    return 0;
 }
