#include "testlib.h"

#include <algorithm>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 5);
    int n;
    int k;

    if (mode == 0) {
        n = rnd.next(3, 8);
        k = rnd.next(1, n);
    } else if (mode == 1) {
        n = rnd.next(3, 37);
        k = rnd.next(0, 1) == 0 ? 1 : n;
    } else if (mode == 2) {
        n = rnd.next(3, 38);
        int mid = (n + 1) / 2;
        int radius = rnd.next(0, 2);
        k = rnd.next(std::max(1, mid - radius), std::min(n, mid + radius));
    } else if (mode == 3) {
        n = rnd.next(30, 38);
        k = n == 38 ? rnd.next(2, 37) : rnd.next(1, n);
    } else if (mode == 4) {
        if (rnd.next(0, 1) == 0) {
            n = 37;
            k = rnd.next(1, n);
        } else {
            n = 38;
            k = rnd.next(2, 37);
        }
    } else {
        n = rnd.next(3, 38);
        int offset = rnd.next(0, std::min(4, n - 1));
        k = rnd.next(0, 1) == 0 ? 1 + offset : n - offset;
        if (n == 38) {
            k = std::max(2, std::min(37, k));
        }
    }

    println(n);
    println(k);

    return 0;
}
