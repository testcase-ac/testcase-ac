#include "testlib.h"
#include <set>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 8, "N");
    inf.readSpace();
    inf.readInt(1, n, "M");
    inf.readEoln();

    vector<int> a = inf.readInts(n, 1, 10000, "a");
    inf.readEoln();

    set<int> seen;
    for (int i = 0; i < n; ++i) {
        ensuref(seen.insert(a[i]).second, "duplicate value a[%d] = %d", i + 1, a[i]);
    }

    inf.readEof();
    return 0;
}
