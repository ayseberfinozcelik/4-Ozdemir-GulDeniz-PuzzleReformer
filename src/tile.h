#pragma once
#include "raylib.h"
#include <cstdint>

enum class PipeType : int {
    Empty   = 0,
    Straight= 1,
    Elbow   = 2,
    Tee     = 3,
    Cross   = 4,
    Start   = 5,
    End     = 6
};

// Port bitleri: Up=1, Right=2, Down=4, Left=8
static constexpr uint8_t PORT_UP    = 1 << 0;
static constexpr uint8_t PORT_RIGHT = 1 << 1;
static constexpr uint8_t PORT_DOWN  = 1 << 2;
static constexpr uint8_t PORT_LEFT  = 1 << 3;

// mask'i 90° CW döndür (Up->Right->Down->Left->Up)
uint8_t RotateMaskCW(uint8_t mask, int rot);

// Animasyon için açı (derece). (3->0 wrap dahil)
float TileAnimAngleDeg(int animFrom, int animTo, float animT);

struct Tile {
    PipeType type = PipeType::Empty;

    int rotation = 0;     // 0..3
    bool selected = false;
    bool locked = false;

    // rotate animation
    float animT = 1.0f;   // 0..1
    int animFrom = 0;
    int animTo = 0;

    uint8_t BasePortsMask() const;
    uint8_t PortsMask() const { return RotateMaskCW(BasePortsMask(), rotation); }
};

void DrawPipeTile(Rectangle cell, const Tile& tile, bool showHint);
