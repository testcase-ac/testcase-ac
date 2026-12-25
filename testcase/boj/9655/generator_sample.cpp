#include "testlib.h"

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(4);
    int n = 1;
    if (mode == 0) {
        n = rnd.next(1, 15);
    } else if (mode == 1) {
        n = rnd.next(16, 200);
    } else if (mode == 2) {
        n = rnd.next(201, 1000);
    } else {
        if (rnd.next(2) == 0) {
            n = rnd.next(1, 6);
        } else {
            n = rnd.next(995, 1000);
        }
    }

    println(n);
    return 0;
}
