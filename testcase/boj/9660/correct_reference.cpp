#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	/*
	int dp[100] = {};
	dp[1] = dp[3] = dp[4] = 1;
	for(int i=5; i<100; i++) {
		if(!dp[i-1] || !dp[i-3] || !dp[i-4])
			dp[i] = 1;
	}
	for(int i=1; i<100; i++) {
		cout << dp[i];
	}
	*/
	long long n;
	cin >> n;
	n = (n-1)%7;
	cout << (n == 1 || n == 6 ? "CY" : "SK");
}
