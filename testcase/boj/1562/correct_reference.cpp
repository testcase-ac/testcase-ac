#include <bits/stdc++.h>
#define MOD 1000000000
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n';
#define addmod(a, b) a = (((a) + (b)) % MOD)

using namespace std;
ll dp[101][4][10];
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	for(int i=1; i<=8; i++) dp[1][0][i] = 1;
	dp[1][2][9] = 1;
	for(int i=1; i<n; i++) {
		for(int j=0; j<4; j++) {
			addmod(dp[i+1][j|1][0], dp[i][j][1]);
			addmod(dp[i+1][j|2][9], dp[i][j][8]);
			for(int k=1; k<=8; k++) {
				addmod(dp[i+1][j][k], (dp[i][j][k-1] + dp[i][j][k+1]));
			}			
		}
	}
	ll ans = 0;
	rep(i,10) ans += dp[n][3][i];
	cout << ans%MOD;
}
