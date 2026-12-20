#include <bits/stdc++.h>
using namespace std;
vector<int> adj[10001];
int w[10001], seen[10001];
int dfs(int i) {
	if(seen[i]) return INT_MAX;
	seen[i] = 1;
	int ret = w[i];
	for(int t: adj[i]) {
		ret = min(ret, dfs(t));
	}
	return ret;
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, m, k;
	cin >> n >> m >> k;
	for(int i=1; i<=n; i++) {
		cin >> w[i];
	}
	while(m--) {
		int u, v;
		cin >> u >> v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	int ans = 0;
	for(int i=1; i<=n; i++) {
		if(!seen[i]) {
			ans += dfs(i);
		}
	}
	if(ans > k)
		cout << "Oh no";
	else
		cout << ans;
}
