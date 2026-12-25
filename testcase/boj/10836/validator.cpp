#include "testlib.h"
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int m = inf.readInt(2, 700, "M");
    inf.readSpace();
    int n = inf.readInt(1, 1000000, "N");
    inf.readEoln();

    int len = 2 * m - 1;
    for (int day = 1; day <= n; ++day) {
        int c0 = inf.readInt(0, len, "c0");
        inf.readSpace();
        int c1 = inf.readInt(0, len, "c1");
        inf.readSpace();
        int c2 = inf.readInt(0, len, "c2");
        inf.readEoln();

        ensuref(c0 + c1 + c2 == len,
                "day %d: c0 + c1 + c2 = %d != 2*M - 1 (%d)",
                day, c0 + c1 + c2, len);
    }

    inf.readEof();
}
