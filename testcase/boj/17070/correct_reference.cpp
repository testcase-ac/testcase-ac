#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll dp[20][20][3], arr[20][20];
bool ok(int i, int j, int k) {
	switch(k) {
		case 0: return !arr[i][j+1];
		case 2: return !arr[i+1][j];
		case 1: return !arr[i][j+1] && !arr[i+1][j] && !arr[i+1][j+1];
	}
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	for(int i=1; i<=n; i++) {
		for(int j=1; j<=n; j++) {
			cin >> arr[i][j];
		}
	}
	dp[1][1][0] = 1;
	for(int i=1; i<=n; i++) {
		for(int j=1; j<=n; j++) {
			for(int k=0; k<3; k++)
				if(!ok(i, j, k))
					dp[i][j][k] = 0;
			dp[i][j+1][0] += dp[i][j][0];
			dp[i][j+1][1] += dp[i][j][0];
			dp[i+1][j+1][0] += dp[i][j][1];
			dp[i+1][j+1][1] += dp[i][j][1];
			dp[i+1][j+1][2] += dp[i][j][1];
			dp[i+1][j][1] += dp[i][j][2];
			dp[i+1][j][2] += dp[i][j][2];
		}
	}
	cout << dp[n-1][n][2] + dp[n-1][n-1][1] + dp[n][n-1][0];
}
