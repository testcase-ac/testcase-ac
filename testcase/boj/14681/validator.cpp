#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int x = inf.readInt(-1000, 1000, "x");
    ensuref(x != 0, "x must be non-zero");
    inf.readEoln();

    int y = inf.readInt(-1000, 1000, "y");
    ensuref(y != 0, "y must be non-zero");
    inf.readEoln();

    inf.readEof();
}
