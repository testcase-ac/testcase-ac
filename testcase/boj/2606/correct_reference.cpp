#include <iostream>
#include <stdio.h>
#include <vector>
#include <stack>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;
vector<vector<int>> adj;
vector<bool> visited;
int visitcnt;
void dfs(int node) {
	for(int n: adj[node]) {
		if(!visited[n]) {
			visitcnt++;
			visited[n] = true;
			dfs(n);
		}
	}
}

int main() {
	int n, m, t1, t2;
	cin >> n >> m;
	adj.resize(n);
	visited.resize(n);
	rep(i, m) {
		cin >> t1 >> t2;
		t1--; t2--;
		adj[t1].push_back(t2);
		adj[t2].push_back(t1);
	}
	visited[0] = true;
	dfs(0);
	cout << visitcnt;


}
