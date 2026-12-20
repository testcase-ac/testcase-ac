#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;
int n, ans;

int solve(int i) {
	ans = max(ans, i);
	int f = i*10+4, s = i*10+7;
	if(f <= n) solve(f);
	if(s <= n) solve(s);
	return ans;
}

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	cin >> n;
	cout << solve(0);
}
