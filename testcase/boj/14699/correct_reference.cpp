#include <bits/stdc++.h>
using namespace std;
#define MX 5000
int n, m;
vector<int> adj[MX];
int height[MX], ans[MX], nodes[MX];

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	cin >> n >> m;
	for(int i=0; i<n; i++) {
		cin >> height[i];
	}
	while(m--) {
		int u, v;
		cin >> u >> v;
		adj[u-1].push_back(v-1);
		adj[v-1].push_back(u-1);
	}
	for(int i=0; i<n; i++)
		nodes[i] = i;
	sort(nodes, nodes+n, [&](int i, int j){return height[i]>height[j];});
	for(int i=0; i<n; i++) {
		int mx = 0;
		for(int a: adj[nodes[i]]) {
			if(height[a] < height[nodes[i]]) continue;
			mx = max(mx, ans[a]);
		}
		ans[nodes[i]] = mx+1;
	}
	for(int i=0; i<n; i++) {
		cout << ans[i] << '\n';
	}
}
