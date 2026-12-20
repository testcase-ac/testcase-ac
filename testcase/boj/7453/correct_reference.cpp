#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define pii pair<int,int>
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	int arr[4][n];
	rep(i,n) {
		rep(j,4) {
			cin >> arr[j][i];
		}
	}
	vector<int> v2(n*n);
	rep(i,n) rep(j,n) {
		v2[i*n+j] = arr[2][i] + arr[3][j];
	}
	sort(v2.begin(), v2.end());
	ll ans = 0;
	rep(i,n) rep(j,n) {
		auto pr = equal_range(v2.begin(), v2.end(), -arr[0][i]-arr[1][j]);
		ans += (pr.second - pr.first);
	}
	cout << ans;
}
