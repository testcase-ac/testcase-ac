#include <bits/stdc++.h>
using namespace std;
#define int long long
int g(int x, int p, int k, int mod) {
	return (((__int128)x * (__int128)x) * p + mod + k) % mod;
}
int factor(int n, bool& isp) {
	for(int k=1; k<=3; k++) {
		for(int p=1; p<=3; p++) {
			if(!p) continue;
			int x = 2, y = 2, d = 1, cnt = 30000;
			while(cnt-- && d == 1) {
				x = g(x, p, k, n);
				y = g(y, p, k, n);
				y = g(y, p, k, n);
				d = gcd(abs(x - y), n);
				if(d != 1) {
					if(d == n)
						break;
					else {
						isp = 0;
						return d;
					}
				}
			}
		}
	}
	isp = 1;
	return n;
}
vector<int> pollard_rho(int n) {
	if(n <= 3)
		return {n};
	vector<int> v;
	bool isp;
	while(n > 1) {
		int p = factor(n, isp);
		if(isp) {
			v.push_back(p);
		} else {
			vector<int> tmp = pollard_rho(p);
			v.insert(v.end(), tmp.begin(), tmp.end());
		}
		n /= p;
	}
	return v;
}
int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	vector<int> v = pollard_rho(n);
	sort(v.begin(), v.end());
	for(int t: v)
		cout << t << '\n';
}