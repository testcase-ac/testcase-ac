#include "testlib.h"
#include <algorithm>
#include <set>
#include <utility>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int n = rnd.next(2, 14);

    // Generate N distinct heights in [1, 1000000]
    vector<int> heights;
    int hMode = rnd.next(0, 3);
    if (hMode == 0) {
        // Dense permutation of 1..N
        heights.resize(n);
        for (int i = 0; i < n; ++i) heights[i] = i + 1;
        shuffle(heights.begin(), heights.end());
    } else if (hMode == 1) {
        // Wide spread up to 1,000,000
        set<int> used;
        while (static_cast<int>(heights.size()) < n) {
            int val = rnd.next(1, 1000000);
            if (used.insert(val).second) heights.push_back(val);
        }
    } else {
        // Sorted ascending or descending
        set<int> used;
        int hi = rnd.next(0, 1) ? n * 5 : 1000000;
        while (static_cast<int>(heights.size()) < n) {
            int val = rnd.next(1, hi);
            if (used.insert(val).second) heights.push_back(val);
        }
        sort(heights.begin(), heights.end());
        if (hMode == 3) reverse(heights.begin(), heights.end());
    }

    int gMode = rnd.next(0, 3);
    vector<pair<int, int>> edges;

    if (gMode == 0) {
        // Simple graph with sampled density
        vector<pair<int, int>> all;
        for (int i = 1; i <= n; ++i) {
            for (int j = i + 1; j <= n; ++j) {
                all.emplace_back(i, j);
            }
        }
        shuffle(all.begin(), all.end());
        int maxM = min(static_cast<int>(all.size()), 25);
        int m = rnd.next(1, maxM);
        edges.assign(all.begin(), all.begin() + m);
    } else if (gMode == 1) {
        // Multi-edge graph (explicitly allowed by statement)
        int m = rnd.next(1, 22);
        int poolSize = rnd.next(1, min(6, n * (n - 1) / 2));
        vector<pair<int, int>> pool;
        for (int i = 0; i < poolSize; ++i) {
            int u = rnd.next(1, n);
            int v = rnd.next(1, n - 1);
            if (v >= u) ++v;
            pool.emplace_back(u, v);
        }
        for (int i = 0; i < m; ++i) {
            auto e = rnd.any(pool);
            if (rnd.next(0, 1)) swap(e.first, e.second);
            edges.push_back(e);
        }
    } else if (gMode == 2) {
        // Chain by height order + shortcut edges (catches greedy-highest/lowest)
        vector<int> ord(n);
        for (int i = 0; i < n; ++i) ord[i] = i + 1;
        sort(ord.begin(), ord.end(), [&](int a, int b) {
            return heights[a - 1] < heights[b - 1];
        });
        for (int i = 0; i + 1 < n; ++i) {
            if (rnd.next(0, 4) > 0) edges.emplace_back(ord[i], ord[i + 1]);
        }
        int extra = rnd.next(1, min(12, n));
        for (int i = 0; i < extra; ++i) {
            int a = rnd.next(0, n - 1);
            int b = rnd.next(0, n - 2);
            if (b >= a) ++b;
            edges.emplace_back(ord[a], ord[b]);
        }
        if (edges.empty()) edges.emplace_back(ord[0], ord[1]);
    } else {
        // Disconnected components / star with isolated shelters
        int active = rnd.next(2, n);
        vector<int> nodes(n);
        for (int i = 0; i < n; ++i) nodes[i] = i + 1;
        shuffle(nodes.begin(), nodes.end());
        int m = rnd.next(1, min(20, active * (active - 1)));
        for (int i = 0; i < m; ++i) {
            int a = rnd.next(0, active - 1);
            int b = rnd.next(0, active - 2);
            if (b >= a) ++b;
            edges.emplace_back(nodes[a], nodes[b]);
        }
    }

    shuffle(edges.begin(), edges.end());
    for (auto& e : edges) {
        if (rnd.next(0, 1)) swap(e.first, e.second);
    }

    println(n, static_cast<int>(edges.size()));
    println(heights);
    for (auto& e : edges) {
        println(e.first, e.second);
    }
    return 0;
}
