#include "testlib.h"
#include <algorithm>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int n = 1;

    if (mode == 0) {
        // Small compact values
        n = rnd.next(1, 20);
    } else if (mode == 1) {
        // Medium compact values
        n = rnd.next(21, 150);
    } else if (mode == 2) {
        // Around powers of 10
        int bases[3] = {10, 100, 1000};
        int base = bases[rnd.next(0, 2)];
        n = clamp(base + rnd.next(-2, 2), 1, 100000);
    } else {
        // Larger-but-fast values
        n = rnd.next(151, 2000);
    }

    println(n);
    return 0;
}
