#include <bits/stdc++.h>
using namespace std;
#define int __int128
int64_t MOD = 1e9+7;
int solve(int N, int K) {
	map<tuple<int, int, bool>, int> mp;
	mp[{N, K, false}] = 1;
	int res = 0;
	while(mp.size()) {
		auto [el, dp] = *mp.rbegin();
		mp.erase(prev(mp.end()));
		auto [n, k, lz] = el;
		if(!lz && k == 1) res += dp;
		if(!n) continue;
		mp[{n/10, 1, true}] += dp;
		for(int d=1; d<=n && d<=9; d++)
			mp[{(n-d)/10, k/__gcd(k, d), false}] += dp;
	}
	return res;
}
int32_t main() {
	int64_t k;
	string L, R;
	cin >> k >> L >> R;
	auto f = [](string &s) {
		int res = 0;
		for(char c: s) res = (res * 10) + c - '0';
		return res;
	};
	cout << (int64_t)((solve(f(R), k) - solve(f(L)-1, k)) % MOD);
}
