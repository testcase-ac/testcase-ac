#include "testlib.h"
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    // Hyper-parameters for different outcome types
    vector<int> errorNs   = {3, 5, 7, 9};      // N odd >=3 => compile error
    vector<int> finiteNs  = {2, 4, 6, 8, 10};  // N even >=2 => finite prints
    vector<int> smallNs   = {0, 1};            // N in {0, 1} => INFINITE or 0 depending on X

    int type = rnd.next(0, 3);
    int N, X;
    if (type == 0) {
        // ERROR case
        N = rnd.any(errorNs);
        X = rnd.next(-100, 100);
    } else if (type == 1) {
        // INFINITE case
        N = rnd.any(smallNs);
        if (N == 0)       // while(0 < x) with x>0 => never changes => infinite
            X = rnd.next(1, 100);
        else              // N==1 => while(0 < -x) with x<0 => infinite
            X = rnd.next(-100, -1);
    } else if (type == 2) {
        // FINITE case
        N = rnd.any(finiteNs);
        X = rnd.next(-100, 100);
    } else {
        // Terminating N in {0, 1}: covers bugs returning INFINITE or dividing by N/2 == 0
        // when X <= 0 for N == 0 or X >= 0 for N == 1 (including the X == 0 boundary).
        N = rnd.any(smallNs);
        int mag = (rnd.next(0, 3) == 0) ? 0 : rnd.next(1, 100);
        X = (N == 0) ? -mag : mag;
    }

    println(X, N);
    return 0;
}
