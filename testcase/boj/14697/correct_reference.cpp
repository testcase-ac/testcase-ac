#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int a,b,c,n;
	cin >> a >> b >> c >> n;
	rep(i,301) rep(j,301) rep(k,301) {
		if(i*a+b*j+c*k==n) return !(cout << 1);
	}
	cout << 0;
}
