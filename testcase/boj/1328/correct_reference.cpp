#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n';
using namespace std;

ll dp[101][101];
ll factorial[101];
ll nCr[101][101];

inline ll mulmod(ll a, ll b, ll c) {
	return (((a*b)%MOD)*c)%MOD;
}
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int N, L, R;
	cin >> N >> L >> R;
	if(N == 1) return !(cout << 1);
	for(int i=1; i<N; i++) {
		nCr[i][0] = nCr[i][i] = 1;
		for(int j=1; j<i; j++) {
			nCr[i][j] = (nCr[i-1][j-1] + nCr[i-1][j]) % MOD;
		}
	}
	factorial[0] = factorial[1] = 1;
	for(int i=2; i<=N; i++) factorial[i] = (factorial[i-1]*i)%MOD;
	dp[1][1] = 1;
	rep(i, N) dp[0][i] = 1;
	for(int n=2; n<N; n++) {
		for(int l=1; l<=n; l++) {
			for(int i=l; i<=n; i++){
				dp[n][l] += mulmod(dp[i-1][l-1],nCr[n-1][i-1],factorial[n-i]);
				dp[n][l] %= MOD;
			}
		}
	}
	ll ans = 0;
	for(int i=L; i<=N-R+1; i++) {
		ll mul = mulmod(dp[i-1][L-1], dp[N-i][R-1], nCr[N-1][i-1]);
		ans += mul;
	}
	cout << ans % MOD;
}
