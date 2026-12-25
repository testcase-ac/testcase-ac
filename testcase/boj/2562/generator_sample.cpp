#include "testlib.h"
#include <algorithm>
#include <numeric>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    vector<int> vals;

    if (mode == 0) {
        // Uniform random 9 distinct integers in [1, 99]
        vector<int> pool(99);
        iota(pool.begin(), pool.end(), 1);
        shuffle(pool.begin(), pool.end());
        vals.assign(pool.begin(), pool.begin() + 9);
    } else if (mode == 1) {
        // Narrow value window
        int span = rnd.next(9, 25);
        int lo = rnd.next(1, 100 - span);
        vector<int> pool(span);
        iota(pool.begin(), pool.end(), lo);
        shuffle(pool.begin(), pool.end());
        vals.assign(pool.begin(), pool.begin() + 9);
    } else if (mode == 2) {
        // Maximum placed at first or last position
        vector<int> pool(99);
        iota(pool.begin(), pool.end(), 1);
        shuffle(pool.begin(), pool.end());
        vals.assign(pool.begin(), pool.begin() + 9);
        auto it = max_element(vals.begin(), vals.end());
        int target = rnd.next(0, 1) ? 0 : 8;
        swap(*it, vals[target]);
    } else if (mode == 3) {
        // Strictly ascending or descending
        vector<int> pool(99);
        iota(pool.begin(), pool.end(), 1);
        shuffle(pool.begin(), pool.end());
        vals.assign(pool.begin(), pool.begin() + 9);
        sort(vals.begin(), vals.end());
        if (rnd.next(0, 1)) reverse(vals.begin(), vals.end());
    } else {
        // Boundary-inclusive distinct values (1 and/or 99)
        vector<int> pool;
        for (int x = 2; x <= 98; ++x) pool.push_back(x);
        shuffle(pool.begin(), pool.end());
        int mask = rnd.next(1, 3);
        if (mask & 1) vals.push_back(1);
        if (mask & 2) vals.push_back(99);
        for (int i = 0; (int)vals.size() < 9; ++i) vals.push_back(pool[i]);
        shuffle(vals.begin(), vals.end());
    }

    for (int x : vals) println(x);
    return 0;
}
