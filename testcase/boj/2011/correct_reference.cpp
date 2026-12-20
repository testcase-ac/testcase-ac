#include <bits/stdc++.h>
using namespace std;
const int MX = 5005, MOD = 1000000;
int dp[MX];
char arr[MX];
bool ok(char a) {
	return a != '0';
}
bool ok(char a, char b) {
	return a == '1' || (a == '2' && b <= '6');
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	cin >> arr;
	int n = strlen(arr);
	dp[0] = ok(arr[0]);
	for(int i=1; i<n; i++) {
		if(ok(arr[i]))
			dp[i] += dp[i-1];
		if(ok(arr[i-1], arr[i]))
			dp[i] += (i == 1 ? 1 : dp[i-2]);
		dp[i] %= MOD;
	}
	cout << dp[n-1];
}
