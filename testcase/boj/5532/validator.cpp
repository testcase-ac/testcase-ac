#include "testlib.h"
#include <algorithm>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int l = inf.readInt(2, 40, "L");
    inf.readEoln();
    int a = inf.readInt(1, 1000, "A");
    inf.readEoln();
    int b = inf.readInt(1, 1000, "B");
    inf.readEoln();
    int c = inf.readInt(1, 100, "C");
    inf.readEoln();
    int d = inf.readInt(1, 100, "D");
    inf.readEoln();
    inf.readEof();

    int daysA = (a + c - 1) / c;
    int daysB = (b + d - 1) / d;
    int needed = max(daysA, daysB);
    ensuref(needed <= l,
            "homework requires %d days (A:%d, B:%d), exceeding L=%d",
            needed, daysA, daysB, l);
}
