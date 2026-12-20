#include <iostream>
#include <stdio.h>
#include <vector>
#include <algorithm>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	vector<ll> dp(n+1), arr(n+1);
	rep(i, n) cin >> arr[i+1];
	if(n == 1) {
		cout << arr[1];
		return 0;
	} else if (n == 2) {
		cout << (arr[1] + arr[2]);
		return 0;
	}
	dp[0] = 0;
	dp[1] = arr[1];
	dp[2] = arr[1] + arr[2];
	for(int i=3; i<=n; i++) {
		dp[i] = max(max(dp[i-2], dp[i-3]+arr[i-1]) + arr[i], dp[i-1]);
	}
	cout << dp[n];
}
