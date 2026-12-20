#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	ll n;
	cin >> n;
	ll res = n;
	for(ll i=2; i*i<=n; i++) {
		if(n % i == 0) {
			while(n % i == 0)
				n /= i;
			res -= res / i;
		}
	}
	if(n > 1)
		res -= res / n;
	cout << res;
}
