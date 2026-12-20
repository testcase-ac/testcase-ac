#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll f(ll n) { // till this number, how many digit?
	ll sum = 0, fac = 1, cnt = 9;
	while(n) {
		sum += min(n, cnt)*fac;
		n -= min(n, cnt);
		fac++;
		cnt *= 10;
	}
	return sum;
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	ll n, k;
	cin >> n >> k;
	ll l = 1, r = k, mid;
	while(l < r) {
		mid = (l+r)/2;
		ll t = f(mid);
		if(t >= k)
			r = mid;
		else
			l = mid+1;
	}
	if(l > n)
		cout << -1;
	else {
		ll t = k - f(l-1) - 1;
		cout << to_string(l)[t];
	}
}
