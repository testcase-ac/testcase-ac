#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define pii pair<int,int>
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;

#define MAXN 1000
int dp[1001];
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	dp[1] = dp[3] = dp[4] = 0; // first player win
	dp[2] = 1; // second player win
	for(int i=5; i<=n; i++) {
		if(dp[i-1] || dp[i-3] || dp[i-4])
			dp[i] = 0;
		else dp[i] = 1;
	}
	cout << (dp[n] ? "CY" : "SK");

}
