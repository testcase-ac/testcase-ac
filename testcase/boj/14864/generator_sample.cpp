#include "testlib.h"
#include <algorithm>
#include <set>
#include <utility>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int n = (mode == 4) ? rnd.next(1, 4) : rnd.next(2, 11);

    vector<pair<int, int>> pairs;

    if (mode == 0 || mode == 1 || mode == 2) {
        // Start from a permutation of 1..N
        vector<int> p(n);
        for (int i = 0; i < n; ++i) p[i] = i + 1;
        if (mode == 0 || mode == 2) {
            shuffle(p.begin(), p.end());
        } else {
            // Structured permutations: identity, reversed, or few swaps
            int sub = rnd.next(0, 3);
            if (sub == 0) {
                // identity -> M = 0
            } else if (sub == 1) {
                reverse(p.begin(), p.end());
            } else if (sub == 2) {
                int swaps = rnd.next(1, n);
                for (int i = 0; i < swaps; ++i) {
                    int idx = rnd.next(0, n - 2);
                    swap(p[idx], p[idx + 1]);
                }
            } else {
                int cut = rnd.next(1, n - 1);
                rotate(p.begin(), p.begin() + cut, p.end());
            }
        }

        set<pair<int, int>> inv;
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (p[i] > p[j]) inv.emplace(i + 1, j + 1);
            }
        }

        if (mode == 2 && n >= 3) {
            // Perturb 1..3 pairs to create near-valid impossible instances
            int ops = rnd.next(1, 3);
            for (int op = 0; op < ops; ++op) {
                int x = rnd.next(1, n - 1);
                int y = rnd.next(x + 1, n);
                pair<int, int> pr(x, y);
                if (inv.count(pr)) {
                    inv.erase(pr);
                } else {
                    inv.insert(pr);
                }
            }
        }

        pairs.assign(inv.begin(), inv.end());
    } else {
        // Pure random subset of pairs (x < y) with sampled density
        vector<pair<int, int>> all;
        for (int i = 1; i <= n; ++i) {
            for (int j = i + 1; j <= n; ++j) {
                all.emplace_back(i, j);
            }
        }
        double density = rnd.next(0.0, 1.0);
        for (auto& e : all) {
            if (rnd.next() < density) pairs.push_back(e);
        }
    }

    int order = rnd.next(0, 2);
    if (order == 0) {
        sort(pairs.begin(), pairs.end());
    } else {
        shuffle(pairs.begin(), pairs.end());
    }

    println(n, static_cast<int>(pairs.size()));
    for (auto& e : pairs) {
        println(e.first, e.second);
    }
    return 0;
}
