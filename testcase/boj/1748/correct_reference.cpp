#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n';
using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	int digit = 1, minnum = 1, maxnum = 10, ans = 0;
	while(1) {
		if(n >= maxnum) {
			ans += (maxnum-minnum)*digit;
			minnum *= 10;
			maxnum *= 10;
			digit++;
		} else {
			ans += (n-minnum+1)*digit;
			return !(cout << ans);
		}
	}
}
