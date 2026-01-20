#pragma once
#include "grid.h"

class Game {
public:
    void Init();
    void Update();
    void Draw();
    void Cleanup();

private:
    Grid grid;
    bool win = false;
};
