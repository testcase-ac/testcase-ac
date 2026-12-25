#include "testlib.h"
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 1000, "n");
    inf.readSpace();
    int m = inf.readInt(1, 1000, "m");
    inf.readSpace();
    int h = inf.readInt(1, 1000, "h");
    inf.readEoln();

    for (int i = 0; i <= n; ++i) {
        inf.readInts(m, -1, h - 1, "hor");
        inf.readEoln();
    }

    for (int i = 0; i < n; ++i) {
        inf.readInts(m + 1, -1, h - 1, "ver");
        inf.readEoln();
    }

    inf.readEof();
}
