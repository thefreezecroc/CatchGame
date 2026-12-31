#include "raylib.h"
#include "Constants.h"
#include "Game.h"

int main() {
    InitWindow(Constants::SCREEN_WIDTH, Constants::SCREEN_HEIGHT, Constants::WINDOW_TITLE);
    SetExitKey(KEY_NULL);
    SetTargetFPS(Constants::TARGET_FPS);
    InitAudioDevice();

    Game game;

    while (!WindowShouldClose()) {

        game.Update();
        game.HandleInput();

        BeginDrawing();
        ClearBackground(WHITE);
            
        game.Draw();
        EndDrawing();
    }

    CloseAudioDevice();
    CloseWindow();
    return 0;
}