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

ll dp[91][2];  //dp[i][j]: j로 끝나는 i자리 이친수의 갯수

int main() {
	dp[1][1] = 1;
	for(int i=2;i<=90;i++) {
		dp[i][0] = dp[i-1][0] + dp[i-1][1];
		dp[i][1] = dp[i-1][0];
	}
	int n;
	cin >> n;
	cout << (dp[n][0] + dp[n][1]);
}
