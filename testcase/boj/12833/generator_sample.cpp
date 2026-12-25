#include "testlib.h"
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int a, b, c;

    if (mode == 0) {
        a = rnd.next(1, 31);
        b = rnd.next(1, 31);
        c = rnd.next(1, 20);
    } else if (mode == 1) {
        a = rnd.next(1, 1000);
        b = rnd.next(1, 1000);
        c = rnd.next(1, 1000);
    } else if (mode == 2) {
        a = rnd.next(1, 1000000000);
        b = rnd.next(1, 1000000000);
        c = rnd.next(1, 1000000000);
    } else if (mode == 3) {
        int bits = rnd.next(1, 29);
        int lim = (1 << bits) - 1;
        int sub = rnd.next(0, 2);
        if (sub == 0) {
            a = rnd.next(1, lim);
            b = a;
        } else if (sub == 1) {
            a = 1 << rnd.next(0, 29);
            b = 1 << rnd.next(0, 29);
        } else {
            a = rnd.next(1, lim);
            b = (lim ^ a);
            if (b == 0) b = 1;
        }
        c = rnd.next(1, 1000000000);
        if (rnd.next(0, 1) == 0) {
            c = rnd.next(1, 4);
        }
    } else {
        const vector<int> edge = {
            1, 2, 3, 15, 16, 255, 256,
            (1 << 29) - 1, 1 << 29, 999999999, 1000000000
        };
        a = rnd.any(edge);
        b = rnd.any(edge);
        c = rnd.any(edge);
    }

    println(a, b, c);
    return 0;
}
