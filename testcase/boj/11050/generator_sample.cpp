#include "testlib.h"
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int n = rnd.next(1, 10);
    int mode = rnd.next(0, 4);
    int k;
    if (mode < 3) {
        k = rnd.next(0, n);
    } else if (mode == 3) {
        vector<int> edges = {0, 1, n - 1, n};
        k = rnd.any(edges);
    } else {
        k = rnd.next(0, 1) ? n / 2 : (n + 1) / 2;
    }

    println(n, k);
    return 0;
}
