#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n;
ll arr[100000];
ll f(ll k) {
	ll r = 0;
	for(int i=0; i<n; i++)
		r += abs(arr[i]-k*i);
	return r;
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	cin >> n;
	for(int i=0; i<n; i++)
		cin >> arr[i];
	ll l = 0, r = 1e9;
	while(l < r) {
		ll m = (l+r)/2;
		if(f(m) < f(m+1))
			r = m;
		else
			l = m+1;
	}
	cout << f(l);
}
