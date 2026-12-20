#include <iostream>
#include <string.h>
#include <algorithm>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;
//https://www.acmicpc.net/problem/2042
inline int dropLastBit(int i) { return i - (i & -i); }
inline int addLastBit(int i) { return i + (i & -i); }

void update(ll* tree, ll index, ll diff, int n) {
	while(index <= n) {
		tree[index] += diff;
		index = addLastBit(index);
	}
}

ll sum(ll* tree, ll upto) {
	ll ret = 0;
	while(upto) {
		ret += tree[upto];
		upto = dropLastBit(upto);
	}
	return ret;
}

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n, m;
	cin >> n >> m;
	ll arr[n+1], tree[n+1];
	set0(tree);
	arr[0] = 0;
	for(int i=1; i<=n; i++) {
		cin >> arr[i];
		update(tree, i, arr[i], n);
	}
	rep(t, m) {
		int left, right;
		cin >> left >> right;
		cout << (sum(tree, right) - sum(tree, left-1)) << '\n';
	}
}
