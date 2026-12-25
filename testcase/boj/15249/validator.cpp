#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(2, 100000, "n");
    inf.readEoln();
    inf.readInts(n, 0, 1000000, "h");
    inf.readEoln();
    inf.readInts(n, -1000000, 1000000, "w");
    inf.readEoln();
    inf.readEof();

    return 0;
}
