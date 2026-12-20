#include <bits/stdc++.h>
using namespace std;

const int MX = 40000, MXL = 16;
vector<pair<int, int>> adj[MX];
int dist[MX], parent[MX][MXL+1], depth[MX];
void dfs(int i, int d, int h) {
	dist[i] = d;
	depth[i] = h;
	for(auto pr: adj[i]) {
		if(dist[pr.first] == -1) {
			parent[pr.first][0] = i;
			dfs(pr.first, d+pr.second, h+1);
		}
	}
}
int lca(int u, int v) {
	if(depth[u] > depth[v]) swap(u, v);
	int diff = depth[v] - depth[u];
	for(int i=0; i<=MXL; i++) {
		if(diff&(1<<i)) v = parent[v][i];
	}
	if(u == v) return u;
	for(int i=MXL; i>=0; i--) {
		if(parent[u][i] != parent[v][i]) {
			u = parent[u][i];
			v = parent[v][i];
		}
	}
	assert(parent[u][0] == parent[v][0]);
	return parent[u][0];
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	for(int i=0; i<n-1; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		adj[u-1].push_back({v-1, w});
		adj[v-1].push_back({u-1, w});
	}
	memset(dist, -1, sizeof dist);
	dfs(0, 0, 0);
	for(int i=1; i<=MXL; i++) {
		for(int j=0; j<n; j++) {
			parent[j][i] = parent[parent[j][i-1]][i-1];
		}
	}
	int m;
	cin >> m;
	while(m--) {
		int u, v;
		cin >> u >> v;
		u--, v--;
		int l = lca(u, v);
		cout << dist[u] + dist[v] - 2*dist[l] << '\n';
	}
}
