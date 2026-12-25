#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 5);
    int n = 1;
    if (mode == 2) {
        n = rnd.next(3, 15);
    } else if (mode == 3) {
        n = rnd.next(2, 15);
    } else if (mode == 5) {
        n = rnd.next(16, 35);
    } else {
        n = rnd.next(1, 15);
    }

    vector<int> a(n), b(n);

    if (mode == 0) {
        int maxV = rnd.next(1, 6);
        for (int i = 0; i < n; ++i) {
            a[i] = rnd.next(1, maxV);
            b[i] = rnd.next(1, maxV);
        }
    } else if (mode == 1) {
        int lo = rnd.next(1, 2000);
        int hi = rnd.next(1, 2000);
        if (lo > hi) swap(lo, hi);
        for (int i = 0; i < n; ++i) {
            a[i] = rnd.next(lo, hi);
            b[i] = rnd.next(lo, hi);
        }
    } else if (mode == 2) {
        for (int i = 0; i < n; ++i) {
            a[i] = rnd.next(1, 10);
            b[i] = rnd.next(10, 199);
        }
        int anchors = rnd.next(1, min(3, n));
        for (int k = 0; k < anchors; ++k) {
            a[rnd.next(0, n - 1)] = rnd.next(50, 200);
        }
    } else if (mode == 3) {
        int hi = rnd.next(5, 200);
        for (int i = 0; i < n; ++i) {
            a[i] = rnd.next(1, hi);
            b[i] = rnd.next(1, hi);
        }
        sort(a.begin(), a.end());
        sort(b.begin(), b.end());
        if (rnd.next(0, 1)) reverse(a.begin(), a.end());
        if (rnd.next(0, 1)) {
            int shift = rnd.next(0, n - 1);
            rotate(b.begin(), b.begin() + shift, b.end());
        } else {
            reverse(b.begin(), b.end());
        }
    } else if (mode == 4) {
        if (rnd.next(0, 1)) {
            int split = rnd.next(1, 2000);
            for (int i = 0; i < n; ++i) {
                a[i] = rnd.next(1, split);
                b[i] = rnd.next(split, 2000);
            }
        } else {
            int base = rnd.next(2, 1999);
            for (int i = 0; i < n; ++i) {
                a[i] = clamp(base + rnd.next(-2, 2), 1, 2000);
                b[i] = clamp(a[i] + rnd.next(-1, 1), 1, 2000);
            }
        }
    } else {
        for (int i = 0; i < n; ++i) {
            a[i] = rnd.next(1, 2000);
            b[i] = rnd.next(1, 2000);
        }
    }

    println(n);
    println(a);
    println(b);
    return 0;
}
