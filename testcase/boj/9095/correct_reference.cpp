#include <iostream>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int dp[11];

int main() {
	int T, inp;
	cin >> T;
	dp[1] = 1;
	dp[2] = 2;
	dp[3] = 4;
	for(int i=4; i<11; i++) {
		dp[i] = (dp[i-1]+ dp[i-2] + dp[i-3]);
	}
	while(T--) {
		cin >> inp;
		cout << dp[inp] << '\n';
	}
}
