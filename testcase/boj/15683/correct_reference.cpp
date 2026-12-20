#include <bits/stdc++.h>
using namespace std;
int dr[] = {1,0,-1,0}, dc[] = {0,1,0,-1}, wcnt, ccnt;
vector<int> cdir(8), types[] = {{},{0},{0,2},{0,1},{0,1,2},{0,1,2,3}};
vector<pair<int, int>> cpos;
int arr[8][8], R, C, ans = 99;
bool seen[8][8];
void rec(int z) {
	if(z == ccnt) {
		memset(seen,0,sizeof seen);
		for(int k=0; k<ccnt; k++) {
			int r,c;
			tie(r,c) = cpos[k];
			for(int t: types[arr[r][c]]) {
				int tr = r, tc = c, d = (t+cdir[k])%4;
				while(0 <= tr && tr < R && 0 <= tc && tc < C && arr[tr][tc] < 6)
					seen[tr][tc] = true, tr += dr[d], tc += dc[d];
			}
		}
		int cnt = 0;
		for(int i=0; i<R; i++)
			for(int j=0; j<C; j++)
				cnt += seen[i][j];
		ans = min(ans, R*C-cnt-wcnt);
		return;
	}
	for(int k=0; k<4; k++) cdir[z] = k, rec(z+1);
}
int main() {
	cin >> R >> C;
	for(int i=0; i<R; i++) {
		for(int j=0; j<C; j++) {
			cin >> arr[i][j];
			if(arr[i][j] && arr[i][j] < 6)
				cpos.push_back({i,j}), ccnt++;
			wcnt += (arr[i][j] == 6);
		}
	}
	rec(0);
	cout << ans;
}
