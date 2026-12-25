#include "testlib.h"
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 10000, "N");
    inf.readSpace();
    int x = inf.readInt(1, 10000, "X");
    inf.readEoln();

    vector<int> a = inf.readInts(n, 1, 10000, "A_i");
    inf.readEoln();

    bool hasSmaller = false;
    for (int v : a) {
        if (v < x) {
            hasSmaller = true;
            break;
        }
    }
    ensuref(hasSmaller, "sequence A must contain at least one element strictly less than X (%d)", x);

    inf.readEof();
}
