#include "testlib.h"

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(4);
    int n = 1;
    if (mode == 0) {
        n = rnd.next(1, 20);
    } else if (mode == 1) {
        int q = rnd.next(0, 142);
        if (rnd.next(2) == 0) {
            n = (q == 0) ? 7 : 7 * q;
        } else {
            n = 7 * q + 2;
        }
    } else if (mode == 2) {
        n = rnd.next(21, 1000);
    } else {
        if (rnd.next(2) == 0) {
            n = rnd.next(1, 10);
        } else {
            n = rnd.next(990, 1000);
        }
    }

    println(n);
    return 0;
}
