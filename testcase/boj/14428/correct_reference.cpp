#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MX = 1e5+2;
pair<int, int> seg[MX*2];
int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	for(int i=0; i<n; i++) {
		int t;
		cin >> t;
		seg[i+n] = {t, i};
	}
	for(int i=n-1; i; i--) {
		seg[i] = min(seg[i*2], seg[i*2+1]);
	}
	int q;
	cin >> q;
	while(q--) {
		int t, a, b;
		cin >> t >> a >> b;
		if(t == 1) {
			a--;
			a += n;
			seg[a].first = b;
			while(a /= 2) {
				seg[a] = min(seg[a*2], seg[a*2+1]);
			}
		} else {
			a--;
			pair<int, int> p = {(int)1e10, 0};
			a += n, b += n;
			while(a < b) {
				if(a&1)
					p = min(p, seg[a++]);
				if(b&1)
					p = min(p, seg[--b]);
				a /= 2, b /= 2;
			}
			cout << p.second + 1 << '\n';
		}
	}
}
