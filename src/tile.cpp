#include "tile.h"
#include <cmath>

static float Lerp(float a, float b, float t) { return a + (b - a) * t; }

uint8_t RotateMaskCW(uint8_t m, int rot) {
    rot &= 3;
    while (rot--) {
        uint8_t up    = (m & PORT_UP)    ? 1 : 0;
        uint8_t right = (m & PORT_RIGHT) ? 1 : 0;
        uint8_t down  = (m & PORT_DOWN)  ? 1 : 0;
        uint8_t left  = (m & PORT_LEFT)  ? 1 : 0;

        m = 0;
        if (left)  m |= PORT_UP;
        if (up)    m |= PORT_RIGHT;
        if (right) m |= PORT_DOWN;
        if (down)  m |= PORT_LEFT;
    }
    return m;
}

float TileAnimAngleDeg(int animFrom, int animTo, float animT) {
    float fromAngle = (float)(animFrom & 3) * 90.0f;
    float toAngle   = (float)(animTo   & 3) * 90.0f;

    if (((animFrom & 3) == 3) && ((animTo & 3) == 0)) {
        toAngle = 360.0f;
    }

    if (animT < 0.0f) animT = 0.0f;
    if (animT > 1.0f) animT = 1.0f;

    return Lerp(fromAngle, toAngle, animT);
}

uint8_t Tile::BasePortsMask() const {
    switch (type) {
        case PipeType::Empty:    return 0;
        case PipeType::Straight: return (uint8_t)(PORT_UP | PORT_DOWN);                 // |
        case PipeType::Elbow:    return (uint8_t)(PORT_UP | PORT_RIGHT);                // L
        case PipeType::Tee:      return (uint8_t)(PORT_LEFT | PORT_UP | PORT_RIGHT);    // T
        case PipeType::Cross:    return (uint8_t)(PORT_UP | PORT_RIGHT | PORT_DOWN | PORT_LEFT);
        case PipeType::Start:    return (uint8_t)(PORT_RIGHT);
        case PipeType::End:      return (uint8_t)(PORT_LEFT);
    }
    return 0;
}

static Vector2 RotateVec(Vector2 v, float rad) {
    float cs = cosf(rad), sn = sinf(rad);
    return Vector2{ v.x * cs - v.y * sn, v.x * sn + v.y * cs };
}

void DrawPipeTile(Rectangle cell, const Tile& tile, bool showHint) {
    DrawRectangleRec(cell, Color{ 10, 35, 60, 255 });
    DrawRectangleLinesEx(cell, 2.0f, Fade(Color{ 60, 120, 170, 255 }, 0.35f));
    if (tile.selected) DrawRectangleLinesEx(cell, 4.0f, Fade(BLUE, 0.85f));

    if (tile.type == PipeType::Empty) {
        if (showHint) DrawText(".", (int)cell.x + 6, (int)cell.y + 6, 18, Fade(RAYWHITE, 0.35f));
        return;
    }

    Vector2 center{ cell.x + cell.width * 0.5f, cell.y + cell.height * 0.5f };

    float w = (cell.width < cell.height ? cell.width : cell.height);
    float thick = w * 0.18f;
    float inner = w * 0.28f;
    float edgeDist = w * 0.5f - w * 0.08f;

    Color pipeShadow = Color{ 120, 160, 185, 255 };
    Color pipeHi     = Color{ 190, 220, 240, 255 };

    float angleDeg = TileAnimAngleDeg(tile.animFrom, tile.animTo, tile.animT);
    float rad = angleDeg * (PI / 180.0f);

    auto drawArm = [&](Vector2 baseDir) {
        Vector2 dir = RotateVec(baseDir, rad);

        Vector2 mid  = { center.x + dir.x * inner,    center.y + dir.y * inner };
        Vector2 edge = { center.x + dir.x * edgeDist, center.y + dir.y * edgeDist };

        DrawLineEx(center, mid, thick, pipeShadow);
        DrawLineEx(mid, edge, thick, pipeShadow);

        DrawLineEx(center, mid, thick * 0.75f, pipeHi);
        DrawLineEx(mid, edge, thick * 0.75f, pipeHi);
    };

    uint8_t base = tile.BasePortsMask();
    if (base & PORT_UP)    drawArm(Vector2{  0.0f, -1.0f });
    if (base & PORT_RIGHT) drawArm(Vector2{  1.0f,  0.0f });
    if (base & PORT_DOWN)  drawArm(Vector2{  0.0f,  1.0f });
    if (base & PORT_LEFT)  drawArm(Vector2{ -1.0f,  0.0f });

    DrawCircleV(center, w * 0.10f, pipeShadow);
    DrawCircleV(center, w * 0.075f, pipeHi);

    if (tile.type == PipeType::Start) DrawCircleV(center, w * 0.05f, Color{ 80, 220, 120, 255 });
    if (tile.type == PipeType::End)   DrawCircleV(center, w * 0.05f, Color{ 220, 160, 80, 255 });

    if (showHint) {
        DrawText(TextFormat("T%d R%d", (int)tile.type, tile.rotation),
                 (int)cell.x + 6, (int)cell.y + 6, 16, Fade(RAYWHITE, 0.45f));
    }
}
