#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define pii pair<int,int>
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;

struct info {
	string s;
	int y, m, d;
	bool operator< (const info& a) const {
		if(y == a.y) {
			if(m == a.m)
				return d < a.d;
			else
				return m < a.m;
		} else
			return y < a.y;
	};
};
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	info a[n];
	rep(i,n) cin >> a[i].s >> a[i].d >> a[i].m >> a[i].y;
	sort(a, a+n);
	cout << a[n-1].s << '\n' << a[0].s;

}
