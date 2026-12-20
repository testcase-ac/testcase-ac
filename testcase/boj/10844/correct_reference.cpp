#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>

#define MOD 1000000000
#define ll long long
#define rep(i, n) for(int i=0;i<n;i++)
#define sz(x) (int)(x).size()

using namespace std;

int main() {
	int n;
	cin >> n;
	ll dp[n+1][10]; memset(dp, 0, sizeof(dp));  // dp[i][j]: count of stair number with i digit and start with j
	for(int i=0; i<10; i++) {
		dp[1][i] = 1;
	}
	for(int i=2; i<=n; i++) {
		dp[i][0] = dp[i-1][1];
		dp[i][9] = dp[i-1][8];
		for(int j=1; j<9; j++) {
			dp[i][j] = dp[i-1][j-1] + dp[i-1][j+1];
			dp[i][j] %= MOD;
		}
	}
	ll sum = 0;
	for(int i=1; i<=9; i++) {
		sum += dp[n][i];
	}
	cout << (sum % MOD);


}
