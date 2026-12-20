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

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n, m;
	cin >> n >> m;
	int arr[n];
	rep(i, n) arr[i] = i+1;
	rep(i, m) {
		int u,v;
		cin >> u >> v;
		u--, v--;
		swap(arr[u], arr[v]);
	}
	rep(i, n) cout << arr[i] << ' ';
}
