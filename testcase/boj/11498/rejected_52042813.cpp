#include <bits/stdc++.h>
using namespace std;
const int MX = 100001;

vector<int> find_path(vector<vector<int>>& adj, int st, int ed) {
    vector<int> path;
    vector<int> prev(adj.size(), -1);
    queue<int> q;
    q.push(st);
    while(!q.empty()) {
        int cur = q.front();
        q.pop();
        for(int nxt: adj[cur]) {
            if(prev[nxt] == -1) {
                prev[nxt] = cur;
                q.push(nxt);
            }
        }
    }
    if(prev[ed] == -1) return path;
    for(int i = ed; i != st; i = prev[i]) {
        path.push_back(i);
    }
    reverse(path.begin(), path.end());
    return path;
}

struct SCC {
    int N;
    vector<vector<int>> adj, adjt, cc;
    vector<int> stk, cc_num, par;
    vector<char> seen;
    SCC(int v) : N(v), adj(v + 1), adjt(v + 1), cc_num(v + 1), par(v + 1), seen(v + 1) {}
    void add_edge(int a, int b) {
        adj[a].push_back(b);
        adjt[b].push_back(a);
    }
    void dfs1(int i) {
        seen[i] = 1;
        for(int a: adj[i]) {
            if(!seen[a]) {
                dfs1(a);
            }
        }
        stk.push_back(i);
    }
    void dfs2(int i) {
        seen[i] = 1;
        cc.back().push_back(i);
        cc_num[i] = cc.size();
        // printf("at i = %d, cc_num = %d\n", i, cc_num[i]);
        for(int a: adjt[i]) {
            if(!seen[a]) {
                par[a] = i;
                dfs2(a);
            }
        }
    }
    void find_scc() {
        for(int i = 1; i <= N; i++)
            if(!seen[i])
                dfs1(i);
        fill(seen.begin(), seen.end(), 0);
        while(!stk.empty()) {
            int i = stk.back();
            stk.pop_back();
            if(!seen[i]) {
                cc.emplace_back();
                dfs2(i);
            }
        }
    }

    vector<int> solve() {
        find_scc();
        for(auto& v: cc) {
            for(int t: v) {
                int trev = t + N / 2;
                if(cc_num[t] == cc_num[trev]) {
                    vector<int> path = find_path(adj, t, trev);
                    vector<int> last_seen(N + 1, -1), result;
                    for(auto& k: path) {
                        if(k > N)
                            k -= N;
                    }
                    for(int i = 0; i < path.size(); i++) {
                        if(path[i] > N / 2)
                            path[i] -= N / 2;
                        if(last_seen[path[i]] != -1) {
                            int dist = i - last_seen[path[i]];
                            if(dist & 1) {
                                // printf("return at 1\n");
                                return vector<int>(path.begin() + last_seen[path[i]], path.begin() + i);
                            }
                        } else {
                            result.push_back(path[i]);
                        }
                        last_seen[path[i]] = i;
                    }
                    // printf("return at 2\n");
                    return result;
                }
            }
        }
        return {};
    }
};
void solve() {
    int N, M;
    cin >> N >> M;
    SCC scc(2 * N);
    for(int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        scc.add_edge(a, N + b);
        scc.add_edge(N + a, b);
    }
    auto v = scc.solve();
    if(v.empty()) {
        cout << "-1\n";
    } else {
        cout << "1\n"
             << v.size() << '\n';
        for(int i = 0; i < v.size(); i++) {
            cout << v[i] << '\n';
        }
    }
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int T;
    cin >> T;
    while(T--)
        solve();
}