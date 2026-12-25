#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 1000000, "N");
    inf.readEoln();

    for (int i = 0; i < n; ++i) {
        inf.readInt(0, 100, "A_i");
        inf.readSpace();
        inf.readInt(0, 100, "B_i");
        inf.readEoln();
    }

    inf.readEof();
}
