#include "testlib.h"
#include <algorithm>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int n = 1;

    if (mode == 0) {
        n = rnd.next(1, 5);
        println(n);
        for (int i = 0; i < n; ++i) {
            int a = rnd.next(100, 1000);
            int b = rnd.next(100, 1000);
            int x = rnd.next(1, 100);
            println(a, b, x);
        }
    } else if (mode == 1) {
        n = rnd.next(1, 8);
        println(n);
        const int edgeAB[] = {100, 101, 500, 999, 1000};
        const int edgeX[] = {1, 2, 3, 50, 99, 100};
        for (int i = 0; i < n; ++i) {
            int a = rnd.next(0, 1) ? edgeAB[rnd.next(0, 4)] : rnd.next(100, 1000);
            int b = rnd.next(0, 2) == 0 ? a : (rnd.next(0, 1) ? edgeAB[rnd.next(0, 4)] : rnd.next(100, 1000));
            int x = rnd.next(0, 1) ? edgeX[rnd.next(0, 5)] : rnd.next(1, 100);
            println(a, b, x);
        }
    } else if (mode == 2) {
        n = rnd.next(2, 10);
        println(n);
        for (int i = 0; i < n; ++i) {
            int a = rnd.next(2, 20) * 50;
            int b = rnd.next(2, 20) * 50;
            int x = rnd.next(1, 15);
            println(a, b, x);
        }
    } else {
        n = rnd.next(10, 25);
        int loA = rnd.next(100, 1000), hiA = rnd.next(100, 1000);
        if (loA > hiA) swap(loA, hiA);
        int loB = rnd.next(100, 1000), hiB = rnd.next(100, 1000);
        if (loB > hiB) swap(loB, hiB);
        int loX = rnd.next(1, 100), hiX = rnd.next(1, 100);
        if (loX > hiX) swap(loX, hiX);
        println(n);
        for (int i = 0; i < n; ++i) {
            println(rnd.next(loA, hiA), rnd.next(loB, hiB), rnd.next(loX, hiX));
        }
    }

    return 0;
}
