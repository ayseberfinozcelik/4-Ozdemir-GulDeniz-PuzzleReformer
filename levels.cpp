#include "levels.h"
#include <stdexcept>

static Level Make6x6(const std::vector<TileType>& t, const std::vector<int>& r) {
    Level L;
    L.rows = 6; L.cols = 6;
    L.types = t;
    L.rots = r;
    if ((int)L.types.size() != 36 || (int)L.rots.size() != 36) {
        throw std::runtime_error("Level must be 6x6 (36 cells).");
    }
    return L;
}

int GetLevelCount() { return 10; }

Level GetLevel(int index) {
    // 6x6 row-major. Rotations are placeholders; Grid scrambles most tiles anyway.
    auto empty = [](){
        return std::pair<std::vector<TileType>, std::vector<int>>(
            std::vector<TileType>(36, TileType::Empty),
            std::vector<int>(36, 0)
        );
    };

    // Helper to place a tile
    auto P = [](std::vector<TileType>& t, std::vector<int>& r, int row, int col, TileType tp, int rot=0) {
        t[row*6+col] = tp;
        r[row*6+col] = rot;
    };

    if (index == 0) {
        // L1: short, mostly linear + few distractors
        auto [t,r] = empty();
        P(t,r,2,0,TileType::Source,0);
        P(t,r,2,1,TileType::Straight);
        P(t,r,2,2,TileType::Elbow);
        P(t,r,1,2,TileType::Straight);
        P(t,r,0,2,TileType::Elbow);
        P(t,r,0,3,TileType::Straight);
        P(t,r,0,4,TileType::Elbow);
        P(t,r,1,4,TileType::Straight);
        P(t,r,2,4,TileType::Elbow);
        P(t,r,2,5,TileType::Sink,0);

        P(t,r,4,1,TileType::Elbow);
        P(t,r,4,2,TileType::Tee);
        P(t,r,3,3,TileType::Elbow);
        return Make6x6(t,r);
    }

    if (index == 1) {
        // L2: longer snake + more distractors
        auto [t,r] = empty();
        P(t,r,5,0,TileType::Source,0);
        P(t,r,5,1,TileType::Straight);
        P(t,r,5,2,TileType::Elbow);
        P(t,r,4,2,TileType::Straight);
        P(t,r,3,2,TileType::Elbow);
        P(t,r,3,3,TileType::Straight);
        P(t,r,3,4,TileType::Elbow);
        P(t,r,2,4,TileType::Straight);
        P(t,r,1,4,TileType::Elbow);
        P(t,r,1,5,TileType::Sink,0);

        P(t,r,0,1,TileType::Tee);
        P(t,r,0,2,TileType::Elbow);
        P(t,r,1,1,TileType::Straight);
        P(t,r,2,1,TileType::Elbow);
        P(t,r,4,4,TileType::Tee);
        P(t,r,4,5,TileType::Elbow);
        return Make6x6(t,r);
    }

    if (index == 2) {
        // L3: must orient a Tee correctly (branch trap)
        auto [t,r] = empty();
        P(t,r,2,0,TileType::Source,0);
        P(t,r,2,1,TileType::Straight);
        P(t,r,2,2,TileType::Straight);
        P(t,r,2,3,TileType::Tee);
        P(t,r,1,3,TileType::Elbow);
        P(t,r,1,4,TileType::Straight);
        P(t,r,1,5,TileType::Sink,0);

        // tempting branch
        P(t,r,3,3,TileType::Elbow);
        P(t,r,4,3,TileType::Straight);
        P(t,r,5,3,TileType::Elbow);
        P(t,r,5,4,TileType::Straight);

        // more noise
        P(t,r,0,0,TileType::Elbow);
        P(t,r,0,1,TileType::Straight);
        P(t,r,4,1,TileType::Tee);
        P(t,r,4,2,TileType::Elbow);
        P(t,r,3,0,TileType::Straight);
        return Make6x6(t,r);
    }

    if (index == 3) {
        // L4: longer + introduces Cross hub + surrounding noise
        auto [t,r] = empty();
        P(t,r,5,0,TileType::Source,0);

        // main snake
        P(t,r,5,1,TileType::Straight);
        P(t,r,5,2,TileType::Elbow);
        P(t,r,4,2,TileType::Straight);
        P(t,r,3,2,TileType::Elbow);
        P(t,r,3,3,TileType::Straight);
        P(t,r,3,4,TileType::Elbow);
        P(t,r,2,4,TileType::Straight);
        P(t,r,1,4,TileType::Elbow);
        P(t,r,1,3,TileType::Straight);
        P(t,r,1,2,TileType::Elbow);
        P(t,r,0,2,TileType::Straight);
        P(t,r,0,3,TileType::Elbow);
        P(t,r,0,4,TileType::Straight);
        P(t,r,0,5,TileType::Sink,0);

        // hub + noise
        P(t,r,2,2,TileType::Cross,0);
        P(t,r,2,1,TileType::Elbow);
        P(t,r,2,3,TileType::Tee);
        P(t,r,4,4,TileType::Tee);
        P(t,r,4,5,TileType::Elbow);
        P(t,r,2,5,TileType::Elbow);
        return Make6x6(t,r);
    }

    if (index == 4) {
        // L5: busiest so far: multiple junctions, longer, heavy distractors
        auto [t,r] = empty();
        P(t,r,4,0,TileType::Source,0);
        P(t,r,4,1,TileType::Straight);
        P(t,r,4,2,TileType::Tee);
        P(t,r,3,2,TileType::Straight);
        P(t,r,2,2,TileType::Cross,0);
        P(t,r,2,3,TileType::Straight);
        P(t,r,2,4,TileType::Elbow);
        P(t,r,1,4,TileType::Straight);
        P(t,r,0,4,TileType::Elbow);
        P(t,r,0,5,TileType::Sink,0);

        // hub surroundings / decoys
        P(t,r,2,1,TileType::Elbow);
        P(t,r,1,1,TileType::Straight);
        P(t,r,0,1,TileType::Elbow);
        P(t,r,0,2,TileType::Straight);

        P(t,r,3,3,TileType::Tee);
        P(t,r,4,3,TileType::Straight);
        P(t,r,5,3,TileType::Elbow);
        P(t,r,5,4,TileType::Straight);
        P(t,r,5,5,TileType::Elbow);

        P(t,r,3,5,TileType::Tee);
        P(t,r,4,5,TileType::Elbow);

        P(t,r,1,3,TileType::Elbow);
        P(t,r,1,2,TileType::Tee);
        return Make6x6(t,r);
    }

    if (index == 5) {
        // L6: longer path + TWO hubs (cross/tee) + dense noise
        auto [t,r] = empty();
        P(t,r,5,0,TileType::Source,0);

        // route to first hub
        P(t,r,5,1,TileType::Straight);
        P(t,r,5,2,TileType::Elbow);
        P(t,r,4,2,TileType::Straight);
        P(t,r,3,2,TileType::Tee);        // hub1
        P(t,r,3,3,TileType::Straight);
        P(t,r,3,4,TileType::Elbow);
        P(t,r,2,4,TileType::Straight);
        P(t,r,1,4,TileType::Cross,0);    // hub2
        P(t,r,1,5,TileType::Elbow);
        P(t,r,0,5,TileType::Sink,0);

        // decoy branches near hub1/hub2
        P(t,r,2,2,TileType::Elbow);
        P(t,r,1,2,TileType::Straight);
        P(t,r,0,2,TileType::Elbow);
        P(t,r,0,3,TileType::Straight);

        P(t,r,2,5,TileType::Straight);
        P(t,r,2,3,TileType::Tee);
        P(t,r,4,4,TileType::Tee);
        P(t,r,4,5,TileType::Elbow);
        P(t,r,5,4,TileType::Elbow);
        P(t,r,5,5,TileType::Straight);
        return Make6x6(t,r);
    }

    if (index == 6) {
        // L7: long zigzag + many tees; easy to make wrong “valid-looking” paths
        auto [t,r] = empty();
        P(t,r,4,0,TileType::Source,0);

        // main line to top-right sink
        P(t,r,4,1,TileType::Straight);
        P(t,r,4,2,TileType::Elbow);
        P(t,r,3,2,TileType::Straight);
        P(t,r,2,2,TileType::Elbow);
        P(t,r,2,3,TileType::Straight);
        P(t,r,2,4,TileType::Tee);
        P(t,r,1,4,TileType::Straight);
        P(t,r,0,4,TileType::Elbow);
        P(t,r,0,5,TileType::Sink,0);

        // dense decoys (tees make it harder)
        P(t,r,5,1,TileType::Tee);
        P(t,r,5,2,TileType::Elbow);
        P(t,r,5,3,TileType::Straight);
        P(t,r,4,3,TileType::Tee);
        P(t,r,3,3,TileType::Elbow);
        P(t,r,3,4,TileType::Straight);
        P(t,r,1,2,TileType::Tee);
        P(t,r,1,3,TileType::Straight);
        P(t,r,0,2,TileType::Elbow);
        P(t,r,0,1,TileType::Straight);
        P(t,r,2,0,TileType::Elbow);
        P(t,r,3,0,TileType::Straight);
        return Make6x6(t,r);
    }

    if (index == 7) {
        // L8: multiple crosses + tight board; visually confusing
        auto [t,r] = empty();
        P(t,r,5,0,TileType::Source,0);

        // core path through two crosses
        P(t,r,5,1,TileType::Straight);
        P(t,r,5,2,TileType::Elbow);
        P(t,r,4,2,TileType::Cross,0);
        P(t,r,4,3,TileType::Straight);
        P(t,r,4,4,TileType::Elbow);
        P(t,r,3,4,TileType::Cross,0);
        P(t,r,3,5,TileType::Elbow);
        P(t,r,2,5,TileType::Straight);
        P(t,r,1,5,TileType::Elbow);
        P(t,r,1,4,TileType::Straight);
        P(t,r,0,4,TileType::Elbow);
        P(t,r,0,5,TileType::Sink,0);

        // fill lots of distractors around hubs
        P(t,r,4,1,TileType::Tee);
        P(t,r,3,2,TileType::Elbow);
        P(t,r,3,3,TileType::Tee);
        P(t,r,2,2,TileType::Cross,0);
        P(t,r,2,3,TileType::Straight);
        P(t,r,2,4,TileType::Elbow);
        P(t,r,1,2,TileType::Tee);
        P(t,r,1,3,TileType::Elbow);
        P(t,r,5,4,TileType::Tee);
        P(t,r,5,5,TileType::Elbow);
        return Make6x6(t,r);
    }

    if (index == 8) {
        // L9: very dense, many junctions; long solution path hidden in noise
        auto [t,r] = empty();
        P(t,r,3,0,TileType::Source,0);

        // main path (snake)
        P(t,r,3,1,TileType::Straight);
        P(t,r,3,2,TileType::Tee);
        P(t,r,2,2,TileType::Straight);
        P(t,r,1,2,TileType::Elbow);
        P(t,r,1,3,TileType::Straight);
        P(t,r,1,4,TileType::Cross,0);
        P(t,r,2,4,TileType::Straight);
        P(t,r,3,4,TileType::Elbow);
        P(t,r,3,5,TileType::Straight);
        P(t,r,2,5,TileType::Elbow);
        P(t,r,1,5,TileType::Straight);
        P(t,r,0,5,TileType::Sink,0);

        // heavy clutter everywhere
        P(t,r,0,0,TileType::Elbow);
        P(t,r,0,1,TileType::Straight);
        P(t,r,0,2,TileType::Tee);
        P(t,r,0,3,TileType::Elbow);
        P(t,r,0,4,TileType::Straight);

        P(t,r,2,0,TileType::Tee);
        P(t,r,2,1,TileType::Elbow);
        P(t,r,2,3,TileType::Tee);

        P(t,r,3,3,TileType::Cross,0);

        P(t,r,4,0,TileType::Elbow);
        P(t,r,4,1,TileType::Tee);
        P(t,r,4,2,TileType::Straight);
        P(t,r,4,3,TileType::Elbow);
        P(t,r,4,4,TileType::Tee);
        P(t,r,4,5,TileType::Elbow);

        P(t,r,5,1,TileType::Straight);
        P(t,r,5,2,TileType::Elbow);
        P(t,r,5,3,TileType::Straight);
        P(t,r,5,4,TileType::Elbow);
        return Make6x6(t,r);
    }

    // index == 9
    {
        // L10: hardest: extremely dense, many tees/crosses, solution threads through “false networks”
        auto [t,r] = empty();
        P(t,r,5,0,TileType::Source,0);

        // main hidden thread to sink at top-right
        P(t,r,5,1,TileType::Tee);
        P(t,r,5,2,TileType::Elbow);
        P(t,r,4,2,TileType::Cross,0);
        P(t,r,3,2,TileType::Tee);
        P(t,r,3,3,TileType::Straight);
        P(t,r,3,4,TileType::Cross,0);
        P(t,r,2,4,TileType::Straight);
        P(t,r,1,4,TileType::Elbow);
        P(t,r,1,5,TileType::Straight);
        P(t,r,0,5,TileType::Sink,0);

        // fill almost the whole board with junctions to maximize confusion
        P(t,r,0,0,TileType::Tee);
        P(t,r,0,1,TileType::Elbow);
        P(t,r,0,2,TileType::Straight);
        P(t,r,0,3,TileType::Cross,0);
        P(t,r,0,4,TileType::Tee);

        P(t,r,1,0,TileType::Elbow);
        P(t,r,1,1,TileType::Cross,0);
        P(t,r,1,2,TileType::Tee);
        P(t,r,1,3,TileType::Elbow);

        P(t,r,2,0,TileType::Cross,0);
        P(t,r,2,1,TileType::Tee);
        P(t,r,2,2,TileType::Elbow);
        P(t,r,2,3,TileType::Straight);
        P(t,r,2,5,TileType::Elbow);

        P(t,r,3,0,TileType::Tee);
        P(t,r,3,1,TileType::Elbow);
        P(t,r,3,5,TileType::Tee);

        P(t,r,4,0,TileType::Elbow);
        P(t,r,4,1,TileType::Tee);
        P(t,r,4,3,TileType::Straight);
        P(t,r,4,4,TileType::Elbow);
        P(t,r,4,5,TileType::Cross,0);

        P(t,r,5,3,TileType::Cross,0);
        P(t,r,5,4,TileType::Tee);
        P(t,r,5,5,TileType::Elbow);

        return Make6x6(t,r);
    }
}
