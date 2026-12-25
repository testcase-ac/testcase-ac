#include "testlib.h"
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int n = 1;

    if (mode == 0) {
        n = rnd.next(1, 21);
    } else if (mode == 1) {
        n = rnd.next(1, 100);
    } else if (mode == 2) {
        int r = rnd.next(0, 1) ? 1 : 3;
        int q = rnd.next(0, (1000 - r) / 7);
        n = 7 * q + r;
    } else if (mode == 3) {
        vector<int> winRem = {0, 2, 4, 5, 6};
        int r = rnd.any(winRem);
        int minQ = (r == 0 ? 1 : 0);
        int maxQ = (1000 - r) / 7;
        n = 7 * rnd.next(minQ, maxQ) + r;
    } else {
        n = rnd.next(950, 1000);
    }

    println(n);
    return 0;
}
