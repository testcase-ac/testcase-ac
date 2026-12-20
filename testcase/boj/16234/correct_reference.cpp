#include <bits/stdc++.h>
using namespace std;

int arr[100][100], n, sum, di[] = {1,-1,0,0}, dj[] = {0,0,1,-1}, l, r, ans;
bool seen[100][100];
vector<pair<int, int>> v;
bool ok(int i){return 0 <= i && i < n;}
void dfs(int i, int j) {
	seen[i][j] = 1;
	sum += arr[i][j];
	v.push_back({i,j});
	for(int t=0; t<4; t++) {
		int ti = i+di[t], tj = j+dj[t];
		if(ok(ti) && ok(tj) && !seen[ti][tj]) {
			int a = abs(arr[ti][tj]-arr[i][j]);
			if(l <= a && a <= r) {
				dfs(ti, tj);
			}
		}
	}
}
bool go() {
	memset(seen, 0, sizeof seen);
	bool change = 0;
	for(int i=0; i<n; i++) {
		for(int j=0; j<n; j++) {
			if(!seen[i][j]) {
				sum = 0;
				v.clear();
				dfs(i, j);
				if(v.size() >= 2) change = 1;
				for(auto &pr: v) {
					arr[pr.first][pr.second] = sum / v.size();
				}
			}
		}
	}
	return change;
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	cin >> n >> l >> r;
	for(int i=0; i<n; i++) {
		for(int j=0; j<n; j++) {
			cin >> arr[i][j];
		}
	}
	while(go()) ans++;
	cout << ans;
}
