#include <bits/stdc++.h>
using namespace std;
#define int long long
struct node {
    int a, b;
    // num - ax - b
    node subtracted_from(int num) {
        return {-a, num - b};
    }
    node operator+(const node &o) const {
        return {a + o.a, b + o.b};
    }
    int eval(int x) {
        return a * x + b;
    }
};
struct edge {
    int v, w;
};
const int MX = 1e5 + 1;
vector<edge> adj[MX], children[MX];
node nodes[MX];
vector<tuple<int, int, int>> backedges;
int seen[MX];
void dfs_pre(int u, int p) {
    seen[u] = 1;
    for(auto &e: adj[u]) {
        if(e.v == p) continue;
        if(seen[e.v]) {
            backedges.push_back({u, e.v, e.w});
        } else {
            children[u].push_back(e);
            dfs_pre(e.v, u);
        }
    }
}
void dfs(int u) {
    for(auto &e: children[u]) {
        nodes[e.v] = nodes[u].subtracted_from(e.w);
        dfs(e.v);
    }
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int N, M;
    cin >> N >> M;
    while(M--) {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
        adj[b].push_back({a, c});
    }
    dfs_pre(1, -1);
    nodes[1] = {1, 0};
    dfs(1);
    bool x_fixed = 0;
    int x = 0;
    for(auto [u, v, w]: backedges) {
        auto [a, b] = nodes[u] + nodes[v];
        // ax + b = w -> x = (w - b) / a
        if(a) {
            if((w - b) % a) {
                return !(cout << "No");
            }
            if(x_fixed && x != (w - b) / a) {
                return !(cout << "No");
            }
            x = (w - b) / a;
            x_fixed = 1;
        } else {
            if(b != w) {
                return !(cout << "No");
            }
        }
    }
    cout << "Yes\n";

    if(!x_fixed) {
        vector<int> v;
        for(int i = 1; i <= N; i++) {
            v.push_back(nodes[i].a >= 1 ? -nodes[i].b : nodes[i].b);
        }
        sort(v.begin(), v.end());
        x = v[(v.size() - 1) / 2];
    }
    for(int i = 1; i <= N; i++) {
        cout << nodes[i].eval(x) << ' ';
    }
}
