#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define pii pair<int,int>
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;

int arr[6][2];

inline int ce(int p, int q) {
	return (p%q == 0 ? p/q:p/q+1);
}
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n, k;
	cin >> n >> k;
	while(n--) {
		int s,y;
		cin >> s >> y;
		y--;
		arr[y][s]++;
	}
	int ans = 0;
	rep(i,6) rep(j,2) {
		ans += ce(arr[i][j],k);
	}
	cout << ans;
}
