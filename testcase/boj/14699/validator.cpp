#include "testlib.h"
#include <set>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(2, 5000, "N");
    inf.readSpace();
    int m = inf.readInt(1, 100000, "M");
    inf.readEoln();

    vector<int> h = inf.readInts(n, 1, 1000000, "h");
    inf.readEoln();

    set<int> seenHeights;
    for (int i = 0; i < n; ++i) {
        ensuref(seenHeights.insert(h[i]).second,
                "duplicate height %d at shelter %d", h[i], i + 1);
    }

    for (int i = 1; i <= m; ++i) {
        int u = inf.readInt(1, n, "u");
        inf.readSpace();
        int v = inf.readInt(1, n, "v");
        inf.readEoln();
        ensuref(u != v, "self-loop at road %d: (%d, %d)", i, u, v);
    }

    inf.readEof();
}
