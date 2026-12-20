#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define pii pair<int,int>
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;

#define MAXN 2000
int dp[MAXN+1][MAXN+1], leftc[MAXN+1], rightc[MAXN+1];

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	memset(dp, 0, sizeof(dp));
	for(int i=n; i>0; i--) cin >> leftc[i];
	for(int i=n; i>0; i--) cin >> rightc[i];
	for(int i=1; i<=n; i++) {
		for(int j=1; j<=n; j++) {
			dp[i][j] = max(dp[i-1][j], dp[i-1][j-1]);
			if(leftc[i] > rightc[j]) dp[i][j] = max(dp[i][j], dp[i][j-1]+rightc[j]);
		}
	}
	cout << dp[n][n];
}
