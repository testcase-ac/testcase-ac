#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int s, k;
	cin >> s >> k;
	ll ans = 1;
	for(int i=0; i<s%k; i++)
		ans *= s/k+1;
	for(int i=s%k; i<k; i++)
		ans *= s/k;
	cout << ans;
}
