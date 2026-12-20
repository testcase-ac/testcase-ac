#include <bits/stdc++.h>
using namespace std;
bool f(int t) {
	if(t == 1) return 0;
	for(int i=2; i<t; i++)
		if(t%i == 0)
			return 0;
	return 1;
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, ans = 0;
	cin >> n;
	for(int i=0; i<n; i++) {
		int t;
		cin >> t;
		ans += f(t);
	}
	cout << ans;
}
