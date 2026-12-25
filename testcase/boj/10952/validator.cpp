#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    // CHECK: statement gives no upper bound on testcase count; capped at repo default 100000
    const int MAX_CASES = 100000;
    int cases = 0;

    while (true) {
        int a = inf.readInt(0, 9, "A");
        inf.readSpace();
        int b = inf.readInt(0, 9, "B");
        inf.readEoln();

        if (a == 0 && b == 0) {
            break;
        }
        ensuref(a >= 1 && b >= 1,
                "case %d has zero operand without 0 0 terminator: (%d, %d)",
                cases + 1, a, b);
        ++cases;
        ensuref(cases <= MAX_CASES, "too many test cases: exceeds %d", MAX_CASES);
    }

    // CHECK: require at least one test case before the 0 0 terminator so input is non-vacuous
    ensuref(cases >= 1, "at least one test case is required before 0 0");

    inf.readEof();
}
