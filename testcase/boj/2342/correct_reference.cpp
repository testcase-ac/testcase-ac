#include <bits/stdc++.h>
using namespace std;
const int MX = 100005, INF = 0x3f3f3f3f;
int n, arr[MX], dp[MX][5][5];
int cost(int a, int b) {
	if(!a) return 2;
	if(a == b) return 1;
	if(a > b) swap(a,b);
	if((a == 1 && b == 3) || (a == 2 && b == 4)) return 4;
	return 3;
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int t;
	for(n=0;; n++) {
		cin >> t;
		if(!t) break;
		arr[n] = t;
	}
	memset(dp, 0x3f, sizeof dp);
	dp[0][0][0] = 0;
	for(int i=0; i<n; i++) {
		for(int j=0; j<5; j++) {
			for(int k=j; k<5; k++) {
				int a, b;
				if(dp[i][j][k] < INF) {
					t = arr[i];
					a = min(t,j), b = max(t,j);
					dp[i+1][a][b] = min(dp[i+1][a][b], dp[i][j][k] + cost(k,t));
					a = min(t,k), b = max(t,k);
					dp[i+1][a][b] = min(dp[i+1][a][b], dp[i][j][k] + cost(j,t));
				}
			}
		}
	}
	int mn = INF;
	for(int i=0; i<5; i++) {
		for(int j=0; j<5; j++) {
			mn = min(mn, dp[n][i][j]);
		}
	}
	cout << mn;
}
