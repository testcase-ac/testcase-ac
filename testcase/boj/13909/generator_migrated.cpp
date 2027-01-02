#include "testlib.h"
using namespace std;

static const long long MAX_N = 2100000000LL;
static const long long MAX_ROOT = 45825LL; // floor(sqrt(2100000000))

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 99);
    long long n = 1;

    if (mode < 25) {
        // Perfect squares: catches strict-inequality bugs (i*i < N) and off-by-one square-root logic.
        long long maxK = (rnd.next(0, 9) < 7) ? 20LL : MAX_ROOT;
        long long k = rnd.next(1LL, maxK);
        n = k * k;
    } else if (mode < 50) {
        // Adjacent to perfect squares (k^2 - 1 and k^2 + 1): catches rounding, ceil, and boundary off-by-one errors.
        long long maxK = (rnd.next(0, 9) < 7) ? 20LL : MAX_ROOT;
        long long delta = rnd.next(0, 1) ? -1LL : 1LL;
        long long minK = (delta == -1LL) ? 2LL : 1LL;
        long long k = rnd.next(minK, maxK);
        n = k * k + delta;
    } else if (mode < 75) {
        // Small values for compact, hand-traceable counterexamples.
        n = rnd.next(1LL, 100LL);
    } else if (mode < 85) {
        // Large values near the upper bound: catches hardcoded limits and overflow near 2.1e9.
        n = rnd.next(MAX_N - 100000LL, MAX_N);
    } else {
        // Uniform full range (preserves original distribution).
        n = rnd.next(1LL, MAX_N);
    }

    println(n);
    return 0;
}
