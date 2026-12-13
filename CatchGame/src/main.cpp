#include "raylib.h"

int main() {
    InitWindow(800, 600, "Catch Game - Setup Test");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(DARKGRAY);
        DrawText("Raylib is working!", 280, 280, 24, RAYWHITE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}