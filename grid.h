#pragma once
#include <vector>
#include "tile.h"
#include "assets.h"

class Grid {
public:
    Vector2 GetCellCenter(int idx) const;

    void Init(int r, int c);
    void Update();
    void Draw();
    bool IsSolved() const;
    void Cleanup();

    int GetLevelIndex() const { return levelIndex; }
    int GetLevelCount() const { return levelCount; }
    void NextLevel();
    void RestartLevel();

private:
    Texture2D farmBg{};
    Texture2D mouseTex{};
    std::vector<int> progressPath;
    float mouseProgress = 0.0f; // in "tile segments"
    float mouseSpeed = 2.2f;    // tiles per second
    int hoverIndex = -1;
    int rows = 0, cols = 0;
    float cell = 90.0f;
    Vector2 origin{80, 170};

    std::vector<Tile> tiles;
    Assets assets;
    bool solved = false;

    int levelIndex = 0;
    int levelCount = 0;

    void ApplyLevel(int idx);
    void UpdateFlowState();
    void DrawTileGraphics(const Tile& t) const;
};

struct CharacterAnim {
    Texture2D tex{};
    int cols = 4;
    int rows = 4;
    int row = 0;          // 0:down 1:left 2:right 3:up (varsayım)
    int frame = 0;
    float fps = 8.0f;
    float acc = 0.0f;
    float size = 48.0f;

    void Load(const char* path) { tex = LoadTexture(path); }
    void Unload() { if (tex.id) UnloadTexture(tex); tex = {}; }

    void SetDir(Vector2 d) {
        // en baskın eksene göre yön seç
        if (fabs(d.x) > fabs(d.y)) row = (d.x >= 0) ? 2 : 1;
        else row = (d.y >= 0) ? 0 : 3;
    }

    void Update(bool moving, float dt) {
        if (!moving) { frame = 0; acc = 0; return; }
        acc += dt;
        float spf = 1.0f / fps;
        while (acc >= spf) { acc -= spf; frame = (frame + 1) % cols; }
    }

    void Draw(Vector2 pos) const {
        if (!tex.id) { DrawCircleV(pos, 10, ORANGE); return; }
        float fw = (float)tex.width / cols;
        float fh = (float)tex.height / rows;
        Rectangle src{ fw * frame, fh * row, fw, fh };
        Rectangle dst{ pos.x, pos.y, size, size };
        DrawTexturePro(tex, src, dst, Vector2{size/2, size/2}, 0.0f, WHITE);
    }
};
