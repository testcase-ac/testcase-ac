#include "testlib.h"
#include <algorithm>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int n = (mode == 4 && rnd.next(0, 2) == 0) ? 1 : rnd.next(2, 18);

    vector<int> a(n);
    if (mode == 0) {
        // All positive steps
        for (int i = 0; i < n; ++i) a[i] = rnd.next(1, n);
    } else if (mode == 1) {
        // All negative steps
        for (int i = 0; i < n; ++i) a[i] = -rnd.next(1, n);
    } else if (mode == 2) {
        // Small magnitude steps (mostly +-1, +-2)
        int maxStep = min(n, rnd.next(1, 3));
        double posProb = rnd.next(0.2, 0.8);
        for (int i = 0; i < n; ++i) {
            int mag = rnd.next(1, maxStep);
            a[i] = (rnd.next() < posProb) ? mag : -mag;
        }
    } else if (mode == 3) {
        // Large magnitude steps near +-N (multiple wrap-arounds)
        int minStep = max(1, n - rnd.next(0, min(n - 1, 2)));
        double posProb = rnd.next(0.2, 0.8);
        for (int i = 0; i < n; ++i) {
            int mag = rnd.next(minStep, n);
            a[i] = (rnd.next() < posProb) ? mag : -mag;
        }
    } else {
        // General nonzero steps across [-N, N] with sampled sign bias
        double posProb = rnd.next(0.1, 0.9);
        for (int i = 0; i < n; ++i) {
            int mag = rnd.next(1, n);
            a[i] = (rnd.next() < posProb) ? mag : -mag;
        }
    }

    println(n);
    println(a);
    return 0;
}
