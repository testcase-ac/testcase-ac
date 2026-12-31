#include "testlib.h"
#include <algorithm>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using namespace std;

static const int DR[4] = {-1, 1, 0, 0};
static const int DC[4] = {0, 0, -1, 1};

static bool inside(int r, int c, int R, int C) {
    return 0 <= r && r < R && 0 <= c && c < C;
}

static vector<vector<pair<int, int>>> findClusters(const vector<string> &grid) {
    int R = (int)grid.size(), C = (int)grid[0].size();
    vector<vector<bool>> vis(R, vector<bool>(C, false));
    vector<vector<pair<int, int>>> clusters;
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            if (grid[r][c] != 'x' || vis[r][c]) continue;
            vector<pair<int, int>> comp;
            queue<pair<int, int>> q;
            vis[r][c] = true;
            q.push({r, c});
            comp.push_back({r, c});
            while (!q.empty()) {
                auto [rr, cc] = q.front();
                q.pop();
                for (int d = 0; d < 4; d++) {
                    int nr = rr + DR[d], nc = cc + DC[d];
                    if (inside(nr, nc, R, C) && !vis[nr][nc] && grid[nr][nc] == 'x') {
                        vis[nr][nc] = true;
                        q.push({nr, nc});
                        comp.push_back({nr, nc});
                    }
                }
            }
            clusters.push_back(std::move(comp));
        }
    }
    return clusters;
}

static bool touchesFloor(const vector<pair<int, int>> &comp, int R) {
    for (auto [r, c] : comp) {
        if (r == R - 1) return true;
    }
    return false;
}

// Non-mutating strict throw simulation matching BOJ 2933's validator:
// enforces <= 1 floating cluster and column-bottommost landing (dAll == dBot).
static bool applyValidThrow(const vector<string> &grid, int height, bool fromLeft,
                            vector<string> &nextGrid, bool &outHit, bool &outDropped) {
    int R = (int)grid.size(), C = (int)grid[0].size();
    vector<string> sim = grid;
    outHit = false;
    outDropped = false;

    int row = R - height;
    if (fromLeft) {
        for (int c = 0; c < C; c++) {
            if (sim[row][c] == 'x') { sim[row][c] = '.'; outHit = true; break; }
        }
    } else {
        for (int c = C - 1; c >= 0; c--) {
            if (sim[row][c] == 'x') { sim[row][c] = '.'; outHit = true; break; }
        }
    }

    if (!outHit) {
        nextGrid = std::move(sim);
        return true;
    }

    vector<vector<pair<int, int>>> floating;
    for (auto &comp : findClusters(sim)) {
        if (!touchesFloor(comp, R)) floating.push_back(std::move(comp));
    }
    if (floating.size() > 1) return false;

    if (floating.size() == 1) {
        const auto &comp = floating[0];
        vector<int> botRow(C, -1);
        for (auto [r, c] : comp) {
            sim[r][c] = '.';
            botRow[c] = max(botRow[c], r);
        }
        int dAll = R, dBot = R;
        for (auto [r, c] : comp) {
            int fall = 0;
            for (int nr = r + 1; nr < R && sim[nr][c] == '.'; nr++) fall++;
            dAll = min(dAll, fall);
        }
        for (int c = 0; c < C; c++) {
            if (botRow[c] == -1) continue;
            int fall = 0;
            for (int nr = botRow[c] + 1; nr < R && sim[nr][c] == '.'; nr++) fall++;
            dBot = min(dBot, fall);
        }
        if (dAll < 1 || dAll != dBot) return false;
        for (auto [r, c] : comp) sim[r + dAll][c] = 'x';
        outDropped = true;
    }

    nextGrid = std::move(sim);
    return true;
}

// Compact hanging-arch / stalactite cave: targets downward-only hanging sub-clusters
// (e.g., BFS/DFS missing (r+1, c)) and column-bottommost drop bugs.
static vector<string> makeHangingArch(int &preferredHeight, bool &preferredFromLeft) {
    int R = rnd.next(4, 9);
    int C = rnd.next(3, 9);
    vector<string> cave(R, string(C, '.'));

    bool legLeft = (rnd.next(2) == 0);
    int legCol = legLeft ? rnd.next(0, C - 3) : rnd.next(2, C - 1);
    int hangCol = legLeft ? rnd.next(legCol + 2, C - 1) : rnd.next(0, legCol - 2);
    int topRow = rnd.next(0, R - 3);

    for (int r = topRow; r < R; r++) cave[r][legCol] = 'x';
    for (int c = min(legCol, hangCol); c <= max(legCol, hangCol); c++) cave[topRow][c] = 'x';

    int maxHang = R - 2 - topRow;
    int hangLen = rnd.next(1, maxHang);
    for (int k = 1; k <= hangLen; k++) cave[topRow + k][hangCol] = 'x';

    // Optionally add a grounded obstacle or extra mineral below/beside the stalactite.
    if (rnd.next(2) == 0) {
        int extraCol = rnd.next(0, C - 1);
        int extraH = rnd.next(1, max(1, R - 1 - topRow - hangLen));
        if (extraCol != hangCol || topRow + hangLen + 1 < R) {
            for (int k = 0; k < extraH; k++) {
                int r = R - 1 - k;
                if (abs(extraCol - hangCol) <= 1 && r <= topRow + hangLen + 1) break;
                cave[r][extraCol] = 'x';
            }
        }
    }
    // Throw from the stalactite side so the destroyed mineral sits directly above
    // the hanging column (reliably exercising downward-only neighbor checks).
    preferredHeight = R - topRow;
    preferredFromLeft = !legLeft;
    return cave;
}

