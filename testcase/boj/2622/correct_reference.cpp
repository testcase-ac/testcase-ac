#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	ll ans = 0;
	cin >> n;
	for(int i=1; 2*i<n; i++) {
		int j = n-2*i, addi = max(0, (min(i, i-j+1)+1)/2);
		ans += addi;
	}
	cout << ans;
}
