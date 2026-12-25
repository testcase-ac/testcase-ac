#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 1000, "N");
    inf.readSpace();
    int m = inf.readInt(1, 1000, "M");
    inf.readEoln();

    for (int i = 0; i < n; ++i) {
        inf.readInts(m, -100, 100, "a_i");
        inf.readEoln();
    }

    inf.readEof();
}
