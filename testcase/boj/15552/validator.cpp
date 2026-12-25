#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    // CHECK: statement only gives T <= 1,000,000; reject empty T = 0
    int T = inf.readInt(1, 1000000, "T");
    inf.readEoln();
    for (int t = 1; t <= T; ++t) {
        setTestCase(t);
        inf.readInt(1, 1000, "A");
        inf.readSpace();
        inf.readInt(1, 1000, "B");
        inf.readEoln();
    }
    inf.readEof();

    return 0;
}
