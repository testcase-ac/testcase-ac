#include "testlib.h"
#include <algorithm>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int R, C, N;
vector<string> cave;
vector<int> heights;

const int dr[4] = {-1, 1, 0, 0};
const int dc[4] = {0, 0, -1, 1};

bool inside(int r, int c) {
    return 0 <= r && r < R && 0 <= c && c < C;
}

void bfs(int r, int c, vector<vector<bool>> &visited, vector<pair<int, int>> &cluster) {
    queue<pair<int, int>> q;
    q.push({r, c});
    visited[r][c] = true;
    cluster.push_back({r, c});
    while (!q.empty()) {
        auto [rr, cc] = q.front();
        q.pop();
        for (int d = 0; d < 4; d++) {
            int nr = rr + dr[d], nc = cc + dc[d];
            if (inside(nr, nc) && !visited[nr][nc] && cave[nr][nc] == 'x') {
                visited[nr][nc] = true;
                cluster.push_back({nr, nc});
                q.push({nr, nc});
            }
        }
    }
}

bool clusterTouchesFloor(const vector<pair<int, int>> &cluster) {
    for (auto [r, c] : cluster) {
        if (r == R - 1) return true;
    }
    return false;
}

vector<vector<pair<int, int>>> findClusters() {
    vector<vector<pair<int, int>>> clusters;
    vector<vector<bool>> visited(R, vector<bool>(C, false));
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            if (cave[r][c] == 'x' && !visited[r][c]) {
                vector<pair<int, int>> cluster;
                bfs(r, c, visited, cluster);
                clusters.push_back(std::move(cluster));
            }
        }
    }
    return clusters;
}

bool throwStick(int height, bool fromLeft) {
    int row = R - height;
    if (fromLeft) {
        for (int c = 0; c < C; c++) {
            if (cave[row][c] == 'x') {
                cave[row][c] = '.';
                return true;
            }
        }
    } else {
        for (int c = C - 1; c >= 0; c--) {
            if (cave[row][c] == 'x') {
                cave[row][c] = '.';
                return true;
            }
        }
    }
    return false;
}

// Enforces BOJ 2933's column-bottommost landing rule: the fall distance across
// all cells in the floating cluster must equal the fall distance of its
// column-bottommost cells (i.e. at least one column-bottommost mineral lands on
// the floor or directly on another mineral).
bool validateAndDropCluster(const vector<pair<int, int>> &cluster) {
    vector<int> botRow(C, -1);
    for (auto [r, c] : cluster) {
        cave[r][c] = '.';
        botRow[c] = max(botRow[c], r);
    }

    int dAll = R;
    for (auto [r, c] : cluster) {
        int fall = 0;
        for (int nr = r + 1; nr < R && cave[nr][c] == '.'; nr++) {
            fall++;
        }
        dAll = min(dAll, fall);
    }

    int dBot = R;
    for (int c = 0; c < C; c++) {
        if (botRow[c] == -1) continue;
        int fall = 0;
        for (int nr = botRow[c] + 1; nr < R && cave[nr][c] == '.'; nr++) {
            fall++;
        }
        dBot = min(dBot, fall);
    }

    if (dAll < 1 || dAll != dBot) {
        return false;
    }

    for (auto [r, c] : cluster) {
        cave[r + dAll][c] = 'x';
    }
    return true;
}

string simulate() {
    for (const auto &cluster : findClusters()) {
        if (!clusterTouchesFloor(cluster)) {
            return "Initial cave has floating cluster (size: " + to_string(cluster.size()) + ")";
        }
    }

    for (int i = 0; i < N; i++) {
        bool fromLeft = (i % 2 == 0);
        if (!throwStick(heights[i], fromLeft)) continue;

        vector<vector<pair<int, int>>> floatingClusters;
        for (auto &cluster : findClusters()) {
            if (!clusterTouchesFloor(cluster)) {
                floatingClusters.push_back(std::move(cluster));
            }
        }

        if (floatingClusters.size() > 1) {
            string sizes;
            for (size_t j = 0; j < floatingClusters.size(); j++) {
                if (j > 0) sizes += ", ";
                sizes += to_string(floatingClusters[j].size());
            }
            return "Multiple clusters falling simultaneously after stick " + to_string(i + 1) +
                   " at height " + to_string(heights[i]) + " (cluster sizes: " + sizes + ")";
        }

        if (floatingClusters.size() == 1) {
            if (!validateAndDropCluster(floatingClusters[0])) {
                return "Cluster does not land via a column-bottommost mineral after stick " +
                       to_string(i + 1) + " at height " + to_string(heights[i]);
            }
        }
    }

    return "OK";
}

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    R = inf.readInt(1, 100, "R");
    inf.readSpace();
    C = inf.readInt(1, 100, "C");
    inf.readEoln();

    // CHECK: Empty caves (zero 'x') are kept valid since mid-simulation caves can become empty.
    cave.resize(R);
    for (int i = 0; i < R; i++) {
        cave[i] = inf.readLine("[.x]{" + to_string(C) + "," + to_string(C) + "}", "cave_row");
    }

    N = inf.readInt(1, 100, "N");
    inf.readEoln();

    heights = inf.readInts(N, 1, R, "heights");
    inf.readEoln();

    inf.readEof();

    string result = simulate();
    ensuref(result == "OK", "Invalid simulation: %s", result.c_str());

    return 0;
}
