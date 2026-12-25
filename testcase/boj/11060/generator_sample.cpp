#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int n;
    vector<int> a;

    if (mode == 0) {
        // Small general random cases with variable max jump and zero density
        n = rnd.next(1, 15);
        int maxA = rnd.next(0, 1) ? rnd.next(0, 6) : rnd.next(0, 20);
        double zeroProb = rnd.next(0.0, 0.5);
        a.resize(n);
        for (int i = 0; i < n; ++i) {
            a[i] = (rnd.next() < zeroProb) ? 0 : rnd.next(0, maxA);
        }
    } else if (mode == 1) {
        // Guaranteed reachable path with zeros and decoy jumps
        n = rnd.next(2, 20);
        a.assign(n, 0);
        int cur = 0;
        while (cur < n - 1) {
            int maxStep = min(n - 1 - cur, rnd.next(1, 5));
            int step = rnd.next(1, maxStep);
            int extra = rnd.next(0, 2);
            a[cur] = min(100, step + extra);
            cur += step;
        }
        double fillProb = rnd.next(0.2, 0.7);
        for (int i = 0; i < n; ++i) {
            if (a[i] == 0 && rnd.next() < fillProb) {
                a[i] = rnd.next(0, 6);
            }
        }
    } else if (mode == 2) {
        // Unreachable barrier case
        n = rnd.next(2, 20);
        int barrier = rnd.next(0, n - 2);
        a.resize(n);
        for (int i = 0; i < barrier; ++i) {
            int limit = min(100, barrier - i);
            a[i] = rnd.next(0, limit);
        }
        a[barrier] = 0;
        for (int i = barrier + 1; i < n; ++i) {
            a[i] = rnd.next(0, 10);
        }
    } else if (mode == 3) {
        // Large jump values that overshoot N (checks DP bounds)
        n = rnd.next(2, 18);
        a.resize(n);
        for (int i = 0; i < n; ++i) {
            if (rnd.next(0, 2) == 0) {
                a[i] = rnd.next(50, 100);
            } else {
                a[i] = rnd.next(0, 5);
            }
        }
    } else {
        // Medium length with small jumps for multi-hop shortest paths
        n = rnd.next(20, 60);
        int maxA = rnd.next(1, 5);
        double zeroProb = rnd.next(0.0, 0.25);
        a.resize(n);
        for (int i = 0; i < n; ++i) {
            a[i] = (rnd.next() < zeroProb) ? 0 : rnd.next(1, maxA);
        }
    }

    println(n);
    println(a);
    return 0;
}
