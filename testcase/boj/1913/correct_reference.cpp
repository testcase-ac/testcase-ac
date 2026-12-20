#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;
#define MAXN 999
int dr[] = {-1,0,1,0}, dc[] = {0,1,0,-1};
int arr[999][999];
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n, m;
	cin >> n >> m;
	int num = 1;
	arr[n/2][n/2] = 1;
	int r = n/2, c = n/2;
	int dir = 0;
	int dist = 2;
	int pr=n/2, pc=n/2;
	while(1) {
		int d = dist/2;
		while(d--) {
			r += dr[dir];
			c += dc[dir];
			if(r == -1 && c == 0) goto out;
			num++;
			arr[r][c] = num;
			if(num == m) pr = r, pc = c;
		}
		dist++;
		dir = (dir+1)%4;
	}
	out:;
	rep(i, n) {
		rep(j, n) {
			cout << arr[i][j] << ' ';
		}
		cout << '\n';
	}
	cout << (pr+1) << ' ' << (pc+1);
}
