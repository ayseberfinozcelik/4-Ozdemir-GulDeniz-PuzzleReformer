#include "game.h"
#include "raylib.h"

void Game::Init() {
    grid.Init(6, 6);
}

void Game::Update() {
    grid.Update();
    win = grid.IsSolved();
}

void Game::Draw() {
        grid.Draw();

    if (win) {
        DrawText("YOU WIN!", 360, 640, 28, GREEN);
    }
}

void Game::Cleanup() {
    grid.Cleanup();
}
