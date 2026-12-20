#include <iostream>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <algorithm>
#include <iomanip>
#include <chrono>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <queue>
#include <stack>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n';
#define ldb long double
using namespace std;
int stk[500001];
int *ptr = stk;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	ll ans = 0;
	while(n--) {
		int t;
		cin >> t;
		while(ptr != stk && *(ptr-1) < t) {
			ptr--;
			ans++;
		}
		auto lb = lower_bound(stk, ptr, t, [](int a, int b){return a > b;});
		if(lb != stk) lb--;
		ans += (ptr - lb);
		*ptr++ = t;
	}
	cout << ans;
}
