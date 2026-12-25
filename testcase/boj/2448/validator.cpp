#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(3, 3072, "N");
    inf.readEoln();

    ensuref(n % 3 == 0, "N must be divisible by 3, got %d", n);
    int q = n / 3;
    ensuref((q & (q - 1)) == 0, "N must be 3 * 2^k (0 <= k <= 10), got %d", n);

    inf.readEof();
    return 0;
}
