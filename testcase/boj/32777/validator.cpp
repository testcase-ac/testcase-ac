#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int q = inf.readInt(2, 100, "Q");
    inf.readEoln();

    for (int i = 0; i < q; ++i) {
        int a = inf.readInt(201, 243, "a");
        inf.readSpace();
        int b = inf.readInt(201, 243, "b");
        inf.readEoln();
        ensuref(a != b, "a and b must differ at query %d: (%d, %d)", i + 1, a, b);
    }

    inf.readEof();
}
