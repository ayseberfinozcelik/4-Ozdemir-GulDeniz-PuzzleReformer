#pragma once
#include <vector>
#include "tile.h"

struct FlowResult {
    bool connected = false;
    std::vector<int> parent;
    int sourceIdx = -1;
    int sinkIdx = -1;
};

FlowResult ComputeFlow(const std::vector<Tile>& tiles, int rows, int cols);
std::vector<int> ReconstructPath(const FlowResult& fr, int endIdx);

// NEW: reachable graph from source (no sink needed)
struct ReachResult {
    int sourceIdx = -1;
    std::vector<int> parent;
    std::vector<int> dist;
    std::vector<char> vis;
};

ReachResult ComputeReachable(const std::vector<Tile>& tiles, int rows, int cols);
std::vector<int> ReconstructPathFromParent(int sourceIdx, const std::vector<int>& parent, int endIdx);
