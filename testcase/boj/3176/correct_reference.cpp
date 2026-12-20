#include <bits/stdc++.h>
using namespace std;

const int MX = 100007;
vector<pair<int, int>> adj[MX];

pair<int, int> table[MX][20];
int height[MX], par[MX][20];

void dfs(int i, int d) {
	height[i] = d;
	for(auto pr: adj[i]) {
		if(!height[pr.first]) {
			table[pr.first][0] = {pr.second, pr.second};
			par[pr.first][0] = i;
			dfs(pr.first, d+1);
		}
	}
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	for(int i=0; i<n-1; i++) {
		int a, b, w;
		cin >> a >> b >> w;
		a--, b--;
		adj[a].push_back({b, w});
		adj[b].push_back({a, w});
	}
	table[0][0] = {INT_MAX, 0};
	dfs(0, 1);
	for(int d=1; d<=19; d++) {
		for(int i=0; i<n; i++) {
			table[i][d] = table[i][d-1];
			table[i][d].first = min(table[i][d].first, table[par[i][d-1]][d-1].first);
			table[i][d].second = max(table[i][d].second, table[par[i][d-1]][d-1].second);
			par[i][d] = par[par[i][d-1]][d-1];
		}
	}
	int k;
	cin >> k;
	while(k--) {
		int a, b;
		cin >> a >> b;
		a--, b--;
		int mn = INT_MAX, mx = 0;
		if(height[a] > height[b])
			swap(a, b);
		int diff = height[b] - height[a];
		for(int i=0;diff;i++,diff/=2) {
			if(diff&1) {
				mn = min(mn, table[b][i].first);
				mx = max(mx, table[b][i].second);
				b = par[b][i];
			}
		}
		assert(height[a] == height[b]);
		if(a != b) {
			for(int d=19; d>=0; d--) {
				if(par[a][d] != par[b][d]) {
					mn = min({mn, table[a][d].first, table[b][d].first});
					mx = max({mx, table[a][d].second, table[b][d].second});
					a = par[a][d];
					b = par[b][d];
				}
			}
			mn = min({mn, table[a][0].first, table[b][0].first});
			mx = max({mx, table[a][0].second, table[b][0].second});
			a = par[a][0];
			b = par[b][0];
		}
		cout << mn << ' ' << mx << '\n';
	}

}
