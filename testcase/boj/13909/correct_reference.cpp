#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	ll n, ans = 0;
	cin >> n;
	for(ll i=1; i*i<=n; i++)
		ans++;
	cout << ans;
}
