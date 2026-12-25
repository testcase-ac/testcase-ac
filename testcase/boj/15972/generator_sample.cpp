#include "testlib.h"
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int n, m, h;
    vector<vector<int>> hor, ver;

    auto genWall = [&](double holeProb, int lo, int hi) {
        if (rnd.next() < holeProb) {
            return rnd.next(lo, hi);
        }
        return -1;
    };

    if (mode == 0) {
        n = rnd.next(1, 5);
        m = rnd.next(1, 5);
        h = rnd.next(1, 12);
        double p = rnd.next(0.0, 1.0);
        int lo = rnd.next(0, h - 1);
        int hi = rnd.next(lo, h - 1);
        hor.assign(n + 1, vector<int>(m));
        ver.assign(n, vector<int>(m + 1));
        for (int i = 0; i <= n; ++i)
            for (int j = 0; j < m; ++j)
                hor[i][j] = genWall(p, lo, hi);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j <= m; ++j)
                ver[i][j] = genWall(p, lo, hi);
    } else if (mode == 1) {
        n = 1;
        m = rnd.next(1, 8);
        h = rnd.next(1, 20);
        double ph = rnd.next(0.0, 1.0);
        double pv = rnd.next(0, 1) ? 0.0 : rnd.next(0.0, 1.0);
        hor.assign(n + 1, vector<int>(m));
        ver.assign(n, vector<int>(m + 1));
        for (int i = 0; i <= n; ++i)
            for (int j = 0; j < m; ++j)
                hor[i][j] = genWall(ph, 0, h - 1);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j <= m; ++j)
                ver[i][j] = genWall(pv, 0, h - 1);
    } else if (mode == 2) {
        n = rnd.next(1, 6);
        m = rnd.next(1, 6);
        h = 1;
        double p = rnd.next(0.0, 1.0);
        hor.assign(n + 1, vector<int>(m));
        ver.assign(n, vector<int>(m + 1));
        for (int i = 0; i <= n; ++i)
            for (int j = 0; j < m; ++j)
                hor[i][j] = genWall(p, 0, 0);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j <= m; ++j)
                ver[i][j] = genWall(p, 0, 0);
    } else if (mode == 3) {
        n = rnd.next(2, 6);
        m = rnd.next(2, 6);
        h = rnd.next(2, 20);
        double pOut = rnd.next(0.0, 0.25);
        double pIn = rnd.next(0.3, 1.0);
        hor.assign(n + 1, vector<int>(m, -1));
        ver.assign(n, vector<int>(m + 1, -1));
        for (int i = 0; i <= n; ++i) {
            bool outer = (i == 0 || i == n);
            for (int j = 0; j < m; ++j)
                hor[i][j] = genWall(outer ? pOut : pIn, 0, h - 1);
        }
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j <= m; ++j) {
                bool outer = (j == 0 || j == m);
                ver[i][j] = genWall(outer ? pOut : pIn, 0, h - 1);
            }
        }
        if (rnd.next(0, 1)) {
            int side = rnd.next(0, 3);
            int val = rnd.next(0, h - 1);
            if (side == 0) hor[0][rnd.next(0, m - 1)] = val;
            else if (side == 1) hor[n][rnd.next(0, m - 1)] = val;
            else if (side == 2) ver[rnd.next(0, n - 1)][0] = val;
            else ver[rnd.next(0, n - 1)][m] = val;
        }
    } else {
        n = rnd.next(1, 4);
        m = rnd.next(1, 4);
        h = rnd.next(50, 1000);
        double p = rnd.next(0.2, 0.9);
        hor.assign(n + 1, vector<int>(m));
        ver.assign(n, vector<int>(m + 1));
        for (int i = 0; i <= n; ++i)
            for (int j = 0; j < m; ++j)
                hor[i][j] = genWall(p, 0, h - 1);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j <= m; ++j)
                ver[i][j] = genWall(p, 0, h - 1);
    }

    println(n, m, h);
    for (int i = 0; i <= n; ++i) println(hor[i]);
    for (int i = 0; i < n; ++i) println(ver[i]);
    return 0;
}
