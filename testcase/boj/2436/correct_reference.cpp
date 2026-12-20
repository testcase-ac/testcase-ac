#include <bits/stdc++.h>
#define ll long long
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	ll a, b;
	cin >> a >> b;
	ll e = b/a;
	vector<ll> factor;
	for(int i=1; i<=sqrt(e); i++) {
		if(e % i == 0) {
			factor.push_back(i);
		}
	}
	ll ans = factor[0];
	for(ll f: factor) {
		ll f2 = e/f;
		if(__gcd(f, f2) != 1) continue;
		if(ans+e/ans > f+e/f) {
			ans = f;
		}
	}
	cout << a*ans << ' ' << a*e/ans;
}
