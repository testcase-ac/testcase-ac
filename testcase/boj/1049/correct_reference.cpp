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
	//ios::sync_with_stdio(false);cin.tie(NULL);
	int n, m, one=MOD, six=MOD;
	cin >> n >> m;
	rep(i, m) {
		int s, o;
		cin >> s >> o;
		one = min(one,o);
		six = min(six,s);
	}
	int ans = 0;
	int s = n / 6;
	ans += s*min(six, one*6);
	int o = n % 6;
	ans += min(six, o*one);
	cout << ans;
}