// General compact connected cave mixing thin branching structures and blobs,
// including tiny boundary dimensions (R, C in 1..3).
static vector<string> makeRandomCave() {
    bool tiny = (rnd.next(10) == 0);
    int R = tiny ? rnd.next(1, 3) : rnd.next(4, 9);
    int C = tiny ? rnd.next(1, 3) : rnd.next(3, 9);
    vector<string> cave(R, string(C, '.'));

    int seeds = rnd.next(1, min(C, 3));
    vector<int> cols(C);
    for (int c = 0; c < C; c++) cols[c] = c;
    shuffle(cols.begin(), cols.end());
    for (int i = 0; i < seeds; i++) cave[R - 1][cols[i]] = 'x';

    bool thin = (rnd.next(10) < 7);
    int target = rnd.next(seeds, max(seeds, R * C * (thin ? 45 : 70) / 100));
    int count = seeds;

    for (int step = 0; step < target * 4 && count < target; step++) {
        vector<pair<int, int>> frontier, thinFrontier;
        for (int r = 0; r < R; r++) {
            for (int c = 0; c < C; c++) {
                if (cave[r][c] != '.') continue;
                int adj = 0;
                for (int d = 0; d < 4; d++) {
                    int nr = r + DR[d], nc = c + DC[d];
                    if (inside(nr, nc, R, C) && cave[nr][nc] == 'x') adj++;
                }
                if (adj >= 1) {
                    frontier.push_back({r, c});
                    if (adj == 1) thinFrontier.push_back({r, c});
                }
            }
        }
        if (frontier.empty()) break;
        const auto &pool = (thin && !thinFrontier.empty() && rnd.next(10) < 8) ? thinFrontier : frontier;
        auto [r, c] = rnd.any(pool);
        cave[r][c] = 'x';
        count++;
    }
    return cave;
}

static vector<int> chooseValidThrows(const vector<string> &cave, int preferredHeight, bool preferredFromLeft) {
    int R = (int)cave.size();
    int maxN = min(8, max(2, R + 2));
    int targetN = rnd.next(1, maxN);
    vector<string> sim = cave;
    vector<int> throws;

    for (int i = 0; i < targetN; i++) {
        bool fromLeft = (i % 2 == 0);
        vector<int> dropH, hitH, missH;
        vector<vector<string>> nextByH(R + 1);
        vector<bool> okByH(R + 1, false);

        for (int h = 1; h <= R; h++) {
            vector<string> nxt;
            bool hit = false, dropped = false;
            if (applyValidThrow(sim, h, fromLeft, nxt, hit, dropped)) {
                okByH[h] = true;
                nextByH[h] = std::move(nxt);
                if (dropped) dropH.push_back(h);
                else if (hit) hitH.push_back(h);
                else missH.push_back(h);
            }
        }

        int chosen = -1;
        // On hanging arches, match throw direction parity with preferredFromLeft:
        // if preferredFromLeft is false (stalactite on right), spend throw 0 on a
        // non-arch height so throw 1 (from right) hits directly above the stalactite.
        if (preferredHeight != -1 && i == 0 && !preferredFromLeft) {
            vector<int> setup;
            for (int h : missH) if (h != preferredHeight) setup.push_back(h);
            if (setup.empty()) {
                for (int h : hitH) if (h != preferredHeight) setup.push_back(h);
            }
            if (!setup.empty()) chosen = rnd.any(setup);
        }
        if (chosen == -1 && preferredHeight != -1 && fromLeft == preferredFromLeft && okByH[preferredHeight]) {
            chosen = preferredHeight;
            preferredHeight = -1;
        }
        if (chosen != -1) {
            // Already selected preferred arch setup/trigger throw.
        } else {
            int roll = rnd.next(100);
            if (!dropH.empty() && roll < 55) chosen = rnd.any(dropH);
            else if (!hitH.empty() && roll < 80) chosen = rnd.any(hitH);
            else if (!missH.empty()) chosen = rnd.any(missH);
            else if (!dropH.empty()) chosen = rnd.any(dropH);
            else if (!hitH.empty()) chosen = rnd.any(hitH);
        }

        if (chosen == -1) break;
        throws.push_back(chosen);
        sim = std::move(nextByH[chosen]);
    }
    return throws;
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int preferredHeight = -1;
    bool preferredFromLeft = true;
    vector<string> cave = (rnd.next(10) < 3) ? makeHangingArch(preferredHeight, preferredFromLeft) : makeRandomCave();
    vector<int> throws = chooseValidThrows(cave, preferredHeight, preferredFromLeft);

    int R = (int)cave.size(), C = (int)cave[0].size();
    println(R, C);
    for (const string &row : cave) println(row);
    println((int)throws.size());
    println(throws);
    return 0;
}
