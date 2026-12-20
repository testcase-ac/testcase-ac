#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, l;
	cin >> n >> l;
	int a[n];
	for(int i=0; i<n; i++) {
		cin >> a[i];
	}
	sort(a, a+n);
	int ans = 1, last = a[0];
	for(int i=1; i<n; i++) {
		if(a[i] > last+l-1) {
			ans++;
			last = a[i];
		}
	}
	cout << ans;
}
