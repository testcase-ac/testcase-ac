#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 5);
    int n;
    vector<int> h, w;

    if (mode == 0) {
        // Small general case with compact weights (includes subtask 2 scale)
        n = rnd.next(2, 10);
        int loH = rnd.next(0, 20);
        int hiH = rnd.next(loH, loH + 20);
        int loW = rnd.next(-20, 0);
        int hiW = rnd.next(0, 20);
        h.resize(n);
        w.resize(n);
        for (int i = 0; i < n; ++i) {
            h[i] = rnd.next(loH, hiH);
            w[i] = rnd.next(loW, hiW);
        }
    } else if (mode == 1) {
        // Mostly negative removal costs to produce negative answers
        n = rnd.next(3, 12);
        int maxH = rnd.next(5, 40);
        h.resize(n);
        w.resize(n);
        for (int i = 0; i < n; ++i) {
            h[i] = rnd.next(0, maxH);
            w[i] = rnd.next(-50, 5);
        }
    } else if (mode == 2) {
        // Positive removal costs with repeated heights (duplicate slopes in CHT)
        n = rnd.next(3, 12);
        int k = rnd.next(1, 4);
        vector<int> palette(k);
        for (int i = 0; i < k; ++i) palette[i] = rnd.next(0, 50);
        h.resize(n);
        w.resize(n);
        for (int i = 0; i < n; ++i) {
            h[i] = rnd.any(palette);
            w[i] = rnd.next(0, 100);
        }
    } else if (mode == 3) {
        // Monotone heights (increasing or decreasing) with mixed weights
        n = rnd.next(3, 12);
        h.resize(n);
        w.resize(n);
        for (int i = 0; i < n; ++i) {
            h[i] = rnd.next(0, 100);
            w[i] = rnd.next(-40, 40);
        }
        sort(h.begin(), h.end());
        if (rnd.next(0, 1)) reverse(h.begin(), h.end());
    } else if (mode == 4) {
        // Large values up to full bounds to test 64-bit arithmetic
        n = rnd.next(2, 10);
        h.resize(n);
        w.resize(n);
        for (int i = 0; i < n; ++i) {
            if (rnd.next(0, 3) == 0) {
                h[i] = rnd.next(0, 1) ? 0 : 1000000;
            } else {
                h[i] = rnd.next(0, 1000000);
            }
            w[i] = rnd.next(-1000000, 1000000);
        }
    } else {
        // Edge small sizes (n = 2 or 3) with arbitrary heights and weights
        n = rnd.next(2, 3);
        h.resize(n);
        w.resize(n);
        int maxH = rnd.next(0, 1) ? 10 : 1000000;
        int maxW = rnd.next(0, 1) ? 20 : 1000000;
        for (int i = 0; i < n; ++i) {
            h[i] = rnd.next(0, maxH);
            w[i] = rnd.next(-maxW, maxW);
        }
    }

    println(n);
    println(h);
    println(w);

    return 0;
}
