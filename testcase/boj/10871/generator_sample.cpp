#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int n = (rnd.next(0, 2) == 0) ? rnd.next(16, 40) : rnd.next(1, 15);

    int x;
    if (mode == 0) {
        x = rnd.next(2, 20);
    } else if (mode == 1) {
        x = (rnd.next(0, 1) == 0) ? 2 : 10000;
    } else {
        x = rnd.next(2, 10000);
    }

    vector<int> a(n);
    if (mode == 0 || mode == 4) {
        int lo = rnd.next(1, x - 1);
        int hi = rnd.next(x, min(10000, x + rnd.next(1, 20)));
        if (mode == 4) {
            lo = 1;
            hi = 10000;
        }
        for (int i = 0; i < n; ++i) {
            a[i] = rnd.next(lo, hi);
        }
    } else if (mode == 1) {
        // Boundary-heavy values around X
        for (int i = 0; i < n; ++i) {
            int r = rnd.next(0, 3);
            if (r == 0) a[i] = max(1, x - 1);
            else if (r == 1) a[i] = x;
            else if (r == 2) a[i] = min(10000, x + 1);
            else a[i] = (rnd.next(0, 1) == 0) ? 1 : 10000;
        }
    } else if (mode == 2) {
        // Exactly one element strictly smaller than X, rest >= X
        for (int i = 0; i < n; ++i) {
            a[i] = rnd.next(x, 10000);
        }
        int pos = rnd.next(0, n - 1);
        a[pos] = rnd.next(1, x - 1);
    } else {
        // All elements strictly smaller than X (with duplicates possible)
        int lo = rnd.next(1, x - 1);
        int hi = rnd.next(lo, x - 1);
        for (int i = 0; i < n; ++i) {
            a[i] = rnd.next(lo, hi);
        }
    }

    bool hasSmaller = false;
    for (int v : a) {
        if (v < x) {
            hasSmaller = true;
            break;
        }
    }
    if (!hasSmaller) {
        a[rnd.next(0, n - 1)] = rnd.next(1, x - 1);
    }

    println(n, x);
    println(a);

    return 0;
}
