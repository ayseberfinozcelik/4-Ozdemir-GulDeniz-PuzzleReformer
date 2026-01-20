#pragma once
#include <vector>
#include "tile.h"
#include "assets.h"
#include "raylib.h"

// forward declare yeterli
struct Level;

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

    Texture2D waterTex{};
    Texture2D furnitureTex{};
    Texture2D chickenHouseTex{};
    Texture2D chickenTex{};
    Texture2D eggTex{};

    static constexpr int EGGS_TOTAL = 5;
    int eggsCollected = 0;
    std::vector<int>  eggTiles;
    std::vector<bool> eggTaken;

    std::vector<int> progressPath;
    float mouseProgress = 0.0f;
    float mouseSpeed = 2.2f;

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

    // BU EKSİKTİ (imza birebir aynı olmalı)
    void SpawnEggsOnSolutionPath(const Level& L);
};