#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int n = 1;
    vector<int> a;

    if (mode == 0) {
        n = rnd.next(1, 6);
        int lo = rnd.next(0, 4000);
        int hi = rnd.next(0, 4000);
        if (lo > hi) swap(lo, hi);
        a.resize(3 * n);
        for (int i = 0; i < 3 * n; ++i) {
            a[i] = rnd.next(lo, hi);
        }
    } else if (mode == 1) {
        n = rnd.next(1, 10);
        int lowVal = rnd.next(0, 2000);
        int highVal = rnd.next(lowVal, 4000);
        int lowCnt = rnd.next(max(0, n - 2), min(3 * n, n + 2));
        a.reserve(3 * n);
        for (int i = 0; i < lowCnt; ++i) a.push_back(lowVal);
        for (int i = lowCnt; i < 3 * n; ++i) a.push_back(highVal);
        shuffle(a.begin(), a.end());
    } else if (mode == 2) {
        n = rnd.next(2, 12);
        int base = rnd.next(0, 100);
        a.resize(3 * n);
        for (int i = 0; i < 3 * n; ++i) {
            a[i] = min(4000, base + i * rnd.next(1, 3));
        }
        int order = rnd.next(0, 2);
        if (order == 1) {
            reverse(a.begin(), a.end());
        } else if (order == 2) {
            shuffle(a.begin(), a.end());
        }
    } else {
        n = rnd.next(10, 30);
        a.resize(3 * n);
        for (int i = 0; i < 3 * n; ++i) {
            a[i] = rnd.next(0, 4000);
        }
    }

    println(n);
    println(a);
    return 0;
}
