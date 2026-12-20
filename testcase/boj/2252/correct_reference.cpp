#include <iostream>
#include <algorithm>
#include <vector>

#define rep(i, n) for(int i=0; i<(n); i++)

using namespace std;
vector<vector<int>> adj;
vector<int> revans, visitstate;
void dfs(int node) {
	visitstate[node] = 1;
	for(int a: adj[node]) {
		if(!visitstate[a])
			dfs(a);
	}
	revans.push_back(node);
}

int main() {
	int n, m;
	cin >> n >> m;
	adj.resize(n);
	visitstate.resize(n);
	rep(i, m) {
		int u, v;
		cin >> u >> v;
		u--, v--;
		adj[u].push_back(v);
	}
	rep(i, n) {
		if(!visitstate[i]) {
			dfs(i);
		}
	}
	reverse(revans.begin(), revans.end());
	for(int i: revans) {
		cout << i+1 << ' ';
	}
}
