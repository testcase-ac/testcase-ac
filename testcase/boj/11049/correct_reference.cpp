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

#define MAXN 500
int arr[MAXN+1];
int dp[MAXN][MAXN];

int solve(int l, int r) { // [l,r] matrix
	if(dp[l][r] != -1) {
		return dp[l][r];
	}
	if(l == r)
		return 0;
	int ret = INT_MAX;
	for(int m=l; m<r; m++)
		ret = min(ret, solve(l,m)+solve(m+1,r)+arr[l]*arr[m+1]*arr[r+1]);
	dp[l][r] = ret;
	return ret;
}
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	memset(dp, -1, sizeof(dp));
	int n;
	cin >> n;
	cin >> arr[0] >> arr[1];
	rep(i, n-1) {
		cin >> arr[2+i] >> arr[2+i];
	}
	cout << solve(0, n-1);
}
