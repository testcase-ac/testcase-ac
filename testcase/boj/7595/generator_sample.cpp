#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    vector<int> sizes;

    if (mode == 0) {
        // Single triangle including boundary values
        int pick = rnd.next(0, 3);
        if (pick == 0) sizes.push_back(1);
        else if (pick == 1) sizes.push_back(100);
        else sizes.push_back(rnd.next(2, 20));
    } else if (mode == 1) {
        // Multiple small triangles with possible duplicates
        int k = rnd.next(2, 8);
        int hi = rnd.next(2, 12);
        for (int i = 0; i < k; ++i) {
            sizes.push_back(rnd.next(1, hi));
        }
    } else if (mode == 2) {
        // Monotonic (ascending or descending) sizes
        int k = rnd.next(2, 7);
        int lo = rnd.next(1, 10);
        int hi = rnd.next(lo, min(100, lo + 25));
        for (int i = 0; i < k; ++i) {
            sizes.push_back(rnd.next(lo, hi));
        }
        sort(sizes.begin(), sizes.end());
        if (rnd.next(0, 1)) {
            reverse(sizes.begin(), sizes.end());
        }
    } else {
        // Mixed small and medium/large values
        int k = rnd.next(2, 5);
        for (int i = 0; i < k; ++i) {
            if (rnd.next(0, 4) == 0) {
                sizes.push_back(rnd.next(50, 100));
            } else {
                sizes.push_back(rnd.next(1, 20));
            }
        }
    }

    for (int n : sizes) {
        println(n);
    }
    println(0);
    return 0;
}
