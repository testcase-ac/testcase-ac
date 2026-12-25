#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int t = inf.readInt(1, 100, "T");
    inf.readEoln();

    for (int i = 1; i <= t; ++i) {
        setTestCase(i);
        inf.readLong(-2147483648LL, 2147483647LL, "A");
        inf.readSpace();
        inf.readLong(-2147483648LL, 2147483647LL, "B");
        inf.readEoln();
    }

    inf.readEof();
}
