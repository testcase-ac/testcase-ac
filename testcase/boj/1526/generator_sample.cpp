#include "testlib.h"
#include <algorithm>

int genLucky(int digits) {
    int val = 0;
    for (int i = 0; i < digits; ++i) {
        val = val * 10 + (rnd.next(0, 1) == 0 ? 4 : 7);
    }
    return val;
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int n = 4;

    if (mode == 0) {
        n = rnd.next(4, 100);
    } else if (mode == 1) {
        int lo[] = {4, 100, 1000, 10000, 100000};
        int hi[] = {100, 1000, 10000, 100000, 1000000};
        int band = rnd.next(0, 4);
        n = rnd.next(lo[band], hi[band]);
    } else if (mode == 2) {
        int d = rnd.next(1, 6);
        int g = genLucky(d);
        int delta = rnd.next(-2, 2);
        n = std::clamp(g + delta, 4, 1000000);
    } else {
        int d = rnd.next(1, 6);
        int all4 = 0, all7 = 0, pow10 = 1;
        for (int i = 0; i < d; ++i) {
            all4 = all4 * 10 + 4;
            all7 = all7 * 10 + 7;
            pow10 *= 10;
        }
        int sub = rnd.next(0, 2);
        if (sub == 0) {
            n = std::clamp(all4 + rnd.next(-1, 1), 4, 1000000);
        } else if (sub == 1) {
            n = std::clamp(all7 + rnd.next(-1, 1), 4, 1000000);
        } else {
            n = std::clamp(pow10 + rnd.next(-1, 1), 4, 1000000);
        }
    }

    println(n);
    return 0;
}
