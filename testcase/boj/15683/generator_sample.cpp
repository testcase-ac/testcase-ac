#include "testlib.h"
#include <algorithm>
#include <utility>
#include <vector>
using namespace std;

static const int DR[4] = {0, 1, 0, -1};
static const int DC[4] = {1, 0, -1, 0};

static void printGrid(int n, int m, const vector<vector<int>>& grid) {
    println(n, m);
    for (int i = 0; i < n; i++) {
        println(grid[i]);
    }
}

static int randomCctvType() {
    return (rnd.next(100) < 85) ? rnd.next(1, 4) : 5;
}

static vector<int> baseDirsForType(int type) {
    if (type == 1) return {0};
    if (type == 2) return {0, 2};
    if (type == 3) return {0, 1};
    if (type == 4) return {0, 1, 2};
    return {0, 1, 2, 3};
}

// Mode 0: General multi-CCTV offices plus boundary shapes (K=7..8, sparse 8x8, 1D/1x1).
static void genGeneral() {
    int sub = rnd.next(100);
    int n, m, k;
    double wallProb;
    bool mixFastTypes = false;

    if (sub < 68) {
        // Compact interacting multi-CCTV grid (greedy vs backtracking, overlap unmarking, walls).
        n = rnd.next(2, 6);
        m = rnd.next(2, 6);
        k = rnd.next(2, min(6, n * m - 1));
        wallProb = rnd.next(0.0, 0.35);
    } else if (sub < 82) {
        // High-CCTV count (K in {7, 8}) catching array-size / recursion-depth off-by-one bugs.
        n = rnd.next(3, 8);
        m = rnd.next(3, 8);
        k = rnd.next(7, 8);
        wallProb = rnd.next(0.0, 0.30);
        mixFastTypes = true;
    } else if (sub < 92) {
        // Sparse large grid (7..8 x 7..8, blind spots up to ~60) catching small ans-init bugs.
        if (rnd.next(2) == 0) {
            n = 8;
            m = 8;
        } else {
            n = rnd.next(7, 8);
            m = rnd.next(7, 8);
        }
        k = rnd.next(1, 2);
        wallProb = rnd.next(0.0, 0.08);
    } else {
        // Tiny / 1D boundary shapes (1x1, 1xM, Nx1).
        if (rnd.next(5) == 0) {
            n = 1;
            m = 1;
            k = 1;
            wallProb = 0.0;
        } else {
            int len = rnd.next(2, 8);
            bool horiz = rnd.next(2) == 0;
            n = horiz ? 1 : len;
            m = horiz ? len : 1;
            k = rnd.next(1, min(4, len - 1));
            wallProb = rnd.next(0.0, 0.25);
        }
    }

    vector<vector<int>> grid(n, vector<int>(m, 0));
    vector<pair<int, int>> cells;
    cells.reserve(n * m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cells.emplace_back(i, j);
            if (rnd.next() < wallProb) grid[i][j] = 6;
        }
    }

    shuffle(cells.begin(), cells.end());
    for (int i = 0; i < k; i++) {
        auto [r, c] = cells[i];
        if (mixFastTypes && i < 2) {
            grid[r][c] = (rnd.next(2) == 0) ? 2 : 5;
        } else {
            grid[r][c] = randomCctvType();
        }
    }
    // Keep at least one empty cell whenever the grid has room for one.
    if (k < n * m) {
        auto [er, ec] = cells[k];
        grid[er][ec] = 0;
    }

    printGrid(n, m, grid);
}

// Mode 1: Four wall-isolated rooms covering every distinct orientation of a CCTV type
// symmetrically (including both orientations of type 2 and type 5), optionally leaving
// unreachable diagonal empty cells so optimal blind spots > 0.
static void genAllOrientations() {
    int type = rnd.next(1, 4);
    int n, m, divR, divC;
    if (type == 1 || type == 3) {
        n = rnd.next(5, 7);
        m = rnd.next(5, 7);
        divR = rnd.next(2, n - 3);
        divC = rnd.next(2, m - 3);
    } else {
        n = rnd.next(7, 8);
        m = rnd.next(7, 8);
        divR = rnd.next(3, n - 4);
        divC = rnd.next(3, m - 4);
    }

    vector<vector<int>> grid(n, vector<int>(m, 6));
    pair<int, int> starts[4] = {{0, 0}, {0, divC + 1}, {divR + 1, 0}, {divR + 1, divC + 1}};
    pair<int, int> sizes[4] = {
        {divR, divC},
        {divR, m - divC - 1},
        {n - divR - 1, divC},
        {n - divR - 1, m - divC - 1},
    };

    vector<pair<int, int>> specs;
    if (type == 2) {
        vector<int> others = {1, 3, 4};
        specs = {
            {2, 0},
            {2, 1},
            {5, 0},
            {rnd.any(others), rnd.next(0, 3)},
        };
    } else {
        for (int rot = 0; rot < 4; rot++) specs.emplace_back(type, rot);
    }
    shuffle(specs.begin(), specs.end());

    vector<pair<int, int>> diagCells;
    for (int q = 0; q < 4; q++) {
        auto [r0, c0] = starts[q];
        auto [rh, rw] = sizes[q];
        auto [qType, qRot] = specs[q];
        vector<int> base = baseDirsForType(qType);

        int rLo = r0, rHi = r0 + rh - 1, cLo = c0, cHi = c0 + rw - 1;
        for (int b : base) {
            int d = (b + qRot) % 4;
            if (DR[d] == -1) rLo = max(rLo, r0 + 1);
            if (DR[d] == 1) rHi = min(rHi, r0 + rh - 2);
            if (DC[d] == -1) cLo = max(cLo, c0 + 1);
            if (DC[d] == 1) cHi = min(cHi, c0 + rw - 2);
        }

        int cr = rnd.next(rLo, rHi);
        int cc = rnd.next(cLo, cHi);
        grid[cr][cc] = qType;
        for (int b : base) {
            int d = (b + qRot) % 4;
            int tr = cr + DR[d], tc = cc + DC[d];
            while (r0 <= tr && tr < r0 + rh && c0 <= tc && tc < c0 + rw) {
                grid[tr][tc] = 0;
                tr += DR[d];
                tc += DC[d];
            }
        }
        for (int r = r0; r < r0 + rh; r++) {
            for (int c = c0; c < c0 + rw; c++) {
                if (r != cr && c != cc) diagCells.emplace_back(r, c);
            }
        }
    }

    if (rnd.next(2) == 0 && !diagCells.empty()) {
        shuffle(diagCells.begin(), diagCells.end());
        int add = rnd.next(1, min(2, static_cast<int>(diagCells.size())));
        for (int i = 0; i < add; i++) {
            grid[diagCells[i].first][diagCells[i].second] = 0;
        }
    }

    printGrid(n, m, grid);
}

