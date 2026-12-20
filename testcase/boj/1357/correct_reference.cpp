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

int rev(int i) {
	string str = to_string(i);
	reverse(str.begin(), str.end());
	return stoi(str);
}

int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	int x, y;
	cin >> x >> y;
	cout << rev(rev(x)+rev(y));
}
