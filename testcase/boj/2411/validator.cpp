#include "testlib.h"

#include <algorithm>
#include <climits>
#include <set>
#include <utility>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 100, "N");
    inf.readSpace();
    int m = inf.readInt(1, 100, "M");
    inf.readSpace();
    int a = inf.readInt(1, n * m, "A");
    inf.readSpace();
    int b = inf.readInt(0, n * m, "B");
    inf.readEoln();

    ensuref(a + b <= n * m, "too many item and obstacle cells: A+B=%d, N*M=%d", a + b, n * m);

    set<pair<int, int>> occupied;
    vector<pair<int, int>> items;
    items.reserve(a);
    for (int i = 0; i < a; ++i) {
        int x = inf.readInt(1, n, "item_x");
        inf.readSpace();
        int y = inf.readInt(1, m, "item_y");
        inf.readEoln();

        // CHECK: positions describe cells on one map, so marked cells must be distinct.
        ensuref(occupied.insert({x, y}).second,
                "duplicate item or occupied cell at item %d: (%d, %d)", i + 1, x, y);
        items.push_back({x, y});
    }

    vector<vector<bool>> blocked(n + 1, vector<bool>(m + 1, false));
    for (int i = 0; i < b; ++i) {
        int x = inf.readInt(1, n, "obstacle_x");
        inf.readSpace();
        int y = inf.readInt(1, m, "obstacle_y");
        inf.readEoln();

        // CHECK: positions describe cells on one map, so marked cells must be distinct.
        ensuref(occupied.insert({x, y}).second,
                "duplicate obstacle or occupied cell at obstacle %d: (%d, %d)", i + 1, x, y);
        // CHECK: an obstacle on the start or destination contradicts the stated route endpoints.
        ensuref(!(x == 1 && y == 1), "start cell cannot contain an obstacle");
        ensuref(!(x == n && y == m), "end cell cannot contain an obstacle");
        blocked[x][y] = true;
    }

    sort(items.begin(), items.end());
    vector<pair<int, int>> waypoints;
    waypoints.reserve(a + 2);
    waypoints.push_back({1, 1});
    for (const auto& cell : items) {
        waypoints.push_back(cell);
    }
    waypoints.push_back({n, m});

    const long long kLimit = INT_MAX;
    long long totalWays = 1;
    for (size_t idx = 0; idx + 1 < waypoints.size(); ++idx) {
        int sx = waypoints[idx].first;
        int sy = waypoints[idx].second;
        int ex = waypoints[idx + 1].first;
        int ey = waypoints[idx + 1].second;
        if (ex < sx || ey < sy) {
            totalWays = 0;
            break;
        }
        int rows = ex - sx + 1;
        int cols = ey - sy + 1;
        vector<vector<long long>> dp(rows, vector<long long>(cols, 0));
        dp[0][0] = blocked[sx][sy] ? 0 : 1;
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                if (i == 0 && j == 0) continue;
                if (blocked[sx + i][sy + j]) {
                    dp[i][j] = 0;
                } else {
                    long long val = (i > 0 ? dp[i - 1][j] : 0) + (j > 0 ? dp[i][j - 1] : 0);
                    dp[i][j] = min(val, kLimit + 1);
                }
            }
        }
        long long segWays = dp[rows - 1][cols - 1];
        if (segWays == 0) {
            totalWays = 0;
            break;
        }
        if (segWays > kLimit || totalWays > kLimit / segWays) {
            totalWays = kLimit + 1;
        } else {
            totalWays *= segWays;
        }
    }
    ensuref(totalWays <= kLimit, "number of paths exceeds signed 32-bit int range");

    inf.readEof();
}
