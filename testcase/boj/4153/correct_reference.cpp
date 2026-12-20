#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int a[3];
	while(1) {
		rep(i,3) cin >> a[i];
		sort(a, a+3);
		if(!a[0] && !a[1] && !a[2]) return 0;
		if(a[0]*a[0]+a[1]*a[1] == a[2]*a[2]) cout << "right\n";
		else cout << "wrong\n";
	}
}
