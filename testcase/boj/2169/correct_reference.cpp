#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n,m;
	cin >> n >> m;
	int arr[n][m], dp[n][m];
	rep(i,n) rep(j,m) cin >> arr[i][j];
	set0(dp);
	dp[0][0] = arr[0][0];
	for(int i=1; i<m; i++)
		dp[0][i] = dp[0][i-1] + arr[0][i];
	for(int i=1;i<n;i++) {
		int dp2[m], dp3[m];
		dp2[0] = dp[i-1][0] + arr[i][0];
		for(int j=1; j<m; j++)
			dp2[j] = max(dp[i-1][j], dp2[j-1]) + arr[i][j];
		dp3[m-1] = dp[i-1][m-1] + arr[i][m-1];
		for(int j=m-2; j>=0; j--)
			dp3[j] = max(dp[i-1][j], dp3[j+1]) + arr[i][j];
		rep(j, m)
			dp[i][j] = (j == m-1 ? dp2[j] : max(dp2[j], dp3[j]));
	}
	cout << dp[n-1][m-1];
}
