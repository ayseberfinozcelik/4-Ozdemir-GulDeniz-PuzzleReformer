#include "grid.h"
#include "raylib.h"
#include "flow.h"
#include "levels.h"

static Color PipeColor(bool inPath) {
    return inPath ? BLUE : DARKGRAY;
}

void Grid::Init(int r, int c) {
    rows = r;
    cols = c;

    levelCount = GetLevelCount();
    if (levelCount <= 0) levelCount = 10;
    levelIndex = 0;

    tiles.assign(rows * cols, Tile{});

    assets.Load();
    ApplyLevel(levelIndex);
}

void Grid::ApplyLevel(int idx) {
    for (int i = 0; i < rows * cols; i++) {
        Rectangle rr{ origin.x + (i % cols) * cell, origin.y + (i / cols) * cell, cell, cell };
        tiles[i].Init(TileType::Empty, 0, rr);
    }

    Level L = GetLevel(idx);

    for (int i = 0; i < rows * cols; i++) {
        tiles[i].type = L.types[i];
        tiles[i].rotation = L.rots[i] % 4;
        tiles[i].inPath = false;

        // scramble difficulty: most non-empty start randomized
        if (tiles[i].type != TileType::Empty &&
            tiles[i].type != TileType::Source &&
            tiles[i].type != TileType::Sink) {
            tiles[i].rotation = GetRandomValue(0, 3);
        }

        // keep Source/Sink stable (so levels are consistent)
        if (tiles[i].type == TileType::Source) tiles[i].rotation = 0;
        if (tiles[i].type == TileType::Sink)   tiles[i].rotation = 0;

        // Cross doesn't matter; still okay randomized but not needed
        if (tiles[i].type == TileType::Cross) tiles[i].rotation = 0;
    }

    solved = false;
    UpdateFlowState();
}

void Grid::NextLevel() {
    levelIndex = (levelIndex + 1) % levelCount;
    ApplyLevel(levelIndex);
}

void Grid::RestartLevel() {
    ApplyLevel(levelIndex);
}

void Grid::Update() {
    Vector2 m = GetMousePosition();

    hoverIndex = -1;
    for (int i = 0; i < (int)tiles.size(); i++) {
        if (tiles[i].type == TileType::Empty) continue;
        if (tiles[i].Hit(m)) { hoverIndex = i; break; }
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (hoverIndex >= 0) {
            tiles[hoverIndex].Rotate();
            UpdateFlowState();
        }
    }

    // Win durumunda SPACE ile sonraki levele geç
    if (solved && IsKeyPressed(KEY_SPACE)) {
        NextLevel();
    }

    // R ile restart
    if (IsKeyPressed(KEY_R)) {
        RestartLevel();
    }

    // === progressive movement (as connections form) ===
    ReachResult rr = ComputeReachable(tiles, rows, cols);
    if (rr.sourceIdx >= 0) {
        int best = rr.sourceIdx;
        int bestDist = 0;
        for (int i = 0; i < (int)tiles.size(); i++) {
            if (!rr.vis[i]) continue;
            if (rr.dist[i] > bestDist) { bestDist = rr.dist[i]; best = i; }
        }
        progressPath = ReconstructPathFromParent(rr.sourceIdx, rr.parent, best);
        float maxProgress = (progressPath.size() > 1) ? (float)(progressPath.size() - 1) : 0.0f;
        mouseProgress = (mouseProgress > maxProgress) ? maxProgress : mouseProgress;

        float dt = GetFrameTime();
        mouseProgress += mouseSpeed * dt;
        if (mouseProgress > maxProgress) mouseProgress = maxProgress;
    }
}

void Grid::UpdateFlowState() {
    for (auto &t : tiles) t.inPath = false;

    auto fr = ComputeFlow(tiles, rows, cols);
    if (!fr.connected) {
        solved = false;
        return;
    }

    auto path = ReconstructPath(fr, fr.sinkIdx);
    for (int idx : path) tiles[idx].inPath = true;

    solved = true;
}

bool Grid::IsSolved() const {
    return solved;
}

