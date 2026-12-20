#include <bits/stdc++.h>
using namespace std;
int dp[101][100001], bic[101], bit[101], wlc[101], wlt[101];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, k;
	cin >> n >> k;
	for(int i=1; i<=n; i++) {
		cin >> wlt[i] >> wlc[i] >> bit[i] >> bic[i];
	}
	for(int i=1; i<=n; i++) {
		for(int j=0; j<=k; j++) {
			if(j-bit[i] >= 0) {
				dp[i][j] = dp[i-1][j-bit[i]]+bic[i];
			}
			if(j-wlt[i] >= 0) {
				dp[i][j] = max(dp[i][j], dp[i-1][j-wlt[i]]+wlc[i]);
			}
			if(dp[i][j] == 0)
				dp[i][j] = INT_MIN;
		}
	}
	cout << dp[n][k];
}
