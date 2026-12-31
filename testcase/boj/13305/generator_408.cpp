#include "testlib.h"
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int mode = rnd.next(0, 99);
    int N;
    vector<int> dist, price;

    if (mode < 50) {
        // Small readable cases for greedy logic bugs.
        N = rnd.next(2, 8);
        for (int i = 0; i < N - 1; i++) dist.push_back(rnd.next(1, 8));
        for (int i = 0; i < N; i++) price.push_back(rnd.next(1, 8));
    } else if (mode < 85) {
        // Compact 32-bit signed/unsigned overflow cases (every edge product >= 4.9e9 > UINT32_MAX).
        N = rnd.next(2, 5);
        for (int i = 0; i < N - 1; i++) dist.push_back(rnd.next(70000, 150000));
        for (int i = 0; i < N; i++) price.push_back(rnd.next(70000, 150000));
    } else {
        // Near-limit cases for double precision loss (> 2^53) and INF initialization bugs.
        N = rnd.next(2, 8);
        int maxDist = 1000000000 / (N - 1);
        for (int i = 0; i < N - 1; i++) dist.push_back(rnd.next(maxDist / 2, maxDist));
        for (int i = 0; i < N; i++) price.push_back(rnd.next(100000000, 1000000000));
    }

    println(N);
    println(dist);
    println(price);
    return 0;
}
