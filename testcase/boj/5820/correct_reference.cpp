#include <bits/stdc++.h>
using namespace std;
struct Path {int u,w;};
const int MX = 2e5+2, MXK = 1e6+2, INF = 0x3f3f3f3f;
vector<Path> adj[MX];
bool iscent[MX];
int seen[MX], dp[MX], n, k, ans = INF;
struct MyMap {
	int arr[MXK];
	vector<int> wrote;
	MyMap() {
		memset(arr, 0x3f, sizeof arr);
	}
	void clear() {
		for(int i: wrote)
			arr[i] = INF;
		wrote.clear();
	}
	int& operator[](int i) {
		if(arr[i] == INF)
			wrote.push_back(i);
		return arr[i];
	}
};
MyMap dist;
vector<pair<int, int>> toadd;

int dfs1(int i) {
	seen[i] = 1;
	dp[i] = 1;
	for(auto& a: adj[i]) {
		if(!seen[a.u] && !iscent[a.u])
			dp[i] += dfs1(a.u);
	}
	return dp[i];
}
void dfs2(int i, int d, int c) {
	seen[i] = 2;
	if(d > k) return;
	toadd.push_back({d, c});
	ans = min(ans,dist[k-d]+c);
	for(auto& a: adj[i]) {
		if(seen[a.u] != 2 && !iscent[a.u])
			dfs2(a.u, d+a.w, c+1);
	}
}
int getcent(int i) {
	int total = dfs1(i);
	while(1) {
		int nxt = -1;
		for(auto& a: adj[i]) {
			if(!iscent[a.u] && dp[a.u] > total/2) {
				nxt = a.u;
				break;
			}
		}
		if(nxt == -1)
			return i;
		dp[i] -= dp[nxt];
		dp[nxt] += dp[i];
		i = nxt;
	}
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	cin >> n >> k;
	for(int i=0; i<n-1; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		adj[u].push_back({v,w});
		adj[v].push_back({u,w});
	}
	queue<int> que({0});
	while(!que.empty()) {
		int s = que.size();
		memset(seen, 0, sizeof seen);
		while(s--) {
			int i = que.front();
			que.pop();
			i = getcent(i);
			iscent[i] = 1;
			seen[i] = 2;
			dist.clear();
			dist[0] = 0;
			for(auto& a: adj[i]) {
				if(iscent[a.u]) continue;
				toadd.clear();
				dfs2(a.u, a.w, 1);
				for(auto& pr: toadd) {
					dist[pr.first] = min(dist[pr.first], pr.second);
				}
				que.push(a.u);
			}
		}
	}
	cout << (ans == INF ? -1 : ans);
}
