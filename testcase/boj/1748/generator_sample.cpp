#include "testlib.h"

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int n = 1;

    if (mode == 0) {
        // Small values for manual verification
        n = rnd.next(1, 120);
    } else if (mode == 1) {
        // Power-of-10 boundary neighborhoods
        int exp = rnd.next(1, 8);
        int p = 1;
        for (int i = 0; i < exp; ++i) p *= 10;
        int delta = rnd.next(-2, 2);
        n = p + delta;
        if (n < 1) n = 1;
        if (n > 100000000) n = 100000000;
    } else if (mode == 2) {
        // Uniform by digit length (1..8 digits)
        int d = rnd.next(1, 8);
        int lo = 1;
        for (int i = 1; i < d; ++i) lo *= 10;
        int hi = lo * 10 - 1;
        n = rnd.next(lo, hi);
    } else {
        // Uniform across full range
        n = rnd.next(1, 100000000);
    }

    println(n);
    return 0;
}
