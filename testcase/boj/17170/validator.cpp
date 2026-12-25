#include "testlib.h"
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 250000, "n");
    inf.readEoln();

    vector<int> a = inf.readInts(n, 1, n, "a");
    inf.readEoln();

    vector<char> seen(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        ensuref(!seen[a[i]], "duplicate value %d at index %d", a[i], i + 1);
        seen[a[i]] = 1;
    }

    inf.readEof();
}
