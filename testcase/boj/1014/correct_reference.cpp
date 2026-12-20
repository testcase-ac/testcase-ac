#include <bits/stdc++.h>
using namespace std;

char arr[10][11];
int dp[10][1024], used[10][1024], base[10], r, c, nill;
bool at(int bm, int j) {
	return bm & (1 << j);
}
int f(int i, int b) {
	if(dp[i][b] != -1)
		return dp[i][b];
	int ret = 0;
	if(!i) {
		for(int j=0; j<c; j++)
			if(!(b & (1 << j)))
				ret++, j++;
	} else {
		for(int b2=0; b2<(1<<c); b2++) {
			if(b2 & b) continue;
			int nbase = base[i-1];
			for(int j=0; j<c; j++) {
				if(b2 & (1 << j)) {
					if(j && (b2 & (1 << (j-1)))) {
						nbase = -1;
						break;
					}
					if(j) nbase |= 1 << (j-1);
					if(j < c-1) nbase |= 1 << (j+1);
				}
			}
			if(nbase != -1) {
				int v = __builtin_popcount(b2)+f(i-1, nbase);
				if(v > ret) {
					ret = v;
					used[i][b] = b2;
				}
			}
		}
	}
	dp[i][b] = ret;
	return ret;
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int T;
	cin >> T;
	while(T--) {
		cin >> r >> c;
		memset(dp, -1, sizeof dp);
		for(int i=0; i<r; i++)
			cin >> arr[i];
		for(int i=0; i<r; i++) {
			base[i] = 0;
			for(int j=0; j<c; j++) {
				if(arr[i][j] == 'x')
					base[i] |= 1 << j;
			}
		}
		cout << f(r-1, base[r-1]) << '\n';
	}
}
