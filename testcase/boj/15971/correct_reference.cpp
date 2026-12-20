#include <bits/stdc++.h>
using namespace std;
const int MX = 1e5+2;
int dist[MX], mxd[MX];
struct Path {
	int v, w;
	bool operator<(const Path &p) const {
		return w > p.w;
	}
};
vector<Path> adj[MX];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, a, b;
	cin >> n >> a >> b;
	for(int i=0; i<n-1; i++) {
		int x, y, d;
		cin >> x >> y >> d;
		adj[x].push_back({y,d});
		adj[y].push_back({x,d});
	}
	memset(dist, 0x3f, sizeof dist);
	dist[a] = 0;
	priority_queue<Path> pq;
	pq.push({a, 0});
	while(!pq.empty()) {
		int v = pq.top().v, w = pq.top().w;
		pq.pop();
		if(dist[v] < w) continue;
		for(auto a: adj[v]) {
			if(w+a.w < dist[a.v]) {
				dist[a.v] = w+a.w;
				mxd[a.v] = max(mxd[v], a.w);
				pq.push({a.v, dist[a.v]});
			}
		}
	}
	cout << dist[b]-mxd[b];
}
