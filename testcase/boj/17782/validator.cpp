#include "testlib.h"
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(3, 100000, "n");
    inf.readSpace();
    int k = inf.readInt(1, n - 1, "k");
    inf.readEoln();

    inf.readInts(k, 0, 1000000000, "a");
    inf.readEoln();

    vector<int> childCount(n, 0);
    for (int i = 1; i < n; ++i) {
        int p = inf.readInt(0, i - 1, "p_i");
        inf.readEoln();
        childCount[p]++;
    }

    int leaves = 0;
    for (int u = 0; u < n; ++u) {
        ensuref(childCount[u] != 1, "node %d has exactly one child", u);
        if (childCount[u] == 0) {
            leaves++;
        }
    }
    ensuref(leaves == k, "expected %d leaves, got %d", k, leaves);

    inf.readEof();
}
