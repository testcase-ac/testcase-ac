#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    constexpr int MAX_N = 1000000000;
    int mode = rnd.next(0, 4);
    int n = 1;
    int b = rnd.next(2, 36);

    if (mode == 0) {
        // Small hand-checkable values
        n = rnd.next(1, 1000);
    } else if (mode == 1) {
        // Medium values
        n = rnd.next(1, 1000000);
    } else if (mode == 2) {
        // Full-range values
        n = rnd.next(1, MAX_N);
    } else if (mode == 3) {
        // Near exact powers of B (all-zero suffix or all-max digits)
        vector<long long> powers = {1};
        while (powers.back() <= MAX_N / b) {
            powers.push_back(powers.back() * b);
        }
        long long p = rnd.any(powers);
        int delta = rnd.next(-1, 1);
        long long val = max(1LL, min<long long>(MAX_N, p + delta));
        n = static_cast<int>(val);
    } else {
        // Digit-boundary stress (0, 9, 10='A', B-1)
        b = rnd.next(11, 36);
        vector<int> special = {0, 9, 10, b - 1};
        long long val = rnd.any(vector<int>{1, 9, 10, b - 1});
        int extraDigits = rnd.next(0, 6);
        for (int i = 0; i < extraDigits; ++i) {
            int d = rnd.any(special);
            if (val > (MAX_N - d) / b) break;
            val = val * b + d;
        }
        n = static_cast<int>(val);
    }

    println(n, b);
    return 0;
}
