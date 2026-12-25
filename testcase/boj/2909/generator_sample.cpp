#include "testlib.h"
#include <algorithm>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    constexpr long long MAX_C = 1000000000LL;
    long long pow10[10];
    pow10[0] = 1;
    for (int i = 1; i <= 9; ++i) pow10[i] = pow10[i - 1] * 10;

    int mode = rnd.next(0, 4);
    long long c = 0;
    int k = 0;

    if (mode == 0) {
        // Compact small values
        k = rnd.next(0, 4);
        c = rnd.next(0LL, 10000LL);
    } else if (mode == 1) {
        // Midpoint rounding boundary: q * 10^k + 5 * 10^(k-1) + {-1, 0, 1}
        k = rnd.next(1, 9);
        long long p = pow10[k];
        long long maxQ = MAX_C / p - 1;
        long long q = (maxQ > 0) ? rnd.next(0LL, maxQ) : 0LL;
        int delta = rnd.next(-1, 1);
        c = clamp(q * p + p / 2 + delta, 0LL, MAX_C);
    } else if (mode == 2) {
        // Carry-chain cases (e.g., ...9950)
        k = rnd.next(1, 8);
        int carryLen = rnd.next(1, 9 - k);
        long long block = pow10[k + carryLen];
        long long mult = rnd.next(1LL, MAX_C / block);
        long long p = pow10[k];
        long long tail = rnd.next(0LL, p / 2);
        c = clamp(mult * block - p / 2 + tail - 1, 0LL, MAX_C);
    } else if (mode == 3) {
        // Edge cases: K=0, C=0, C=10^9, or C < 10^K
        int sub = rnd.next(0, 3);
        if (sub == 0) {
            k = 0;
            c = rnd.next(0, 1) ? rnd.next(0LL, 1000LL) : rnd.next(0LL, MAX_C);
        } else if (sub == 1) {
            k = rnd.next(0, 9);
            c = rnd.next(0, 1) ? 0LL : MAX_C;
        } else if (sub == 2) {
            k = rnd.next(1, 9);
            c = rnd.next(0LL, pow10[k] - 1);
        } else {
            k = rnd.next(1, 9);
            long long p = pow10[k];
            c = clamp(rnd.next(0LL, MAX_C / p) * p, 0LL, MAX_C);
        }
    } else {
        // Full range random
        k = rnd.next(0, 9);
        c = rnd.next(0LL, MAX_C);
    }

    println(c, k);
    return 0;
}
