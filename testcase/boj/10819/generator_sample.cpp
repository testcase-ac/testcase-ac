#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 5);
    int n = (mode == 5) ? 8 : rnd.next(3, 8);
    vector<int> a(n);

    if (mode == 0) {
        int lo = rnd.next(-100, 100);
        int hi = rnd.next(-100, 100);
        if (lo > hi) swap(lo, hi);
        for (int i = 0; i < n; ++i) a[i] = rnd.next(lo, hi);
    } else if (mode == 1) {
        for (int i = 0; i < n; ++i) a[i] = rnd.next(-100, -1);
    } else if (mode == 2) {
        for (int i = 0; i < n; ++i) {
            int bucket = rnd.next(0, 2);
            if (bucket == 0) a[i] = rnd.next(-100, -90);
            else if (bucket == 1) a[i] = rnd.next(90, 100);
            else a[i] = rnd.next(-5, 5);
        }
    } else if (mode == 3) {
        int distinct = rnd.next(1, 3);
        vector<int> pool(distinct);
        for (int i = 0; i < distinct; ++i) pool[i] = rnd.next(-100, 100);
        for (int i = 0; i < n; ++i) a[i] = rnd.any(pool);
    } else if (mode == 4) {
        for (int i = 0; i < n; ++i) a[i] = rnd.next(-100, 100);
        sort(a.begin(), a.end());
        if (rnd.next(0, 1)) reverse(a.begin(), a.end());
    } else {
        for (int i = 0; i < n; ++i) a[i] = rnd.next(-100, 100);
    }

    println(n);
    println(a);
    return 0;
}
