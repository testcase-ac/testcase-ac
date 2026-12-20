#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>
#include <queue>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	int a, b;
	cin >> a >> b;
	a--, b--;
	int m;
	cin >> m;
	vector<vector<int>> adj(n);
	rep(i, m) {
		int u, v;
		cin >> u >> v;
		u--, v--;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	queue<pair<int,int>> que;
	vector<bool> visited(n);
	visited[a] = true;
	for(int i: adj[a]) {
		visited[i] = true;
		que.emplace(i, 1);
	}
	while(!que.empty()) {
		auto pr = que.front();
		que.pop();
		if(pr.first == b) {
			return !(cout << pr.second);
		}
		for(int i: adj[pr.first]) {
			if(!visited[i]) {
				visited[i] = true;
				que.emplace(i, pr.second+1);
			}
		}
	}
	cout << -1;
}
