#include "testlib.h"
#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>

using namespace std;

struct DSU {
    vector<int> parent;
    int components;

    explicit DSU(int n) : parent(n + 1), components(n) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a != b) {
            parent[b] = a;
            --components;
        }
    }
};

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(2, 100000, "N");
    inf.readSpace();
    int e = inf.readInt(1, 500000, "E");
    inf.readEoln();

    vector<pair<int, int>> edges;
    edges.reserve(e);
    DSU dsu(n);

    for (int i = 0; i < e; ++i) {
        int u = inf.readInt(1, n, "u_i");
        inf.readSpace();
        int v = inf.readInt(1, n, "v_i");
        inf.readEoln();
        ensuref(u != v, "self-loop at road %d: (%d, %d)", i + 1, u, v);
        edges.emplace_back(min(u, v), max(u, v));
        dsu.unite(u, v);
    }

    sort(edges.begin(), edges.end());
    auto dup = adjacent_find(edges.begin(), edges.end());
    if (dup != edges.end()) {
        quitf(_fail, "duplicate road: (%d, %d)", dup->first, dup->second);
    }
    ensuref(dsu.components == 1, "graph is not connected: %d components", dsu.components);

    int q = inf.readInt(1, 300000, "Q");
    inf.readEoln();

    for (int i = 0; i < q; ++i) {
        int type = inf.readInt(1, 2, "type");
        inf.readSpace();
        if (type == 1) {
            int a = inf.readInt(1, n, "A");
            inf.readSpace();
            int b = inf.readInt(1, n, "B");
            inf.readSpace();
            int g1 = inf.readInt(1, n, "G1");
            inf.readSpace();
            int g2 = inf.readInt(1, n, "G2");
            inf.readEoln();
            ensuref(a != b, "query %d (type 1): A and B must be distinct (%d)", i + 1, a);
            pair<int, int> road = {min(g1, g2), max(g1, g2)};
            ensuref(binary_search(edges.begin(), edges.end(), road),
                    "query %d (type 1): road (%d, %d) does not exist", i + 1, g1, g2);
        } else {
            int a = inf.readInt(1, n, "A");
            inf.readSpace();
            int b = inf.readInt(1, n, "B");
            inf.readSpace();
            int c = inf.readInt(1, n, "C");
            inf.readEoln();
            ensuref(a != b && b != c && a != c,
                    "query %d (type 2): A, B, C must be pairwise distinct (%d, %d, %d)",
                    i + 1, a, b, c);
        }
    }

    inf.readEof();
}
