#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <algorithm>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)

using namespace std;
vector<string> arr;
vector<bool> passed(26);
int n, m;
int ans;
inline int andat(int bitmask, int i, int j) {
	return bitmask & (1 << (arr[i][j]-'A'));
}
inline int orat(int bitmask, int i, int j) {
	return bitmask | (1 << (arr[i][j]-'A'));
}

void rec(int i, int j, int step, int bitmask) {
	ans = max(ans, step);
	if(i - 1 >= 0 && !andat(bitmask, i-1, j))
		rec(i-1, j, step+1, orat(bitmask, i-1, j));
	if(i + 1 < n && !andat(bitmask, i+1, j))
		rec(i+1, j, step+1, orat(bitmask, i+1, j));
	if(j - 1 >= 0 && !andat(bitmask, i, j-1))
		rec(i, j-1, step+1, orat(bitmask, i, j-1));
	if(j + 1 < m && !andat(bitmask, i, j+1))
		rec(i, j+1, step+1, orat(bitmask, i, j+1));
}

int main() {
	cin >> n >> m;
	arr.resize(n);
	rep(i, n) {
		cin >> arr[i];
	}
	rec(0, 0, 1, (1<<(arr[0][0]-'A')));
	cout << ans;
}
