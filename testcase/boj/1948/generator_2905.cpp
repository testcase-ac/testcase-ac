#include "testlib.h"
#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    // Unified compact s-t DAG generator (no forced Hamiltonian path):
    // - 50% random weights
    // - 50% potential-tied weights (guaranteed tied critical paths, zero dead ties,
    //   plus optional non-critical decoy edges preserving all vertex potentials)
    bool tied = (rnd.next(2) == 0);
    int N = tied ? rnd.next(4, 10) : rnd.next(2, 10);

    vector<int> ord(N);
    iota(ord.begin(), ord.end(), 1);
    shuffle(ord.begin(), ord.end());

    vector<vector<bool>> hasEdge(N, vector<bool>(N, false));
    vector<int> indeg(N, 0), outdeg(N, 0);
    vector<pair<int, int>> pairs;
    auto addEdge = [&](int u, int v) {
        if (hasEdge[u][v]) return;
        hasEdge[u][v] = true;
        outdeg[u]++;
        indeg[v]++;
        pairs.push_back({u, v});
    };

    // Ensure every node is reachable from s = ord[0] and can reach t = ord[N-1].
    for (int v = 1; v < N; v++) addEdge(rnd.next(0, v - 1), v);
    for (int u = 0; u < N - 1; u++) {
        if (outdeg[u] == 0) addEdge(u, rnd.next(u + 1, N - 1));
    }

    vector<pair<int, int>> rem;
    for (int u = 0; u < N; u++) {
        for (int v = u + 1; v < N; v++) {
            if (!hasEdge[u][v]) rem.push_back({u, v});
        }
    }
    shuffle(rem.begin(), rem.end());
    int maxExtra = min((int)rem.size(), max(0, 18 - (int)pairs.size()));
    int minExtra = (tied && maxExtra >= 1) ? 1 : 0;
    int extra = (maxExtra > 0) ? rnd.next(minExtra, maxExtra) : 0;
    for (int i = 0; i < extra; i++) addEdge(rem[i].first, rem[i].second);

    int M = (int)pairs.size();
    vector<int> weights(M);

    if (!tied) {
        int Wmax = rnd.next(1, 20);
        for (int i = 0; i < M; i++) weights[i] = rnd.next(1, Wmax);
    } else {
        int stepW = rnd.next(1, 10);
        vector<vector<int>> inAdj(N);
        for (auto [u, v] : pairs) inAdj[v].push_back(u);
        vector<int> pot(N, 0);
        for (int v = 1; v < N; v++) {
            int mx = 0;
            for (int u : inAdj[v]) mx = max(mx, pot[u]);
            pot[v] = mx + rnd.next(1, stepW);
        }
        vector<int> critOut = outdeg, critIn = indeg;
        for (int i = 0; i < M; i++) {
            weights[i] = pot[pairs[i].second] - pot[pairs[i].first];
        }
        // Optionally lower a subset of redundant edges into non-critical decoys
        // while keeping every vertex on at least one critical s -> t path.
        vector<int> idx(M);
        iota(idx.begin(), idx.end(), 0);
        shuffle(idx.begin(), idx.end());
        for (int i : idx) {
            auto [u, v] = pairs[i];
            if (critOut[u] > 1 && critIn[v] > 1 && weights[i] > 1 && rnd.next(100) < 35) {
                weights[i] = rnd.next(1, weights[i] - 1);
                critOut[u]--;
                critIn[v]--;
            }
        }
    }

    vector<int> outOrd(M);
    iota(outOrd.begin(), outOrd.end(), 0);
    shuffle(outOrd.begin(), outOrd.end());

    println(N);
    println(M);
    for (int i : outOrd) {
        println(ord[pairs[i].first], ord[pairs[i].second], weights[i]);
    }
    println(ord[0], ord[N - 1]);
    return 0;
}
