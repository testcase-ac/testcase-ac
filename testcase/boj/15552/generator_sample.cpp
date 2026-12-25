#include "testlib.h"
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int T;
    if (mode == 0) {
        T = 1;
    } else if (mode == 1) {
        T = rnd.next(2, 10);
    } else {
        T = rnd.next(5, 20);
    }

    println(T);
    const vector<int> corners = {1, 2, 500, 999, 1000};
    int lo = 1, hi = 1000;
    if (mode == 1) {
        lo = rnd.next(1, 50);
        hi = rnd.next(lo, 100);
    }

    for (int i = 0; i < T; ++i) {
        int a, b;
        if (mode == 3 && rnd.next(0, 1) == 0) {
            a = rnd.any(corners);
            b = rnd.any(corners);
        } else {
            a = rnd.next(lo, hi);
            b = rnd.next(lo, hi);
        }
        println(a, b);
    }

    return 0;
}
