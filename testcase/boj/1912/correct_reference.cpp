#include <iostream>
#include <stdio.h>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	vector<int> dp(n), arr(n);
	rep(i, n) cin >> arr[i];
	dp[0] = arr[0];
	for(int i=1; i<n; i++) {
		dp[i] = max(dp[i-1] + arr[i], arr[i]);
	}
	int m = dp[0];
	for(int i=1; i<n; i++) {
		m = max(m, dp[i]);
	}
	cout << m;
}
