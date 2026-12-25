#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int n;
    vector<int> ks;

    if (mode == 0) {
        n = rnd.next(1, 10);
        for (int i = 0; i < n; ++i) {
            ks.push_back(rnd.next(1, 15));
        }
    } else if (mode == 1) {
        n = rnd.next(5, 25);
        for (int i = 0; i < n; ++i) {
            ks.push_back(rnd.next(1, 80));
        }
    } else if (mode == 2) {
        n = rnd.next(1, 15);
        const vector<int> edge = {1, 2, 3, 40, 79, 80};
        for (int i = 0; i < n; ++i) {
            if (rnd.next(0, 1) == 0) {
                ks.push_back(rnd.any(edge));
            } else {
                ks.push_back(rnd.next(1, 80));
            }
        }
    } else if (mode == 3) {
        n = rnd.next(2, 20);
        int sub = rnd.next(0, 2);
        if (sub == 0) {
            int val = rnd.next(1, 80);
            ks.assign(n, val);
        } else {
            for (int i = 0; i < n; ++i) {
                ks.push_back(rnd.next(1, 80));
            }
            sort(ks.begin(), ks.end());
            if (sub == 2) {
                reverse(ks.begin(), ks.end());
            }
        }
    } else {
        n = rnd.next(25, 100);
        int lo = rnd.next(1, 80);
        int hi = rnd.next(1, 80);
        if (lo > hi) swap(lo, hi);
        for (int i = 0; i < n; ++i) {
            ks.push_back(rnd.next(lo, hi));
        }
    }

    println(n);
    for (int k : ks) {
        println(k);
    }

    return 0;
}
