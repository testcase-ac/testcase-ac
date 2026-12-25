#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    // CHECK: The statement does not specify an upper bound on the number of EOF-terminated test cases;
    // require at least 1 and cap at 100000 per local defaults.
    const int MAX_CASES = 100000;
    int cases = 0;

    while (!inf.eof()) {
        ++cases;
        ensuref(cases <= MAX_CASES, "too many test cases: exceeds %d", MAX_CASES);
        setTestCase(cases);
        inf.readInt(0, 250, "n");
        inf.readEoln();
    }

    ensuref(cases >= 1, "input must contain at least one test case");
    inf.readEof();
}
