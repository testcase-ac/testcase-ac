#include <bits/stdc++.h>
using namespace std;
int a[1000], b[1000];
int f(int i) {return i > 0 ? 1 : (i < 0 ? -1 : 0);}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	for(int i=0; i<n; i++) {
		cin >> a[i];
	}
	for(int i=0; i<n; i++) {
		cin >> b[i];
	}
	int ans = 0;
	while(1) {
		int len = 0, l, r, diff;
		for(int i=0, j=0; i<n; i=j) {
			int mndiff = 1000;
			while(j < n && f(a[i]-b[i]) == f(a[j]-b[j])) {
				mndiff = min(mndiff, abs(a[j]-b[j]));
				j++;
			}
			if(!f(a[i]-b[i])) continue;
			if(j-i > len) {
				len = j-i;
				l = i, r = j;
				diff = f(a[i]-b[i])*mndiff;
			}
		}
		if(!len)
			return !(cout << ans);
		for(int i=l; i<r; i++)
			a[i] -= diff;
		ans += abs(diff);
	}
}
