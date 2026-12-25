#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    constexpr int MAX_X = 2147483647;
    int mode = rnd.next(0, 4);
    int n = 1;
    vector<int> ops;

    if (mode == 0) {
        // Mixed push/pop with small value domain (duplicates and ties)
        n = rnd.next(2, 25);
        int maxVal = rnd.any(vector<int>{3, 10, 50, 500});
        double popProb = rnd.next(0.25, 0.65);
        ops.resize(n);
        for (int i = 0; i < n; ++i) {
            ops[i] = (rnd.next() < popProb) ? 0 : rnd.next(1, maxVal);
        }
    } else if (mode == 1) {
        // Push phase followed by draining past empty
        n = rnd.next(4, 25);
        int pushes = rnd.next(1, n - 1);
        int maxVal = rnd.next(0, 1) ? rnd.next(1, 20) : rnd.next(1, 1000);
        ops.reserve(n);
        for (int i = 0; i < pushes; ++i) {
            ops.push_back(rnd.next(1, maxVal));
        }
        for (int i = pushes; i < n; ++i) {
            ops.push_back(0);
        }
    } else if (mode == 2) {
        // Near 2^31 - 1 boundary values (catches signed comparator overflow)
        n = rnd.next(3, 18);
        double popProb = rnd.next(0.3, 0.55);
        ops.resize(n);
        for (int i = 0; i < n; ++i) {
            if (rnd.next() < popProb) {
                ops[i] = 0;
            } else {
                int kind = rnd.next(0, 3);
                if (kind == 0) {
                    ops[i] = MAX_X - rnd.next(0, 10);
                } else if (kind == 1) {
                    ops[i] = rnd.next(1, 10);
                } else if (kind == 2) {
                    ops[i] = (1 << 30) + rnd.next(-5, 5);
                } else {
                    ops[i] = rnd.next(1, MAX_X);
                }
            }
        }
    } else if (mode == 3) {
        // Monotonic (increasing or decreasing) pushes interleaved with pops
        n = rnd.next(4, 25);
        bool ascending = rnd.next(0, 1) == 1;
        int cur = ascending ? rnd.next(1, 10) : rnd.next(100, 300);
        double popProb = rnd.next(0.25, 0.5);
        ops.resize(n);
        for (int i = 0; i < n; ++i) {
            if (rnd.next() < popProb) {
                ops[i] = 0;
            } else {
                ops[i] = max(1, cur);
                int step = rnd.next(0, 5);
                cur = ascending ? (cur + step) : max(1, cur - step);
            }
        }
    } else {
        // Medium size with empty-heap pops and alternating bursts
        n = rnd.next(20, 45);
        int maxVal = rnd.next(1, 100);
        ops.resize(n);
        for (int i = 0; i < n; ++i) {
            ops[i] = (rnd.next(0, 1) == 0) ? 0 : rnd.next(1, maxVal);
        }
    }

    // Ensure at least one output-producing pop operation
    if (find(ops.begin(), ops.end(), 0) == ops.end()) {
        ops[rnd.next(0, n - 1)] = 0;
    }

    println(n);
    for (int x : ops) {
        println(x);
    }
    return 0;
}
