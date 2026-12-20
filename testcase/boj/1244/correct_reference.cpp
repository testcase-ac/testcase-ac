#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	int a[n+1];
	for(int i=1; i<=n; i++)
		cin >> a[i];
	int m;
	cin >> m;
	while(m--) {
		int s, t;
		cin >> s >> t;
		if(s == 1) {
			for(int i=t; i<=n; i+=t)
				a[i] ^= 1;
		} else {
			a[t] ^= 1;
			for(int i=1;t+i<=n&&t-i>=1;i++) {
				if(a[t+i] == a[t-i]) {
					a[t+i] ^= 1;
					a[t-i] ^= 1;
				} else break;
			}
		}
	}
	for(int i=1; i<=n; i++) {
		cout << a[i] << ' ';
		if(i % 20 == 0)
			cout << '\n';
	}
}
