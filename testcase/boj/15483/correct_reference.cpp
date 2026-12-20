#include <bits/stdc++.h>
using namespace std;
#define int long long
int dp[1001][1001];
char a[2001], b[2001];
void solve() {
	string sa, sb;
	cin >> sa >> sb;
	memcpy(a+1, sa.c_str(), sa.size()+1);
	memcpy(b+1, sb.c_str(), sb.size()+1);
	int n = strlen(a+1), m = strlen(b+1);
	memset(dp, 0, sizeof dp);
	for(int i=1; i<=n; i++) {
		dp[i][0] = i;
	}
	for(int i=1; i<=m; i++) {
		dp[0][i] = i;
	}
	for(int i=1; i<=n; i++) {
		for(int j=1; j<=m; j++) {
			int &v = dp[i][j];
			v = INT_MAX;
			if(a[i] == b[j]) {
				v = min(v, dp[i-1][j-1]);
			} else {
				v = min(v, min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]})+1);
			}
		}
	}
	cout << dp[n][m] << '\n';
}
int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	solve();
}
