#include "grid.h"
#include "raylib.h"
#include "flow.h"
#include "levels.h"
#include <algorithm>
#include <vector>
#include <cmath>

static Color PipeColor(bool inPath) {
    Color brown = { 110, 70, 30, 255 };
    return inPath ? BLUE : brown;
}

static void LoadTexturePNG(Texture2D& outTex, const char* p1, const char* p2) {
    const char* path = FileExists(p1) ? p1 : p2;
    if (!FileExists(path)) {
        outTex = Texture2D{};
        TraceLog(LOG_WARNING, "Texture not found: %s / %s", p1, p2);
        return;
    }

    Image img = LoadImage(path);
    if (!img.data) {
        outTex = Texture2D{};
        TraceLog(LOG_WARNING, "Image load failed: %s", path);
        return;
    }

    outTex = LoadTextureFromImage(img);
    UnloadImage(img);

    if (outTex.id) SetTextureFilter(outTex, TEXTURE_FILTER_POINT);
    TraceLog(LOG_INFO, "LOADED %s (id=%d w=%d h=%d)", path, (int)outTex.id, outTex.width, outTex.height);
}

static int FindTileIndexByType(const std::vector<Tile>& tiles, TileType t) {
    for (int i = 0; i < (int)tiles.size(); i++) if (tiles[i].type == t) return i;
    return -1;
}

static Vector2 CenterOfRect(const Rectangle& r) {
    return Vector2{ r.x + r.width * 0.5f, r.y + r.height * 0.5f };
}

// ------------------------------------------------------------
// NEW: Yumurtaları level’ın “çözüm rotasyonları” ile çıkan doğru yol üzerine koy
// ------------------------------------------------------------
void Grid::SpawnEggsOnSolutionPath(const Level& L) {
    eggTiles.clear();
    eggTaken.clear();
    eggsCollected = 0;

    // tiles’ın rect’lerini kullanacağız; ama çözüm hesabında rotation’ları L.rots yapacağız
    std::vector<Tile> sol = tiles;

    for (int i = 0; i < rows * cols; i++) {
        sol[i].type = L.types[i];
        sol[i].rotation = L.rots[i] % 4;
        sol[i].inPath = false;
    }

    auto fr = ComputeFlow(sol, rows, cols);

    std::vector<int> solPath;
    if (fr.connected) {
        solPath = ReconstructPath(fr, fr.sinkIdx);
    } else {
        // çok nadir: çözüm path bağlı değilse (level yanlışsa), yumurta koyma
        return;
    }

    // solPath: source -> ... -> sink
    // yumurtalar: source ve sink hariç, path üzerinde homojen (indeksle) dağılsın
    // eğer path çok kısa ise mümkün olduğu kadar yerleştiririz
    std::vector<int> candidates;
    candidates.reserve(solPath.size());
    for (int idx : solPath) {
        if (sol[idx].type == TileType::Source) continue;
        if (sol[idx].type == TileType::Sink) continue;
        candidates.push_back(idx);
    }
    if (candidates.empty()) return;

    int n = (int)candidates.size();
    int want = std::min(EGGS_TOTAL, n);

    eggTiles.reserve(want);
    eggTaken.assign(want, false);

    // homojen dağıtım: [0..n-1] üzerinde (k+1)/(want+1)
    for (int k = 0; k < want; k++) {
        float t = (float)(k + 1) / (float)(want + 1);
        int ci = (int)std::round(t * (n - 1));
        ci = std::clamp(ci, 0, n - 1);

        // aynı tile’a denk gelirse bir sağa kaydır (basit collision fix)
        int chosen = candidates[ci];
        bool used = false;
        for (int u : eggTiles) if (u == chosen) { used = true; break; }
        if (used) {
            for (int step = 1; step < n; step++) {
                int cj = std::clamp(ci + step, 0, n - 1);
                int tryIdx = candidates[cj];
                bool ok = true;
                for (int u : eggTiles) if (u == tryIdx) { ok = false; break; }
                if (ok) { chosen = tryIdx; break; }
            }
        }

        eggTiles.push_back(chosen);
    }

    TraceLog(LOG_INFO, "EGGS spawned on solution path: %d", (int)eggTiles.size());
}

// ------------------------------------------------------------

