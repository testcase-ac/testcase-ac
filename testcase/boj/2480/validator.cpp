#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    inf.readInts(3, 1, 6, "dice");
    inf.readEoln();
    inf.readEof();
    return 0;
}
