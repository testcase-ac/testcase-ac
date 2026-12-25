#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 1000, "N");
    inf.readEoln();

    for (int i = 1; i <= n; ++i) {
        setTestCase(i);

        int a = inf.readInt(1, 100, "a");
        inf.readSpace();
        inf.readInts(a, 1, 4, "a_shape");
        inf.readEoln();

        int b = inf.readInt(1, 100, "b");
        inf.readSpace();
        inf.readInts(b, 1, 4, "b_shape");
        inf.readEoln();
    }

    inf.readEof();
}
