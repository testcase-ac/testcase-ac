#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int T;
	cin >> T;
	while(T--) {
		int n;
		cin >> n;
		int a[n];
		for(int i=0; i<n; i++) {
			cin >> a[i];
		}
		sort(a, a+n);
		int ans = 0;
		for(int i=2; i<n; i++) {
			ans = max(ans, a[i] - a[i-2]);
		}
		cout << ans << '\n';
	}
}
