#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    inf.readInt(1, 9, "A");
    inf.readEoln();
    inf.readInt(1, 9, "B");
    inf.readEoln();
    inf.readEof();
    return 0;
}
