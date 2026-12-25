#include "testlib.h"

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int quad = rnd.next(1, 4);
    int mode = rnd.next(0, 4);

    int ax, ay;
    if (mode == 0) {
        ax = rnd.next(1, 20);
        ay = rnd.next(1, 20);
    } else if (mode == 1) {
        ax = rnd.next(1, 200);
        ay = rnd.next(1, 200);
    } else if (mode == 2) {
        ax = rnd.next(1, 1000);
        ay = rnd.next(1, 1000);
    } else if (mode == 3) {
        ax = rnd.next(0, 1) ? 1 : 1000;
        ay = rnd.next(0, 1) ? 1 : 1000;
        if (rnd.next(0, 1)) ax = rnd.next(990, 1000);
        if (rnd.next(0, 1)) ay = rnd.next(990, 1000);
    } else {
        ax = rnd.next(1, 1000);
        ay = ax;
    }

    int x = (quad == 1 || quad == 4) ? ax : -ax;
    int y = (quad == 1 || quad == 2) ? ay : -ay;

    println(x);
    println(y);
    return 0;
}
