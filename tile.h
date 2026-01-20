#pragma once
#include "raylib.h"
#include <cstdint>

enum class TileType : int {
    Empty = 0,
    Straight,   // I
    Elbow,      // L
    Tee,        // T
    Cross,      // +
    Source,
    Sink
};

// Bitmask: N=1, E=2, S=4, W=8
enum DirMask : uint8_t {
    N = 1 << 0,
    E = 1 << 1,
    S = 1 << 2,
    W = 1 << 3
};

struct Tile {
    TileType type = TileType::Empty;
    int rotation = 0; // 0..3 (0,90,180,270)
    Rectangle rect{};
    bool inPath = false;

    void Init(TileType t, int rot, Rectangle r);
    void Rotate();
    bool Hit(Vector2 m) const;

    uint8_t BaseMask() const;      // mask at rotation=0
    uint8_t RotatedMask() const;   // mask with current rotation applied
};
