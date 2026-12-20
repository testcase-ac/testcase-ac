#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MX = 100002;
int arr[MX], acc[MX];
int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, L, B;
	cin >> n >> L >> B;
	for(int i=1; i<=n; i++) {
		cin >> arr[i];
		acc[i] = acc[i-1] + arr[i];
	}
	int l = 1, r = n;
	while(l < r) {
		int m = (l+r+1)/2;
		int mn = LLONG_MAX;
		for(int i=m; i<=n; i++) {
			int tl = i-m+1, tr = i, tm = (tl+tr)/2;
			int cost = (tm - tl + 1) * arr[tm] - (acc[tm] - acc[tl-1]) + (acc[tr] - acc[tm]) - (tr - tm) * arr[tm];
			mn = min(mn, cost);
		}
		if(mn <= B) {
			l = m;
		} else {
			r = m-1;
		}
	}
	cout << l;
}