// Mode 2: Aligned corridors and 1D strips explicitly exercising CCTV-through-CCTV rays
// and wall-vs-CCTV blocking, always keeping empty cells on the corridor.
static void genCorridors() {
    if (rnd.next(10) < 3) {
        // 1D strip with guaranteed empty cells (at least one 0 remains alongside 2..4 CCTVs).
        int len = rnd.next(3, 8);
        bool horiz = rnd.next(2) == 0;
        int n = horiz ? 1 : len;
        int m = horiz ? len : 1;
        vector<vector<int>> grid(n, vector<int>(m, 0));

        vector<int> pos(len);
        for (int i = 0; i < len; i++) pos[i] = i;
        shuffle(pos.begin(), pos.end());

        int k = rnd.next(2, min(4, len - 1));
        for (int i = 0; i < k; i++) {
            int p = pos[i];
            grid[horiz ? 0 : p][horiz ? p : 0] = rnd.next(1, 5);
        }
        if (len - k >= 2 && rnd.next(2) == 0) {
            int p = pos[k];
            grid[horiz ? 0 : p][horiz ? p : 0] = 6;
        }
        printGrid(n, m, grid);
        return;
    }

    // 2D office with a cleared corridor holding 2..min(4, L-1) aligned CCTVs and >=1 empty cell.
    int n = rnd.next(3, 7);
    int m = rnd.next(3, 7);
    double wallProb = rnd.next(0.10, 0.35);
    vector<vector<int>> grid(n, vector<int>(m, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (rnd.next() < wallProb) grid[i][j] = 6;
        }
    }

    bool alongRow = rnd.next(2) == 0;
    int line = alongRow ? rnd.next(0, n - 1) : rnd.next(0, m - 1);
    int len = alongRow ? m : n;
    vector<int> pos(len);
    for (int t = 0; t < len; t++) {
        pos[t] = t;
        grid[alongRow ? line : t][alongRow ? t : line] = 0;
    }
    shuffle(pos.begin(), pos.end());

    int maxLineCctv = (len >= 4) ? min(4, len - 2) : 2;
    int kLine = rnd.next(2, maxLineCctv);
    for (int i = 0; i < kLine; i++) {
        int t = pos[i];
        int r = alongRow ? line : t;
        int c = alongRow ? t : line;
        grid[r][c] = rnd.next(1, 5);
        // Clear perpendicular neighbors of half the corridor CCTVs so they can turn away,
        // forcing another corridor CCTV's ray to pass through them.
        if (rnd.next(2) == 0) {
            int pr = alongRow ? 1 : 0;
            int pc = alongRow ? 0 : 1;
            for (int s : {-1, 1}) {
                int nr = r + s * pr, nc = c + s * pc;
                if (0 <= nr && nr < n && 0 <= nc && nc < m) grid[nr][nc] = 0;
            }
        }
    }
    if (len - kLine >= 2 && rnd.next(3) == 0) {
        int t = pos[kLine];
        grid[alongRow ? line : t][alongRow ? t : line] = 6;
    }

    vector<pair<int, int>> offLine;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if ((alongRow && i != line) || (!alongRow && j != line)) {
                offLine.emplace_back(i, j);
            }
        }
    }
    shuffle(offLine.begin(), offLine.end());
    int extra = rnd.next(0, min(3, 8 - kLine));
    for (int i = 0; i < extra; i++) {
        grid[offLine[i].first][offLine[i].second] = randomCctvType();
    }

    printGrid(n, m, grid);
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(100);
    if (mode < 50) {
        genGeneral();
    } else if (mode < 75) {
        genAllOrientations();
    } else {
        genCorridors();
    }
    return 0;
}
