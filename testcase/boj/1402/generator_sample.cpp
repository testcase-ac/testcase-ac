#include "testlib.h"

long long genVal(int kind) {
    if (kind == 0) {
        return rnd.next(-20LL, 20LL);
    } else if (kind == 1) {
        return rnd.next(-10000LL, 10000LL);
    } else if (kind == 2) {
        return rnd.next(-2147483648LL, 2147483647LL);
    } else {
        static const long long specials[] = {
            -2147483648LL, -2147483647LL, -100LL, -2LL, -1LL,
            0LL, 1LL, 2LL, 6LL, 100LL, 2147483646LL, 2147483647LL
        };
        return specials[rnd.next(0, 11)];
    }
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int t = (mode == 3) ? rnd.next(5, 20) : rnd.next(1, 8);
    println(t);

    for (int i = 0; i < t; ++i) {
        int k = (mode == 3) ? rnd.next(0, 3) : mode;
        long long a = genVal(k);
        long long b = (rnd.next(0, 5) == 0) ? a : genVal(k);
        println(a, b);
    }

    return 0;
}
