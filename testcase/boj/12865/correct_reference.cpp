#include <bits/stdc++.h>
using namespace std;
int dp[101][100001];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, k;
	cin >> n >> k;
	for(int i=1; i<=n; i++) {
		int w, v;
		cin >> w >> v;
		for(int j=1; j<=k; j++) {
			dp[i][j] = dp[i-1][j];
			if(j >= w)
				dp[i][j] = max(dp[i][j], dp[i-1][j-w]+v);
		}
	}
	cout << dp[n][k];
}
