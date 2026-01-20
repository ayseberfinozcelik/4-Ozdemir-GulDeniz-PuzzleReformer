#include "raylib.h"
#include "game.h"

int main() {
    InitWindow(900, 700, "Pipe Rotation Puzzle (raylib)");
    SetTargetFPS(60);

    Game game;
    game.Init();

    while (!WindowShouldClose()) {
        game.Update();

        BeginDrawing();
        ClearBackground(RAYWHITE);
        game.Draw();
        EndDrawing();
    }

    game.Cleanup();
    CloseWindow();
    return 0;
}
