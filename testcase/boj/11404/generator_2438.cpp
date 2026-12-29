/* generator code */
#include "testlib.h"
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, c;
};

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    // Number of cities
    int n = rnd.next(2, 10);

    // Build all possible directed edges i->j, i != j
    vector<pair<int,int>> all;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i != j) all.emplace_back(i, j);
        }
    }

    // Choose a cost cap for diversity
    vector<int> caps = {10, 50, 100};
    int cap = rnd.any(caps);

    // Mode 0: simple directed graph (distinct edges).
    // Mode 1: directed multigraph with parallel edges of distinct costs
    // (catches overwriting dist[a][b], keeping only the first edge, or summing parallel edges).
    int mode = rnd.next(0, 1);
    vector<Edge> edges;

    shuffle(all.begin(), all.end());
    if (mode == 0) {
        int maxEdges = min((int)all.size(), 20);
        int m = rnd.next(1, maxEdges);
        for (int i = 0; i < m; i++) {
            edges.push_back({all[i].first, all[i].second, rnd.next(1, cap)});
        }
    } else {
        int maxBase = min((int)all.size(), 12);
        int base = rnd.next(1, maxBase);
        for (int i = 0; i < base; i++) {
            edges.push_back({all[i].first, all[i].second, rnd.next(1, cap)});
        }

        int maxDup = min(base, 20 - base);
        int dup = rnd.next(1, maxDup);
        vector<int> indices(base);
        for (int i = 0; i < base; i++) indices[i] = i;
        shuffle(indices.begin(), indices.end());
        for (int i = 0; i < dup; i++) {
            const Edge& e = edges[indices[i]];
            int c2 = rnd.next(1, cap);
            if (c2 == e.c) c2 = (e.c % cap) + 1;
            edges.push_back({e.u, e.v, c2});
        }

        shuffle(edges.begin(), edges.end());
    }

    // Output
    println(n);
    println((int)edges.size());
    for (const Edge& e : edges) {
        println(e.u, e.v, e.c);
    }

    return 0;
}
