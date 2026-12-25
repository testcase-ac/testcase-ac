#include "testlib.h"
#include <algorithm>
#include <functional>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(3, 100000, "N");
    inf.readSpace();
    int m = inf.readInt(2, 1000000, "M");
    inf.readSpace();
    int k = inf.readInt(1, n - 1, "K");
    inf.readEoln();

    long long maxEdges = 1LL * n * (n - 1) / 2;
    ensuref(m <= maxEdges, "M=%d exceeds maximum simple graph edges %lld for N=%d", m, maxEdges, n);

    vector<pair<int, int>> edgePairs;
    edgePairs.reserve(m);
    vector<vector<pair<int, int>>> adj(n);

    for (int i = 0; i < m; ++i) {
        int u = inf.readInt(0, n - 1, "R[i][0]");
        inf.readSpace();
        int v = inf.readInt(0, n - 1, "R[i][1]");
        inf.readSpace();
        int w = inf.readInt(1, 1000000000, "L[i]");
        inf.readEoln();

        ensuref(u != v, "self-loop at corridor %d: (%d, %d)", i, u, v);
        auto e = minmax(u, v);
        edgePairs.push_back(e);
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    sort(edgePairs.begin(), edgePairs.end());
    for (int i = 1; i < m; ++i) {
        ensuref(edgePairs[i] != edgePairs[i - 1],
                "duplicate corridor between %d and %d",
                edgePairs[i].first, edgePairs[i].second);
    }

    vector<char> isExit(n, 0);
    for (int i = 0; i < k; ++i) {
        int p = inf.readInt(1, n - 1, "P[i]");
        inf.readEoln();
        ensuref(!isExit[p], "duplicate exit room %d", p);
        isExit[p] = 1;
    }

    inf.readEof();

    // CHECK: graph connectivity is not required in general (only Subtask 1 is a tree)
    for (int v = 0; v < n; ++v) {
        if (!isExit[v]) {
            ensuref(static_cast<int>(adj[v].size()) >= 2,
                    "non-exit room %d has degree %d < 2",
                    v, static_cast<int>(adj[v].size()));
        }
    }

    const long long INF = (1LL << 60);
    vector<long long> d1(n, INF), d2(n, INF);
    vector<char> settled(n, 0);
    using State = pair<long long, int>;
    priority_queue<State, vector<State>, greater<State>> pq;

    for (int v = 0; v < n; ++v) {
        if (isExit[v]) {
            d1[v] = d2[v] = 0;
            pq.push({0, v});
        }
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
                if (d2[to] < INF) {
                    pq.push({d2[to], to});
                }
            } else if (cand < d2[to]) {
                d2[to] = cand;
                pq.push({d2[to], to});
            }
        }
    }

    ensuref(d2[0] <= 1000000000LL,
            "no good escape plan from room 0 with time <= 1000000000 (computed %lld)",
            d2[0]);
}
