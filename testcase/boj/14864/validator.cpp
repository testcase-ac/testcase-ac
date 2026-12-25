#include "testlib.h"
#include <algorithm>
#include <utility>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 100000, "N");
    inf.readSpace();
    int m = inf.readInt(0, 1000000, "M");
    inf.readEoln();

    ensuref(static_cast<long long>(m) <= 1LL * n * (n - 1) / 2,
            "M=%d exceeds maximum possible pairs for N=%d", m, n);

    vector<pair<int, int>> pairs;
    pairs.reserve(m);
    for (int i = 1; i <= m; ++i) {
        int x = inf.readInt(1, n, "X");
        inf.readSpace();
        int y = inf.readInt(1, n, "Y");
        inf.readEoln();
        ensuref(x < y, "expected X < Y at pair %d, got (%d, %d)", i, x, y);
        pairs.emplace_back(x, y);
    }

    sort(pairs.begin(), pairs.end());
    for (int i = 1; i < m; ++i) {
        ensuref(pairs[i] != pairs[i - 1],
                "duplicate pair (%d, %d)", pairs[i].first, pairs[i].second);
    }

    inf.readEof();
}
