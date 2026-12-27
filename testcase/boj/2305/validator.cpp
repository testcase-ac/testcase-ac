#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(3, 40, "N");
    inf.readEoln();

    int k = inf.readInt(1, n, "K");
    inf.readEoln();

    ensuref(n <= 37 || (n == 38 && 2 <= k && k <= 37),
            "answer for N=%d, K=%d exceeds 2^31 - 1", n, k);

    inf.readEof();
}
