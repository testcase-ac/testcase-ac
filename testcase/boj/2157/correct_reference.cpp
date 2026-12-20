#include <bits/stdc++.h>
using namespace std;

int edge[301][301], dp[301][301];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, m, t;
	cin >> n >> m >> t;
	while(t--) {
		int a, b, c;
		cin >> a >> b >> c;
		if(a > b) continue;
		edge[a][b] = max(edge[a][b], c);
	}
	memset(dp, -1, sizeof dp);
	dp[1][n] = 0;
	for(int i=2; i<=m; i++) {
		for(int j=1; j<=n; j++) {
			for(int k=j+1; k<=n; k++) {
				if(!edge[j][k] || dp[i-1][k] == -1) continue;
				dp[i][j] = max(dp[i][j], edge[j][k] + dp[i-1][k]);
			}
		}
	}
	int ans = 0;
	for(int i=2; i<=m; i++) {
		ans = max(ans, dp[i][1]);
	}
	cout << ans;
}
