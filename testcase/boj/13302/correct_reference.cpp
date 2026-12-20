#include <bits/stdc++.h>
using namespace std;
/*
dp[i][j]: consider to day i. Have j coupon. Min cost?
*/
int dp[101][201];
bool nogo[101];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, m;
	cin >> n >> m;
	while(m--) {
		int t;
		cin >> t;
		nogo[t] = true;
	}
	for(int j=1; j<=200; j++)
		dp[0][j] = 1e9;
	for(int i=1; i<=n; i++) {
		for(int j=0;j<=200;j++) {
			if(nogo[i])
				dp[i][j] = dp[i-1][j];
			else {
				dp[i][j] = dp[i-1][j] + 10000;
				if(j+3<=200) dp[i][j] = min(dp[i][j], dp[i-1][j+3]);
				if(j >= 1) {
					for(int k=max(0,i-3); k<i; k++) {
						dp[i][j] = min(dp[i][j], dp[k][j-1] + 25000);
					}
				}
				if(j >= 2) {
					for(int k=max(0,i-5); k<i; k++) {
						dp[i][j] = min(dp[i][j], dp[k][j-2] + 37000);
					}
				}
			}
		}
	}
	cout << *min_element(dp[n], dp[n]+201);
}
