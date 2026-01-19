#pragma once
#include "raylib.h"
#include <vector>
#include "tile.h"

class Grid {
public:
    Grid() = default;
    Grid(int n, int tileSize, int originX, int originY);

    void ApplyLevel(int n, int tileSize, int originX, int originY,
                    const std::vector<int>& correct, const std::vector<int>& start);

    void Update(float dt);
    void Draw(bool showHint) const;

    int PickTile(Vector2 mousePos) const;
    void Select(int index);
    bool RotateSelected();
    bool IsSolved() const;

   
    void SetLocked(const std::vector<int>& indices, bool locked);

private:
    Rectangle TileRect(int index) const;
    Vector2 TileCenter(int index) const;

    int IndexOf(int r, int c) const;
    void RCOf(int index, int& r, int& c) const;

    bool AreConnected(int aIdx, int bIdx, int dirFromAToB) const;

private:
    int m_n = 0;
    int m_tileSize = 0;
    int m_originX = 0;
    int m_originY = 0;

    int m_selectedIndex = -1;
    std::vector<Tile> m_tiles;

    int m_startIndex = -1;
    int m_endIndex = -1;

    std::vector<bool> m_locked;
};
