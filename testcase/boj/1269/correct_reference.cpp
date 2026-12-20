#include <bits/stdc++.h>
using namespace std;
int a[200000], b[200000];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, m;
	cin >> n >> m;
	for(int i=0; i<n; i++) {
		cin >> a[i];
	}
	for(int i=0; i<m; i++) {
		cin >> b[i];
	}
	sort(a, a+n);
	sort(b, b+m);
	int ans = 0;
	for(int i=0; i<n; i++) {
		if(!binary_search(b, b+m, a[i])) ans++;
	}
	for(int i=0; i<m; i++) {
		if(!binary_search(a, a+n, b[i])) ans++;
	}
	cout << ans;
}
