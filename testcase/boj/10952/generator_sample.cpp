#include "testlib.h"

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int t = (rnd.next(0, 2) == 0) ? rnd.next(11, 25) : rnd.next(1, 10);

    for (int i = 0; i < t; ++i) {
        int a, b;
        if (mode == 0) {
            a = rnd.next(1, 9);
            b = rnd.next(1, 9);
        } else if (mode == 1) {
            // Boundary values 1 and 9
            a = (rnd.next(0, 1) == 0) ? 1 : 9;
            b = (rnd.next(0, 1) == 0) ? 1 : 9;
        } else if (mode == 2) {
            // Two-digit sums vs single-digit sums around 10
            a = rnd.next(1, 9);
            int target = rnd.next(9, 11);
            b = target - a;
            if (b < 1 || b > 9) b = rnd.next(1, 9);
        } else {
            // Equal pairs or narrow range
            int lo = rnd.next(1, 7);
            int hi = rnd.next(lo, 9);
            a = rnd.next(lo, hi);
            b = (rnd.next(0, 1) == 0) ? a : rnd.next(lo, hi);
        }
        println(a, b);
    }
    println(0, 0);

    return 0;
}
