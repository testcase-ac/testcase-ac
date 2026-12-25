#include "testlib.h"
#include <algorithm>
#include <set>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int sizeMode = rnd.next(0, 9);
    int n, m;
    if (sizeMode < 6) {
        n = rnd.next(1, 5);
        m = rnd.next(1, n);
    } else if (sizeMode < 9) {
        n = rnd.next(4, 8);
        m = rnd.next(1, min(n, 3));
    } else {
        n = rnd.next(1, 6);
        m = n;
    }

    int valMode = rnd.next(0, 3);
    set<int> used;
    vector<int> a;

    auto tryAdd = [&](int x) {
        if (x >= 1 && x <= 10000 && used.insert(x).second) {
            a.push_back(x);
        }
    };

    if (valMode == 0) {
        // Dense small range
        int base = rnd.next(1, 9980);
        int span = rnd.next(n, 20);
        while ((int)a.size() < n) {
            tryAdd(rnd.next(base, min(10000, base + span)));
        }
    } else if (valMode == 1) {
        // Mixed digit lengths to expose string-order sorting bugs
        const vector<pair<int, int>> ranges = {{1, 9}, {10, 99}, {100, 999}, {1000, 9999}, {10000, 10000}};
        while ((int)a.size() < n) {
            auto r = rnd.any(ranges);
            tryAdd(rnd.next(r.first, r.second));
        }
    } else if (valMode == 2) {
        // Boundary-heavy values including 1 and 10000
        if (rnd.next(0, 1)) tryAdd(1);
        if ((int)a.size() < n && rnd.next(0, 1)) tryAdd(10000);
        while ((int)a.size() < n) {
            tryAdd(rnd.next(1, 10000));
        }
    } else {
        // Uniform full range
        while ((int)a.size() < n) {
            tryAdd(rnd.next(1, 10000));
        }
    }

    int orderMode = rnd.next(0, 3);
    if (orderMode == 0) {
        sort(a.begin(), a.end());
    } else if (orderMode == 1) {
        sort(a.rbegin(), a.rend());
    } else {
        shuffle(a.begin(), a.end());
    }

    println(n, m);
    println(a);
    return 0;
}
