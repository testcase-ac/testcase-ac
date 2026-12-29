#include "testlib.h"
#include <vector>
#include <utility>
#include <cassert>
using namespace std;

bool pathRightDown(const vector<vector<int>>& a) {
    int M = (int)a.size();
    int N = (int)a[0].size();
    if (a[0][0] == 0 || a[M - 1][N - 1] == 0) return false;
    vector<vector<char>> dp(M, vector<char>(N, 0));
    dp[0][0] = 1;
    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < N; ++j) {
            if (!dp[i][j] || a[i][j] == 0) continue;
            if (i + 1 < M && a[i + 1][j] == 1) dp[i + 1][j] = 1;
            if (j + 1 < N && a[i][j + 1] == 1) dp[i][j + 1] = 1;
        }
    }
    return dp[M - 1][N - 1];
}

vector<vector<int>> buildPathGrid(int N, int M, bool addRandomAround, vector<vector<char>>* onPathOut = nullptr) {
    vector<vector<int>> g(M, vector<int>(N, 0));
    vector<vector<char>> onPath(M, vector<char>(N, 0));

    int r = 0, c = 0;
    g[0][0] = 1;
    onPath[0][0] = 1;
    while (r != M - 1 || c != N - 1) {
        bool canDown = (r + 1 < M);
        bool canRight = (c + 1 < N);
        if (!canDown) {
            ++c;
        } else if (!canRight) {
            ++r;
        } else {
            if (rnd.next(0, 1) == 0) ++c;
            else ++r;
        }
        g[r][c] = 1;
        onPath[r][c] = 1;
    }

    if (addRandomAround) {
        int densType = rnd.next(0, 2);
        int p;
        if (densType == 0) p = 30;
        else if (densType == 1) p = 60;
        else p = 80;
        for (int i = 0; i < M; ++i) {
            for (int j = 0; j < N; ++j) {
                if (!onPath[i][j]) {
                    g[i][j] = (rnd.next(0, 99) < p) ? 1 : 0;
                }
            }
        }
    }

    if (onPathOut) {
        *onPathOut = onPath;
    }
    return g;
}

bool pathWithDirs(const vector<vector<int>>& a, bool allowUp, bool allowLeft) {
    int M = (int)a.size();
    int N = (int)a[0].size();
    if (a[0][0] == 0 || a[M - 1][N - 1] == 0) return false;
    vector<vector<char>> vis(M, vector<char>(N, 0));
    vector<pair<int, int>> st;
    vis[0][0] = 1;
    st.push_back({0, 0});
    int dr[4] = {1, 0, -1, 0};
    int dc[4] = {0, 1, 0, -1};
    while (!st.empty()) {
        auto [r, c] = st.back();
        st.pop_back();
        if (r == M - 1 && c == N - 1) return true;
        for (int k = 0; k < 4; ++k) {
            if (k == 2 && !allowUp) continue;
            if (k == 3 && !allowLeft) continue;
            int nr = r + dr[k];
            int nc = c + dc[k];
            if (0 <= nr && nr < M && 0 <= nc && nc < N && a[nr][nc] == 1 && !vis[nr][nc]) {
                vis[nr][nc] = 1;
                st.push_back({nr, nc});
            }
        }
    }
    return false;
}

