#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 10000000, "N");
    inf.readSpace();
    inf.readInt(1, n, "K");
    inf.readSpace();
    int l = inf.readInt(1, 1000000000, "L");
    inf.readEoln();

    int prev = -1;
    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            inf.readSpace();
        }
        int pos = inf.readInt(0, l - 1, "positions_i");
        if (i > 0) {
            ensuref(pos >= prev, "positions must be non-decreasing at index %d: %d < %d", i, pos, prev);
        }
        prev = pos;
    }
    inf.readEoln();

    inf.readEof();
}
