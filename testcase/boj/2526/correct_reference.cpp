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
	int n,p;
	cin >> n >> p;
	vector<int> ok(p);
	int now = n;
	now = (now*n)%p;
	int i = 1;
	while(!ok[now]) {
		ok[now] = i;
		i++;
		now = (now*n)%p;
	}
	cout << (i - ok[now]);
}
