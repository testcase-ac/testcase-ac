#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n';
using namespace std;

int n;
#define MAXN 5
struct Matrix {
	int v[MAXN][MAXN] = {};
	Matrix operator*(Matrix &m) {
		Matrix ret;
		rep(i,n) {
			rep(j,n) {
				rep(k,n) {
					ret.v[i][j] += v[i][k]*m.v[k][j];
				}
				ret.v[i][j] %= 1000;
			}
		}
		return ret;
	}

};

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	ll b;
	cin >> n >> b;
	Matrix m, ans;
	rep(i,n) {
		rep(j,n) {
			cin >> m.v[i][j];
			ans.v[i][j] = (i==j);
		}
	}
	while(b) {
		if(b & 1) ans = ans * m;
		m = m * m;
		b >>= 1;
	}
	rep(i,n) {
		rep(j,n) {
			cout << ans.v[i][j] << ' ';
		}
		cout << '\n';
	}

}
