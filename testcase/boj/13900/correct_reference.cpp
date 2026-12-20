#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;

ll a[100000];
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	rep(i,n) cin >> a[i];
	ll sum = accumulate(a,a+n,0LL);
	ll ans = 0;
	rep(i,n) ans += a[i]*(sum-a[i]);
	cout << ans/2;
}