void Grid::Init(int r, int c) {
    rows = r;
    cols = c;

    levelCount = GetLevelCount();
    if (levelCount <= 0) levelCount = 10;
    levelIndex = 0;

    tiles.assign(rows * cols, Tile{});

    assets.Load();

    LoadTexturePNG(mouseTex,
        "assets/textures/characters/player_sheet.png",
        "../assets/textures/characters/player_sheet.png"
    );

    // water: dokunma
    LoadTexturePNG(waterTex,
        "assets/textures/ui/water.png",
        "../assets/textures/ui/water.png"
    );

    // bed: kırpılmış tek sprite
    LoadTexturePNG(furnitureTex,
        "assets/textures/world/Basic Furniture.png",
        "../assets/textures/world/Basic Furniture.png"
    );

    LoadTexturePNG(chickenHouseTex,
        "assets/textures/ui/chicken_house.png",
        "../assets/textures/ui/chicken_house.png"
    );

    if (FileExists("assets/textures/ui/chicken_sprites.png") || FileExists("../assets/textures/ui/chicken_sprites.png")) {
        LoadTexturePNG(chickenTex,
            "assets/textures/ui/chicken_sprites.png",
            "../assets/textures/ui/chicken_sprites.png"
        );
    } else {
        LoadTexturePNG(chickenTex,
            "assets/textures/characters/chicken.png",
            "../assets/textures/characters/chicken.png"
        );
    }

    LoadTexturePNG(eggTex,
        "assets/textures/ui/egg.png",
        "../assets/textures/ui/egg.png"
    );

    // --- grid centering ---
    const float topUI = 120.0f;
    const float bottomUI = 60.0f;

    float availW = (float)GetScreenWidth();
    float availH = (float)GetScreenHeight() - topUI - bottomUI;

    float gridW = cols * cell;
    float gridH = rows * cell;

    float sx = (gridW > 0.0f) ? (availW / gridW) : 1.0f;
    float sy = (gridH > 0.0f) ? (availH / gridH) : 1.0f;
    float s = (sx < sy ? sx : sy);

    s = std::clamp(s, 0.1f, 1.0f);
    cell *= s;

    gridW = cols * cell;
    gridH = rows * cell;

    origin.x = (availW - gridW) * 0.5f;
    origin.y = topUI + (availH - gridH) * 0.5f;

    ApplyLevel(levelIndex);
}

void Grid::ApplyLevel(int idx) {
    for (int i = 0; i < rows * cols; i++) {
        Rectangle rr{
            origin.x + (i % cols) * cell,
            origin.y + (i / cols) * cell,
            cell, cell
        };
        tiles[i].Init(TileType::Empty, 0, rr);
    }

    Level L = GetLevel(idx);

    for (int i = 0; i < rows * cols; i++) {
        tiles[i].type = L.types[i];
        tiles[i].rotation = L.rots[i] % 4;
        tiles[i].inPath = false;

        // scramble (except fixed)
        if (tiles[i].type != TileType::Empty &&
            tiles[i].type != TileType::Source &&
            tiles[i].type != TileType::Sink) {
            tiles[i].rotation = GetRandomValue(0, 3);
        }

        if (tiles[i].type == TileType::Source) tiles[i].rotation = 0;
        if (tiles[i].type == TileType::Sink)   tiles[i].rotation = 0;
        if (tiles[i].type == TileType::Cross)  tiles[i].rotation = 0;
    }

    solved = false;

    mouseProgress = 0.0f;
    progressPath.clear();

    // IMPORTANT: yumurtaları burada (seviye başında) spawn et
    SpawnEggsOnSolutionPath(L);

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

    if (solved && IsKeyPressed(KEY_SPACE)) NextLevel();
    if (IsKeyPressed(KEY_R)) RestartLevel();

    // progressive movement: CURRENT reachable (anlık)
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
        mouseProgress = std::min(mouseProgress, maxProgress);

        float dt = GetFrameTime();
        mouseProgress += mouseSpeed * 0.5f * dt;
        mouseProgress = std::min(mouseProgress, maxProgress);

        // egg collection: karakter hangi tile'daysa o tile eggTiles içindeyse al
        if (!progressPath.empty() && !eggTiles.empty()) {
            int seg = (int)std::clamp(mouseProgress, 0.0f, (float)(progressPath.size() - 1));
            int curTile = progressPath[seg];

            for (int k = 0; k < (int)eggTiles.size(); k++) {
                if (eggTaken[k]) continue;
                if (eggTiles[k] == curTile) {
                    eggTaken[k] = true;
                    eggsCollected++;
                }
            }
        }
    } else {
        mouseProgress = 0.0f;
        progressPath.clear();
        // yumurtaları sıfırlama! seviye başında sabit kalsın.
    }
}

