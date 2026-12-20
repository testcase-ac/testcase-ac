#include <iostream>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

#define MAXN 15
int board[MAXN][MAXN];
int ans;

void check(int col, int n) {
	if(col == n) {
		ans++;
		return;
	}
	for(int i=0;i<n;i++) {
		if(!board[i][col]) {
			for(int j=col+1;j<n;j++)
				board[i][j]++;
			int delta = 0;
			while(col+delta < n && i+delta < n) {
				board[i+delta][col+delta]++;
				delta++;
			}
			delta = 0;
			while(col+delta < n && i-delta >=0) {
				board[i-delta][col+delta]++;
				delta++;
			}
			check(col+1,n);
			for(int j=col+1;j<n;j++)
				board[i][j]--;
			delta = 0;
			while(col+delta < n && i+delta < n) {
				board[i+delta][col+delta]--;
				delta++;
			}
			delta = 0;
			while(col+delta < n && i-delta >= 0) {
				board[i-delta][col+delta]--;
				delta++;
			}
		}
	}
}

int main() {
	int n;
	cin >> n;
	check(0, n);
	cout << ans;
}
