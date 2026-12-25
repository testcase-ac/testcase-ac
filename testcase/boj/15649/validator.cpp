#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 8, "N");
    inf.readSpace();
    inf.readInt(1, n, "M");
    inf.readEoln();
    inf.readEof();

    return 0;
}
