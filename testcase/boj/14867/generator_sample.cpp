#include "testlib.h"
#include <numeric>
using namespace std;

static void pickBoundaryTarget(int a, int b, bool preferMultipleOfGcd, int& c, int& d) {
    int g = gcd(a, b);
    int side = rnd.next(0, 3);
    if (side == 0 || side == 1) {
        c = (side == 0) ? 0 : a;
        if (preferMultipleOfGcd) {
            d = rnd.next(0, b / g) * g;
        } else {
            d = rnd.next(0, b);
        }
    } else {
        d = (side == 2) ? 0 : b;
        if (preferMultipleOfGcd) {
            c = rnd.next(0, a / g) * g;
        } else {
            c = rnd.next(0, a);
        }
    }
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 5);
    int a, b, c, d;

    if (mode == 0) {
        // Small jugs, boundary target
        a = rnd.next(1, 25);
        b = rnd.next(a + 1, 30);
        pickBoundaryTarget(a, b, rnd.next(0, 2) > 0, c, d);
    } else if (mode == 1) {
        // Medium jugs (Subtask 3 scale), boundary target
        a = rnd.next(2, 900);
        b = rnd.next(a + 1, 1000);
        pickBoundaryTarget(a, b, rnd.next(0, 2) > 0, c, d);
    } else if (mode == 2) {
        // Large jugs (Subtask 4 scale), boundary target
        a = rnd.next(1000, 99999);
        b = rnd.next(a + 1, 100000);
        pickBoundaryTarget(a, b, rnd.next(0, 2) > 0, c, d);
    } else if (mode == 3) {
        // Subtask 1 (a = 1) or Subtask 2 (b is a multiple of a)
        if (rnd.next(0, 1)) {
            a = 1;
            b = rnd.next(2, rnd.next(0, 1) ? 50 : 100000);
        } else {
            a = rnd.next(2, 50);
            int k = rnd.next(2, 50);
            b = a * k;
        }
        pickBoundaryTarget(a, b, rnd.next(0, 1) == 1, c, d);
    } else if (mode == 4) {
        // Corner targets: (0,0), (a,0), (0,b), (a,b)
        a = rnd.next(1, 50);
        b = rnd.next(a + 1, 100);
        int corner = rnd.next(0, 3);
        c = (corner & 1) ? a : 0;
        d = (corner & 2) ? b : 0;
    } else {
        // Strictly interior target (always impossible: -1)
        a = rnd.next(2, 50);
        b = rnd.next(a + 1, 100);
        c = rnd.next(1, a - 1);
        d = rnd.next(1, b - 1);
    }

    println(a, b, c, d);
    return 0;
}
