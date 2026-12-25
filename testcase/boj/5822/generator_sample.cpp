#include "testlib.h"
#include <algorithm>
#include <functional>
#include <queue>
#include <set>
#include <tuple>
#include <utility>
#include <vector>
using namespace std;

static long long computeEscapeTime(int n, const vector<tuple<int, int, int>>& edges, const vector<int>& exits) {
    vector<vector<pair<int, int>>> adj(n);
    for (const auto& [u, v, w] : edges) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    vector<char> isExit(n, 0);
    for (int p : exits) isExit[p] = 1;

    const long long INF = (1LL << 60);
    vector<long long> d1(n, INF), d2(n, INF);
    vector<char> settled(n, 0);
    using State = pair<long long, int>;
    priority_queue<State, vector<State>, greater<State>> pq;

    for (int p : exits) {
        d1[p] = d2[p] = 0;
        pq.push({0, p});
    }

    while (!pq.empty()) {
        auto [cur, v] = pq.top();
        pq.pop();
        if (settled[v]) continue;
        settled[v] = 1;
        for (const auto& [to, w] : adj[v]) {
            if (isExit[to] || settled[to]) continue;
            long long cand = cur + w;
            if (cand < d1[to]) {
                d2[to] = d1[to];
                d1[to] = cand;
                if (d2[to] < INF) pq.push({d2[to], to});
            } else if (cand < d2[to]) {
                d2[to] = cand;
                pq.push({d2[to], to});
            }
        }
    }
    return d2[0];
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int weightMode = rnd.next(0, 3);

    auto pickWeight = [&](int maxW) {
        if (weightMode == 0) return rnd.next(1, min(maxW, 15));
        if (weightMode == 1) return rnd.next(1, min(maxW, 200));
        if (weightMode == 2) return rnd.next(1, maxW);
        return rnd.next(1, min(maxW, 5));
    };

    int n = 3;
    vector<tuple<int, int, int>> edges;
    set<pair<int, int>> used;
    vector<int> exits;

    auto addEdge = [&](int u, int v, int w) {
        auto e = minmax(u, v);
        if (u == v || used.count(e)) return false;
        used.insert(e);
        if (rnd.next(0, 1)) swap(u, v);
        edges.emplace_back(u, v, w);
        return true;
    };

    if (mode == 0) {
        // Tree (Subtask 1 shape): internal nodes have >= 2 children, all leaves are exits
        int internalCount = rnd.next(1, 4);
        vector<int> perm;
        for (int i = 1; i < 12; ++i) perm.push_back(i);
        // Build tree by expanding internal nodes starting from root 0
        vector<int> childrenCount(1, 0);
        vector<pair<int, int>> treeEdges;
        vector<int> leaves = {0};
        for (int step = 0; step < internalCount; ++step) {
            int idx = rnd.next(0, static_cast<int>(leaves.size()) - 1);
            int parent = leaves[idx];
            leaves.erase(leaves.begin() + idx);
            int deg = rnd.next(2, 3);
            if (static_cast<int>(childrenCount.size()) + deg > 12) deg = 2;
            for (int c = 0; c < deg; ++c) {
                int child = static_cast<int>(childrenCount.size());
                childrenCount.push_back(0);
                treeEdges.emplace_back(parent, child);
                leaves.push_back(child);
            }
        }
        n = static_cast<int>(childrenCount.size());
        vector<int> relabel(n);
        relabel[0] = 0;
        for (int i = 1; i < n; ++i) relabel[i] = i;
        shuffle(relabel.begin() + 1, relabel.end());

        int maxW = (weightMode == 2) ? (1000000000 / n) : 1000;
        for (auto [u, v] : treeEdges) {
            addEdge(relabel[u], relabel[v], pickWeight(maxW));
        }
        for (int lf : leaves) {
            exits.push_back(relabel[lf]);
        }
    } else {
        // General graph with guaranteed escape DAG backbone + optional cycles/traps
        n = (mode == 3) ? rnd.next(6, 12) : rnd.next(3, 11);
        int k = rnd.next(2, min(n - 1, max(2, n / 2 + 1)));

        vector<int> order;
        for (int i = 1; i < n; ++i) order.push_back(i);
        shuffle(order.begin(), order.end());
        order.insert(order.begin(), 0);

        int nonExitCount = n - k;
        for (int i = nonExitCount; i < n; ++i) {
            exits.push_back(order[i]);
        }

        int maxBackboneW = (weightMode == 2) ? (1000000000 / max(2, nonExitCount)) : 1000;
        int trapCount = (mode == 3 && nonExitCount >= 3) ? rnd.next(1, nonExitCount - 2) : 0;
        int goodNonExits = nonExitCount - trapCount;

        // Backbone for good non-exit nodes: each connects to >= 2 later good/exit nodes
        for (int i = goodNonExits - 1; i >= 0; --i) {
            vector<int> cands;
            for (int j = i + 1; j < goodNonExits; ++j) cands.push_back(order[j]);
            for (int j = nonExitCount; j < n; ++j) cands.push_back(order[j]);
            shuffle(cands.begin(), cands.end());
            int deg = min(static_cast<int>(cands.size()), rnd.next(2, 3));
            for (int t = 0; t < deg; ++t) {
                addEdge(order[i], cands[t], pickWeight(maxBackboneW));
            }
        }

        // Trap non-exit nodes: ensure degree >= 2 (connect to a single exit or to each other/good nodes)
        if (trapCount > 0) {
            int singleExit = exits[0];
            for (int i = goodNonExits; i < nonExitCount; ++i) {
                int u = order[i];
                addEdge(u, singleExit, pickWeight(100));
                if (i + 1 < nonExitCount) {
                    addEdge(u, order[i + 1], pickWeight(100));
                } else if (trapCount >= 2) {
                    addEdge(u, order[goodNonExits], pickWeight(100));
                } else {
                    addEdge(u, order[rnd.next(0, goodNonExits - 1)], pickWeight(100));
                }
            }
        }

        // Extra random edges controlled by sampled density
        double density = (mode == 1) ? rnd.next(0.0, 0.35) : rnd.next(0.2, 0.85);
        int extraMaxW = (weightMode == 2) ? 1000000000 : 1000;
        vector<pair<int, int>> allPairs;
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (!used.count({i, j})) {
                    allPairs.emplace_back(i, j);
                }
            }
        }
        shuffle(allPairs.begin(), allPairs.end());
        int capExtra = min(static_cast<int>(allPairs.size()), max(0, 28 - static_cast<int>(edges.size())));
        for (int i = 0; i < capExtra; ++i) {
            if (rnd.next() < density) {
                addEdge(allPairs[i].first, allPairs[i].second, pickWeight(extraMaxW));
            }
        }
    }

    // Safety check: ensure T <= 1e9 (shrink weights proportionally if needed)
    long long ans = computeEscapeTime(n, edges, exits);
    while (ans > 1000000000LL) {
        for (auto& [u, v, w] : edges) {
            w = max(1, w / 2);
        }
        ans = computeEscapeTime(n, edges, exits);
    }

    shuffle(edges.begin(), edges.end());
    shuffle(exits.begin(), exits.end());

    println(n, static_cast<int>(edges.size()), static_cast<int>(exits.size()));
    for (const auto& [u, v, w] : edges) {
        println(u, v, w);
    }
    for (int p : exits) {
        println(p);
    }
    return 0;
}