void Grid::DrawTileGraphics(const Tile& t) const {
    DrawRectangleRec(t.rect, Fade(LIGHTGRAY, 0.35f));
    DrawRectangleLinesEx(t.rect, 2, Fade(GRAY, 0.6f));

    // hover glow
    // (hoverIndex is applied in Draw() by drawing a second outline)

    if (t.type == TileType::Empty) return;

    // SOURCE / SINK markers
    if (t.type == TileType::Source) {
        DrawCircle((int)(t.rect.x + cell*0.25f), (int)(t.rect.y + cell*0.5f), 10, ORANGE);
    }
    if (t.type == TileType::Sink) {
        DrawCircle((int)(t.rect.x + cell*0.75f), (int)(t.rect.y + cell*0.5f), 10, RED);
    }

    // Pipe via rotated mask
    uint8_t m = t.RotatedMask();
    Color c = PipeColor(t.inPath);

    Vector2 center{ t.rect.x + cell/2, t.rect.y + cell/2 };
    float thick = 10.0f;

    DrawCircleV(center, thick/2, c);

    if (m & N) DrawRectangleV({center.x - thick/2, t.rect.y + 10}, {thick, center.y - (t.rect.y + 10)}, c);
    if (m & S) DrawRectangleV({center.x - thick/2, center.y}, {thick, (t.rect.y + cell - 10) - center.y}, c);
    if (m & W) DrawRectangleV({t.rect.x + 10, center.y - thick/2}, {center.x - (t.rect.x + 10), thick}, c);
    if (m & E) DrawRectangleV({center.x, center.y - thick/2}, {(t.rect.x + cell - 10) - center.x, thick}, c);
}

void Grid::Draw() {
        // background
    if (farmBg.id) DrawTexture(farmBg, 0, 0, WHITE);
    // ==== TOP HUD BAR ====
    // DrawRectangle(...RAYWHITE...) disabled
    DrawLine(0, 120, GetScreenWidth(), 120, Fade(GRAY, 0.5f));

    DrawText("PIPE ROTATION PUZZLE", 30, 25, 28, DARKGRAY);
    DrawText(TextFormat("Level %d / %d", levelIndex + 1, levelCount),
             30, 65, 22, GRAY);

    DrawText("R: Restart   SPACE: Next level (when solved)",
             GetScreenWidth() - 520, 35, 18, GRAY);

    // ==== GRID FRAME ====
    DrawRectangleLines((int)origin.x - 10, (int)origin.y - 10,
                       (int)(cols * cell) + 20,
                       (int)(rows * cell) + 20,
                       Fade(GRAY, 0.5f));

    // ==== TILES ====
    for (const auto &t : tiles) DrawTileGraphics(t);

    // draw mouse on current progress path
    if (progressPath.size() >= 1) {
        int seg = (int)mouseProgress;
        float tlerp = mouseProgress - (float)seg;
        if (seg >= (int)progressPath.size() - 1) { seg = (int)progressPath.size() - 1; tlerp = 0.0f; }

        Vector2 p = GetCellCenter(progressPath[seg]);
        if (seg + 1 < (int)progressPath.size()) {
            Vector2 q = GetCellCenter(progressPath[seg + 1]);
            p.x = p.x + (q.x - p.x) * tlerp;
            p.y = p.y + (q.y - p.y) * tlerp;
        }

        if (mouseTex.id) {
            Rectangle src{0,0,(float)mouseTex.width,(float)mouseTex.height};
            Rectangle dst{p.x, p.y, 48.0f, 48.0f};
            DrawTexturePro(mouseTex, src, dst, Vector2{24,24}, 0.0f, WHITE);
        } else {
            DrawCircleV(p, 10, ORANGE); // fallback
        }
    }

    if (hoverIndex >= 0) {
        DrawRectangleLinesEx(tiles[hoverIndex].rect, 4, Fade(BLUE, 0.35f));
    }

    // ==== FOOTER ====
    DrawLine(0, GetScreenHeight() - 60, GetScreenWidth(), GetScreenHeight() - 60, Fade(GRAY, 0.3f));
    DrawText("Click tiles to rotate", 30, GetScreenHeight() - 45, 18, DARKGRAY);

    // ==== WIN PANEL ====
    if (solved) {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.25f));

        Rectangle panel{ static_cast<float>(GetScreenWidth()/2 - 220), static_cast<float>(GetScreenHeight()/2 - 90), 440.0f, 180.0f };
        DrawRectangleRec(panel, RAYWHITE);
        DrawRectangleLinesEx(panel, 3, DARKGRAY);

        DrawText("LEVEL COMPLETE!", panel.x + 60, panel.y + 30, 28, GREEN);
        DrawText("Press SPACE for next level", panel.x + 50, panel.y + 80, 20, DARKGRAY);
        DrawText("R to replay level", panel.x + 120, panel.y + 115, 18, GRAY);
    }
}

void Grid::Cleanup() {
    if (farmBg.id) UnloadTexture(farmBg);
    if (mouseTex.id) UnloadTexture(mouseTex);
}

Vector2 Grid::GetCellCenter(int idx) const {
    const Tile& t = tiles[idx];
    return Vector2{ t.rect.x + t.rect.width/2.0f, t.rect.y + t.rect.height/2.0f };
}
