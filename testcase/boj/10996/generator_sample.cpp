#include "testlib.h"

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int n;
    if (mode == 0) {
        n = rnd.next(1, 10);
    } else if (mode == 1) {
        n = rnd.next(11, 30);
    } else if (mode == 2) {
        // Odd N
        n = 2 * rnd.next(0, 49) + 1;
    } else if (mode == 3) {
        // Even N
        n = 2 * rnd.next(1, 50);
    } else {
        n = rnd.next(1, 100);
    }

    println(n);
    return 0;
}
