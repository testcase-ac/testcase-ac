#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 250000, "N");
    inf.readEoln();
    for (int i = 1; i <= n; ++i) {
        inf.readLong(0LL, 1000000000000000LL, "L_i");
        inf.readSpace();
        inf.readLong(1LL, 1000000000LL, "D_i");
        inf.readEoln();
    }
    inf.readEof();

    return 0;
}
