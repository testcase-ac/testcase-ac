#include <bits/stdc++.h>
#define rep(i,n) for(int i=0; i<(n); i++)
using namespace std;

int dp[101][51];
int arr[101];
int n, m;
int solve(int num, int seg) {
	if(seg <= 0) return 0;
	if(dp[num][seg] != -1) return dp[num][seg];
	int ret = INT_MIN;
	int lb = n - num, ub = n-(seg-1)*2;
	for(int i=lb; i<ub; i++) { 
		int sum = 0;
		for(int j=i; j<ub; j++) {
			sum += arr[j];
			ret = max(ret, sum + solve(n-j-2, seg-1));
		}
	}
	dp[num][seg] = ret;
	return ret;
}

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	cin >> n >> m;
	memset(dp, -1, sizeof(dp));
	rep(i,n) cin >> arr[i];
	cout << solve(n,m);
}
