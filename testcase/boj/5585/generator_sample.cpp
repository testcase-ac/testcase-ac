#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int price = 1;
    if (mode == 0) {
        // Near coin denomination boundaries in change (1000 - price)
        const vector<int> coins = {500, 100, 50, 10, 5, 1};
        int c = rnd.any(coins);
        int change = c + rnd.next(-1, 1);
        price = max(1, min(999, 1000 - change));
    } else if (mode == 1) {
        // Extreme prices near 1 or 999
        price = rnd.next(0, 1) ? rnd.next(1, 20) : rnd.next(980, 999);
    } else if (mode == 2) {
        // Multiples of 5, 10, or 50
        const vector<int> steps = {5, 10, 50};
        int step = rnd.any(steps);
        price = rnd.next(1, 999 / step) * step;
    } else {
        // Uniform over valid range
        price = rnd.next(1, 999);
    }

    println(price);
    return 0;
}
