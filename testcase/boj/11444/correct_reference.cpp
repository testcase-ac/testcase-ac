#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n';
using namespace std;
const int MAXN = 2;
struct Matrix {
	ll v[MAXN][MAXN] = {};
	int n;
	Matrix(int _n) {
		n = _n;
	}
	Matrix operator*(Matrix &m) {
		Matrix ret(n);
		rep(i,n) {
			rep(j,n) {
				rep(k,n) {
					ret.v[i][j] += v[i][k]*m.v[k][j];
				}
				ret.v[i][j] %= MOD;
			}
		}
		return ret;
	}
};
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	ll n;
	cin >> n;
	Matrix ans(2), m(2);
	ans.v[0][0] = ans.v[1][1] = m.v[0][1] = m.v[1][0] = m.v[1][1] = 1;
	while(n) {
		if(n&1) ans = ans * m;
		m = m * m;
		n >>= 1;
	}
	cout << ans.v[0][1];

}
