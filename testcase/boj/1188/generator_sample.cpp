#include "testlib.h"
#include <numeric>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int n = 1, m = 1;

    if (mode == 0) {
        n = rnd.next(1, 20);
        m = rnd.next(1, 20);
    } else if (mode == 1) {
        n = rnd.next(1, 100);
        m = rnd.next(1, 100);
    } else if (mode == 2) {
        int g = rnd.next(2, 25);
        int lim = 100 / g;
        n = rnd.next(1, lim) * g;
        m = rnd.next(1, lim) * g;
    } else if (mode == 3) {
        int base = rnd.next(1, 50);
        int mult = rnd.next(1, 100 / base);
        if (rnd.next(0, 1) == 0) {
            n = base * mult;
            m = base;
        } else {
            n = base;
            m = base * mult;
        }
    } else {
        int sub = rnd.next(0, 2);
        if (sub == 0) {
            n = m = rnd.next(1, 100);
        } else if (sub == 1) {
            n = rnd.next(1, 100);
            m = rnd.next(1, 100);
            while (std::gcd(n, m) != 1) {
                n = rnd.next(1, 100);
                m = rnd.next(1, 100);
            }
        } else {
            int edges[] = {1, 2, 99, 100};
            n = edges[rnd.next(0, 3)];
            m = rnd.next(1, 100);
            if (rnd.next(0, 1) == 1) std::swap(n, m);
        }
    }

    println(n, m);
    return 0;
}
