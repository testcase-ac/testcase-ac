#include <bits/stdc++.h>
using namespace std;

char arr[30][30];
int di[] = {1,-1,0,0}, dj[] = {0,0,1,-1};
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	for(int i=10; i<=16; i++) {
		string row;
		cin >> row;
		memcpy(arr[i]+((i <= 11 || i >= 15) ? 12 : 10), row.c_str(), row.size()+1);
	}
	int ans = 0;
	for(int i=10; i<=16; i++) {
		for(int j=10; j<=16; j++) {
			if(arr[i][j] != 'o') continue;
			for(int k=0; k<4; k++) {
				int ti = i+di[k], tj = j+dj[k];
				if(arr[ti][tj] != 'o') continue;
				ti += di[k], tj += dj[k];
				if(arr[ti][tj] == '.') ans++;
			}
		}
	}
	cout << ans;
}
