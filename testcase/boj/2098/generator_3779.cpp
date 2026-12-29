#include "testlib.h"
#include <vector>
#include <numeric>
#include <algorithm>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    // Hyper-parameter for weight scale:
    // - small (60%): original compact [1, 100] range for hand-checkable graphs.
    // - medium (15%): [1, 100000] range to catch small INF sentinels (e.g., 1e3..1e5).
    // - large (25%): high weights in [500001, 1000000] with N <= 8 to reliably catch
    //   undersized INF sentinels (e.g., 1e6 + 1 up to several million) while staying compact.
    int mode = rnd.next(0, 99);
    int N, minW, maxW;
    if (mode < 60) {
        int biasN = rnd.next(-1, 1);
        N = rnd.wnext(9, biasN) + 2; // N in [2, 10]
        minW = 1;
        maxW = rnd.next(1, 100);
    } else if (mode < 75) {
        int biasN = rnd.next(-1, 1);
        N = rnd.wnext(7, biasN) + 2; // N in [2, 8]
        maxW = rnd.next(1000, 100000);
        minW = rnd.next(1, maxW);
    } else {
        int biasN = rnd.next(-1, 1);
        N = rnd.wnext(7, biasN) + 2; // N in [2, 8]
        minW = rnd.next(500001, 1000000);
        maxW = rnd.next(minW, 1000000);
    }

    int biasW = rnd.next(-1, 1);

    // Hyper-parameter for extra edges probability
    int p10 = rnd.next(1, 9);
    double extraP = p10 / 10.0;

    // Initialize adjacency matrix with zeros (0 means no edge or self-loop)
    vector<vector<int>> W(N, vector<int>(N, 0));

    // Ensure at least one Hamiltonian cycle exists
    vector<int> perm(N);
    iota(perm.begin(), perm.end(), 0);
    shuffle(perm.begin(), perm.end());
    for (int i = 0; i < N; i++) {
        int u = perm[i];
        int v = perm[(i + 1) % N];
        W[u][v] = rnd.next(minW, maxW);
    }

    // Fill other edges randomly with probability extraP
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j || W[i][j] > 0) continue;
            if (rnd.next() < extraP) {
                W[i][j] = minW + rnd.wnext(maxW - minW + 1, biasW);
            }
        }
    }

    // Output
    println(N);
    for (int i = 0; i < N; i++) {
        println(W[i]);
    }

    return 0;
}
