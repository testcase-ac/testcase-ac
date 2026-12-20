#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>
#include <queue>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int dx[] = {2, 2, 1, 1, -1, -1, -2, -2};
int dy[] = {1, -1, 2, -2, 2, -2, 1, -1};
inline bool isvalid(int x, int y, int n) {
	return (x >= 0 && y>= 0 && x < n && y < n);
}
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int T;
	cin >> T;
	while(T--) {
		int n;
		cin >> n;
		int dp[n][n];
		memset(dp, -1, sizeof(dp));
		int sx, sy, ex, ey;
		cin >> sx >> sy >> ex >> ey;
		dp[sx][sy] = 0;
		queue<pair<int,int>> que;
		que.emplace(sx, sy);
		while(dp[ex][ey] == -1) {
			auto pos = que.front();
			que.pop();
			int x = pos.first, y = pos.second, tx, ty;
			rep(i, 8) {
				tx = x+dx[i];
				ty = y+dy[i];
				if(!isvalid(tx, ty, n)) continue;
				if(dp[tx][ty] == -1) {
					dp[tx][ty] = dp[x][y] + 1;
					que.emplace(tx, ty);
				}
			}
		}
		cout << dp[ex][ey] << '\n';
	}
}
