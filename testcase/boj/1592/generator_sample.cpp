#include "testlib.h"
#include <numeric>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int n = 3, m = 1, l = 1;

    if (mode == 0) {
        // Small values for easy hand-checking
        n = rnd.next(3, 12);
        m = rnd.next(1, 8);
        l = rnd.next(1, n - 1);
    } else if (mode == 1) {
        // Full uniform range
        n = rnd.next(3, 50);
        m = rnd.next(1, 50);
        l = rnd.next(1, n - 1);
    } else if (mode == 2) {
        // Non-coprime N and L (gcd(N, L) > 1)
        int g = rnd.next(2, 10);
        int k = rnd.next(2, 50 / g);
        n = g * k;
        l = g * rnd.next(1, k - 1);
        m = rnd.next(1, 50);
    } else if (mode == 3) {
        // Coprime N and L (gcd(N, L) == 1)
        n = rnd.next(3, 50);
        vector<int> coprimes;
        for (int x = 1; x < n; ++x) {
            if (gcd(n, x) == 1) coprimes.push_back(x);
        }
        l = rnd.any(coprimes);
        m = rnd.next(1, 50);
    } else {
        // Boundary/extreme choices
        n = rnd.next(0, 1) ? rnd.next(3, 5) : rnd.next(45, 50);
        int mType = rnd.next(0, 2);
        if (mType == 0) m = rnd.next(1, 2);
        else if (mType == 1) m = rnd.next(48, 50);
        else m = rnd.next(3, 47);
        int lType = rnd.next(0, 2);
        if (lType == 0) l = 1;
        else if (lType == 1) l = n - 1;
        else l = rnd.next(1, n - 1);
    }

    println(n, m, l);
    return 0;
}
