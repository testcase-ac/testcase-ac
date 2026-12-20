#include <bits/stdc++.h>
using namespace std;
int dist[101][101];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, m;
	cin >> n >> m;
	memset(dist, 0x3f, sizeof dist);
	for(int i=1; i<=n; i++) {
		dist[i][i] = 0;
	}
	while(m--) {
		int u, v, w;
		cin >> u >> v >> w;
		dist[u][v] = min(dist[u][v], w);
	}
	for(int k=1; k<=n; k++) {
		for(int i=1; i<=n; i++) {
			for(int j=1; j<=n; j++) {
				dist[i][j] = min(dist[i][j], dist[i][k]+dist[k][j]);
			}
		}
	}
	for(int i=1; i<=n; i++) {
		for(int j=1; j<=n; j++) {
			cout << (dist[i][j] == 0x3f3f3f3f ? 0 : dist[i][j]) << ' ';
		}
		cout << '\n';
	}
}
