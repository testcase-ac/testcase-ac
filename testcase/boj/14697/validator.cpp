#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int a = inf.readInt(1, 50, "A");
    inf.readSpace();
    int b = inf.readInt(1, 50, "B");
    inf.readSpace();
    int c = inf.readInt(1, 50, "C");
    ensuref(a < b && b < c, "expected A < B < C, got (%d, %d, %d)", a, b, c);
    inf.readSpace();
    inf.readInt(1, 300, "N");
    inf.readEoln();

    inf.readEof();
}
