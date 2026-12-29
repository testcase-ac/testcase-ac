#include "testlib.h"
#include <algorithm>
#include <string>
#include <utility>
#include <vector>

using namespace std;

static const int DR[4] = {-1, 1, 0, 0};
static const int DC[4] = {0, 0, -1, 1};

static bool inBounds(int r, int c, int H, int W) {
    return r >= 0 && r < H && c >= 0 && c < W;
}

static void ensureAtLeastTwoLand(vector<string>& grid) {
    int H = (int)grid.size();
    int W = (int)grid[0].size();
    int land = 0;
    for (int r = 0; r < H; r++) {
        for (int c = 0; c < W; c++) {
            if (grid[r][c] == 'L') land++;
        }
    }
    while (land < 2) {
        int r = rnd.next(H);
        int c = rnd.next(W);
        if (grid[r][c] == 'W') {
            grid[r][c] = 'L';
            land++;
        }
    }
}

static void addRandomBranches(vector<string>& grid, const vector<pair<int, int>>& baseCells, int branchCount, int maxLen) {
    int H = (int)grid.size();
    int W = (int)grid[0].size();
    if (baseCells.empty() || branchCount <= 0 || maxLen <= 0) return;

    for (int b = 0; b < branchCount; b++) {
        auto cur = rnd.any(baseCells);
        int steps = rnd.next(1, maxLen);
        for (int s = 0; s < steps; s++) {
            vector<pair<int, int>> cands;
            for (int d = 0; d < 4; d++) {
                int nr = cur.first + DR[d];
                int nc = cur.second + DC[d];
                if (!inBounds(nr, nc, H, W) || grid[nr][nc] == 'L') continue;
                int adjLand = 0;
                for (int d2 = 0; d2 < 4; d2++) {
                    int ar = nr + DR[d2];
                    int ac = nc + DC[d2];
                    if (inBounds(ar, ac, H, W) && grid[ar][ac] == 'L') adjLand++;
                }
                if (adjLand == 1) {
                    cands.emplace_back(nr, nc);
                }
            }
            if (cands.empty()) break;
            cur = rnd.any(cands);
            grid[cur.first][cur.second] = 'L';
        }
    }
}

static vector<string> genRandomGrid() {
    int H = rnd.next(2, 14);
    int W = rnd.next(2, 14);
    double landProb = rnd.next(0.30, 0.85);
    vector<string> grid(H, string(W, 'W'));
    for (int r = 0; r < H; r++) {
        for (int c = 0; c < W; c++) {
            if (rnd.next() < landProb) {
                grid[r][c] = 'L';
            }
        }
    }
    ensureAtLeastTwoLand(grid);
    return grid;
}

static vector<string> genCycleWithBranches() {
    int H = rnd.next(3, 14);
    int W = rnd.next(3, 14);
    vector<string> grid(H, string(W, 'W'));

    int maxRh = (H >= 4 && rnd.next(0, 1) == 0) ? H - 1 : H;
    int maxRw = (W >= 4 && rnd.next(0, 1) == 0) ? W - 1 : W;
    int rh = rnd.next(3, maxRh);
    int rw = rnd.next(3, maxRw);
    int r0 = rnd.next(0, H - rh);
    int c0 = rnd.next(0, W - rw);

    vector<pair<int, int>> loopCells;
    for (int r = r0; r < r0 + rh; r++) {
        for (int c = c0; c < c0 + rw; c++) {
            if (r == r0 || r == r0 + rh - 1 || c == c0 || c == c0 + rw - 1) {
                grid[r][c] = 'L';
                loopCells.emplace_back(r, c);
            }
        }
    }

    // Optionally add a chord or small interior perturbation to vary cycle topology.
    if (rh >= 5 && rw >= 5 && rnd.next(0, 2) == 0) {
        if (rnd.next(0, 1) == 0) {
            int r = rnd.next(r0 + 2, r0 + rh - 3);
            for (int c = c0 + 1; c < c0 + rw - 1; c++) {
                grid[r][c] = 'L';
                loopCells.emplace_back(r, c);
            }
        } else {
            int c = rnd.next(c0 + 2, c0 + rw - 3);
            for (int r = r0 + 1; r < r0 + rh - 1; r++) {
                grid[r][c] = 'L';
                loopCells.emplace_back(r, c);
            }
        }
    }

    // Occasionally keep a pure cycle (0 branches); otherwise attach random arms.
    int branchCount = (rnd.next(0, 5) == 0) ? 0 : rnd.next(1, 5);
    addRandomBranches(grid, loopCells, branchCount, rnd.next(1, 5));

    // Optionally sprinkle a few extra land cells.
    if (rnd.next(0, 2) == 0) {
        int extra = rnd.next(1, max(1, (H * W) / 10));
        for (int i = 0; i < extra; i++) {
            grid[rnd.next(H)][rnd.next(W)] = 'L';
        }
    }

    return grid;
}

static vector<string> genStructured() {
    int sub = rnd.next(0, 2);
    if (sub == 0) {
        // Thin strip or single row/column.
        int len = rnd.next(2, 15);
        int thick = rnd.next(1, 2);
        int H = thick, W = len;
        if (rnd.next(0, 1) == 0) swap(H, W);
        double landProb = rnd.next(0.45, 0.95);
        vector<string> grid(H, string(W, 'W'));
        for (int r = 0; r < H; r++) {
            for (int c = 0; c < W; c++) {
                if (rnd.next() < landProb) grid[r][c] = 'L';
            }
        }
        ensureAtLeastTwoLand(grid);
        return grid;
    }
    if (sub == 1) {
        // Dense grid with few walls.
        int H = rnd.next(2, 12);
        int W = rnd.next(2, 12);
        double wallProb = rnd.next(0.0, 0.30);
        vector<string> grid(H, string(W, 'L'));
        for (int r = 0; r < H; r++) {
            for (int c = 0; c < W; c++) {
                if (rnd.next() < wallProb) grid[r][c] = 'W';
            }
        }
        ensureAtLeastTwoLand(grid);
        return grid;
    }
    // Multiple random walks.
    int H = rnd.next(4, 14);
    int W = rnd.next(4, 14);
    vector<string> grid(H, string(W, 'W'));
    int walks = rnd.next(2, 4);
    for (int w = 0; w < walks; w++) {
        int r = rnd.next(H);
        int c = rnd.next(W);
        int steps = rnd.next(2, max(2, H + W));
        grid[r][c] = 'L';
        for (int s = 0; s < steps; s++) {
            int d = rnd.next(4);
            int nr = r + DR[d];
            int nc = c + DC[d];
            if (inBounds(nr, nc, H, W)) {
                r = nr;
                c = nc;
                grid[r][c] = 'L';
            }
        }
    }
    ensureAtLeastTwoLand(grid);
    return grid;
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 9);
    vector<string> grid;
    if (mode < 4) {
        grid = genRandomGrid();
    } else if (mode < 8) {
        grid = genCycleWithBranches();
    } else {
        grid = genStructured();
    }

    int H = (int)grid.size();
    int W = (int)grid[0].size();
    println(H, W);
    for (int r = 0; r < H; r++) {
        println(grid[r]);
    }
    return 0;
}
