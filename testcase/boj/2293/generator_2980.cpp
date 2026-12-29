#include "testlib.h"
#include <vector>
#include <set>
#include <algorithm>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    // Sum to make
    int k = rnd.next(1, 20);
    // Number of coin types
    int maxN = min(8, k);
    int n = rnd.next(1, maxN);

    // Hyper-parameter: sometimes force a coin of value 1
    bool includeOne = rnd.next(0, 1);

    // Bug class: solutions that index dp[c] without checking c <= k (or size dp to k/10000)
    // and solutions that mishandle cases where all coins exceed k (answer 0).
    bool includeOverK = rnd.next(0, 99) < 35;
    int overCount = includeOverK ? rnd.next(1, n) : 0;
    int smallCount = n - overCount;

    vector<int> coins;
    coins.reserve(n);

    if (smallCount > 0) {
        // Build a pool of possible coin values from 1..k
        vector<int> pool;
        for (int i = 1; i <= k; ++i) pool.push_back(i);
        shuffle(pool.begin(), pool.end());

        // Pick first smallCount distinct values
        coins.assign(pool.begin(), pool.begin() + smallCount);

        // Ensure coin "1" is included if requested
        if (includeOne) {
            bool has1 = false;
            for (int v : coins) if (v == 1) { has1 = true; break; }
            if (!has1) {
                int idx = rnd.next(0, smallCount - 1);
                coins[idx] = 1;
            }
        }
    }

    if (overCount > 0) {
        // Keep values compact half the time; use the full statement upper bound
        // half the time to also catch fixed-size arrays up to 10000.
        int hi = rnd.next(0, 1) ? min(100000, k + 20) : 100000;
        set<int> used;
        while ((int)used.size() < overCount) {
            used.insert(rnd.next(k + 1, hi));
        }
        for (int v : used) coins.push_back(v);
    }

    // Randomize order of coin types
    shuffle(coins.begin(), coins.end());

    // Output in required format
    println(n, k);
    for (int v : coins) println(v);

    return 0;
}