void Grid::UpdateFlowState() {
    for (auto &t : tiles) t.inPath = false;

    auto fr = ComputeFlow(tiles, rows, cols);
    if (!fr.connected) { solved = false; return; }

    auto path = ReconstructPath(fr, fr.sinkIdx);
    for (int idx : path) tiles[idx].inPath = true;

    solved = true;
}

bool Grid::IsSolved() const { return solved; }

void Grid::DrawTileGraphics(const Tile& t) const {
    DrawRectangleRec(t.rect, Fade(LIGHTGRAY, 0.35f));
    DrawRectangleLinesEx(t.rect, 2, Fade(GRAY, 0.6f));

    if (t.type == TileType::Empty) return;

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

Vector2 Grid::GetCellCenter(int idx) const {
    const Tile& t = tiles[idx];
    return Vector2{ t.rect.x + t.rect.width/2.0f, t.rect.y + t.rect.height/2.0f };
}

void Grid::Draw() {
    const float bottomUI = 60.0f;

    // water
    if (waterTex.id) {
        Rectangle src{0,0,(float)waterTex.width,(float)waterTex.height};
        Rectangle dst{0,0,(float)GetScreenWidth(),(float)GetScreenHeight()};
        DrawTexturePro(waterTex, src, dst, Vector2{0,0}, 0, WHITE);
    } else {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), SKYBLUE);
    }

    // inner
    float gridW = cols * cell;
    float innerW = gridW + 240.0f;
    Rectangle innerDst{
        (GetScreenWidth() - innerW) * 0.5f,
        0.0f,
        innerW,
        (float)GetScreenHeight()
    };

    if (assets.bg.id) {
        Rectangle src{ 0, 0, (float)assets.bg.width, (float)assets.bg.height };
        DrawTexturePro(assets.bg, src, innerDst, Vector2{0, 0}, 0.0f, WHITE);
    } else {
        DrawRectangleRec(innerDst, DARKGREEN);
    }

    // HUD
    DrawLine((int)innerDst.x, 120, (int)(innerDst.x + innerDst.width), 120, Fade(GRAY, 0.5f));

    DrawText("PIPE ROTATION PUZZLE", (int)innerDst.x + 30, 25, 28, DARKGRAY);
    DrawText(TextFormat("Level %d / %d", levelIndex + 1, levelCount),
             (int)innerDst.x + 30, 65, 22, GRAY);

    DrawText("R: Restart   SPACE: Next level (when solved)",
             (int)(innerDst.x + innerDst.width) - 520, 35, 18, GRAY);

    DrawText(TextFormat("Egg collected %d/%d", eggsCollected, (int)eggTiles.size()),
             (int)innerDst.x + 30, 95, 20, DARKGRAY);

    // frame
    DrawRectangleLines((int)origin.x - 10, (int)origin.y - 10,
                       (int)(cols * cell) + 20,
                       (int)(rows * cell) + 20,
                       Fade(GRAY, 0.5f));

    // tiles
    for (const auto &t : tiles) DrawTileGraphics(t);

    int sourceIdx = FindTileIndexByType(tiles, TileType::Source);
    int sinkIdx   = FindTileIndexByType(tiles, TileType::Sink);

    // BED: source'ın solunda, dışarıda
    if (sourceIdx >= 0 && furnitureTex.id) {
        Rectangle src{0,0,(float)furnitureTex.width,(float)furnitureTex.height};
        Rectangle srcCell = tiles[sourceIdx].rect;

        float bedBox = cell * 0.95f;
        float boxX = srcCell.x - bedBox * 0.95f;
        float boxY = srcCell.y + (srcCell.height - bedBox) * 0.5f;

        float sx = bedBox / (float)furnitureTex.width;
        float sy = bedBox / (float)furnitureTex.height;
        float s  = (sx < sy ? sx : sy);

        float w = furnitureTex.width * s;
        float h = furnitureTex.height * s;

        Rectangle dst{ boxX + (bedBox - w)*0.5f, boxY + (bedBox - h)*0.5f, w, h };
        DrawTexturePro(furnitureTex, src, dst, Vector2{0,0}, 0.0f, WHITE);
    }

    // CHICKEN HOUSE: sink'in sağında
    Vector2 housePos{0,0};
    float houseSize = cell * 1.15f;
    if (sinkIdx >= 0 && chickenHouseTex.id) {
        Rectangle sinkR = tiles[sinkIdx].rect;
        housePos.x = sinkR.x + cell * 1.05f;
        housePos.y = sinkR.y + (cell - houseSize) * 0.5f;

        Rectangle src{0,0,(float)chickenHouseTex.width,(float)chickenHouseTex.height};
        Rectangle dst{housePos.x, housePos.y, houseSize, houseSize};
        DrawTexturePro(chickenHouseTex, src, dst, Vector2{0,0}, 0.0f, WHITE);
    }

    // CHICKENS: sabit frame, çoklu
    if (sinkIdx >= 0 && chickenTex.id) {
        bool isSheet = (chickenTex.width == 64 && chickenTex.height == 32);
        Rectangle src = isSheet ? Rectangle{0,0,16,16}
                                : Rectangle{0,0,(float)chickenTex.width,(float)chickenTex.height};

        float chickSize = cell * 0.50f;
        Vector2 base{ housePos.x + (houseSize - chickSize)*0.5f, housePos.y + houseSize + 6.0f };

        const Vector2 offsets[4] = {
            { -chickSize*0.75f, 0.0f },
            {  0.0f,            0.0f },
            {  chickSize*0.75f, 0.0f },
            {  chickSize*0.35f, chickSize*0.35f }
        };

        for (int i = 0; i < 4; i++) {
            Rectangle dst{ base.x + offsets[i].x, base.y + offsets[i].y, chickSize, chickSize };
            DrawTexturePro(chickenTex, src, dst, Vector2{0,0}, 0.0f, WHITE);
        }
    }

    // EGGS: level başından itibaren görünür (solution path tile'larında), taken ise çizme
    if (eggTex.id && !eggTiles.empty() && !eggTaken.empty()) {
        Rectangle src{0,0,(float)eggTex.width,(float)eggTex.height};
        float eggSize = cell * 0.35f;

        for (int k = 0; k < (int)eggTiles.size(); k++) {
            if (eggTaken[k]) continue;

            int tileIdx = eggTiles[k];
            Vector2 p = CenterOfRect(tiles[tileIdx].rect);

            Rectangle dst{ p.x - eggSize*0.5f, p.y - eggSize*0.5f, eggSize, eggSize };
            DrawTexturePro(eggTex, src, dst, Vector2{0,0}, 0.0f, WHITE);
        }
    }

    // CHARACTER (same logic)
    if (!progressPath.empty()) {
        int seg = (int)std::clamp(mouseProgress, 0.0f, (float)(progressPath.size() - 1));
        Vector2 p = CenterOfRect(tiles[progressPath[seg]].rect);

        if (mouseTex.id) {
            const int COLS = 6;
            const int frameW = mouseTex.width / COLS;
            const int frameH = mouseTex.height / COLS;

            Rectangle src{0.0f, 0.0f, (float)frameW, (float)frameH};
            Rectangle dst{ p.x, p.y, 48.0f, 48.0f };
            DrawTexturePro(mouseTex, src, dst, Vector2{24,24}, 0.0f, WHITE);
        } else {
            DrawCircleV(p, 10, ORANGE);
        }
    }

    if (hoverIndex >= 0) {
        DrawRectangleLinesEx(tiles[hoverIndex].rect, 4, Fade(BLUE, 0.35f));
    }

    // footer
    DrawLine((int)innerDst.x, GetScreenHeight() - (int)bottomUI,
             (int)(innerDst.x + innerDst.width), GetScreenHeight() - (int)bottomUI,
             Fade(GRAY, 0.3f));
    DrawText("Click tiles to rotate", (int)innerDst.x + 30, GetScreenHeight() - 45, 18, DARKGRAY);

    // win panel
    if (solved) {
        DrawRectangleRec(innerDst, Fade(BLACK, 0.25f));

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
    if (waterTex.id) UnloadTexture(waterTex);
    if (furnitureTex.id) UnloadTexture(furnitureTex);
    if (chickenHouseTex.id) UnloadTexture(chickenHouseTex);
    if (chickenTex.id) UnloadTexture(chickenTex);
    if (eggTex.id) UnloadTexture(eggTex);
}