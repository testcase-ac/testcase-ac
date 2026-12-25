#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    vector<int> vals(7);

    auto randOdd = [&](int lo, int hi) {
        int a = (lo % 2 == 1) ? lo : lo + 1;
        int b = (hi % 2 == 1) ? hi : hi - 1;
        int cnt = (b - a) / 2 + 1;
        return a + 2 * rnd.next(0, cnt - 1);
    };
    auto randEven = [&](int lo, int hi) {
        int a = (lo % 2 == 0) ? lo : lo + 1;
        int b = (hi % 2 == 0) ? hi : hi - 1;
        int cnt = (b - a) / 2 + 1;
        return a + 2 * rnd.next(0, cnt - 1);
    };

    if (mode == 0) {
        // Uniform random 7 values in [1, 99]
        for (int i = 0; i < 7; ++i) vals[i] = rnd.next(1, 99);
    } else if (mode == 1) {
        // All even (outputs -1)
        for (int i = 0; i < 7; ++i) vals[i] = randEven(2, 98);
    } else if (mode == 2) {
        // All odd, sometimes sorted or with duplicates
        int lo = rnd.next(0, 1) ? 1 : rnd.next(1, 80);
        int hi = rnd.next(0, 1) ? 99 : min(99, lo + rnd.next(2, 20));
        for (int i = 0; i < 7; ++i) vals[i] = randOdd(lo, hi);
        int order = rnd.next(0, 2);
        if (order == 1) sort(vals.begin(), vals.end());
        else if (order == 2) sort(vals.rbegin(), vals.rend());
    } else if (mode == 3) {
        // Exactly one odd number at a random position (including extremes 1 and 99)
        for (int i = 0; i < 7; ++i) vals[i] = randEven(2, 98);
        int pos = rnd.next(0, 6);
        int pick = rnd.next(0, 2);
        if (pick == 0) vals[pos] = 1;
        else if (pick == 1) vals[pos] = 99;
        else vals[pos] = randOdd(1, 99);
    } else {
        // Narrow range with controlled odd probability
        int lo = rnd.next(1, 90);
        int hi = min(99, lo + rnd.next(2, 15));
        double oddProb = rnd.next(0.1, 0.9);
        for (int i = 0; i < 7; ++i) {
            if (rnd.next() < oddProb) vals[i] = randOdd(lo, hi);
            else vals[i] = randEven(lo, hi);
        }
    }

    for (int x : vals) println(x);
    return 0;
}
