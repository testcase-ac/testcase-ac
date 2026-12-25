#include "testlib.h"
#include <algorithm>
#include <utility>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    const long long MAX_L = 1000000000000000LL;
    const long long MAX_D = 1000000000LL;

    int mode = rnd.next(0, 5);
    vector<pair<long long, long long>> balloons;

    if (mode == 0) {
        // Small tight limits to force greedy exchanges
        int n = rnd.next(2, 12);
        long long maxD = rnd.next(3LL, 15LL);
        long long maxL = rnd.next(1LL, maxD * n / 2 + 5);
        for (int i = 0; i < n; ++i) {
            long long l = rnd.next(0LL, maxL);
            long long d = rnd.next(1LL, maxD);
            balloons.emplace_back(l, d);
        }
    } else if (mode == 1) {
        // Many ties in L_i + D_i to stress comparator tie-breaking
        int n = rnd.next(3, 12);
        int groups = rnd.next(1, 3);
        vector<long long> sums(groups);
        for (int g = 0; g < groups; ++g) sums[g] = rnd.next(3LL, 40LL);
        for (int i = 0; i < n; ++i) {
            long long s = rnd.any(sums);
            long long d = rnd.next(1LL, min(s, 25LL));
            long long l = s - d;
            balloons.emplace_back(l, d);
        }
    } else if (mode == 2) {
        // Exact boundary chain (sum == L_i) mixed with heavy distractors
        int chain = rnd.next(2, 7);
        int extra = rnd.next(1, 5);
        long long cur = 0;
        for (int i = 0; i < chain; ++i) {
            long long d = rnd.next(1LL, 8LL);
            long long l = cur + rnd.next(0LL, 1LL);
            balloons.emplace_back(l, d);
            cur += d;
        }
        for (int i = 0; i < extra; ++i) {
            long long l = rnd.next(0LL, max(1LL, cur));
            long long d = rnd.next(3LL, 20LL);
            balloons.emplace_back(l, d);
        }
    } else if (mode == 3) {
        // Many L_i = 0 balloons mixed with higher-limit balloons
        int n = rnd.next(2, 10);
        for (int i = 0; i < n; ++i) {
            long long l = rnd.next(0, 1) ? 0LL : rnd.next(1LL, 20LL);
            long long d = rnd.next(1LL, 15LL);
            balloons.emplace_back(l, d);
        }
    } else if (mode == 4) {
        // 64-bit scale values (up to 10^15 for L_i, 10^9 for D_i)
        int n = rnd.next(2, 10);
        long long cur = 0;
        for (int i = 0; i < n; ++i) {
            long long d = rnd.next(100000000LL, MAX_D);
            long long l;
            int pick = rnd.next(0, 3);
            if (pick == 0) {
                l = min(MAX_L, cur);
            } else if (pick == 1) {
                l = rnd.next(0LL, min(MAX_L, cur + MAX_D));
            } else if (pick == 2) {
                l = rnd.next(2000000000LL, 5000000000LL);
            } else {
                l = rnd.next(0LL, MAX_L);
            }
            balloons.emplace_back(l, d);
            if (cur <= l) cur += d;
        }
    } else {
        // Edge small sizes (N = 1 or 2)
        int n = rnd.next(1, 2);
        for (int i = 0; i < n; ++i) {
            long long l = rnd.next(0, 2) == 0 ? 0LL : (rnd.next(0, 1) ? rnd.next(1LL, 20LL) : MAX_L);
            long long d = rnd.next(0, 1) ? rnd.next(1LL, 10LL) : MAX_D;
            balloons.emplace_back(l, d);
        }
    }

    shuffle(balloons.begin(), balloons.end());

    println((int)balloons.size());
    for (const auto& [l, d] : balloons) {
        println(l, d);
    }

    return 0;
}
