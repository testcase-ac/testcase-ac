#include "testlib.h"

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int k;
    if (mode == 0) {
        k = rnd.next(0, 2);
    } else if (mode == 1) {
        k = rnd.next(3, 4);
    } else if (mode == 2) {
        k = rnd.next(5, 6);
    } else {
        k = rnd.next(0, 6);
    }

    int n = 3 << k;
    println(n);
    return 0;
}
