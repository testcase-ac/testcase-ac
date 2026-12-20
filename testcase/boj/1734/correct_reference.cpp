#include <bits/stdc++.h>
using namespace std;
const int MX = 100001;
vector<int> adj[MX];
vector<int> children[MX];

int in[MX], out[MX], low[MX], par[MX], height[MX], ind = 1;

void dfs(int u, int p) {
    low[u] = in[u] = ind++;
    for(int a: adj[u]) {
        if(a == p) continue;
        if(in[a]) {
            low[u] = min(low[u], in[a]);
        } else {
            par[a] = u;
            height[a] = height[u] + 1;
            children[u].push_back(a);
            dfs(a, u);
            low[u] = min(low[u], low[a]);
        }
    }
    out[u] = ind++;
}
bool is_in_subtree(int up, int down) {
    return in[up] <= in[down] && out[down] <= out[up];
}
int find_desc(int up, int down) {
    auto it = upper_bound(children[up].begin(), children[up].end(), down, [](int a, int b) {
        return in[a] < in[b];
    });
    return *(it - 1);
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int N, E;
    cin >> N >> E;
    while(E--) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    height[1] = 1;
    dfs(1, 0);
    for(int i = 1; i <= N; i++) {
        sort(children[i].begin(), children[i].end(), [&i](int a, int b) {
            return in[a] < in[b];
        });
    }
    int q;
    cin >> q;
    while(q--) {
        int t;
        cin >> t;
        if(t == 1) {
            int a, b, g1, g2;
            cin >> a >> b >> g1 >> g2;
            if(height[g1] > height[g2])
                swap(g1, g2);
            bool a_at_parent = !is_in_subtree(g2, a);
            bool b_at_parent = !is_in_subtree(g2, b);
            if(height[g1] + 1 != height[g2]) {
                cout << "yes\n";
            } else if(a_at_parent && b_at_parent) {
                cout << "yes\n";
            } else if(a_at_parent || b_at_parent) {
                cout << (low[g2] < in[g2] ? "yes\n" : "no\n");
            } else {
                cout << "yes\n";
            }

        } else {
            int a, b, c;
            cin >> a >> b >> c;
            bool a_at_parent = !is_in_subtree(c, a);
            bool b_at_parent = !is_in_subtree(c, b);
            if((a_at_parent || low[find_desc(c, a)] < in[c]) && (b_at_parent || low[find_desc(c, b)] < in[c])) {
                cout << "yes\n";
            } else if(!a_at_parent && !b_at_parent && find_desc(c, a) == find_desc(c, b)) {
                cout << "yes\n";
            } else {
                cout << "no\n";
            }
        }
    }
}
