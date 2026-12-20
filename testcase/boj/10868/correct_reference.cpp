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
//http://codeforces.com/blog/entry/18051

#define MAXN 100000
int tree[2*MAXN];
int n, m;
void build() {
	for(int i=n-1; i>0; i--)
		tree[i] = min(tree[i*2], tree[i*2+1]);
}

int query(int l, int r) {
	int ret = MOD;
	l += n, r += n;
	while(l < r) {
		if(l % 2) {
			ret = min(ret, tree[l]);
			l++;
		}
		if(r % 2) {
			r--;
			ret = min(ret, tree[r]);
		}
		l /= 2, r /= 2;
	}
	return ret;
}
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	cin >> n >> m;
	for(int i=n; i<2*n; i++)
		cin >> tree[i];
	build();
	rep(i, m) {
		int a, b;
		cin >> a >> b;
		cout << query(a-1, b) << '\n';
	}
}
