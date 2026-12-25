#include "testlib.h"
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int a = 0, b = 0;

    if (mode == 0) {
        // Uniform random 3-digit numbers
        a = rnd.next(100, 999);
        b = rnd.next(100, 999);
    } else if (mode == 1) {
        // Zero digits in b (and sometimes a)
        auto makeWithZero = [&]() {
            int h = rnd.next(1, 9);
            int t = rnd.next(0, 9);
            int u = rnd.next(0, 9);
            int pat = rnd.next(0, 2);
            if (pat == 0) t = 0;
            else if (pat == 1) u = 0;
            else { t = 0; u = 0; }
            return h * 100 + t * 10 + u;
        };
        a = rnd.next(0, 1) ? rnd.next(100, 999) : makeWithZero();
        b = makeWithZero();
    } else if (mode == 2) {
        // Boundary and extreme digits (100s, 999s, {0,1,9} digits)
        auto makeExtreme = [&]() {
            int sub = rnd.next(0, 2);
            if (sub == 0) return rnd.next(100, 109);
            if (sub == 1) return rnd.next(990, 999);
            int h = rnd.next(0, 1) ? 1 : 9;
            int ds[3] = {0, 1, 9};
            int t = ds[rnd.next(0, 2)];
            int u = ds[rnd.next(0, 2)];
            return h * 100 + t * 10 + u;
        };
        a = makeExtreme();
        b = makeExtreme();
    } else {
        // Equal or repeated-digit numbers
        if (rnd.next(0, 1)) {
            a = rnd.next(100, 999);
            b = a;
        } else {
            int da = rnd.next(1, 9);
            int db = rnd.next(1, 9);
            a = da * 111;
            b = db * 111;
        }
    }

    println(a);
    println(b);
    return 0;
}
