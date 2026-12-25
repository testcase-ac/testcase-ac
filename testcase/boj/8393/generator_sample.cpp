#include "testlib.h"

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(4);
    int n = 1;
    if (mode == 0) {
        n = rnd.next(1, 20);
    } else if (mode == 1) {
        n = rnd.next(21, 500);
    } else if (mode == 2) {
        n = rnd.next(501, 10000);
    } else {
        if (rnd.next(2) == 0) {
            n = rnd.next(1, 5);
        } else {
            n = rnd.next(9995, 10000);
        }
    }

    println(n);
    return 0;
}
