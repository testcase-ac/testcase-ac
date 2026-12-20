#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MX = 1e5+2;
struct edge {
	int v, w;
	bool operator< (const edge &e) const {
		return w < e.w;
	}
};
vector<edge> adj[MX];
int val[MX], ans[MX];
vector<edge> stk = {{1, 0}};
void dfs(int i, int p) {
	edge tmp = {0, stk.back().w - val[i]};
	ans[i] = lower_bound(stk.begin(), stk.end(), tmp)->v;
	for(auto [v, w]: adj[i]) {
		if(v == p) continue;
		stk.push_back({v, stk.back().w+w}); // error: i ->v
		dfs(v, i);
		stk.pop_back();
	}
}
int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	for(int i=1; i<=n; i++) {
		cin >> val[i];
	}
	for(int i=0; i<n-1; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		adj[u].push_back({v, w});
		adj[v].push_back({u, w});
	}
	dfs(1, 0);
	for(int i=1; i<=n; i++) {
		cout << ans[i] << '\n';
	}
}
