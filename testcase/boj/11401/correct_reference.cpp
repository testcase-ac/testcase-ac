#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define pii pair<int,int>
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;
/*
nCk = n!/(k!*(n-k)!) (mod m)
Let a = n!, b = k!*(n-k)!  Ans is a/b (mod m)
By fermat's little theorem, b^(m-1) = 1 (mod m)
Multiply line 2 and 3, leads to ans = a*b^(m-2) (mod m)
*/

ll powmod(ll x, ll m) {
	ll ret = 1, mult = x;
	while(m) {
		if(m&1) ret = (ret * mult) % MOD;
		mult = (mult * mult) % MOD;
		m /= 2;
	}
	return ret;
}
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	ll n, k;
	cin >> n >> k;
	ll a = 1, b = 1;
	for(int i=2; i<=n; i++) a = (a*i) % MOD;
	for(int i=2; i<=k; i++) b = (b*i) % MOD;
	for(int i=2; i<=(n-k); i++) b = (b*i) % MOD;
	cout << (a*powmod(b, MOD-2)) % MOD;
}
