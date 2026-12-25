#include "testlib.h"
#include <algorithm>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int a = 0, b = 0;

    if (mode == 0) {
        a = rnd.next(-20, 20);
        b = rnd.next(-20, 20);
    } else if (mode == 1) {
        int sub = rnd.next(0, 2);
        if (sub == 0) {
            a = b = rnd.next(-20, 20);
        } else if (sub == 1) {
            a = b = rnd.next(-10000, 10000);
        } else {
            int edges[] = {-10000, -1, 0, 1, 10000};
            a = b = edges[rnd.next(0, 4)];
        }
    } else if (mode == 2) {
        a = rnd.next(-10000, 10000);
        b = std::clamp(a + rnd.next(-2, 2), -10000, 10000);
    } else {
        if (rnd.next(0, 1) == 0) {
            a = rnd.next(-10000, 10000);
            b = rnd.next(-10000, 10000);
        } else {
            int edges[] = {-10000, -9999, -1, 0, 1, 9999, 10000};
            a = edges[rnd.next(0, 6)];
            b = edges[rnd.next(0, 6)];
        }
    }

    println(a, b);
    return 0;
}
