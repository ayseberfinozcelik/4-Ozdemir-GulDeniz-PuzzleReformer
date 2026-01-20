#include "flow.h"
#include <queue>

static bool InBounds(int r, int c, int rows, int cols) {
    return r >= 0 && r < rows && c >= 0 && c < cols;
}
static int Idx(int r, int c, int cols) { return r * cols + c; }

static void Neigh(int dir, int& dr, int& dc, uint8_t& needOut, uint8_t& needIn) {
    if (dir == 0) { dr = -1; dc = 0; needOut = N; needIn = S; }
    if (dir == 1) { dr = 0; dc = 1;  needOut = E; needIn = W; }
    if (dir == 2) { dr = 1; dc = 0;  needOut = S; needIn = N; }
    if (dir == 3) { dr = 0; dc = -1; needOut = W; needIn = E; }
}

FlowResult ComputeFlow(const std::vector<Tile>& tiles, int rows, int cols) {
    FlowResult fr;
    fr.parent.assign((int)tiles.size(), -1);

    for (int i = 0; i < (int)tiles.size(); i++) {
        if (tiles[i].type == TileType::Source) fr.sourceIdx = i;
        if (tiles[i].type == TileType::Sink)   fr.sinkIdx = i;
    }
    if (fr.sourceIdx < 0 || fr.sinkIdx < 0) return fr;

    std::queue<int> q;
    std::vector<char> vis(tiles.size(), 0);
    q.push(fr.sourceIdx);
    vis[fr.sourceIdx] = 1;

    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (u == fr.sinkIdx) { fr.connected = true; break; }

        int ur = u / cols, uc = u % cols;
        uint8_t um = tiles[u].RotatedMask();

        for (int d = 0; d < 4; d++) {
            int dr, dc; uint8_t needOut, needIn;
            Neigh(d, dr, dc, needOut, needIn);

            int vr = ur + dr, vc = uc + dc;
            if (!InBounds(vr, vc, rows, cols)) continue;

            int v = Idx(vr, vc, cols);
            if (vis[v]) continue;

            uint8_t vm = tiles[v].RotatedMask();
            if ((um & needOut) && (vm & needIn)) {
                vis[v] = 1;
                fr.parent[v] = u;
                q.push(v);
            }
        }
    }
    return fr;
}

std::vector<int> ReconstructPath(const FlowResult& fr, int endIdx) {
    std::vector<int> path;
    if (endIdx < 0) return path;
    int cur = endIdx;
    while (cur != -1) {
        path.push_back(cur);
        if (cur == fr.sourceIdx) break;
        cur = fr.parent[cur];
    }
    if (path.empty() || path.back() != fr.sourceIdx) return {};
    for (int i = 0, j = (int)path.size() - 1; i < j; i++, j--) std::swap(path[i], path[j]);
    return path;
}

// -------- NEW: reachable (progressive) --------

ReachResult ComputeReachable(const std::vector<Tile>& tiles, int rows, int cols) {
    ReachResult rr;
    int n = (int)tiles.size();
    rr.parent.assign(n, -1);
    rr.dist.assign(n, -1);
    rr.vis.assign(n, 0);

    for (int i = 0; i < n; i++) {
        if (tiles[i].type == TileType::Source) rr.sourceIdx = i;
    }
    if (rr.sourceIdx < 0) return rr;

    std::queue<int> q;
    q.push(rr.sourceIdx);
    rr.vis[rr.sourceIdx] = 1;
    rr.dist[rr.sourceIdx] = 0;

    while (!q.empty()) {
        int u = q.front(); q.pop();
        int ur = u / cols, uc = u % cols;
        uint8_t um = tiles[u].RotatedMask();

        for (int d = 0; d < 4; d++) {
            int dr, dc; uint8_t needOut, needIn;
            Neigh(d, dr, dc, needOut, needIn);

            int vr = ur + dr, vc = uc + dc;
            if (!InBounds(vr, vc, rows, cols)) continue;

            int v = Idx(vr, vc, cols);
            if (rr.vis[v]) continue;

            uint8_t vm = tiles[v].RotatedMask();
            if ((um & needOut) && (vm & needIn)) {
                rr.vis[v] = 1;
                rr.parent[v] = u;
                rr.dist[v] = rr.dist[u] + 1;
                q.push(v);
            }
        }
    }
    return rr;
}

std::vector<int> ReconstructPathFromParent(int sourceIdx, const std::vector<int>& parent, int endIdx) {
    std::vector<int> path;
    if (sourceIdx < 0 || endIdx < 0) return path;
    int cur = endIdx;
    while (cur != -1) {
        path.push_back(cur);
        if (cur == sourceIdx) break;
        cur = parent[cur];
    }
    if (path.empty() || path.back() != sourceIdx) return {};
    for (int i = 0, j = (int)path.size() - 1; i < j; i++, j--) std::swap(path[i], path[j]);
    return path;
}
