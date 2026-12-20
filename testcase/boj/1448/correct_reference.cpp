#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	int a[n];
	for(int i=0; i<n; i++) {
		cin >> a[i];
	}
	sort(a, a+n, greater<int>());
	for(int i=0; i<n-2; i++) {
		if(a[i+1]+a[i+2] > a[i]) {
			return !(cout << a[i]+a[i+1]+a[i+2]);
		}
	}
	cout << -1;
}
