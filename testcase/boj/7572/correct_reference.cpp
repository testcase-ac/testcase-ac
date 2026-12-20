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
using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	if(n < 2013)
		n += 2400;
	int i = 5, j = 9, y = 2013;
	while(y < n) {
		i++;
		j++;
		y++;
		if(i >= 12) i = 0;
		if(j >= 10) j = 0;
	}
	cout << (char)(i+'A') << j;
}
