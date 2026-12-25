#include "testlib.h"
#include <algorithm>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 100000, "n");
    inf.readSpace();
    int w = inf.readInt(1, 1000, "w");
    inf.readSpace();
    int u = inf.readInt(1, 100, "u");
    inf.readSpace();
    int v = inf.readInt(1, 100, "v");
    inf.readSpace();
    int t1 = inf.readInt(0, 999999, "t_1");
    inf.readSpace();
    int t2 = inf.readInt(t1 + 1, 1000000, "t_2");
    inf.readEoln();

    const long long scale = 1LL * u * v;
    const long long T1 = 1LL * t1 * scale;
    const long long T2 = 1LL * t2 * scale;

    long long total_ships = 0;
    vector<pair<long long, long long>> blocked;

    for (int i = 0; i < n; ++i) {
        string dir = inf.readToken("[EW]", format("dir[%d]", i + 1).c_str());
        inf.readSpace();
        int m = inf.readInt(0, 100000, format("m[%d]", i + 1).c_str());

        total_ships += m;
        ensuref(total_ships <= 100000,
                "total number of ships exceeds 100000 at lane %d", i + 1);

        int prev_l = 0;
        int prev_p = 0;
        for (int j = 0; j < m; ++j) {
            inf.readSpace();
            int l = inf.readInt(1, 1000, format("l[%d][%d]", i + 1, j + 1).c_str());
            inf.readSpace();
            int p = inf.readInt(-1000000, 1000000, format("p[%d][%d]", i + 1, j + 1).c_str());

            if (j > 0) {
                ensuref(prev_p < p,
                        "lane %d ships %d and %d are not in strictly increasing position order (%d >= %d)",
                        i + 1, j, j + 1, prev_p, p);
                if (dir == "E") {
                    ensuref(prev_p < p - l,
                            "lane %d eastbound ships %d and %d overlap or touch (prev_p=%d, p=%d, l=%d)",
                            i + 1, j, j + 1, prev_p, p, l);
                } else {
                    ensuref(prev_p + prev_l < p,
                            "lane %d westbound ships %d and %d overlap or touch (prev_p=%d, prev_l=%d, p=%d)",
                            i + 1, j, j + 1, prev_p, prev_l, p);
                }
            }
            prev_l = l;
            prev_p = p;

            long long q = (dir == "E") ? -(long long)p : (long long)p;
            long long st = q * v - 1LL * (i + 1) * w * u;
            long long ed = (q + l) * v - 1LL * i * w * u;
            long long cl = max(st, T1);
            long long cr = min(ed, T2);
            if (cl < cr) {
                blocked.emplace_back(cl, cr);
            }
        }
        inf.readEoln();
    }

    inf.readEof();

    ensuref(total_ships >= 1, "total number of ships must be at least 1");

    sort(blocked.begin(), blocked.end());
    long long max_gap = 0;
    long long cur = T1;
    for (const auto& [cl, cr] : blocked) {
        if (cl > cur) {
            max_gap = max(max_gap, cl - cur);
        }
        if (cr > cur) {
            cur = cr;
        }
    }
    if (T2 > cur) {
        max_gap = max(max_gap, T2 - cur);
    }

    ensuref(max_gap * 10 > scale,
            "maximum safe crossing interval d=%.6f must satisfy d > 0.1",
            (double)max_gap / (double)scale);

    return 0;
}
