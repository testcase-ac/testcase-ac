#include <bits/stdc++.h>
using namespace std;
vector<int> adj[1001];
bool seen[1001];
void dfs(int i) {
	if(seen[i]) return;
	seen[i] = 1;
	cout << i << ' ';
	for(int a: adj[i])
		dfs(a);
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, m, k;
	cin >> n >> m >> k;
	while(m--) {
		int a, b;
		cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	for(int i=1; i<=n; i++)
		sort(adj[i].begin(), adj[i].end());
	dfs(k);
	cout << '\n';
	memset(seen, 0, sizeof seen);
	seen[k] = 1;
	queue<int> que;
	que.push(k);
	while(!que.empty()) {
		int t = que.front();
		que.pop();
		cout << t << ' ';
		for(int a: adj[t]) {
			if(!seen[a]) {
				seen[a] = 1;
				que.push(a);
			}
		}
	}
}
