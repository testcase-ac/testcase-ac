#include "testlib.h"
#include <algorithm>
#include <numeric>
#include <set>
#include <utility>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int n = (mode == 2) ? rnd.next(4, 14) : rnd.next(2, 14);

    set<pair<int, int>> edgeSet;
    auto addEdge = [&](int u, int v) {
        if (u != v) edgeSet.emplace(min(u, v), max(u, v));
    };

    if (mode == 0) {
        // Random tree: every edge is a bridge, every internal vertex is an articulation point
        for (int i = 2; i <= n; ++i) {
            int p = rnd.next(1, i - 1);
            addEdge(p, i);
        }
    } else if (mode == 1) {
        // Random connected graph with sampled extra-edge density
        for (int i = 2; i <= n; ++i) {
            int p = rnd.next(1, i - 1);
            addEdge(p, i);
        }
        double density = rnd.next(0.0, 1.0);
        for (int u = 1; u <= n; ++u) {
            for (int v = u + 1; v <= n; ++v) {
                if (rnd.next() < density) addEdge(u, v);
            }
        }
    } else if (mode == 2) {
        // Block-cut / cactus-like structure: small cycles/blocks joined by bridges or cut vertices
        int cur = 1;
        while (cur < n) {
            int rem = n - cur;
            int blockType = rnd.next(0, 2);
            if (blockType == 0 || rem == 1) {
                // Attach a bridge from an existing vertex to a new vertex
                int anchor = rnd.next(1, cur);
                ++cur;
                addEdge(anchor, cur);
            } else {
                // Attach a cycle (possibly with chords) of 2..min(rem, 4) new vertices onto an anchor
                int anchor = rnd.next(1, cur);
                int k = rnd.next(2, min(rem, 4));
                vector<int> block = {anchor};
                for (int i = 0; i < k; ++i) {
                    block.push_back(++cur);
                }
                int sz = static_cast<int>(block.size());
                for (int i = 0; i < sz; ++i) {
                    addEdge(block[i], block[(i + 1) % sz]);
                }
                if (blockType == 2 && sz >= 4) {
                    addEdge(block[0], block[2]);
                }
            }
        }
    } else {
        // Cycle or dense biconnected graph
        for (int i = 1; i <= n; ++i) {
            addEdge(i, (i % n) + 1);
        }
        double density = rnd.next(0.0, 0.4);
        for (int u = 1; u <= n; ++u) {
            for (int v = u + 1; v <= n; ++v) {
                if (rnd.next() < density) addEdge(u, v);
            }
        }
    }

    // Relabel vertices randomly
    vector<int> perm(n + 1);
    iota(perm.begin(), perm.end(), 0);
    shuffle(perm.begin() + 1, perm.end());

    vector<pair<int, int>> edges;
    edges.reserve(edgeSet.size());
    for (auto [u, v] : edgeSet) {
        int ru = perm[u], rv = perm[v];
        if (rnd.next(0, 1)) swap(ru, rv);
        edges.emplace_back(ru, rv);
    }
    shuffle(edges.begin(), edges.end());

    int q = rnd.next(1, 15);
    double type1Prob = (n == 2) ? 1.0 : rnd.next(0.2, 0.8);

    println(n, static_cast<int>(edges.size()));
    for (auto [u, v] : edges) {
        println(u, v);
    }
    println(q);
    for (int i = 0; i < q; ++i) {
        if (n == 2 || rnd.next() < type1Prob) {
            auto [g1, g2] = rnd.any(edges);
            if (rnd.next(0, 1)) swap(g1, g2);
            int a, b;
            if (rnd.next(0, 3) == 0) {
                // Directly query the endpoints of the removed edge
                a = g1;
                b = g2;
            } else {
                a = rnd.next(1, n);
                b = rnd.next(1, n - 1);
                if (b >= a) ++b;
            }
            println(1, a, b, g1, g2);
        } else {
            int a = rnd.next(1, n);
            int b = rnd.next(1, n - 1);
            if (b >= a) ++b;
            int c = rnd.next(1, n - 2);
            int lo = min(a, b), hi = max(a, b);
            if (c >= lo) ++c;
            if (c >= hi) ++c;
            println(2, a, b, c);
        }
    }

    return 0;
}
