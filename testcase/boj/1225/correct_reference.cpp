#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n';
using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	string s, t;
	cin >> s >> t;
	ll ans = 0;
	for(char c1: s) {
		for(char c2: t) {
			int a = c1 - '0', b = c2 - '0';
			ans += a*b;
		}
	}
	cout << ans;
}
