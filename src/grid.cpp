#include "grid.h"
#include <queue>

Grid::Grid(int n, int tileSize, int originX, int originY)
: m_n(n), m_tileSize(tileSize), m_originX(originX), m_originY(originY) {
    m_tiles.resize(m_n * m_n);
}

void Grid::ApplyLevel(int n, int tileSize, int originX, int originY,
                      const std::vector<int>& correct, const std::vector<int>& start) {
    m_n = n;
    m_tileSize = tileSize;
    m_originX = originX;
    m_originY = originY;

    m_tiles.assign(m_n * m_n, Tile{});
    m_selectedIndex = -1;

    m_startIndex = -1;
    m_endIndex = -1;

    for (int i = 0; i < (int)m_tiles.size(); i++) {
        int typeVal = (i < (int)correct.size()) ? correct[i] : 0;
        int rotVal  = (i < (int)start.size())   ? start[i]   : 0;

        if (typeVal < 0 || typeVal > 6) typeVal = 0;

        Tile& t = m_tiles[i];
        t.type = (PipeType)typeVal;

        t.rotation = rotVal % 4;
        if (t.rotation < 0) t.rotation += 4;

        t.selected = false;
        t.locked = (t.type == PipeType::Start || t.type == PipeType::End);

        t.animT = 1.0f;
        t.animFrom = t.rotation;
        t.animTo = t.rotation;

        if (t.type == PipeType::Start && m_startIndex == -1) m_startIndex = i;
        if (t.type == PipeType::End   && m_endIndex == -1)   m_endIndex = i;
    }
}

void Grid::Update(float dt) {
    for (auto& t : m_tiles) {
        if (t.animT < 1.0f) {
            t.animT += dt * 10.0f;
            if (t.animT > 1.0f) t.animT = 1.0f;
        }
    }
}

Rectangle Grid::TileRect(int index) const {
    int r = index / m_n;
    int c = index % m_n;
    return Rectangle{
        (float)(m_originX + c * m_tileSize),
        (float)(m_originY + r * m_tileSize),
        (float)m_tileSize,
        (float)m_tileSize
    };
}

Vector2 Grid::TileCenter(int index) const {
    Rectangle rc = TileRect(index);
    return Vector2{ rc.x + rc.width/2.0f, rc.y + rc.height/2.0f };
}

int Grid::PickTile(Vector2 mousePos) const {
    for (int i = 0; i < (int)m_tiles.size(); i++) {
        if (CheckCollisionPointRec(mousePos, TileRect(i))) return i;
    }
    return -1;
}

void Grid::Select(int index) {
    if (index < 0 || index >= (int)m_tiles.size()) return;

    if (m_selectedIndex != -1) m_tiles[m_selectedIndex].selected = false;
    m_selectedIndex = index;
    m_tiles[m_selectedIndex].selected = true;
}

bool Grid::RotateSelected() {
    if (m_selectedIndex < 0 || m_selectedIndex >= (int)m_tiles.size()) return false;

    Tile& t = m_tiles[m_selectedIndex];

    if (t.type == PipeType::Empty) return false;
    if (t.locked) return false;

    int from = t.rotation;
    int to = (t.rotation + 1) & 3;
    t.rotation = to;

    t.animFrom = from;
    t.animTo = to;
    t.animT = 0.0f;

    return true;
}

int Grid::IndexOf(int r, int c) const { return r * m_n + c; }
void Grid::RCOf(int index, int& r, int& c) const { r = index / m_n; c = index % m_n; }

bool Grid::AreConnected(int aIdx, int bIdx, int dirFromAToB) const {
    const Tile& A = m_tiles[aIdx];
    const Tile& B = m_tiles[bIdx];
    if (A.type == PipeType::Empty || B.type == PipeType::Empty) return false;

    uint8_t Am = A.PortsMask();
    uint8_t Bm = B.PortsMask();

    uint8_t aBit = (uint8_t)(1 << dirFromAToB);
    uint8_t opp  = (uint8_t)((dirFromAToB + 2) & 3);
    uint8_t bBit = (uint8_t)(1 << opp);

    return (Am & aBit) && (Bm & bBit);
}

bool Grid::IsSolved() const {
    if (m_startIndex < 0 || m_endIndex < 0) return false;

    std::vector<bool> vis(m_tiles.size(), false);
    std::queue<int> q;

    q.push(m_startIndex);
    vis[m_startIndex] = true;

    while (!q.empty()) {
        int cur = q.front(); q.pop();
        if (cur == m_endIndex) return true;

        int r, c;
        RCOf(cur, r, c);

        // Up
        if (r - 1 >= 0) {
            int nb = IndexOf(r - 1, c);
            if (!vis[nb] && AreConnected(cur, nb, 0)) { vis[nb] = true; q.push(nb); }
        }
        // Right
        if (c + 1 < m_n) {
            int nb = IndexOf(r, c + 1);
            if (!vis[nb] && AreConnected(cur, nb, 1)) { vis[nb] = true; q.push(nb); }
        }
        // Down
        if (r + 1 < m_n) {
            int nb = IndexOf(r + 1, c);
            if (!vis[nb] && AreConnected(cur, nb, 2)) { vis[nb] = true; q.push(nb); }
        }
        // Left
        if (c - 1 >= 0) {
            int nb = IndexOf(r, c - 1);
            if (!vis[nb] && AreConnected(cur, nb, 3)) { vis[nb] = true; q.push(nb); }
        }
    }

    return false;
}

void Grid::Draw(bool showHint) const {
    for (int i = 0; i < (int)m_tiles.size(); i++) {
        DrawPipeTile(TileRect(i), m_tiles[i], showHint);
    }

    Rectangle border = { (float)m_originX, (float)m_originY, (float)(m_n*m_tileSize), (float)(m_n*m_tileSize) };
    DrawRectangleLinesEx(border, 2, Fade(BLACK, 0.25f));
}

void Grid::SetLocked(const std::vector<int>& indices, bool locked) {
    for (int idx : indices) {
        if (idx < 0 || idx >= (int)m_tiles.size()) continue;
        m_tiles[idx].locked = locked;
    }

    // Eğer kilitlenen tile seçiliyse, selection'ı kaldır
    if (m_selectedIndex >= 0 &&
        m_selectedIndex < (int)m_tiles.size() &&
        m_tiles[m_selectedIndex].locked) {

        m_tiles[m_selectedIndex].selected = false;
        m_selectedIndex = -1;
    }
}

