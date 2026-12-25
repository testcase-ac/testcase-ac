#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    inf.readInt(-10000, 10000, "A");
    inf.readSpace();
    inf.readInt(-10000, 10000, "B");
    inf.readEoln();
    inf.readEof();
}
