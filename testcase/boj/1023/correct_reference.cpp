#include <bits/stdc++.h>
using namespace std;
#define int long long
int dp[51][51][101];
int f(int i, int j, int k) {
	if(!(0 <= j && j <= 50) || !(0 <= k && k <= 100) || (j > k))
		return 0;
	if(i == 0) {
		if(j == 50 && k == 50)
			return 1;
		else
			return 0;
	}
	int &ret = dp[i][j][k];
	if(ret != -1)
		return ret;
	ret = f(i-1, j, k-1) + f(i-1, j, k+1);
	if(j == k)
		ret += f(i-1, k+1, j+1);
	return ret;
}
int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	memset(dp, -1, sizeof dp);
	int n, K;
	cin >> n >> K;
	string ans;
	int mn = 0, cur = 0;
	for(int i=1; i<=n; i++) {
		cur++;
		int acc = 0;
		for(int j=0; j<=50; j++) {
			for(int k=0; k<=100; k++) {
				if(mn >= 0 && j == 50-cur && k == 50-cur)
					continue;
				acc += f(n-i, j, k);
			}
		}
		if(acc <= K) {
			K -= acc;
			cur -= 2;
			mn = min(mn, cur);
			ans.push_back(')');
		} else {
			ans.push_back('(');
		}
	}
	if(K > 0)
		cout << -1;
	else
		cout << ans;
}
