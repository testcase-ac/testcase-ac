#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(2, 1000, "N");
    inf.readEoln();
    inf.readInts(n, 0, 1000, "score");
    inf.readEoln();
    inf.readEof();

    return 0;
}
