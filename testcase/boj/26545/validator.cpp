#include "testlib.h"
#include <climits>

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    // CHECK: The statement does not specify bounds on n; require a non-empty list
    // with a practical cap of 100000.
    int n = inf.readInt(1, 100000, "n");
    inf.readEoln();

    for (int i = 0; i < n; ++i) {
        // CHECK: The statement does not specify value bounds for each integer;
        // enforce standard 32-bit signed integer range.
        inf.readInt(INT_MIN, INT_MAX, "x_i");
        inf.readEoln();
    }

    inf.readEof();
}
