#include "testlib.h"
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    constexpr int kMinP[7] = {0, 75, 2, 0, 210, 4, 0};
    constexpr int kMaxP[7] = {26, 100000, 100000, 42, 100000, 100000, 254};
    constexpr int kTypLo[7] = {12, 80, 5, 21, 215, 10, 120};
    constexpr int kTypHi[7] = {25, 220, 25, 40, 700, 70, 245};
    constexpr int kWideHi[7] = {26, 500, 100, 42, 1500, 200, 254};

    int sizeMode = rnd.next(3);
    int t = 1;
    if (sizeMode == 0) {
        t = 1;
    } else if (sizeMode == 1) {
        t = rnd.next(2, 5);
    } else {
        t = rnd.next(6, 15);
    }

    println(t);
    for (int tc = 0; tc < t; ++tc) {
        int rowMode = rnd.next(4);
        vector<int> p(7);
        for (int i = 0; i < 7; ++i) {
            if (rowMode == 0) {
                p[i] = rnd.next(kTypLo[i], kTypHi[i]);
            } else if (rowMode == 1) {
                if (rnd.next(2) == 0) {
                    p[i] = kMinP[i];
                } else {
                    p[i] = (i == 0 || i == 3 || i == 6) ? kMaxP[i] : rnd.next(kMinP[i], kMinP[i] + 5);
                }
            } else if (rowMode == 2) {
                p[i] = rnd.next(kMinP[i], kWideHi[i]);
            } else {
                if (rnd.next(3) == 0) {
                    p[i] = (i == 0 || i == 3 || i == 6) ? rnd.next(kMaxP[i] - 2, kMaxP[i])
                                                        : rnd.next(kMinP[i], kMinP[i] + 3);
                } else {
                    p[i] = rnd.next(kTypLo[i], kWideHi[i]);
                }
            }
        }
        println(p);
    }

    return 0;
}
