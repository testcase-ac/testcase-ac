#include "testlib.h"
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(2, 100000, "n");
    inf.readSpace();
    int m = inf.readInt(1, n - 1, "m");
    inf.readSpace();
    int k = inf.readInt(1, 100000, "k");
    inf.readEoln();

    for (int i = 2; i <= n; ++i) {
        inf.readInt(1, i - 1, "p_i");
        inf.readEoln();
    }

    vector<char> hasFruit(n + 1, 0);
    for (int j = 0; j < m; ++j) {
        int v = inf.readInt(2, n, "v_j");
        inf.readSpace();
        inf.readInt(1, k, "d_j");
        inf.readSpace();
        inf.readInt(1, 1000000000, "w_j");
        inf.readEoln();

        ensuref(!hasFruit[v], "duplicate fruit at vertex %d (fruit index %d)", v, j + 1);
        hasFruit[v] = 1;
    }

    inf.readEof();
}
