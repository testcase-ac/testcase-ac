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
int dp[MAXN+1];
/*			
(two hor)a1 a2 (a1+b1+c1)
(one ver)b1 b2 (a2+b2+c2)
(one box)c1 c2 (a1+b1+c1)

a b 2a+b
*/
int main() {
	dp[1] = 1;
	dp[2] = 3;
	for(int i=3;i<=MAXN;i++) {
		dp[i] = (dp[i-1] + dp[i-2] * 2) % MOD;
	}
	int n;
	cin >> n;
	cout << dp[n];
}
