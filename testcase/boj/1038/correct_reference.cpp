#include <iostream>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <algorithm>
#include <vector>
#include <set>
#include <map>
#include <queue>
#include <stack>

#define MOD 1000000007
#define ll long long
#define len(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))
#define deb(v) cout << #v << ':' << v << '\n'

using namespace std;
vector<ll> dp[10][10];

inline ll append(ll num, ll app) {
	ll f = 1;
	ll n = num;
	do {
		n /= 10;
		f *= 10;
	} while(n);
	return app*f+num;
}

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	rep(j, 10) dp[0][j] = {j};
	for(int i=1; i<10; i++)
		for(int j=i; j<10; j++)
			for(int k=0; k<j; k++)
				for(ll d: dp[i-1][k])
					dp[i][j].push_back(append(d, j));
	rep(i, 10) {
		rep(j, 10) {
			if(n < len(dp[i][j]))
				return !(cout << dp[i][j][n]);
			n -= len(dp[i][j]);
		}
	}
	cout << -1;
}
