#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;
int grid[128][128], ans[2];

void solve(int x, int y, int n) {
	int c = grid[x][y];
	bool ok = true;
	for(int i=x; i<x+n; i++) {
		for(int j=y; j<y+n; j++) {
			if(grid[i][j] != c) {
				ok = false;
				goto out;
			}
		}
	}
	out:;
	if(ok) {
		ans[c]++;
	} else {
		solve(x,y,n/2);
		solve(x,y+n/2,n/2);
		solve(x+n/2,y,n/2);
		solve(x+n/2,y+n/2,n/2);
	}
}

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	rep(i,n) rep(j,n) cin >> grid[i][j];
	solve(0,0,n);
	cout << ans[0] << '\n' << ans[1];
}
