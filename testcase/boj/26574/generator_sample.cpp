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
        n = rnd.next(1, 12);
        int hi = rnd.next(1, 50);
        for (int i = 0; i < n; ++i) {
            vals.push_back(rnd.next(1, hi));
        }
    } else if (mode == 1) {
        n = rnd.next(1, 15);
        int a = rnd.next(-1000, 1000);
        int b = rnd.next(-1000, 1000);
        if (a > b) swap(a, b);
        for (int i = 0; i < n; ++i) {
            vals.push_back(rnd.next(a, b));
        }
    } else if (mode == 2) {
        int sub = rnd.next(0, 2);
        if (sub == 0) {
            n = 1;
            vals.push_back(rnd.next(-100000, 100000));
        } else if (sub == 1) {
            n = rnd.next(2, 10);
            int v = rnd.next(-100, 100);
            vals.assign(n, v);
        } else {
            n = rnd.next(2, 10);
            for (int i = 0; i < n; ++i) {
                vals.push_back(rnd.next(-100000, 100000));
            }
        }
    } else {
        n = rnd.next(10, 25);
        for (int i = 0; i < n; ++i) {
            vals.push_back(rnd.next(0, 9999));
        }
    }

    println(n);
    for (int x : vals) {
        println(x);
    }

    return 0;
}
