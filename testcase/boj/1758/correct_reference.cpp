#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	vector<int> a(n);
	for(int i=0; i<n; i++) {
		cin >> a[i];
	}
	sort(a.begin(), a.end(), greater<int>());
	long long ans = 0;
	for(int i=0; i<n; i++) {
		ans += max(0, a[i]-i);
	}
	cout << ans;
}