vector<vector<int>> buildUpDetourGrid(int N, int M) {
    // Requires N >= 5, M >= 2. Guarantees no right/down path and no right/down/left path,
    // while guaranteeing a path that moves upward inside column cMid.
    int rTop = rnd.next(0, M - 2);
    int rBot = rnd.next(rTop + 1, M - 1);
    int cLeft = rnd.next(1, N - 4);
    int cRight = rnd.next(cLeft + 2, N - 2);
    int cMid = rnd.next(cLeft + 1, cRight - 1);

    int densType = rnd.next(0, 2);
    int p = (densType == 0) ? 0 : (densType == 1) ? 35 : 65;
    vector<vector<int>> g(M, vector<int>(N, 0));
    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < N; ++j) {
            g[i][j] = (rnd.next(0, 99) < p) ? 1 : 0;
        }
    }

    // Carve an S-shaped path: down -> right -> up -> right -> down
    for (int r = 0; r <= rBot; ++r) g[r][0] = 1;
    for (int c = 0; c <= cMid; ++c) g[rBot][c] = 1;
    for (int r = rBot; r >= rTop; --r) g[r][cMid] = 1;
    for (int c = cMid; c < N; ++c) g[rTop][c] = 1;
    for (int r = rTop; r < M; ++r) g[r][N - 1] = 1;

    // Place vertical walls that block any right/down (or right/down/left) crossing
    for (int r = 0; r < rBot; ++r) g[r][cLeft] = 0;
    for (int r = rTop + 1; r < M; ++r) g[r][cRight] = 0;

    return g;
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int scenario = rnd.next(0, 11);
    int N = 0, M = 0; // N: width (columns), M: height (rows)
    bool expectYes = true;
    bool requireUpOnly = false;
    bool requireLeftOnly = false;
    vector<vector<int>> g;

    switch (scenario) {
        case 0: {
            // 1x1 trivial Yes
            N = 1; M = 1;
            g.assign(1, vector<int>(1, 1));
            break;
        }
        case 1: {
            // Single row, guaranteed path (all 1s)
            M = 1;
            N = rnd.next(2, 15);
            g.assign(M, vector<int>(N, 1));
            break;
        }
        case 2: {
            // Single column, guaranteed path (all 1s)
            N = 1;
            M = rnd.next(2, 15);
            g.assign(M, vector<int>(N, 1));
            break;
        }
        case 3: {
            // Small grid, only one monotone path of 1s, others 0
            N = rnd.next(2, 6);
            M = rnd.next(2, 6);
            g = buildPathGrid(N, M, false);
            break;
        }
        case 4: {
            // Small grid with guaranteed monotone path and random surroundings
            N = rnd.next(2, 6);
            M = rnd.next(2, 6);
            g = buildPathGrid(N, M, true);
            break;
        }
        case 5: {
            // Medium grid with random path and random surroundings
            N = rnd.next(5, 15);
            M = rnd.next(5, 15);
            g = buildPathGrid(N, M, true);
            break;
        }
        case 6: {
            // Grid with a "barrier" row/column that has a single gap along the path
            N = rnd.next(4, 10);
            M = rnd.next(4, 10);
            vector<vector<char>> onPath;
            g = buildPathGrid(N, M, true, &onPath);

            bool useRow = (M >= 3 && (N < 3 || rnd.next(0, 1) == 0));
            if (useRow) {
                int r = rnd.next(1, M - 2);
                for (int j = 0; j < N; ++j) {
                    if (!onPath[r][j]) g[r][j] = 0;
                }
            } else {
                int c = rnd.next(1, N - 2);
                for (int i = 0; i < M; ++i) {
                    if (!onPath[i][c]) g[i][c] = 0;
                }
            }
            break;
        }
        case 7: {
            // Single row or column with at least one blocked cell
            expectYes = false;
            bool isRow = (rnd.next(0, 1) == 0);
            if (isRow) {
                M = 1;
                N = rnd.next(3, 15);
            } else {
                N = 1;
                M = rnd.next(3, 15);
            }
            int densType = rnd.next(0, 1);
            int p = (densType == 0) ? 50 : 80;
            g.assign(M, vector<int>(N, 1));
            for (int i = 0; i < M; ++i) {
                for (int j = 0; j < N; ++j) {
                    if ((i == 0 && j == 0) || (i == M - 1 && j == N - 1)) continue;
                    g[i][j] = (rnd.next(0, 99) < p) ? 1 : 0;
                }
            }
            if (isRow) {
                int c = rnd.next(1, N - 2);
                g[0][c] = 0;
            } else {
                int r = rnd.next(1, M - 2);
                g[r][0] = 0;
            }
            break;
        }
        case 8: {
            // Small disconnected grid (random, with anti-diagonal cut fallback)
            expectYes = false;
            N = rnd.next(2, 6);
            M = rnd.next(2, 6);
            int densType = rnd.next(0, 2);
            int p = (densType == 0) ? 20 : (densType == 1) ? 40 : 60;
            bool found = false;
            for (int attempt = 0; attempt < 50 && !found; ++attempt) {
                g.assign(M, vector<int>(N, 0));
                for (int i = 0; i < M; ++i) {
                    for (int j = 0; j < N; ++j) {
                        g[i][j] = (rnd.next(0, 99) < p) ? 1 : 0;
                    }
                }
                g[0][0] = 1;
                g[M - 1][N - 1] = 1;
                if (!pathRightDown(g)) found = true;
            }
            if (!found) {
                int d = rnd.next(1, M + N - 3);
                for (int i = 0; i < M; ++i) {
                    int j = d - i;
                    if (0 <= j && j < N) g[i][j] = 0;
                }
            }
            break;
        }
        case 9: {
            // Grid with a completely blocked barrier row or column
            expectYes = false;
            N = rnd.next(4, 12);
            M = rnd.next(4, 12);
            int densType = rnd.next(0, 2);
            int p = (densType == 0) ? 30 : (densType == 1) ? 60 : 80;
            g.assign(M, vector<int>(N, 0));
            for (int i = 0; i < M; ++i) {
                for (int j = 0; j < N; ++j) {
                    g[i][j] = (rnd.next(0, 99) < p) ? 1 : 0;
                }
            }
            bool useRow = (rnd.next(0, 1) == 0);
            if (useRow) {
                int r = rnd.next(1, M - 2);
                for (int j = 0; j < N; ++j) g[r][j] = 0;
            } else {
                int c = rnd.next(1, N - 2);
                for (int i = 0; i < M; ++i) g[i][c] = 0;
            }
            break;
        }
        case 10: {
            // Targets 4-dir / up-allowing DFS/BFS bugs: destination is reachable only via an upward move
            expectYes = false;
            requireUpOnly = true;
            N = rnd.next(5, 10);
            M = rnd.next(2, 7);
            g = buildUpDetourGrid(N, M);
            break;
        }
        case 11: {
            // Targets 4-dir / left-allowing DFS/BFS bugs: destination is reachable only via a leftward move
            expectYes = false;
            requireLeftOnly = true;
            N = rnd.next(2, 7);
            M = rnd.next(5, 10);
            vector<vector<int>> base = buildUpDetourGrid(M, N);
            g.assign(M, vector<int>(N, 0));
            for (int r = 0; r < M; ++r) {
                for (int c = 0; c < N; ++c) {
                    g[r][c] = base[c][r];
                }
            }
            break;
        }
    }

    // Ensure endpoints are passable
    g[0][0] = 1;
    g[M - 1][N - 1] = 1;

    // Safety check: ensure reachability matches the scenario
    if (expectYes) {
        assert(pathRightDown(g));
    } else {
        assert(!pathRightDown(g));
    }
    if (requireUpOnly) {
        assert(pathWithDirs(g, true, false));
        assert(!pathWithDirs(g, false, true));
    }
    if (requireLeftOnly) {
        assert(pathWithDirs(g, false, true));
        assert(!pathWithDirs(g, true, false));
    }

    // Output: N (width), M (height), then M rows of N integers
    println(N, M);
    for (int i = 0; i < M; ++i)
        println(g[i]);

    return 0;
}
