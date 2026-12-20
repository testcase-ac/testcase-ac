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
#define MAXN 1000
#define MOD 10007

int dp[MAXN+1][10];
int main() {
	rep(i, 10) dp[1][i] = 1;
	for(int i=2; i<=MAXN; i++) {
		for(int j=0; j<10; j++) {
			int sum = 0;
			for(int k=0; k<=j; k++) sum += dp[i-1][k];
			dp[i][j] = sum % MOD;
		}
	}
	int n;
	cin >> n;
	int ans = 0;
	rep(i, 10) ans += dp[n][i];
	cout << (ans % MOD);


}
