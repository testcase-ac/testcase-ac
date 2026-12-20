#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;

//1330
int board[10][10];
int n, ans[2], tans;
vector<pair<int, int>> emptys[2];
vector<vector<int>> atdiag[2];
vector<int> blockcnt[2];

inline bool meet(pair<int, int> &a, pair<int, int> &b) {
	return abs(a.first-b.first) == abs(a.second - b.second);
}
void solve(int k, int i) {
	if(i == sz(emptys[k])) {
		ans[k] = max(ans[k], tans);
		return;
	}
	solve(k, i+1);
	if(!blockcnt[k][i]) {
		for(int a: atdiag[k][i])
			blockcnt[k][a]++;
		tans++;
		solve(k, i+1);
		tans--;
		for(int a: atdiag[k][i])
			blockcnt[k][a]--;
	}
}

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	cin >> n;
	rep(i,n) rep(j,n) {
		cin >> board[i][j];
		if(board[i][j])
			emptys[(i+j)%2].emplace_back(i, j);
	}
	rep(i,2) {
		atdiag[i].resize(sz(emptys[i]));
		blockcnt[i].resize(sz(emptys[i]));
	}
	rep(k,2) {
		for(int i=0; i<sz(emptys[k]); i++) {
			for(int j=i+1; j<sz(emptys[k]); j++) {
				if(meet(emptys[k][i], emptys[k][j])) {
					atdiag[k][i].push_back(j);
					atdiag[k][j].push_back(i);
				}
			}
		}
	}
	solve(0, 0);
	solve(1, 0);
	cout << ans[0] + ans[1];
}
