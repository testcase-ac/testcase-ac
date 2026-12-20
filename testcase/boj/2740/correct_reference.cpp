#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n,m,k;
	cin >> n >> m;
	int A[n][m];
	rep(i,n)rep(j,m) cin >> A[i][j];
	cin >> m >> k;
	int B[m][k];
	rep(i,m)rep(j,k) cin >> B[i][j];
	rep(i, n) {
		rep(j, k) {
			int res = 0;
			rep(a, m) res += (A[i][a] * B[a][j]);
			cout << res << ' ';
		}
		cout << '\n';
	}
}
