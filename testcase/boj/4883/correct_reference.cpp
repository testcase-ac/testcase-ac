#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int tc = 0;
	while(++tc) {
		int n;
		cin >> n;
		if(!n) break;
		int a[3], dp[2][3];
		rep(j,3) cin >> a[j];
		dp[0][0] = MOD, dp[0][1] = a[1], dp[0][2] = a[1]+a[2];
		int curr, prev;
		for(int i=1; i<n; i++) {
			rep(j,3) cin >> a[j];
			curr = i&1, prev = curr^1;
			dp[curr][0] = min(dp[prev][0], dp[prev][1]) + a[0];
			dp[curr][1] = min({dp[prev][0], dp[prev][1], dp[prev][2], dp[curr][0]})+a[1];
			dp[curr][2] = min({dp[prev][1], dp[prev][2], dp[curr][1]}) + a[2];
		}
		cout << tc << ". " << dp[curr][1] << '\n';
	}
}
