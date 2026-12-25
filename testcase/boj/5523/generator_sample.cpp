#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 5);
    int n = 1;
    if (mode == 0) {
        n = rnd.next(1, 3);
    } else if (mode == 5) {
        n = rnd.next(10, 40);
    } else {
        n = rnd.next(1, 25);
    }

    int lo = rnd.next(0, 100);
    int hi = rnd.next(0, 100);
    if (lo > hi) swap(lo, hi);

    int biasSide = rnd.next(0, 1);
    double drawProb = rnd.next(0.3, 1.0);
    const vector<int> extremes = {0, 1, 50, 99, 100};

    println(n);
    for (int i = 0; i < n; ++i) {
        int a = 0, b = 0;
        if (mode == 0) {
            a = rnd.next(0, 1) ? rnd.any(extremes) : rnd.next(0, 100);
            b = rnd.next(0, 1) ? rnd.any(extremes) : rnd.next(0, 100);
        } else if (mode == 1) {
            // Draw-heavy rounds
            a = rnd.next(lo, hi);
            b = (rnd.next() < drawProb) ? a : rnd.next(lo, hi);
        } else if (mode == 2) {
            // Skewed toward one winner
            a = rnd.next(0, 100);
            b = rnd.next(0, 100);
            if (a != b && ((biasSide == 0 && a < b) || (biasSide == 1 && a > b))) {
                swap(a, b);
            }
        } else if (mode == 3) {
            // Close scores
            int center = rnd.next(0, 100);
            a = max(0, min(100, center + rnd.next(-2, 2)));
            b = max(0, min(100, center + rnd.next(-2, 2)));
        } else if (mode == 4) {
            // Boundary values heavy
            a = rnd.any(extremes);
            b = rnd.any(extremes);
        } else {
            // General uniform within sampled range
            a = rnd.next(lo, hi);
            b = rnd.next(lo, hi);
        }
        println(a, b);
    }

    return 0;
}
