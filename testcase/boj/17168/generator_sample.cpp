#include "testlib.h"
#include <utility>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int n;
    vector<pair<int, int>> boxes;

    if (mode == 0) {
        n = 3;
        int maxVal = rnd.next(0, 1) ? rnd.next(1, 15) : rnd.next(1, 1000);
        for (int i = 0; i < n; ++i) {
            boxes.emplace_back(rnd.next(1, maxVal), rnd.next(1, maxVal));
        }
    } else if (mode == 1) {
        n = rnd.next(3, 12);
        int lo = rnd.next(1, 10);
        int hi = rnd.next(lo, 30);
        for (int i = 0; i < n; ++i) {
            int s = rnd.next(lo, hi);
            boxes.emplace_back(s, s);
        }
    } else if (mode == 2) {
        n = rnd.next(3, 14);
        int lo = rnd.next(1, 8);
        int hi = rnd.next(lo, 25);
        for (int i = 0; i < n; ++i) {
            boxes.emplace_back(rnd.next(lo, hi), rnd.next(lo, hi));
        }
    } else if (mode == 3) {
        n = rnd.next(4, 15);
        int maxS = rnd.next(4, 20);
        vector<int> tops;
        int distinctTops = rnd.next(1, min(n, 5));
        for (int i = 0; i < distinctTops; ++i) {
            tops.push_back(rnd.next(2, maxS));
        }
        for (int i = 0; i < n; ++i) {
            int a = rnd.any(tops);
            int b = rnd.next(1, a);
            if (rnd.next(0, 1)) swap(a, b);
            boxes.emplace_back(a, b);
        }
    } else {
        n = rnd.next(3, 10);
        for (int i = 0; i < n; ++i) {
            int w = rnd.next(0, 1) ? rnd.next(1, 1000000) : rnd.next(900000, 1000000);
            int h = rnd.next(0, 1) ? rnd.next(1, 1000000) : rnd.next(1, 100);
            if (rnd.next(0, 1)) swap(w, h);
            boxes.emplace_back(w, h);
        }
    }

    shuffle(boxes.begin(), boxes.end());
    println(n);
    for (auto [w, h] : boxes) {
        println(w, h);
    }
    return 0;
}
