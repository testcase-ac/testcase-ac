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
int n, m;
#define MAXN 40
int dp[MAXN+1];

int main() {
	cin >> n >> m;
	dp[0] = 1;
	dp[1] = 1;
	dp[2] = 2;
	for(int i=3; i<=MAXN; i++)
		dp[i] = dp[i-1]+dp[i-2];
	int ans = 1;
	int last = 1;
	rep(i, m) {
		int inp;
		cin >> inp;
		ans *= dp[inp-last];
		last = inp+1;
	}
	ans *= dp[n-last+1];
	cout << ans;
}
