#include "testlib.h"
#include <algorithm>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int s1 = 2, s2 = 2, s3 = 2;

    if (mode == 0) {
        s1 = rnd.next(2, 8);
        s2 = rnd.next(2, 8);
        s3 = rnd.next(2, 12);
    } else if (mode == 1) {
        s1 = rnd.next(2, 20);
        s2 = rnd.next(2, 20);
        s3 = rnd.next(2, 40);
    } else if (mode == 2) {
        int base = rnd.next(2, 20);
        s1 = std::clamp(base + rnd.next(-2, 2), 2, 20);
        s2 = std::clamp(base + rnd.next(-2, 2), 2, 20);
        s3 = std::clamp(base + rnd.next(-2, 2), 2, 40);
    } else {
        int sub = rnd.next(0, 2);
        if (sub == 0) {
            s1 = rnd.next(2, 5);
            s2 = rnd.next(2, 5);
            s3 = rnd.next(15, 40);
        } else if (sub == 1) {
            s1 = rnd.next(15, 20);
            s2 = rnd.next(2, 5);
            s3 = rnd.next(2, 5);
            if (rnd.next(0, 1) == 1) std::swap(s1, s2);
        } else {
            s1 = rnd.next(15, 20);
            s2 = rnd.next(15, 20);
            s3 = rnd.next(2, 10);
        }
    }

    println(s1, s2, s3);
    return 0;
}
