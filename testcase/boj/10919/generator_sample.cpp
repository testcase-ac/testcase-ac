#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int n = (rnd.next(0, 2) == 0) ? rnd.next(13, 25) : rnd.next(1, 12);

    int kMode = rnd.next(0, 3);
    int k;
    if (kMode == 0) k = 1;
    else if (kMode == 1) k = n;
    else if (kMode == 2) k = rnd.next(1, max(1, n / 2));
    else k = rnd.next(1, n);

    int lMode = rnd.next(0, 3);
    int l;
    if (lMode == 0) l = rnd.next(1, 20);
    else if (lMode == 1) l = rnd.next(21, 200);
    else if (lMode == 2) l = rnd.next(201, 10000);
    else l = rnd.next(100000, 1000000000);

    int posMode = rnd.next(0, 4);
    vector<int> pos(n);

    if (posMode == 0) {
        // Uniform across [0, L-1]
        for (int i = 0; i < n; ++i) {
            pos[i] = rnd.next(0, l - 1);
        }
    } else if (posMode == 1) {
        // Clustered around L/2 to trigger full-circle wrap-around decisions
        int mid = l / 2;
        int rad = max(1, min(mid, rnd.next(1, max(1, l / 4))));
        int lo = max(0, mid - rad);
        int hi = min(l - 1, mid + rad);
        for (int i = 0; i < n; ++i) {
            pos[i] = rnd.next(lo, hi);
        }
    } else if (posMode == 2) {
        // Heavy duplicates including possible 0s and L-1
        int distinct = rnd.next(1, min(n, 4));
        vector<int> pool;
        pool.reserve(distinct);
        if (rnd.next(0, 1) == 0) pool.push_back(0);
        if ((int)pool.size() < distinct && rnd.next(0, 1) == 0) pool.push_back(l - 1);
        while ((int)pool.size() < distinct) {
            pool.push_back(rnd.next(0, l - 1));
        }
        for (int i = 0; i < n; ++i) {
            pos[i] = rnd.any(pool);
        }
    } else if (posMode == 3) {
        // One-sided (all <= L/2 or all >= L/2)
        int mid = l / 2;
        if (rnd.next(0, 1) == 0) {
            for (int i = 0; i < n; ++i) pos[i] = rnd.next(0, min(l - 1, mid));
        } else {
            for (int i = 0; i < n; ++i) pos[i] = rnd.next(min(l - 1, mid), l - 1);
        }
    } else {
        // Split near 0 and L-1
        int span = max(1, min(l / 4, 20));
        for (int i = 0; i < n; ++i) {
            if (rnd.next(0, 1) == 0) {
                pos[i] = rnd.next(0, min(l - 1, span));
            } else {
                pos[i] = rnd.next(max(0, l - 1 - span), l - 1);
            }
        }
    }

    sort(pos.begin(), pos.end());

    println(n, k, l);
    println(pos);

    return 0;
}
