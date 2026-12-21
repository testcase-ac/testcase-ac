#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MX = 2501;
struct edge {
    int v, w;
};
struct elem {
    int v, c, w;
    bool operator<(const elem &rhs) const {
        return w > rhs.w;
    }
};
int cost[MX], dist[MX][MX], N, M;
vector<edge> adj[MX];
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    cin >> N >> M;
    for(int i = 1; i <= N; i++) {
        cin >> cost[i];
    }
    for(int i = 0; i < M; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    memset(dist, 0x3f, sizeof(dist));
    dist[1][cost[1]] = 0;
    priority_queue<elem> pq;
    pq.push({1, cost[1], 0});
    while(!pq.empty()) {
        auto [u, c, w] = pq.top();
        pq.pop();
        if(w > dist[u][c]) {
            continue;
        }
        for(auto [ev, ew]: adj[u]) {
            int nc = min(c, cost[ev]);
            int nw = w + ew * c;
            if(nw < dist[ev][nc]) {
                dist[ev][nc] = nw;
                pq.push({ev, nc, nw});
            }
        }
    }
    cout << *min_element(dist[N], dist[N] + MX);
}
