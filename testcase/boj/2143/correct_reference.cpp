#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define pii pair<int,int>
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;
int main() {
	#define int long long
	ios::sync_with_stdio(false);cin.tie(NULL);
	int t, n;
	cin >> t >> n;
	int a[n];
	rep(i,n) cin >> a[i];
	int m;
	cin >> m;
	int b[m];
	rep(i,m) cin >> b[i];
	int cuma[n];
	cuma[0] = a[0];
	for(int i=1; i<n; i++) cuma[i] = cuma[i-1] + a[i];
	vector<int> possible(n*(n+1)/2);
	int ptr = 0;
	for(int i=0; i<n; i++) {
		for(int j=i; j<n; j++) {
			possible[ptr++] = cuma[j] - (i ? cuma[i-1] : 0);
		}
	}
	sort(possible.begin(), possible.end());
	int cumb[m];
	cumb[0] = b[0];
	for(int i=1; i<m; i++) cumb[i] = cumb[i-1] + b[i];
	ll ans = 0;
	for(int i=0; i<m; i++) {
		for(int j=i; j<m; j++) {
			int s = cumb[j] - (i ? cumb[i-1] : 0);
			auto pr = equal_range(possible.begin(), possible.end(), t-s);
			ans += (pr.second - pr.first);
		}
	}
	cout << ans;
}
