#include "testlib.h"
#include <algorithm>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int shapeMode = rnd.next(0, 4);
    int n = 1, m = 1;
    if (shapeMode == 0) {
        // Single row or single column
        if (rnd.next(0, 1)) {
            n = 1;
            m = rnd.next(1, 10);
        } else {
            n = rnd.next(1, 10);
            m = 1;
        }
    } else if (shapeMode == 1) {
        // Very small grid
        n = rnd.next(2, 4);
        m = rnd.next(2, 4);
    } else {
        // Compact general grid
        n = rnd.next(2, 9);
        m = rnd.next(2, 9);
    }

    int valMode = rnd.next(0, 4);
    vector<vector<int>> grid(n, vector<int>(m, 0));

    if (valMode == 0) {
        // All negative values (exposes 0-initialized DP bugs)
        int lo = rnd.next(-100, -10);
        int hi = rnd.next(lo, -1);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                grid[i][j] = rnd.next(lo, hi);
    } else if (valMode == 1) {
        // All nonnegative values
        int lo = rnd.next(0, 50);
        int hi = rnd.next(lo, 100);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                grid[i][j] = rnd.next(lo, hi);
    } else if (valMode == 2) {
        // Mixed sampled interval within [-100, 100]
        int a = rnd.next(-100, 100);
        int b = rnd.next(-100, 100);
        int lo = min(a, b), hi = max(a, b);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                grid[i][j] = rnd.next(lo, hi);
    } else if (valMode == 3) {
        // Zigzag / left-and-right rewarding rows with negative traps
        for (int i = 0; i < n; ++i) {
            bool leftBias = (i % 2 == 1);
            for (int j = 0; j < m; ++j) {
                if (rnd.next(0, 2) == 0) {
                    grid[i][j] = rnd.next(-100, -20);
                } else if ((leftBias && j < m / 2) || (!leftBias && j >= m / 2)) {
                    grid[i][j] = rnd.next(20, 100);
                } else {
                    grid[i][j] = rnd.next(-30, 50);
                }
            }
        }
    } else {
        // Extreme values (-100, 0, 100) mixed with small noise
        const int extremes[3] = {-100, 0, 100};
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                grid[i][j] = rnd.next(0, 1) ? extremes[rnd.next(0, 2)] : rnd.next(-10, 10);
    }

    println(n, m);
    for (int i = 0; i < n; ++i) {
        println(grid[i]);
    }

    return 0;
}
