#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MX = 1e7+2;
int arr[MX], dp[MX];
int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, k, l, m;
	cin >> n >> k >> l;
	m = n+1;
	for(int i=1; i<=n; i++) {
		cin >> arr[i];
		if(m == n+1 && arr[i] > l/2) {
			m = i;
		}
	}
	for(int i=1; i<m; i++) {
		dp[i] = dp[max(i-k, 0ll)] + arr[i] * 2;
	}
	for(int i=n; i>=m; i--) {
		dp[i] = dp[min(n+1, i+k)] + (l-arr[i]) * 2;
	}
	int ans = dp[m-1] + dp[m];
	for(int i=m; i<=m+k; i++) {
		if(i-k < 0 || i-k >= m)
			continue;
		if(i > n)
			continue;
		ans = min(ans, dp[i-k] + dp[i+1] + l);
	}
	cout << ans;
}
