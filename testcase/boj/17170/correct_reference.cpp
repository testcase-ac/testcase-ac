#include <bits/stdc++.h>
using namespace std;
#define int long long
struct info {
	int val, l, r;
	info merge(info t) {
		if(val > t.val)
			return *this;
		else if(val < t.val)
			return t;
		else {
			return {val, min(l, t.l), max(r, t.r)};
		}
	}
};
const int MX = 3e5;
int n, a[MX], dp[MX], lft[MX], rht[MX], sp[20][MX];
info seg[MX*2]; // dp val, leftmost, rightmost

info query(int l, int r) {
	l += MX, r += MX;
	info res = {-1,0,0};
	while(l < r) {
		if(l&1) res = res.merge(seg[l++]);
		if(r&1) res = res.merge(seg[--r]);
		l /= 2, r /= 2;
	}
	return res;
}
void update(int i, int v) {
	seg[i+MX] = {v, i, i};
	i += MX;
	while(i /= 2)
		seg[i] = seg[i*2].merge(seg[i*2+1]);
}
vector<int> solve() {
	vector<int> dep(n+1);
	memset(seg, 0, sizeof seg);
	vector<int> v(n);
	for(int i=0; i<n; i++) {
		v[i] = i+1;
	}
	sort(v.begin(), v.end(), [&](int x, int y) {
		return a[x] < a[y];
	});
	for(int i: v) {
		info res = query(0, i);
		lft[i] = res.l;
		rht[i] = res.r;
		dp[i] = res.val + 1;
		update(i, dp[i]);
	}
	for(int i=1; i<=n; i++) {
		int l = lft[i], r = rht[i];
		if(l != r) {
			if(dep[l] < dep[r])
				swap(l, r);
			int diff = dep[l] - dep[r];
			for(int j=0; j<20; j++) {
				if(diff & (1 << j))
					l = sp[j][l];
			}
			if(l == r)
				goto end;
			for(int j=19; j>=0; j--) {
				if(sp[j][l] != sp[j][r]) {
					l = sp[j][l];
					r = sp[j][r];
				}
			}
			l = sp[0][l];
			r = sp[0][r];
		}
		end:;
		dep[i] = dep[l] + 1;
		sp[0][i] = l;
		for(int j=1; j<20; j++) {
			sp[j][i] = sp[j-1][sp[j-1][i]];
		}
	}
	return dep;
}
int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	cin >> n;
	for(int i=1; i<=n; i++)
		cin >> a[i];
	vector<int> dep = solve();
	reverse(a+1, a+n+1);
	for(int i=1; i<=n; i++) {
		a[i] = n - a[i] + 1;
	}
	vector<int> dep2 = solve();
	for(int i=1; i<=n; i++) {
		cout << dep[i] + dep2[n-i+1] - 2 << ' ';
	}
}
