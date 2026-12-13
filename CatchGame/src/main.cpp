#include "raylib.h"
#include "Constants.h"
#include "Game.h"

int main() {
    InitWindow(Constants::SCREEN_WIDTH, Constants::SCREEN_HEIGHT, Constants::WINDOW_TITLE);
    SetTargetFPS(Constants::TARGET_FPS);

    Game game;

    while (!WindowShouldClose()) {

        game.Update();
        game.HandleInput();

        BeginDrawing();
        ClearBackground(WHITE);
            
        game.Draw();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}