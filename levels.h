#pragma once
#include <vector>
#include "tile.h"

struct Level {
    int rows = 6;
    int cols = 6;
    // tiles size = rows*cols, rotations are initial rotations (will be scrambled except fixed ones)
    std::vector<TileType> types;
    std::vector<int> rots;
};

// returns total number of levels
int GetLevelCount();

// fills out the level definition for index [0..count-1]
Level GetLevel(int index);
