#include <iostream>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <algorithm>
#include <vector>
#include <set>
#include <map>
#include <queue>
#include <stack>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))
#define deb(v) cout << #v << ':' << v

using namespace std;

int bit[500001];
int n;
inline int lsb(int i) {return i & -i;}
void update(int i, int val) {
	while(i <= n) {
		bit[i] += val;
		i += lsb(i);
	}
}
int query(int i) {
	int ret = 0;
	while(i) {
		ret += bit[i];
		i -= lsb(i);
	}
	return ret;
}

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	cin >> n;
	vector<int> a(1000000+1), b(n);
	rep(i, n) {
		int q;
		cin >> q;
		a[q] = i;
	}
	rep(i, n) {
		int q;
		cin >> q;
		b[a[q]] = i;
	}
	ll ans = 0;
	for(int i=n-1; i>=0; i--) {
		update(b[i]+1, 1);
		ans += query(b[i]);
	}
	cout << ans;
}
