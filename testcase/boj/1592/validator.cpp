#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(3, 50, "N");
    inf.readSpace();
    inf.readInt(1, 50, "M");
    inf.readSpace();
    inf.readInt(1, n - 1, "L");
    inf.readEoln();
    inf.readEof();
}
