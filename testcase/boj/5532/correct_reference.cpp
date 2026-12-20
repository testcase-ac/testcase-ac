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
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;
inline int f(int a, int b) { return (a%b == 0 ? a/b : a/b+1);}
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int l, a, b, c, d;
	cin >> l >> a >> b >> c >> d;
	cout << (l - max(f(a,c), f(b,d)));
}
