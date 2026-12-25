#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int a = inf.readInt(1, 99999, "a");
    inf.readSpace();
    int b = inf.readInt(1, 100000, "b");
    ensuref(a < b, "expected a < b, got a=%d, b=%d", a, b);
    inf.readSpace();
    inf.readInt(0, a, "c");
    inf.readSpace();
    inf.readInt(0, b, "d");
    inf.readEoln();

    inf.readEof();
}
