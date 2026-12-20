#include <iostream>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <algorithm>
#include <functional>
#include <vector>
#include <set>
#include <map>
#include <queue>
#include <stack>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))
#define def function
#define deb(v) cout << #v << ':' << v << '\n';
#define ldb long double
using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	int a[n];
	rep(i,n) cin >> a[i];
	sort(a, a+n);
	int lb = lower_bound(a, a+n, 1) - a;
	int ub = upper_bound(a+lb, a+n, 1) - a;
	int i = 0, ans = 0;
	while(i+1 < lb) {
		ans += a[i] * a[i+1];
		i+=2;
	}
	while(i < ub || (n-i)%2)
		ans += a[i++];
	while(i < n) {
		ans += a[i] * a[i+1];
		i+= 2;
	}
	cout << ans;
}
