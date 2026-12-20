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
	int n, l;
	cin >> n >> l;
	for(int i=l; i<=100; i++) {
		ldb res = (ldb)n/i-(ldb)(i-1)/2;
		if(res == (int)res && res >= 0) {
			int r = (int)res;
			for(int j=r; j<r+i; j++) cout << j << ' ';
			return 0;
		}
	}
	cout << -1;
}
