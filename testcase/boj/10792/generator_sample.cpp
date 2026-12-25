#include "testlib.h"
#include <algorithm>
#include <cstdio>
#include <utility>
#include <vector>

using namespace std;

struct Lane {
    char dir;
    vector<pair<int, int>> ships; // (l, p)
};

long long computeMaxGapScaled(int w, int u, int v, int t1, int t2, const vector<Lane>& lanes) {
    const long long scale = 1LL * u * v;
    const long long T1 = 1LL * t1 * scale;
    const long long T2 = 1LL * t2 * scale;
    vector<pair<long long, long long>> blocked;

    for (int i = 0; i < (int)lanes.size(); ++i) {
        for (auto [l, p] : lanes[i].ships) {
            long long q = (lanes[i].dir == 'E') ? -(long long)p : (long long)p;
            long long st = q * v - 1LL * (i + 1) * w * u;
            long long ed = (q + l) * v - 1LL * i * w * u;
            long long cl = max(st, T1);
            long long cr = min(ed, T2);
            if (cl < cr) {
                blocked.emplace_back(cl, cr);
            }
        }
    }

    sort(blocked.begin(), blocked.end());
    long long max_gap = 0;
    long long cur = T1;
    for (auto [cl, cr] : blocked) {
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
    return max_gap;
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    for (int attempt = 0; attempt < 200; ++attempt) {
        int mode = rnd.next(0, 3);
        int n = (mode == 2) ? 1 : rnd.next(1, 5);
        int w = rnd.next(1, 120);
        int u = rnd.next(1, 20);
        int v = rnd.next(1, 20);
        int t1 = (rnd.next(0, 2) == 0) ? 0 : rnd.next(1, 60);
        int span = (mode == 3) ? rnd.next(5, 40) : rnd.next(20, 200);
        int t2 = t1 + span;

        vector<Lane> lanes(n);
        int total_ships = 0;

        for (int i = 0; i < n; ++i) {
            lanes[i].dir = rnd.next(0, 1) ? 'E' : 'W';
            int m = (n == 1) ? rnd.next(1, 5) : rnd.next(0, 4);
            if (mode == 1 && i == n - 1 && total_ships == 0) {
                m = max(m, 1);
            }
            if (m == 0) {
                continue;
            }

            // Target crossing-line time window around [t1, t2] + lane offset
            double base_t = t1 + (double)i * w / v;
            double end_t = t2 + (double)(i + 1) * w / v;
            int min_q = max(-1000000, (int)(base_t * u) - 200);
            int max_q = min(1000000, (int)(end_t * u) + 200);
            if (mode == 3) {
                // Occasionally place ships away from crossing window
                if (rnd.next(0, 2) == 0) {
                    min_q = -500;
                    max_q = -50;
                }
            }
            if (min_q > max_q - 50) {
                min_q = -500;
                max_q = 500;
            }

            vector<pair<int, int>> ships;
            if (lanes[i].dir == 'W') {
                // Westbound: occupy [p, p + l], sorted by p increasing, prev_p + prev_l < p
                int cur_p = rnd.next(min_q, max(min_q, max_q - 100));
                for (int j = 0; j < m; ++j) {
                    int l = rnd.next(1, 80);
                    int p = cur_p;
                    if (p < -1000000 || p > 1000000) {
                        break;
                    }
                    ships.emplace_back(l, p);
                    int gap = rnd.next(1, max(10, (max_q - min_q) / max(1, m)));
                    cur_p = p + l + gap;
                }
            } else {
                // Eastbound: occupy [p - l, p], sorted by p increasing, prev_p < p - l
                // Generate q = -p decreasing => p increasing
                int cur_p = rnd.next(-max_q, max(-max_q, -min_q - 100));
                for (int j = 0; j < m; ++j) {
                    int l = rnd.next(1, 80);
                    int p = (j == 0) ? cur_p : cur_p + l + rnd.next(1, max(10, (max_q - min_q) / max(1, m)));
                    if (p < -1000000 || p > 1000000) {
                        break;
                    }
                    ships.emplace_back(l, p);
                    cur_p = p;
                }
            }
            lanes[i].ships = move(ships);
            total_ships += (int)lanes[i].ships.size();
        }

        if (total_ships == 0) {
            int l = rnd.next(1, 50);
            int p = rnd.next(-200, 200);
            lanes[0].ships.emplace_back(l, p);
            total_ships = 1;
        }

        long long scale = 1LL * u * v;
        long long max_gap = computeMaxGapScaled(w, u, v, t1, t2, lanes);
        if (max_gap * 10 <= scale) {
            continue;
        }

        println(n, w, u, v, t1, t2);
        for (int i = 0; i < n; ++i) {
            printf("%c %d", lanes[i].dir, (int)lanes[i].ships.size());
            for (auto [l, p] : lanes[i].ships) {
                printf(" %d %d", l, p);
            }
            printf("\n");
        }
        return 0;
    }

    // Fallback guaranteed valid case
    println(1, 50, 5, 10, 0, 100);
    println("W 1 20 100");
    return 0;
}
