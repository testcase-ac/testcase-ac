#include <bits/stdc++.h>
using namespace std;
#define ll long long
int arr[20][2];
ll ans;
void comb(int n, int k, int cx, int cy) {
	if(n == 0) {
		if(k == 0)
			ans = min(ans, (ll)cx*cx+(ll)cy*cy);
		return;
	}
	comb(n-1, k, cx+arr[n-1][0], cy+arr[n-1][1]);
	if(k)
		comb(n-1, k-1, cx-arr[n-1][0], cy-arr[n-1][1]);
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int T;
	cin >> T;
	while(T--) {
		int n;
		cin >> n;
		for(int i=0; i<n; i++) {
			cin >> arr[i][0] >> arr[i][1];
		}
		ans = LLONG_MAX;
		comb(n, n/2, 0, 0);
		cout << fixed << setprecision(10) << sqrt(ans) << '\n';
	}
}
