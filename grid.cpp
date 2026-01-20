#include "grid.h"
#include "raylib.h"
#include "flow.h"
#include "levels.h"

static Color PipeColor(bool inPath) {
    Color brown = { 110, 70, 30, 255 }; // güzel koyu kahverengi
    return inPath ? BLUE : brown;
}

// Pipe center-line helpers (character will walk exactly on the pipe line)
static float PipeLineX(const Rectangle& r) { return r.x + r.width  * 0.5f; }
static float PipeLineY(const Rectangle& r) { return r.y + r.height * 0.5f; }

void Grid::Init(int r, int c) {
    rows = r;
    cols = c;

    levelCount = GetLevelCount();
    if (levelCount <= 0) levelCount = 10;
    levelIndex = 0;

    tiles.assign(rows * cols, Tile{});

    // Load background (assets.cpp)
    assets.Load();

    // --- PLAYER SHEET (macOS PNG workaround) ---
    // File: assets/textures/characters/player_sheet.png
    {
        const char* p1 = "assets/textures/characters/player_sheet.png";
        const char* p2 = "../assets/textures/characters/player_sheet.png";
        const char* path = FileExists(p1) ? p1 : p2;

        Image img = LoadImage(path);
        mouseTex = LoadTextureFromImage(img);
        UnloadImage(img);

        SetTextureFilter(mouseTex, TEXTURE_FILTER_POINT);
    }

    // =========================================================
    // GRID ORTALAMA (HUD/FOOTER alanını hesaba katar)
    // =========================================================
    const float topUI = 120.0f;     // üst hud çizgisine kadar
    const float bottomUI = 60.0f;   // alt footer alanı

    float availW = (float)GetScreenWidth();
    float availH = (float)GetScreenHeight() - topUI - bottomUI;

    // Eğer grid ekrana sığmıyorsa cell'i otomatik küçült
    float gridW = cols * cell;
    float gridH = rows * cell;

    float sx = (gridW > 0.0f) ? (availW / gridW) : 1.0f;
    float sy = (gridH > 0.0f) ? (availH / gridH) : 1.0f;
    float s = sx < sy ? sx : sy;
    if (s > 1.0f) s = 1.0f; // büyütme yapma
    if (s < 0.1f) s = 0.1f; // aşırı küçülmesin

    cell *= s;

    // Yeni cell ile tekrar hesapla ve ortala
    gridW = cols * cell;
    gridH = rows * cell;

    origin.x = (availW - gridW) * 0.5f;
    origin.y = topUI + (availH - gridH) * 0.5f;
    // =========================================================

    ApplyLevel(levelIndex);
}

void Grid::ApplyLevel(int idx) {
    for (int i = 0; i < rows * cols; i++) {
        Rectangle rr{
            origin.x + (i % cols) * cell,
            origin.y + (i / cols) * cell,
            cell,
            cell
        };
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

        // keep Source/Sink stable
        if (tiles[i].type == TileType::Source) tiles[i].rotation = 0;
        if (tiles[i].type == TileType::Sink)   tiles[i].rotation = 0;

        // Cross doesn't matter
        if (tiles[i].type == TileType::Cross) tiles[i].rotation = 0;
    }

    solved = false;

    // RESET character progress when level changes/restarts
    mouseProgress = 0.0f;
    progressPath.clear();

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
        if (mouseProgress > maxProgress) mouseProgress = maxProgress;

        float dt = GetFrameTime();

        // slower movement (50% slower)
        mouseProgress += mouseSpeed * 0.5f * dt;

        if (mouseProgress > maxProgress) mouseProgress = maxProgress;
    } else {
        // if no reachable path, keep character at start
        mouseProgress = 0.0f;
        progressPath.clear();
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
    // Background
    if (assets.bg.id) {
        Rectangle src{ 0, 0, (float)assets.bg.width, (float)assets.bg.height };
        Rectangle dst{ 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() };
        DrawTexturePro(assets.bg, src, dst, Vector2{0, 0}, 0.0f, WHITE);
    } else {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), DARKGREEN);
    }

    // ==== TOP HUD BAR ====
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

    // ==== CHARACTER (sprite sheet -> only 1st frame) ====
    if (!progressPath.empty()) {
        float maxProgress = (progressPath.size() > 1) ? (float)(progressPath.size() - 1) : 0.0f;
        float prog = mouseProgress;
        if (prog < 0.0f) prog = 0.0f;
        if (prog > maxProgress) prog = maxProgress;

        int seg = (int)prog;
        float tlerp = prog - (float)seg;

        // clamp end: stop exactly on the last tile's pipe line
        if (seg >= (int)progressPath.size() - 1) {
            seg = (int)progressPath.size() - 1;
            tlerp = 0.0f;
        }

        int a = progressPath[seg];
        int b = (seg + 1 < (int)progressPath.size()) ? progressPath[seg + 1] : a;

        Rectangle ra = tiles[a].rect;
        Rectangle rb = tiles[b].rect;

        int ax = a % cols, ay = a / cols;
        int bx = b % cols, by = b / cols;

        float x = PipeLineX(ra);
        float y = PipeLineY(ra);

        if (a == b) {
            x = PipeLineX(ra);
            y = PipeLineY(ra);
        } else if (bx != ax) {
            float x0 = PipeLineX(ra);
            float x1 = PipeLineX(rb);
            y = PipeLineY(ra);
            x = x0 + (x1 - x0) * tlerp;
        } else if (by != ay) {
            float y0 = PipeLineY(ra);
            float y1 = PipeLineY(rb);
            x = PipeLineX(ra);
            y = y0 + (y1 - y0) * tlerp;
        }

        Vector2 p{ x, y };

        if (mouseTex.id) {
            // sheet 6x6: 192x192 => frame 32x32
            const int COLS = 6;
            const int frameW = mouseTex.width / COLS;
            const int frameH = mouseTex.height / COLS;

            int frameIndex = 0; // idle: 1. kare

            int fx = frameIndex % COLS;
            int fy = frameIndex / COLS;

            Rectangle src{
                (float)(fx * frameW),
                (float)(fy * frameH),
                (float)frameW,
                (float)frameH
            };

            Rectangle dst{ p.x, p.y, 48.0f, 48.0f };
            DrawTexturePro(mouseTex, src, dst, Vector2{24,24}, 0.0f, WHITE);
        } else {
            DrawCircleV(p, 10, ORANGE);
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

        Rectangle panel{
            (float)(GetScreenWidth()/2 - 220),
            (float)(GetScreenHeight()/2 - 90),
            440.0f,
            180.0f
        };
        DrawRectangleRec(panel, RAYWHITE);
        DrawRectangleLinesEx(panel, 3, DARKGRAY);

        DrawText("LEVEL COMPLETE!", (int)(panel.x + 60), (int)(panel.y + 30), 28, GREEN);
        DrawText("Press SPACE for next level", (int)(panel.x + 50), (int)(panel.y + 80), 20, DARKGRAY);
        DrawText("R to replay level", (int)(panel.x + 120), (int)(panel.y + 115), 18, GRAY);
    }
}

void Grid::Cleanup() {
    assets.Unload();
    if (mouseTex.id) UnloadTexture(mouseTex);
}

Vector2 Grid::GetCellCenter(int idx) const {
    const Tile& t = tiles[idx];
    return Vector2{ t.rect.x + t.rect.width/2.0f, t.rect.y + t.rect.height/2.0f };
}