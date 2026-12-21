#include <bits/stdc++.h>
using namespace std;
const int INF = 0x3f3f3f3f, MX = 100001;

struct dist_elem {
    int fst, snd;
    bool apply(int v) {
        if(v >= snd) {
            return 0;
        }
        snd = v;
        if(fst > snd) {
            swap(fst, snd);
        }
        return 1;
    }
};
struct elem {
    int v, w;
    bool operator<(const elem &e) const {
        return w > e.w;
    }
};
dist_elem dist[MX];
vector<pair<int, int>> adj[MX];
bool seen[MX];
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int N, M, K;
    cin >> N >> M >> K;
    for(int i = 0; i < M; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    memset(dist, 0x3f, sizeof dist);
    priority_queue<elem> pq;
    for(int i = 0; i < K; i++) {
        int u;
        cin >> u;
        dist[u] = {0, 0};
        pq.push({u, 0});
    }
    while(!pq.empty()) {
        auto [v, w] = pq.top();
        pq.pop();
        if(seen[v]) {
            continue;
        }
        seen[v] = 1;
        for(auto [ev, ew]: adj[v]) {
            if(dist[ev].apply(w + ew) && dist[ev].snd < INF) {
                pq.push({ev, dist[ev].snd});
                // printf("at v = %d, relaxed %d to %d - %d\n", v, ev, dist[ev].fst, dist[ev].snd);
            }
        }
    }
    cout << dist[0].snd;
}
