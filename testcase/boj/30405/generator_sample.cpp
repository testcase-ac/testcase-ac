#include "testlib.h"
#include <cstdio>
#include <vector>

using namespace std;

int chooseRange(int smallLo, int smallHi, int medHi, int largeHi, int maxVal) {
    int bucket = rnd.next(0, 99);
    if (bucket < 55) return rnd.next(smallLo, smallHi);
    if (bucket < 80) return rnd.next(smallHi + 1, medHi);
    if (bucket < 92) return rnd.next(medHi + 1, largeHi);
    return maxVal;
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    // 0: uniform random K in [2, 10]
    // 1: fixed K = 10
    // 2: endpoints skewed toward 1 (50% = 1)
    // 3: endpoints skewed toward M (40% = M)
    // 4: clustered / narrow-interval endpoints for tie-breaking
    int mode = rnd.next(0, 4);

    int N = chooseRange(2, 30, 3000, 30000, 200000);
    int M = chooseRange(2, 30, 3000, 200000, 200000);

    // Keep max-size cases compact enough across 100 seeds while still exercising N = M = 200000
    // across uniform, K = 10, and both skewed modes.
    if (N == 200000 && mode <= 3) {
        M = 200000;
    }

    int lo = 1, hi = M;
    if (mode == 4) {
        lo = rnd.next(1, M);
        hi = rnd.next(lo, M);
    }

    vector<int> endpoints;
    if (mode == 2 || mode == 3) {
        endpoints.resize(2 * N);
        int skewedCount = (mode == 2) ? N : (4 * N / 5);
        for (int i = 0; i < skewedCount; ++i) {
            endpoints[i] = (mode == 2) ? 1 : M;
        }
        for (int i = skewedCount; i < 2 * N; ++i) {
            endpoints[i] = (mode == 2) ? rnd.next(2, M) : rnd.next(1, M - 1);
        }
        shuffle(endpoints.begin(), endpoints.end());
    }

    printf("%d %d\n", N, M);
    for (int i = 0; i < N; ++i) {
        int K = (mode == 1 || mode == 2 || mode == 3) ? 10 : rnd.next(2, 10);
        printf("%d ", K);

        int firstVal, lastVal;
        if (mode == 2 || mode == 3) {
            firstVal = endpoints[2 * i];
            lastVal = endpoints[2 * i + 1];
        } else {
            firstVal = rnd.next(lo, hi);
            lastVal = rnd.next(lo, hi);
        }

        printf("%d ", firstVal);
        for (int j = 1; j < K - 1; ++j) {
            printf("%d ", rnd.next(1, M));
        }
        printf("%d\n", lastVal);
    }
    return 0;
}
