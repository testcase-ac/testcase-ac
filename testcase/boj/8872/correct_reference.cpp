#include <bits/stdc++.h>
using namespace std;
const int MX = 1e5;
vector<pair<int, int>> adj[MX];
int seen[MX], prv[MX], prvw[MX], mxat, mxdist, maxmx;
vector<int> vec;
void dfs(int i, int p, int d) {
	seen[i] = 1;
	if(d > mxdist) {
		mxdist = d;
		mxat = i;
	}
	for(auto [u, w]: adj[i]) {
		if(u == p) continue;
		prv[u] = i;
		prvw[u] = w;
		dfs(u, i, d+w);
	}
}
int farthest(int s) {
	mxdist = -1;
	prv[s] = -1;
	dfs(s, -1, 0);
	return mxat;
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, m, l;
	cin >> n >> m >> l;
	for(int i=0; i<m; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		adj[u].push_back({v, w});
		adj[v].push_back({u, w});
	}
	for(int i=0; i<n; i++) {
		if(!seen[i]) {
			int t = farthest(i);
			int f = farthest(t);
			int hd = 0;
			maxmx = max(maxmx, mxdist);
			while(1) {
				if((hd+prvw[f])*2 >= mxdist) {
					vec.push_back(min(mxdist-hd, hd+prvw[f]));
					break;
				}
				hd += prvw[f];
				f = prv[f];
			}
		}
	}
	sort(vec.begin(), vec.end(), greater<int>());
	if(vec.size() >= 2) {
		maxmx = max(maxmx, vec[0]+vec[1]+l);
	}
	if(vec.size() >= 3) {
		maxmx = max(maxmx, vec[1]+vec[2]+2*l);
	}
	cout << maxmx;
}
