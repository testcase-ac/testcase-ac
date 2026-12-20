#include <bits/stdc++.h>
using namespace std;
const int MX = 1e3+1;
char arr[MX][MX];
int dp[MX][MX][11], dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1};
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, m, k;
	cin >> n >> m >> k;
	for(int i=0; i<n; i++) {
		cin >> arr[i];
	}
	queue<tuple<int,int,int>> que;
	memset(dp, 0x3f, sizeof dp);
	que.push({0,0,0});
	dp[0][0][0] = 0;
	while(!que.empty()) {
		int r, c, t;
		tie(r, c, t) = que.front();
		que.pop();
		for(int i=0; i<4; i++) {
			int tr = r+dr[i], tc = c+dc[i];
			if(0 <= tr && tr < n && 0 <= tc && tc < m) {
				if(arr[tr][tc] == '0') {
					if(dp[tr][tc][t] > dp[r][c][t]+1) {
						dp[tr][tc][t] = dp[r][c][t]+1;
						que.push({tr, tc, t});
					}
				} else {
					if(t+1 <= k && dp[tr][tc][t+1] > dp[r][c][t]+1) {
						dp[tr][tc][t+1] = dp[r][c][t]+1;
						que.push({tr, tc, t+1});
					}
				}
			}
		}
	}
	int t = *min_element(dp[n-1][m-1], dp[n-1][m-1]+11);
	cout << (t > 1e9 ? -1 : t+1);
}
