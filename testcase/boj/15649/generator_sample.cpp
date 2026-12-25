#include "testlib.h"
#include <algorithm>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 9);
    int n, m;
    if (mode < 5) {
        // Compact hand-checkable pairs
        n = rnd.next(1, 5);
        m = rnd.next(1, n);
    } else if (mode < 8) {
        // Larger N with small M to test full N bound while keeping output concise
        n = rnd.next(1, 8);
        m = rnd.next(1, min(n, 3));
    } else if (mode == 8) {
        // Full permutations (M == N)
        n = rnd.next(1, 6);
        m = n;
    } else {
        // Larger combinations up to N = 8, M = 5
        n = rnd.next(5, 8);
        m = rnd.next(1, min(n, 5));
    }

    println(n, m);
    return 0;
}
