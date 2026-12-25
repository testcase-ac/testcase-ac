#include "testlib.h"

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int t = rnd.next(1, 15);

    for (int i = 0; i < t; ++i) {
        int n = 0;
        if (mode == 0) {
            // Small values including n = 0 and base cases
            n = rnd.next(0, 20);
        } else if (mode == 1) {
            // Medium values around 32-bit and 64-bit overflow boundaries
            n = rnd.next(15, 70);
        } else if (mode == 2) {
            // Large values requiring arbitrary-precision integers
            n = rnd.next(71, 250);
        } else {
            // Mixed across full [0, 250] with extra weight on boundary values
            int pick = rnd.next(0, 9);
            if (pick == 0) n = 0;
            else if (pick == 1) n = 250;
            else n = rnd.next(0, 250);
        }
        println(n);
    }

    return 0;
}
