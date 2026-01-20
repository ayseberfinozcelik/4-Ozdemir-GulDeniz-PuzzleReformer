#include "tile.h"

static uint8_t RotateMask90(uint8_t m) {
    uint8_t out = 0;
    if (m & N) out |= E;
    if (m & E) out |= S;
    if (m & S) out |= W;
    if (m & W) out |= N;
    return out;
}

void Tile::Init(TileType t, int rot, Rectangle r) {
    type = t;
    rotation = rot % 4;
    rect = r;
    inPath = false;
}

void Tile::Rotate() {
    rotation = (rotation + 1) % 4;
}

bool Tile::Hit(Vector2 m) const {
    return CheckCollisionPointRec(m, rect);
}

uint8_t Tile::BaseMask() const {
    switch (type) {
        case TileType::Empty:   return 0;
        case TileType::Straight:return (uint8_t)(N | S);
        case TileType::Elbow:   return (uint8_t)(N | E);
        case TileType::Tee:     return (uint8_t)(N | E | W);
        case TileType::Cross:   return (uint8_t)(N | E | S | W);
        case TileType::Source:  return (uint8_t)(E);   // source çıkışı
        case TileType::Sink:    return (uint8_t)(W);   // sink sadece soldan kabul eder
        default: return 0;
    }
}

uint8_t Tile::RotatedMask() const {
    uint8_t m = BaseMask();
    for (int i = 0; i < rotation; i++) m = RotateMask90(m);
    return m;
}
