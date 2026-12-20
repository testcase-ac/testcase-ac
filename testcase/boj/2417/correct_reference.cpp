#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	ll n;
	cin >> n;
	ll l = (ll)sqrt(n);
	if(l*l<n) cout << l+1;
	else cout << l;
}
