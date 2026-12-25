#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int n = 1;
    vector<int> vals;

    if (mode == 0) {
        n = rnd.next(1, 15);
        int hi = rnd.next(1, 50);
        for (int i = 0; i < n; ++i) {
            vals.push_back(rnd.next(1, hi));
        }
    } else if (mode == 1) {
        n = rnd.next(1, 20);
        int a = rnd.next(-100, 100);
        int b = rnd.next(-100, 100);
        if (a > b) swap(a, b);
        for (int i = 0; i < n; ++i) {
            vals.push_back(rnd.next(a, b));
        }
    } else if (mode == 2) {
        int sub = rnd.next(0, 3);
        if (sub == 0) {
            n = 1;
            vals.push_back(rnd.next(-1000, 1000));
        } else if (sub == 1) {
            n = rnd.next(1, 10);
            vals.assign(n, 0);
        } else if (sub == 2) {
            n = rnd.next(2, 12);
            for (int i = 0; i < n; ++i) {
                vals.push_back(rnd.next(-200, -1));
            }
        } else {
            int half = rnd.next(1, 8);
            n = 2 * half;
            for (int i = 0; i < half; ++i) {
                int v = rnd.next(1, 500);
                vals.push_back(v);
                vals.push_back(-v);
            }
            shuffle(vals.begin(), vals.end());
        }
    } else {
        n = rnd.next(5, 30);
        int bound = rnd.next(100, 10000);
        for (int i = 0; i < n; ++i) {
            vals.push_back(rnd.next(-bound, bound));
        }
    }

    println(n);
    for (int x : vals) {
        println(x);
    }

    return 0;
}
