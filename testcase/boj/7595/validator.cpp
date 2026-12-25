#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int count = 0;
    long long totalStars = 0;
    while (true) {
        int n = inf.readInt(0, 100, "n");
        inf.readEoln();
        if (n == 0) {
            break;
        }
        ++count;
        // CHECK: statement leaves case count unbounded; cap case count and total output size practically
        ensuref(count <= 10000, "too many test cases: %d > 10000", count);
        totalStars += 1LL * n * (n + 1) / 2;
        ensuref(totalStars <= 2000000LL,
                "total output stars too large: %lld > 2000000", totalStars);
    }
    // CHECK: require at least one positive triangle size before terminating 0
    ensuref(count >= 1, "expected at least one positive n before 0");

    inf.readEof();
}
