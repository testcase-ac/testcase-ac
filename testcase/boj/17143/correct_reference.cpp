#include <bits/stdc++.h>
using namespace std;
struct Shark {
	int s, d, z;
	bool operator<(Shark p) {
		return z > p.z;
	}
};
int dr[] = {-1,1,0,0}, dc[] = {0,0,1,-1};
vector<Shark> arr[101][101], nxt[101][101];
int R, C;
bool valid(int r, int c) {
	return 1 <= r && r <= R && 1 <= c && c <= C;
}
void f() {
	for(int r=1; r<=R; r++) {
		for(int c=1; c<=C; c++) {
			for(auto p: arr[r][c]) {
				int tr = r, tc = c, s = p.s%(p.d<2 ? 2*R-2 : 2*C-2);
				while(s--) {
					if(!valid(tr+dr[p.d], tc+dc[p.d]))
						p.d ^= 1;
					tr += dr[p.d];
					tc += dc[p.d];
				}
				nxt[tr][tc].push_back(p);
			}
		}
	}
	for(int r=1; r<=R; r++) {
		for(int c=1; c<=C; c++) {
			if(nxt[r][c].size() >= 2) {
				sort(nxt[r][c].begin(), nxt[r][c].end());
				nxt[r][c].erase(nxt[r][c].begin()+1, nxt[r][c].end());
			}
			arr[r][c] = nxt[r][c];
			nxt[r][c].clear();
		}
	}
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int m;
	cin >> R >> C >> m;
	for(int i=0; i<m; i++) {
		int r, c, s, d, z;
		cin >> r >> c >> s >> d >> z;
		arr[r][c].push_back({s, d-1, z});
	}
	int ans = 0;
	for(int c=1; c<=C; c++) {
		for(int r=1; r<=R; r++) {
			if(arr[r][c].size()) {
				assert(arr[r][c].size() == 1);
				ans += arr[r][c][0].z;
				arr[r][c] = {};
				break;
			}
		}
		f();
	}
	cout << ans;
}
