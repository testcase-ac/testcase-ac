#include <bits/stdc++.h>
using namespace std;
const int MX = 1e6+2;
vector<int> adj[MX];
int dp[MX][2];
void dfs(int i) {
	dp[i][1] = 1;
	for(int a: adj[i]) {
		if(!dp[a][1]) {
			dfs(a);
			dp[i][0] += dp[a][1];
			dp[i][1] += min(dp[a][0], dp[a][1]);
		}
	}
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	for(int i=0; i<n-1; i++) {
		int a, b;
		cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	dfs(1);
	cout << min(dp[1][0], dp[1][1]);
}
