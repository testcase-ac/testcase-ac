#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 100, "N");
    inf.readEoln();

    for (int i = 0; i < n; ++i) {
        inf.readInt(100, 1000, "A_i");
        inf.readSpace();
        inf.readInt(100, 1000, "B_i");
        inf.readSpace();
        inf.readInt(1, 100, "X_i");
        inf.readEoln();
    }

    inf.readEof();
}
