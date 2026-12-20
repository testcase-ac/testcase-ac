#include <bits/stdc++.h>

#pragma GCC optimize ("O3")
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define pii pair<int,int>
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	int a[n];
	rep(i,n) cin >> a[i];
	sort(a,a+n);
	rep(i,n) cout << a[i] << '\n';
}
