#include <bits/stdc++.h>
using namespace std;
#define int long long
int MOD = 1234567891, prime = 31, MXL = 2001;
int charh(char c) {
    return c-'a'+1;
}
vector<int> po;
struct hasher {
	int n;
	vector<int> po, acc;
	hasher(string &s) {
		n = s.size();
		acc.resize(n);
		if(po.empty()) {
			po.resize(MXL);
			po[0] = 1;
			for(int i=1; i<MXL; i++) {
				po[i] = (po[i-1] * prime) % MOD;
			}
		}
		acc[0] = charh(s[0]);
		for(int i=1; i<s.size(); i++) {
			acc[i] = (acc[i-1] + charh(s[i]) * po[i]) % MOD;
		}
	}
	int val(int l, int r) { // [l, r]
		int t = (r >= 0 ? acc[r] : 0) - (l ? acc[l-1] : 0);
		if(t < 0)
			t += MOD;
		return (t * po[MXL-1-r]) % MOD;
	}
};
int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	string s;
	cin >> n >> s;
	MXL = n;
	hasher hsh(s);
	cout << hsh.val(0, s.size()-1);
}
