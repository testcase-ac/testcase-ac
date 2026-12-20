#include <bits/stdc++.h>
using namespace std;
#define int long long

vector<int> adj[300001];
int dist[300001];
int32_t main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int n, m, k, x;
    cin >> n >> m >> k >> x;
    for(int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
    }
    memset(dist, 0x3f, sizeof(dist));
    dist[x] = 0;
    // find distance with queue
    queue<int> que;
    que.push(x);
    bool has = 0;
    while(que.size()) {
        int s = que.size();
        while(s--) {
            int u = que.front();
            que.pop();
            for(int v: adj[u]) {
                if(dist[v] > dist[u] + 1) {
                    dist[v] = dist[u] + 1;
                    if(dist[u] + 1 == k) {
                        has = 1;
                    }
                    que.push(v);
                }
            }
        }
    }
    if(has) {
        for(int i = 1; i <= n; i++) {
            if(dist[i] == k) {
                cout << i << '\n';
            }
        }
    } else {
        cout << -1;
    }
}
