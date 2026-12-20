#include <bits/stdc++.h>
using namespace std;

int grid[50][5];
vector<pair<int, int>> dir = {{0,1},{-1,0},{0,-1},{1,0}};
int main() {
	int r1, c1, r2, c2;
	cin >> r1 >> c1 >> r2 >> c2;
	r1 += 5000, c1 += 5000, r2 += 5000, c2 += 5000;

	if(r1 <= 5000 && 5000 <= r2 && c1 <= 5000 && 5000 <= c2) grid[5000-r1][5000-c1] = 1;
	int d = 0, tow = 2, cnt = 1;
	int r = 5000, c = 5000;
	while(tow <= 10001*10001) {
		int mv = cnt;
		while(mv--) {
			r += dir[d].first, c += dir[d].second;
			if(r1<=r && r<=r2 && c1<=c && c<=c2) grid[r-r1][c-c1] = tow;
			tow++;
		}
		if(d&1) cnt++;
		d = (d+1)%4;
	}
	int mxlen = 0;
	for(r = r1; r<=r2; r++) {
		for(c = c1; c<=c2; c++) {
			mxlen = max((int)to_string(grid[r-r1][c-c1]).size(), mxlen);
		}
	}
	char fmt[5] = {};
	fmt[0] = '%';
	fmt[1] = mxlen+'0';
	fmt[2] = 'd';
	fmt[3] = ' ';
	for(r = r1; r<=r2; r++) {
		for(c = c1; c<=c2; c++)
			printf(fmt, grid[r-r1][c-c1]);
		printf("\n");
	}
}
