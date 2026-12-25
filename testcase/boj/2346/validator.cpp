#include "testlib.h"
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 1000, "N");
    inf.readEoln();

    vector<int> a = inf.readInts(n, -n, n, "a_i");
    inf.readEoln();

    for (int i = 0; i < n; ++i) {
        ensuref(a[i] != 0, "paper value at balloon %d must not be 0", i + 1);
    }

    inf.readEof();
}
