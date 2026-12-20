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

int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	bool paper[100][100]; set0(paper);
	int n;
	cin >> n;
	rep(i, n) {
		int c, r;
		cin >> c >> r;
		rep(dc, 10) {
			rep(dr, 10) {
				paper[r+dr][c+dc] = true;
			}
		}
	}
	int ans = 0;
	rep(i, 100) {
		rep(j, 100) {
			if(paper[i][j])
				ans++;
		}
	}
	cout << ans;
}
