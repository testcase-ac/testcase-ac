#include <bits/stdc++.h>
using namespace std;
/*
........
........
...x.xx.
...xxx..
..xxx...
..x.xxx.
..x...x.
.xxx..x.
*/
bool arr[100][100], tmp[100][100];
int seen[100][100], di[] = {1,-1,0,0}, dj[] = {0,0,1,-1};
int R, C, mxr, nxt;
void dfs(int i, int j) {
	if(i < 0 || j < 0 || i >= R || j >= C || seen[i][j] || !arr[i][j]) return;
	seen[i][j] = nxt;
	mxr = max(mxr, i);
	for(int t=0; t<4; t++) {
		int ti = i+di[t], tj = j+dj[t];
		dfs(ti, tj);
	}
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	cin >> R >> C;
	for(int i=0; i<R; i++) {
		string s;
		cin >> s;
		for(int j=0; j<C; j++) {
			arr[i][j] = s[j] == 'x';
		}
	}
	int n;
	cin >> n;
	for(int k=0; k<n; k++) {
		int t;
		cin >> t;
		t = R - t;
		if(k&1) {
			for(int i=C-1; i>=0; i--) {
				if(arr[t][i]) {
					arr[t][i] = 0;
					break;
				}
			}
		} else {
			for(int i=0; i<C; i++) {
				if(arr[t][i]) {
					arr[t][i] = 0;
					break;
				}
			}
		}
		memset(seen, 0, sizeof seen);
		nxt = 1;
		for(int i=0; i<R; i++) {
			for(int j=0; j<C; j++) {
				if(seen[i][j] || !arr[i][j]) continue;
				mxr = i;
				dfs(i, j);
				if(mxr != R-1) {
					int disp = INT_MAX;
					for(int c=0; c<C; c++) {
						int lst = R;
						for(int r=R-1; r>=0; r--) {
							if(arr[r][c]) {
								if(seen[r][c] != nxt) {
									lst = r;
								} else {
									disp = min(disp, lst-r-1);
									break;
								}
							}
						}
					}
					memset(tmp, 0, sizeof tmp);
					for(int r=0; r<R; r++) {
						for(int c=0; c<C; c++) {
							if(arr[r][c]) {
								if(seen[r][c] == nxt) {
									tmp[r+disp][c] = 1;
								} else {
									tmp[r][c] = 1;
								}
							}
						}
					}
					memcpy(arr, tmp, sizeof arr);
					goto ntc;
				}
				nxt++;
			}
		}
		ntc:;
	}
	for(int i=0; i<R; i++) {
		for(int j=0; j<C; j++) {
			cout << (arr[i][j] ? 'x' : '.');
		}
		cout << '\n';
	}
}
